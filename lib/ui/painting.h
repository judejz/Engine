
#ifndef KEELS_LIB_UI_PAINTING_H_
#define KEELS_LIB_UI_PAINTING_H_

#include <any>
#include <array>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <functional>
#include <future>
#include <iomanip>
#include <iterator>
#include <memory>
#include <optional>
#include <sstream>
#include <stack>
#include <string>
#include <unordered_set>
#include "flutter/lib/base/bytedata.h"
#include "flutter/lib/base/clamp.h"
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/base/matrix4.h"
#include "math.h"
#include "painting/codec.h"
#include "painting/color_filter.h"
#include "painting/fragment_shader.h"
#include "painting/image.h"
#include "painting/image_filter.h"
#include "painting/immutable_buffer.h"

namespace keels {
using Uint8List = std::vector<uint8_t>;
class Color;
static constexpr Endianness _kFakeHostEndian = Endianness::little;
bool _rectIsValid(const keels::Rect& rect);
bool _rrectIsValid(const keels::RRect& rrect);
bool _offsetIsValid(const keels::Offset& offset);
bool _matrix4IsValid(const keels::Matrix4& matrix4);
bool _radiusIsValid(const keels::Radius& radius);
Color _scaleAlpha(const Color& a, double factor);

template <typename T>
using _Callback = std::function<void(T result)>;

// Typedef for _CallbackWithError<T>
template <typename T>
using _CallbackWithError =
    std::function<void(T result, const std::string* error)>;

// Typedef for _Callbacker<T>
template <typename T>
using _Callbacker = std::function<std::string(_Callback<T>)>;

// Typedef for _CallbackerWithError<T>
template <typename T>
using _CallbackerWithError = std::function<std::string(_CallbackWithError<T>)>;

template <typename T>
std::future<T> _futurize(_Callbacker<T> callbacker) {
  std::promise<T> promise;
  auto future = promise.get_future();

  // If the callback synchronously throws an error, then synchronously
  // rethrow that error instead of adding it to the completer. This
  // prevents the Zone from receiving an uncaught exception.
  bool isSync = true;

  auto callback = [&promise, &isSync](std::optional<T> t) {
    if (!t.has_value()) {
      // TODO: Exception
      if (isSync) {
        return future;
        // throw std::runtime_error("operation failed");
      } else {
        promise.set_exception(
            std::make_exception_ptr(std::runtime_error("operation failed")));
      }
    } else {
      promise.set_value(t.value());
    }
  };

  std::string error = callbacker(callback);
  isSync = false;

  // TODO: Exception
  // if (!error.empty()) {
  //   throw std::runtime_error(error);
  // }

  assert(!error.empty());

  return future;
}

// Function to futurize a _CallbackerWithError<T>
template <typename T>
std::future<T> _futurizeWithError(_CallbackerWithError<T> callbackerWithError) {
  std::promise<T> promise;
  auto future = promise.get_future();

  // If the callback synchronously throws an error, then synchronously
  // rethrow that error instead of adding it to the completer. This
  // prevents the Zone from receiving an uncaught exception.
  bool isSync = true;

  auto callbackWithError = [&promise, &isSync](std::optional<T> t,
                                               const std::string* error) {
    if (t.has_value()) {
      promise.set_value(t.value());
    } else {
      if (isSync) {
        return future;
        // TODO: Exception
        // throw std::runtime_error(error ? *error : "operation failed");
      } else {
        promise.set_exception(std::make_exception_ptr(
            std::runtime_error(error ? *error : "operation failed")));
      }
    }
  };

  std::string error = callbackerWithError(callbackWithError);
  isSync = false;

  assert(error.empty());
  // TODO : Exception
  // if (!error.empty()) {
  //   throw std::runtime_error(error);
  // }

  return future;
}

/// An immutable 32 bit color value in ARGB format.
class Color {
 public:
  Color() {}
  /// Construct a color from the lower 32 bits of an [int].
  ///
  /// The bits are interpreted as follows:
  ///
  /// * Bits 24-31 are the alpha value.
  /// * Bits 16-23 are the red value.
  /// * Bits 8-15 are the green value.
  /// * Bits 0-7 are the blue value.
  ///
  /// In other words, if AA is the alpha value in hex, RR the red value in hex,
  /// GG the green value in hex, and BB the blue value in hex, a color can be
  /// expressed as `const Color(0xAARRGGBB)`.
  ///
  /// For example, to get a fully opaque orange, you would use `const
  /// Color(0xFFFF9000)` (`FF` for the alpha, `FF` for the red, `90` for the
  /// green, and `00` for the blue).
  Color(int64_t value) : value(value & 0xFFFFFFFF) {}
  Color(int64_t a, int64_t r, int64_t g, int64_t b)
      : value((((a & 0xff) << 24) | ((r & 0xff) << 16) | ((g & 0xff) << 8) |
               ((b & 0xff) << 0)) &
              0xFFFFFFFF) {}

  /// Construct a color from the lower 8 bits of four integers.
  ///
  /// * `a` is the alpha value, with 0 being transparent and 255 being fully
  ///   opaque.
  /// * `r` is [red], from 0 to 255.
  /// * `g` is [green], from 0 to 255.
  /// * `b` is [blue], from 0 to 255.
  ///
  /// Out of range values are brought into range using modulo 255.
  ///
  /// See also [fromRGBO], which takes the alpha value as a floating point
  /// value.
  static Color fromARGB(int64_t a, int64_t r, int64_t g, int64_t b);

  /// Create a color from red, green, blue, and opacity, similar to `rgba()` in
  /// CSS.
  ///
  /// * `r` is [red], from 0 to 255.
  /// * `g` is [green], from 0 to 255.
  /// * `b` is [blue], from 0 to 255.
  /// * `opacity` is alpha channel of this color as a double, with 0.0 being
  ///   transparent and 1.0 being fully opaque.
  ///
  /// Out of range values are brought into range using modulo 255.
  ///
  /// See also [fromARGB], which takes the opacity as an integer value.
  static Color fromRGBO(int64_t r, int64_t g, int64_t b, double opacity);
  static Color fromHSV(double h, double s, double v);
  static Color fromAHSV(int64_t a, double h, double s, double v);
  static Color fromHSL(double h, double s, double l);
  static Color fromAHSL(int64_t a, double h, double s, double l);

  int64_t getValue() const { return value; }

  /// The alpha channel of this color in an 8 bit value.
  ///
  /// A value of 0 means this color is fully transparent. A value of 255 means
  /// this color is fully opaque.
  int64_t getAlpha() const { return (0xff000000 & value) >> 24; }

  /// The alpha channel of this color as a double.
  ///
  /// A value of 0.0 means this color is fully transparent. A value of 1.0 means
  /// this color is fully opaque.
  double getOpacity() const { return getAlpha() / 0xff; }

  /// The red channel of this color in an 8 bit value.
  int64_t getRed() const { return (0x00ff0000 & value) >> 16; }

  /// The green channel of this color in an 8 bit value.
  int64_t getGreen() const { return (0x0000ff00 & value) >> 8; }

  /// The blue channel of this color in an 8 bit value.
  int64_t getBlue() const { return (0x000000ff & value) >> 0; }

  /// Returns a new color that matches this color with the alpha channel
  /// replaced with `a` (which ranges from 0 to 255).
  ///
  /// Out of range values will have unexpected effects.
  Color withAlpha(int64_t a) const;

  /// Returns a new color that matches this color with the alpha channel
  /// replaced with the given `opacity` (which ranges from 0.0 to 1.0).
  ///
  /// Out of range values will have unexpected effects.
  Color withOpacity(double opacity) const;

  /// Returns a new color that matches this color with the red channel replaced
  /// with `r` (which ranges from 0 to 255).
  ///
  /// Out of range values will have unexpected effect
  Color withRed(int64_t r) const;

  /// Returns a new color that matches this color with the green channel
  /// replaced with `g` (which ranges from 0 to 255).
  ///
  /// Out of range values will have unexpected effects.
  Color withGreen(int64_t g) const;

  /// Returns a new color that matches this color with the blue channel replaced
  /// with `b` (which ranges from 0 to 255).
  ///
  /// Out of range values will have unexpected effects.
  Color withBlue(int64_t b) const;

  static double _linearizeColorComponent(double component);

  /// Returns a brightness value between 0 for darkest and 1 for lightest.
  ///
  /// Represents the relative luminance of the color. This value is
  /// computationally expensive to calculate.
  double computeLuminance() const;

  /// Linearly interpolate between two colors.
  ///
  /// This is intended to be fast but as a result may be ugly. Consider
  /// [HSVColor] or writing custom logic for interpolating colors.
  ///
  /// If either color is null, this function linearly interpolates from a
  /// transparent instance of the other color. This is usually preferable to
  /// interpolating from [material.Colors.transparent] (`const
  /// Color(0x00000000)`), which is specifically transparent _black_.
  ///
  /// The `t` argument represents position on the timeline, with 0.0 meaning
  /// that the interpolation has not started, returning `a` (or something
  /// equivalent to `a`), 1.0 meaning that the interpolation has finished,
  /// returning `b` (or something equivalent to `b`), and values in between
  /// meaning that the interpolation is at the relevant point on the timeline
  /// between `a` and `b`. The interpolation can be extrapolated beyond 0.0 and
  /// 1.0, so negative values and values greater than 1.0 are valid (and can
  /// easily be generated by curves such as [Curves.elasticInOut]). Each channel
  /// will be clamped to the range 0 to 255.
  ///
  /// Values for `t` are usually obtained from an [Animation<double>], such as
  /// an [AnimationController].
  static std::optional<Color> lerp(const Color* a, const Color* b, double t);

  /// Combine the foreground color as a transparent color over top
  /// of a background color, and return the resulting combined color.
  ///
  /// This uses standard alpha blending ("SRC over DST") rules to produce a
  /// blended color from two colors. This can be used as a performance
  /// enhancement when trying to avoid needless alpha blending compositing
  /// operations for two things that are solid colors with the same shape, but
  /// overlay each other: instead, just paint one with the combined color.
  static Color alphaBlend(const Color& foreground, const Color& background);

  /// Returns an alpha value representative of the provided [opacity] value.
  ///
  /// The [opacity] value may not be null.
  static int64_t getAlphaFromOpacity(double opacity);

  bool operator==(const Color& other) const { return value == other.value; }
  bool operator!=(const Color& other) const { return !(*this == other); }
  int64_t hashCode() const;
  std::string toString() const;

 private:
  int64_t value{0};  // 32-bit ARGB value
  static double hue2rgb(double p, double q, double t);
};

enum class BlendMode {
  CLEAR,
  SRC,
  DST,
  SRC_OVER,
  DST_OVER,
  SRC_IN,
  DST_IN,
  SRC_OUT,
  DST_OUT,
  SRC_ATOP,
  DST_ATOP,
  XOR_,
  PLUS,
  MODULATE,
  SCREEN,
  OVERLAY,
  DARKEN,
  LIGHTEN,
  COLOR_DODGE,
  COLOR_BURN,
  HARD_LIGHT,
  SOFT_LIGHT,
  DIFFERENCE,
  EXCLUSION,
  MULTIPLY,
  HUE,
  SATURATION,
  COLOR,
  LUMINOSITY
};
enum class FilterQuality { NONE, LOW, MEDIUM, HIGH };

std::string filterQualityToString(FilterQuality quality) {
  switch (quality) {
    case FilterQuality::NONE:
      return "none";
    case FilterQuality::LOW:
      return "low";
    case FilterQuality::MEDIUM:
      return "medium";
    case FilterQuality::HIGH:
      return "high";
    default:
      return "unknown";
  }
}

enum class StrokeCap { butt, round, square };
enum class StrokeJoin { miter, round, bevel };
enum class PaintingStyle { fill, stroke };
enum class Clip { none, hardEdge, antiAlias, antiAliasWithSaveLayer };

class AColorFilter;
class AImageFilter;
class _Shader;
class MaskFilter;

/// A description of the style to use when drawing on a [Canvas].
class Paint {
 public:
  Paint() {}

  static constexpr int64_t _kIsAntiAliasIndex = 0;
  static constexpr int64_t _kColorIndex = 1;
  static constexpr int64_t _kBlendModeIndex = 2;
  static constexpr int64_t _kStyleIndex = 3;
  static constexpr int64_t _kStrokeWidthIndex = 4;
  static constexpr int64_t _kStrokeCapIndex = 5;
  static constexpr int64_t _kStrokeJoinIndex = 6;
  static constexpr int64_t _kStrokeMiterLimitIndex = 7;
  static constexpr int64_t _kFilterQualityIndex = 8;
  static constexpr int64_t _kMaskFilterIndex = 9;
  static constexpr int64_t _kMaskFilterBlurStyleIndex = 10;
  static constexpr int64_t _kMaskFilterSigmaIndex = 11;
  static constexpr int64_t _kInvertColorIndex = 12;

  static constexpr int64_t _kIsAntiAliasOffset = _kIsAntiAliasIndex << 2;
  static constexpr int64_t _kColorOffset = _kColorIndex << 2;
  static constexpr int64_t _kBlendModeOffset = _kBlendModeIndex << 2;
  static constexpr int64_t _kStyleOffset = _kStyleIndex << 2;
  static constexpr int64_t _kStrokeWidthOffset = _kStrokeWidthIndex << 2;
  static constexpr int64_t _kStrokeCapOffset = _kStrokeCapIndex << 2;
  static constexpr int64_t _kStrokeJoinOffset = _kStrokeJoinIndex << 2;
  static constexpr int64_t _kStrokeMiterLimitOffset = _kStrokeMiterLimitIndex
                                                      << 2;
  static constexpr int64_t _kFilterQualityOffset = _kFilterQualityIndex << 2;
  static constexpr int64_t _kMaskFilterOffset = _kMaskFilterIndex << 2;
  static constexpr int64_t _kMaskFilterBlurStyleOffset =
      _kMaskFilterBlurStyleIndex << 2;
  static constexpr int64_t _kMaskFilterSigmaOffset = _kMaskFilterSigmaIndex
                                                     << 2;
  static constexpr int64_t _kInvertColorOffset = _kInvertColorIndex << 2;

  static constexpr int64_t _kShaderIndex = 0;
  static constexpr int64_t _kColorFilterIndex = 1;
  static constexpr int64_t _kImageFilterIndex = 2;
  static constexpr int64_t _kObjectCount = 3;

  static constexpr int64_t _kDataByteCount = 52;
  static constexpr int64_t _kColorDefault = 0xFF000000;
  static constexpr double _kStrokeMiterLimitDefault = 4.0;
  static constexpr int64_t _kBlendModeDefault =
      static_cast<int64_t>(BlendMode::srcOver);

  std::vector<std::optional<std::any>> _ensureObjectsInitialized();

  /// Whether to apply anti-aliasing to lines and images drawn on the
  /// canvas.
  /// Defaults to true.
  bool isAntiAlias() const;
  void setIsAntiAlias(bool value);

  /// The color to use when stroking or filling a shape.
  ///
  /// Defaults to opaque black.
  Color getColor() const;
  void setColor(const Color& value);

  /// A blend mode to apply when a shape is drawn or a layer is composited.
  ///
  /// The source colors are from the shape being drawn (e.g. from
  /// [Canvas.drawPath]) or layer being composited (the graphics that were drawn
  /// between the [Canvas.saveLayer] and [Canvas.restore] calls), after applying
  /// the [colorFilter], if any.
  ///
  /// The destination colors are from the background onto which the shape or
  /// layer is being composited.
  ///
  /// Defaults to [BlendMode.srcOver].
  BlendMode getBlendMode() const;
  void setBlendMode(BlendMode value);

  /// Whether to paint inside shapes, the edges of shapes, or both.
  ///
  /// Defaults to [PaintingStyle.fill].
  PaintingStyle getStyle() const;
  void setStyle(PaintingStyle value);

  /// How wide to make edges drawn when [style] is set to
  /// [PaintingStyle.stroke]. The width is given in logical pixels measured in
  /// the direction orthogonal to the direction of the path.
  ///
  /// Defaults to 0.0, which correspond to a hairline width.
  double getStrokeWidth() const;
  void setStrokeWidth(double value);

  /// The kind of finish to place on the end of lines drawn when
  /// [style] is set to [PaintingStyle.stroke].
  ///
  /// Defaults to [StrokeCap.butt], i.e. no caps.
  StrokeCap getStrokeCap() const;
  void setStrokeCap(StrokeCap value);

  /// The kind of finish to place on the joins between segments.
  ///
  /// This applies to paths drawn when [style] is set to [PaintingStyle.stroke],
  /// It does not apply to points drawn as lines with [Canvas.drawPoints].
  ///
  /// Defaults to [StrokeJoin.miter], i.e. sharp corners.
  StrokeJoin getStrokeJoin() const;
  void setStrokeJoin(StrokeJoin value);

  /// The limit for miters to be drawn on segments when the join is set to
  /// [StrokeJoin.miter] and the [style] is set to [PaintingStyle.stroke]. If
  /// this limit is exceeded, then a [StrokeJoin.bevel] join will be drawn
  /// instead. This may cause some 'popping' of the corners of a path if the
  /// angle between line segments is animated, as seen in the diagrams below.
  ///
  /// This limit is expressed as a limit on the length of the miter.
  ///
  /// Defaults to 4.0.  Using zero as a limit will cause a [StrokeJoin.bevel]
  /// join to be used all the time.
  float getStrokeMiterLimit() const;
  void setStrokeMiterLimit(double value);

  /// A mask filter (for example, a blur) to apply to a shape after it has been
  /// drawn but before it has been composited into the image.
  std::optional<MaskFilter> getMaskFilter() const;
  void setMaskFilter(std::optional<MaskFilter> value);

  /// Controls the performance vs quality trade-off to use when sampling
  /// bitmaps, as with an [ImageShader], or when drawing images, as with
  /// [Canvas.drawImage], [Canvas.drawImageRect], [Canvas.drawImageNine] or
  /// [Canvas.drawAtlas].
  ///
  /// Defaults to [FilterQuality.none
  FilterQuality getFilterQuality() const;
  void setFilterQuality(FilterQuality value);

  /// The shader to use when stroking or filling a shape.
  /// When this is null, the [color] is used instead.
  std::optional<_Shader> getShader() const;
  void setShader(std::optional<keels::_Shader*> value);

  /// A color filter to apply when a shape is drawn or when a layer is
  /// composited.
  /// See [ColorFilter] for details.
  std::optional<AColorFilter> getColorFilter() const;
  void setColorFilter(std::optional<AColorFilter> value);

  /// The [ImageFilter] to use when drawing raster images
  /// See [ImageFilter] for details.
  std::optional<AImageFilter> getImageFilter() const;
  void setImageFilter(std::optional<AImageFilter> value);

  /// Whether the colors of the image are inverted when drawn.
  ///
  /// Inverting the colors of an image applies a new color filter that will
  /// be composed with any user provided color filters. This is primarily
  /// used for implementing smart invert on iOS.
  bool getInvertColors() const;
  void setInvertColors(bool value);

  std::string toString() const;

 private:
  ByteData _data = ByteData(_kDataByteCount);
  std::vector<std::optional<std::any>> _objects;

  std::string getStrokeCapString(StrokeCap cap) const;
  std::string getStrokeJoinString(StrokeJoin join) const;
  std::string getBlendModeString(BlendMode mode) const;
  std::string getFilterQualityString(FilterQuality quality) const;
};

enum class ColorSpace { SRGB, EXTENDEDSRGB };

enum class ImageByteFormat {
  RAW_RGBA,
  RAW_STRAIGHT_RGBA,
  RAW_UNMODIFIED,
  RAW_EXTENDED_RGBA_128,
  PNG
};

enum class PixelFormat { RGBA8888, BGRA8888, RGBA_FLOAT32 };

class Image;
// class _Image;

using _Image = ::flutter::CanvasImage;

/// Signature for [Image] lifecycle events.

using StackTrace = std::stack<std::string>;

static std::shared_ptr<StackTrace> currentStackTrace =
    std::make_shared<StackTrace>();

// base class _Image extends NativeFieldWrapperClass1 {
// class _Image {
//  public:
//   // This class is created by the engine, and should not be instantiated
//   // or extended directly.
//   //
//   // _Images are always handed out wrapped in [Image]s. To create an [Image],
//   // use the ImageDescriptor API.
//   _Image() { _image = flutter::CanvasImage::Create(); }

//   int width() { return _image->width(); }

//   int height() { return _image->height(); }

//   std::future<ByteData> toByteData(
//       ImageByteFormat format = ImageByteFormat::RAW_RGBA) {
//     _CallbackerWithError<ByteData> callbackerWithError =
//         [format, this](const _CallbackWithError<ByteData>& callback) {
//           std::optional<std::string> result = _toByteData(
//               static_cast<int>(format),
//               [callback](const Uint8List* encoded, const std::string* error)
//               {
//                 if (encoded) {
//                   callback(ByteData(*encoded), nullptr);
//                 } else {
//                   callback(ByteData(0), error);
//                 }
//               });
//           return result;
//         };
//     return _futurizeWithError(callbackerWithError);
//   }
//   std::optional<std::string> _toByteData(int format,
//                                          std::function<void(Uint8List*,
//                                                             std::string*)>
//                                              callback) {
//     return _image->toByteData(format, callback);
//   }

//   void dispose() {
//     assert(!_disposed);
//     assert(_handles.empty());
//     _disposed = true;
//     _image->dispose();
//   }

//   void _dispose() { _image->dispose(); }

//   int colorSpace() { return _image->colorSpace(); }

//   bool getDisposed() { return _disposed; }

//   std::string toString() {
//     return "[" + std::to_string(width()) + "*" + std::to_string(height()) +
//     "]";
//   }

//   std::unordered_set<std::shared_ptr<Image>> handles() const {
//     return _handles;
//   }

//  private:
//   bool _disposed = false;
//   std::unordered_set<std::shared_ptr<Image>> _handles;
//   fml::RefPtr<flutter::CanvasImage> _image;
// };

class Image {
  //  public:
  Image(std::shared_ptr<_Image> image, int width, int height)
      : _image(std::move(image)), width(width), height(height) {
    _debugStack = keels::currentStackTrace;
    _image->handles().insert(std::shared_ptr<Image>(this));
    if (onCreate) {
      onCreate(*this);
    }
  }

  static std::function<void(Image&)> onCreate;
  static std::function<void(Image&)> onDispose;

  void dispose();

  bool debugDisposed() const;

  std::future<ByteData> toByteData(
      ImageByteFormat format = ImageByteFormat::RAW_RGBA) const;

  ColorSpace getColorSpace() const;

  std::optional<std::vector<std::shared_ptr<StackTrace>>>
  debugGetOpenHandleStackTraces() const;

  std::shared_ptr<Image> clone();

  bool isCloneOf(const std::shared_ptr<Image>& other) const;

  std::string toString() const;

  std::shared_ptr<_Image> getImage() const { return _image; }
  void setImage(std::shared_ptr<_Image> image) { _image = image; }
  int getWidth() const { return width; }
  void setWidth(int width) { this->width = width; }
  int getHeight() const { return height; }
  void setHeight(int height) { this->height = height; }
  bool getDisposed() const { return _disposed; }
  void setDisposed(bool disposed) { _disposed = disposed; }

 private:
  std::shared_ptr<_Image> _image;
  int width;
  int height;
  bool _disposed = false;
  std::shared_ptr<StackTrace> _debugStack;
};

Image _wrapImage(_Image image) {
  return Image(image, image.width(), image.height());
}

/// Callback signature for [decodeImageFromList].
using ImageDecoderCallback = std::function<void(Image&)>;
using Duration = std::chrono::milliseconds;
class FrameInfo {
 public:
  /// This class is created by the engine, and should not be instantiated
  /// or extended directly.
  /// To obtain an instance of the [FrameInfo] interface, see
  /// [Codec.getNextFrame].
  FrameInfo(Duration duration, std::shared_ptr<Image> image)
      : duration(duration), image(image) {}

  std::shared_ptr<Image> getImage() const { return image; }
  Duration getDuration() const { return duration; }

 private:
  Duration duration;
  std::shared_ptr<Image> image;
};

using ImageEventCallback = std::function<void(Image)>;

using Codec = ::flutter::Codec
    // class Codec {
    //  public:
    //   virutal std::future<FrameInfo> getNextFrame() = 0;
    //   virtual void dispose() = 0;

    //  private:
    //   int frameCount;
    //   int repetitionCount;
    // };

    // class _NativeCodec : public Codec {

    //   public:
    //   _NativeCodec()  {}

    //   std::optional<int> _cachedFrameCount;

    //   int frameCount() const{
    //     if(_cachedRepetitionCount.has_value()){
    //       return _cachedRepetitionCount.value()
    //     }else{
    //       return _frameCount
    //     }
    //   }

    //   std::optional<int> _cachedRepetitionCount;

    //   int repetitionCount(){
    //     if(_cachedRepetitionCount.has_value()){
    //       return _cachedRepetitionCount.value();
    //     }else{
    //       return _repetitionCount;
    //     }
    //   }

    //   int _repetitionCount(){

    //   }

    //   int getFrameCount() override {
    //     if (_cachedFrameCount.has_value()) {
    //         return _cachedFrameCount.value();
    //     }
    //     return _frameCount;
    // }

    //   private:
    //     int _frameCount() {
    //       Codec::frameCount();
    //     }

    //     int _repetitionCount() {
    //         return 1;
    //     }

    // }

    using Uint8List = std::vector<uint8_t>;

class ImmutableBuffer {
 public:
  ImmutableBuffer(int length) : _length(length), _debugDisposed(false) {}

  static std::future<ImmutableBuffer> fromUint8List(const Uint8List& list) {
    auto instance = std::make_shared<ImmutableBuffer>(list.size());
    // std::promise<ImmutableBuffer> promise;
    // auto future = promise.get_future();

    // auto callback = [_promise = std::move(promise)]() mutable {
    //   _promise.set_value(ImmutableBuffer(_promise.get_future().share().get()));
    // };

    // std::string result = _init(list);
    // if (!result.empty()) {
    //   promise.set_exception(
    //       std::make_exception_ptr(std::runtime_error(result)));
    // } else {
    //   callback();
    // }

    // return future;

    return _futurize((_Callback<void> callback) {
             return instance._init(list, callback);
           })
        .then((_) = > instance);
    // return _futurize()
  }

  static std::future<ImmutableBuffer> fromAsset(const std::string& assetKey) {
    std::string encodedKey = uri::encode(assetKey);
    auto instance = std::make_shared<ImmutableBuffer>(0);
    std::promise<ImmutableBuffer> promise;
    auto future = promise.get_future();

    auto callback = [_promise = std::move(promise)](int length) mutable {
      _promise.set_value(
          ImmutableBuffer(*_promise.get_future().share().get(), length));
    };

    int length = _initFromAsset(instance.get(), encodedKey, callback);
    if (length == -1) {
      promise.set_exception(
          std::make_exception_ptr(std::runtime_error("Asset not found")));
    } else {
      instance->_length = length;
      callback(length);
    }

    return future;
  }

  static std::future<ImmutableBuffer> fromFilePath(const std::string& path) {
    auto instance = std::make_shared<ImmutableBuffer>(0);
    std::promise<ImmutableBuffer> promise;
    auto future = promise.get_future();

    auto callback = [_promise = std::move(promise)](int length) mutable {
      _promise.set_value(
          ImmutableBuffer(*_promise.get_future().share().get(), length));
    };

    int length = _initFromFile(instance.get(), path, callback);
    if (length == -1) {
      promise.set_exception(std::make_exception_ptr(
          std::runtime_error("Could not load file at " + path)));
    } else {
      instance->_length = length;
      callback(length);
    }

    return future;
  }

  std::optional<std::string> _init(std::vector<uint8_t> list) {
    return flutter::ImmutableBuffer::init2(list);
  }

  std::optional<std::string> _initFromAsset(std::string assetKey,
                                            std::function<int> callback) {
    return flutter::ImmutableBuffer::initFromAsset(assetKey, callback);
  }

  std::optional<std::string> _initFromFile(std::string assetKey,
                                           std::function<int> callback) {
    return flutter::ImmutableBuffer::initFromFile(assetKey, callback);
  }

  int length() const { return _length; }
  int _length;

  bool _debugDisposed = false;
  bool debugDisposed() const {
    bool disposed;
    disposed = _debugDisposed;
    return disposed;
  }

  void dispose() {
    assert(!_debugDisposed);
    _debugDisposed = true;
    _dispose(this);
  }

  void _dispose() { return immutableBuffer.dispose(); }

 private:
  fml::RefPtr<flutter::ImmutableBuffer> immutableBuffer = _init();
};

class TargetImageSize {
 public:
  TargetImageSize(std::optional<int> width = std::nullopt,
                  std::optional<int> height = std::nullopt)
      : width_(width), height_(height) {
    assert(width == std::nullopt || width > 0);
    assert(height == std::nullopt || height > 0);
  }

  std::optional<int> width() const { return width_; }
  std::optional<int> height() const { return height_; }

  std::string toString() const {
    if (width_.has_value() && height_.has_value()) {
      return "TargetImageSize(" + std::to_string(width_.value()) + " x " +
             std::to_string(height_.value()) + ")";
    } else if (width_.has_value()) {
      return "TargetImageSize(" + std::to_string(width_.value()) + " x null)";
    } else if (height_.has_value()) {
      return "TargetImageSize(null x " + std::to_string(height_.value()) + ")";
    } else {
      return "TargetImageSize(null x null)";
    }
  }

 private:
  std::optional<int> width_;
  std::optional<int> height_;
};

std::future<std::shared_ptr<flutter::Codec>> instantiateImageCodec(
    const std::vector<uint8_t>& list,
    std::optional<int> targetWidth = 0,
    std::optional<int> targetHeight = 0,
    bool allowUpscaling = true) {
  return std::async(
      std::launch::async, [list, targetWidth, targetHeight, allowUpscaling]() {
        auto buffer = ImmutableBuffer::fromUint8List(list);
        return instantiateImageCodecFromBuffer(buffer->data(), targetWidth,
                                               targetHeight, allowUpscaling);
      });
};

std::future<std::shared_ptr<flutter::Codec>> instantiateImageCodecFromBuffer(
    ImmutableBuffer buffer,
    std::optional<int> targetWidth = std::nullopt,
    std::optional<int> targetHeight = std::nullopt,
    bool allowUpscaling = true) {
  return instantiateImageCodecWithSize(
      buffer, [targetWidth, targetHeight, allowUpscaling](int intrinsicWidth,
                                                          int intrinsicHeight) {
        int finalWidth = targetWidth.value_or(intrinsicWidth);
        int finalHeight = targetHeight.value_or(intrinsicHeight);
        if (!allowUpscaling) {
          if (targetWidth && finalWidth > intrinsicWidth) {
            finalWidth = intrinsicWidth;
          }
          if (targetHeight && finalHeight > intrinsicHeight) {
            finalHeight = intrinsicHeight;
          }
        }

        return TargetImageSize(finalWidth, finalHeight);
      });
}

using TargetImageSizeCallback = std::function<TargetImageSize(int, int)>;

TargetImageSize _getDefaultImageSize(int intrinsicWidth, int intrinsicHeight) {
  return TargetImageSize();
}

class ImageDescriptor;

std::future<std::shared_ptr<flutter::Codec>> instantiateImageCodecWithSize(
    ImmutableBuffer buffer,
    std::optional<TargetImageSizeCallback> getTargetSize =
        _getDefaultImageSize()) {
  return std::async(std::launch::async, [buffer, getTargetSize]() {
    auto descriptor = ImageDescriptor::encoded(buffer).get();
    // try {
    TargetImageSize targetSize =
        getTargetSize(descriptor.width, descriptor.height);

    assert(targetSize.width == 0 || targetSize.width > 0);
    assert(targetSize.height == 0 || targetSize.height > 0);

    auto codec =
        descriptor.instantiateCodec(targetSize.width, targetSize.height);
    return codec;
    // } finally {
    buffer.dispose();
    // }
  });
}

/// Signature for a callback that determines the size to which an image should
/// be decoded given its intrinsic size.
///
/// See also:
///
///  * [instantiateImageCodecWithSize], which used this signature for its
///    `getTargetSize` argument.

void decodeImageFromList(Uint8List list, ImageDecoderCallback callback) {
  _decodeImageFromListAsync(list, callback);
}

void _decodeImageFromListAsync(const std::vector<uint8_t>& list,
                               ImageDecoderCallback callback) {
  // 异步调用，模拟 Dart 中的 await
  auto codecFuture = instantiateImageCodec(list);
  codecFuture.then([callback](std::shared_ptr<Codec> codec) {
    // 获取下一个帧并通过回调传递图像
    auto frameFuture = codec->getNextFrame();
    frameFuture.then([callback](FrameInfo frameInfo) {
      // 调用回调，传递图像
      callback(frameInfo.image);
    });
  });
}

void decodeImageFromPixels(const Uint8List& pixels,
                           int width,
                           int height,
                           PixelFormat format,
                           ImageDecoderCallback callback,
                           std::optional<int> rowBytes = 0,
                           std::optional<int> targetWidth = -1,
                           std::optional<int> targetHeight = -1,
                           bool allowUpscaling = true) {
  if (targetWidth != std::nullopt) {
    assert(allowUpscaling || targetWidth <= width);
  }
  if (targetHeight != std::nullopt) {
    assert(allowUpscaling || targetHeight <= height);
  }

  auto bufferFuture = ImmutableBuffer::fromUint8List(pixels);
  bufferFuture.then([=](std::shared_ptr<ImmutableBuffer> buffer) {
    ImageDescriptor descriptor =
        ImageDescriptor::raw(buffer, width, height, rowBytes, format);

    if (!allowUpscaling) {
      if (targetWidth != std::nullopt && targetWidth > descriptor.width) {
        targetWidth = descriptor.width;
      }
      if (targetHeight != std::nullopt && targetHeight > descriptor.height) {
        targetHeight = descriptor.height;
      }
    }

    auto codec = descriptor.instantiateCodec(targetWidth, targetHeight);

    auto frameInfoFuture = codec->getNextFrame();
    frameInfoFuture.then([=](FrameInfo frameInfo) {
      // 释放资源
      buffer->dispose();
      codec->dispose();
      descriptor.dispose();

      callback(frameInfo.image);
    });
  });
}

enum class PathFillType {
  NONZERO,
  EVENODD
}

enum class PathOperation {
  DIFFERENCE,  ///< Subtract the second path from the first path.
  INTERSECT,   ///< Create a new path that is the intersection of the two paths.
  UNION,  ///< Create a new path that is the union (inclusive-or) of the two
          ///< paths.
  XOR,    ///< Create a new path that is the exclusive-or of the two paths.
  REVERSE_DIFFERENCE  ///< Subtract the first path from the second path.
};

using EngineLayer = ::flutter::EngineLayer;

// class EngineLayer {
//  public:
//   virtual void dispose() = 0;
// };

// class _NativeEngineLayer : public EngineLayer {
//  public:
//   _NativeEngineLayer() {}
// };

// using Float64List = std::vector<double>;

// bool operator==(const Float64List& lhs, const Float64List& rhs) {
//   return lhs.size() == rhs.size() &&
//          std::equal(lhs.begin(), lhs.end(), rhs.begin());
// }

// class Path {
//  public:
//   static std::shared_ptr<Path> create() {
//     return std::make_shared<_NativePath>();
//   }

//   static std::shared_ptr<Path> from(const std::shared_ptr<Path>& source) {
//     auto clonedPath = std::make_shared<_NativePath>();
//     source->clone(clonedPath);
//     return clonedPath;
//   }

//   virtual PathFillType getFillType() = 0;
//   virtual void setFillType() = 0;
//   virtual void moveTo(double x, double y) = 0;
//   virtual void relativeMoveTo(double dx, double dy) = 0;
//   virtual void lineTo(double x, double y) = 0;
//   virtual void relativeLineTo(double dx, double dy) = 0;
//   virtual void quadraticBezierTo(double x1,
//                                  double y1,
//                                  double x2,
//                                  double y2) = 0;
//   virtual void relativeQuadraticBezierTo(double x1,
//                                          double y1,
//                                          double x2,
//                                          double y2) = 0;
//   virtual void cubicTo(double x1,
//                        double y1,
//                        double x2,
//                        double y2,
//                        double x3,
//                        double y3) = 0;
//   virtual void relativeCubicTo(double x1,
//                                double y1,
//                                double x2,
//                                double y2,
//                                double x3,
//                                double y3) = 0;
//   virtual void conicTo(double x1,
//                        double y1,
//                        double x2,
//                        double y2,
//                        double w) = 0;
//   virtual void relativeConicTo(double x1,
//                                double y1,
//                                double x2,
//                                double y2,
//                                double w) = 0;
//   virtual void arcTo(Rect rect,
//                      double startAngle,
//                      double sweepAngle,
//                      bool forceMoveTo) = 0;
//   virtual void arcToPoint(Offset arcEnd,
//                           Radius radius = Radius.zero,
//                           double rotation = 0.0,
//                           bool largeArc = false,
//                           bool clockwise = true, ) = 0;
//   virtual void relativeArcToPoint(Offset arcEndDelta,

//                                   Radius radius = Radius.zero,
//                                   double rotation = 0.0,
//                                   bool largeArc = false,
//                                   bool clockwise = true, ) = 0;
//   virtual void addRect(Rect rect) = 0;
//   virtual void addOval(Rect oval) = 0;
//   virtual void addArc(Rect oval, double startAngle, double sweepAngle) = 0;

//   virtual void addPolygon(List<Offset> points, bool close) = 0;
//   virtual void addRRect(RRect rrect) = 0;
//   virtual void addPath(Path path,
//                        Offset offset,
//                        std::optional<Float64List> matrix4) = 0;
//   virtual void extendWithPath(Path path,
//                               Offset offset,
//                               std::optional<Float64List> matrix4) = 0;
//   virtual void close() = 0;
//   virtual void reset() = 0;
//   virtual bool contains(Offset point) = 0;
//   virtual Path shift(Offset offset) = 0;
//   virtual Path transform(Float64List matrix4) = 0;
//   virtual Rect getBounds() = 0;
//   static Path combine(PathOperation operation, Path path1, Path path2) {
//     _NativePath path = _NativePath();
//     if (path._op(path1 as _NativePath, path2 as _NativePath,
//     operation.index)) {
//       return path;
//     }
//     throw StateError(
//         'Path.combine() failed.  This may be due an invalid path; in
//         particular, check for NaN values.');
//   }
//   virtual PathMetrics computeMetrics({bool forceClosed = false}) = 0;
// };

using _NativePath = ::flutter::CanvasPath;

class Tangent {
 public:
  // Constructor
  Tangent(const Offset& position, const Offset& vector)
      : position(position), vector(vector) {}

  // Factory method to create Tangent from an angle
  static Tangent fromAngle(const Offset& position, double angle) {
    Offset vector(std::cos(angle), std::sin(angle));
    return Tangent(position, vector);
  }

  // Getter for angle
  double getAngle() const { return -std::atan2(vector.dy, vector.dx); }

  // For easy printing
  void print() const {
    std::cout << "Position: ";
    position.print();
    std::cout << "Vector: ";
    vector.print();
    std::cout << "Angle: " << getAngle() << " radians\n";
  }

  Offset position;
  Offset vector;
};

class PathMetricIterator;
class PathMetrics {
 public:
  PathMetrics(std::shared_ptr<Path> path, bool forceClosed) {
    _iterator =
        std::make_shared<PathMetricIterator>(std::make_shared<PathMetric>());
    // 你可以根据 Path 和 forceClosed 初始化 _iterator
  }
  std::shared_ptr<PathMetricIterator> _iterator;
};

class PathMetricIterator
    : public std::iterator<std::input_iterator_tag, PathMetric> {
 public:
  PathMetricIterator(std::shared_ptr<PathMetric> pathMetric)
      : _pathMetric(pathMetric), _index(0) {}

  PathMetricIterator& operator++() {
    // 自定义迭代逻辑，可能会更新 _index 和 _pathMetric
    // 假设我们有一个更新迭代器的逻辑
    ++_index;
    return *this;
  }

  bool operator!=(const PathMetricIterator& other) const {
    return _index != other._index;
  }

  PathMetric& operator*() {
    // 返回当前 PathMetric 元素
    return *_pathMetric;
  }

  PathMetric getCurrent() {
    std::optional<PathMetric> currentMetric = _pathMetric;
    if (currentMetric == std::nullopt) {
      // TODO: throw exception
      // throw RangeError(
      //   'PathMetricIterator is not pointing to a PathMetric. This can happen
      //   in two situations:\n'
      //   '- The iteration has not started yet. If so, call "moveNext" to start
      //   iteration.\n'
      //   '- The iterator ran out of elements. If so, check that "moveNext"
      //   returns true prior to calling "current".'
      // );
      return std::nullopt;
    }
    return currentMetric;
  }

  bool moveNext() {
    if (_pathMeasure._nextContour()) {
      _pathMetric = PathMetric(_pathMeasure);
      return true;
    }
    _pathMetric = std::nullopt;
    return false;
  }

 private:
  std::optional<PathMetric> _pathMetric;
  CanvasPathMeasure _pathMeasure;
  size_t _index;
};

class PathMetric {
 public:
  PathMetric(_PathMeasure _measure)
      : length(_measure.length(_measure.currentContourIndex)),
        isClosed(_measure.isClosed(_measure.currentContourIndex)),
        contourIndex(_measure.currentContourIndex) {}

  double length;
  bool isClosed;
  int contourIndex;
  CanvasPathMeasure _measure;

  std::optional<Tangent> getTangentForOffset(double distance) {
    return _measure.getTangentForOffset(contourIndex, distance);
  }

  Path extractPath(double start, double end, bool startWithMoveTo = true) {
    return _measure.extractPath(contourIndex, start, end, startWithMoveTo);
  }

  std::string toString() {
    return "PathMetric(length: " + std::to_string(length) +
           ", isClosed:" + std::to_string(isClosed) +
           ", contourIndex: " + std::to_string(contourIndex);
  }
}

using Float32List = std::vector<float>;
// _PathMeasure == CanvasPathMeasure

using _PathMeasure = ::flutter::CanvasPathMeasure;

// class _PathMeasure {
//  public:
//   _PathMeasure(CanvasPath* path, bool forceClosed) {
//     _constructor(path, forceClosed);
//   }

//   void _constructor(CanvasPath* path, bool forceClosed) {
//     auto pathMeasure = PathMeasure::Create(path, forceClosed);
//   }

//   double length(int contourIndex) {
//     assert(contourIndex <= currentContourIndex,
//            'Iterator must be advanced before index $contourIndex can be
//            used.');
//     return _length(contourIndex);
//   }

//   double _length(int contourIndex) { return pathMeasure.length(contourIndex);
//   }

//   std::optional<Tangent> getTangentForOffset(int contourIndex,
//                                              double distance) {
//     assert(contourIndex <= currentContourIndex,
//            'Iterator must be advanced before index $contourIndex can be
//            used.');
//     Float32List posTan = _getPosTan(contourIndex, distance);
//     // first entry == 0 indicates that Skia returned false
//     if (posTan[0] == 0.0) {
//       return std::nullopt;
//     } else {
//       return Tangent(Offset(posTan[1], posTan[2]),
//                      Offset(posTan[3], posTan[4]));
//     }
//   }

//   Float32List _getPosTan(int contourIndex, double distance) {
//     return pathMeasure.getPosTan(contourIndex, distance);
//   }

//   Path extractPath(int contourIndex,
//                    double start,
//                    double end,
//                    bool startWithMoveTo = true) {
//     assert(contourIndex <= currentContourIndex,
//            "Iterator must be advanced before index $contourIndex can be
//            used.");
//     _NativePath path = _NativePath._();
//     _extractPath(path, contourIndex, start, end, startWithMoveTo);
//     return path;
//   }

//   void _extractPath(Path outPath,
//                     int contourIndex,
//                     double start,
//                     double end,
//                     bool startWithMoveTo) {
//     pathMeasure.getSegment(Path outPath, int contourIndex, double start,
//                            double end, bool startWithMoveTo);
//   }

//   bool isClosed(int contourIndex) {
//     assert(contourIndex <= currentContourIndex,
//            "Iterator must be advanced before index $contourIndex can be
//            used.");
//     return _isClosed(contourIndex);
//   }

//   bool _isClosed(int contourIndex) {
//     return pathMeasure.isClosed(contourIndex);
//   }

//   bool _nextContour() {
//     bool next = _nativeNextContour();
//     if (next) {
//       currentContourIndex++;
//     }
//     return next;
//   }

//   bool _nativeNextContour() { return pathMeasure.nextContour(); }

//   int currentContourIndex = -1;

//  private:
//   fml::RefPtr<CanvasPathMeasure> pathMeasure;
// }

enum class BlurStyle { NORMAL, SOLID, OUTER, INNER };

/// A mask filter to apply to shapes as they are painted. A mask filter is a
/// function that takes a bitmap of color pixels, and returns another bitmap
/// of color pixels.
class MaskFilter {
 public:
  MaskFilter(BlurStyle style, double sigma) : _style(style), _sigma(sigma) {}

  static constexpr int64_t _TypeNone = 0;
  static constexpr int64_t _TypeBlur = 1;

  /// Creates a mask filter that takes the shape being drawn and blurs it.
  ///
  /// This is commonly used to approximate shadows.
  ///
  /// The `style` argument controls the kind of effect to draw; see
  /// [BlurStyle].
  ///
  /// The `sigma` argument controls the size of the effect. It is the standard
  /// deviation of the Gaussian blur to apply. The value must be greater than
  /// zero. The sigma corresponds to very roughly half the radius of the
  /// effect in pixels.
  ///
  /// A blur is an expensive operation and should therefore be used sparingly.
  ///
  /// The arguments must not be null.
  static MaskFilter blur(BlurStyle style, double sigma);
  BlurStyle style() const { return _style; }
  double sigma() const { return _sigma; }

  bool operator==(const MaskFilter& other) const;
  bool operator!=(const MaskFilter& other) const;

  int64_t hashCode() const;
  std::string toString() const;

 private:
  BlurStyle _style;
  double _sigma;

  std::string blurStyleToString(BlurStyle style) const;
};

using _ColorFilter = ::flutter::ColorFilter;

class ColorFilter : public ImageFilter {
  ColorFilter(Color color, BlendMode blendMode)
      : _color(color), _blendMode(blendMode), _matrix(std::nullopt) {}

  ColorFilter(Color color,
              BlendMode blendMode,
              std::vector<double> matrix,
              int type)
      : _color(color), _blendMode(blendMode), _matrix(matrix), _type(type) {}

  static ColorFilter mode(Color color, BlendMode blendMode) {
    return ColorFilter(color, blendMode);
  }

  static ColorFilter matrix(std::vector<double> matrix) {
    return ColorFilter(std::nullopt, std::nullopt, matrix, _kTypeMatrix);
  }

  static ColorFilter linearToSrgbGamma() {
    return ColorFilter(std::nullopt, std::nullopt, std::nullopt,
                       _kTypeLinearToSrgbGamma);
  }

  static ColorFilter srgbToLinearGamma(){
      return ColorFilter(std::nullopt,
                         std::nullopt,
                         std::nullopt,
                         _kTypeSrgbToLinearGamma)}

  std::optional<Color> _color;
  std::optional<BlendMode> _blendMode;
  std::optional<std::vector<double>> _matrix;
  int _type;

  static constexpr int _kTypeMode = 1;    // MakeModeFilter
  static constexpr int _kTypeMatrix = 2;  // MakeMatrixFilterRowMajor255
  static constexpr int _kTypeLinearToSrgbGamma = 3;  // MakeLinearToSRGBGamma
  static constexpr int _kTypeSrgbToLinearGamma = 4;  // MakeSRGBToLinearGamma

  _ImageFilter _toNativeImageFilter() { _ImageFilter.fromColorFilter(this); }

  std::optional<_ColorFilter> _toNativeColorFilter() {
    switch (_type) {
      case _kTypeMode:
        if (!_color || !_blendMode) {
          return std::nullopt;
        }
        return _ColorFilter::mode(this);  // 调用 _ColorFilter::mode() 方法
      case _kTypeMatrix:
        if (_matrix.empty()) {
          return std::nullopt;
        }
        assert(_matrix.size() == 20 && "Color Matrix must have 20 entries.");
        return _ColorFilter::matrix(this);  // 调用 _ColorFilter::matrix() 方法
      case _kTypeLinearToSrgbGamma:
        return _ColorFilter::linearToSrgbGamma(
            this);  // 调用 _ColorFilter::linearToSrgbGamma() 方法
      case _kTypeSrgbToLinearGamma:
        return _ColorFilter::srgbToLinearGamma(
            this);  // 调用 _ColorFilter::srgbToLinearGamma() 方法
      default:
        // throw std::runtime_error("Unknown mode for ColorFilter.");
        return std::nullopt;
    }
  }

  bool operator==(const ColorFilter& other) const {
    return other._type == _type && _listEquals(other._matrix, _matrix) &&
           other._color == _color && other._blendMode == _blendMode;
  }

  size_t hashCode() const {
    size_t result = 0;
    // Combine hash for _color (using std::hash for shared_ptr)
    if (_color) {
      result ^= std::hash<std::shared_ptr<_ColorFilter>>{}(_color) +
                0x9e3779b9 + (result << 6) + (result >> 2);
    }

    // Combine hash for _blendMode (using std::hash for shared_ptr)
    if (_blendMode) {
      result ^= std::hash<std::shared_ptr<_ColorFilter>>{}(_blendMode) +
                0x9e3779b9 + (result << 6) + (result >> 2);
    }

    // Combine hash for _matrix (using std::hash for std::vector<double>)
    if (!_matrix.empty()) {
      result ^= std::hash<std::vector<double>>{}(_matrix) + 0x9e3779b9 +
                (result << 6) + (result >> 2);
    }

    // Combine hash for _type
    result ^=
        std::hash<int>{}(_type) + 0x9e3779b9 + (result << 6) + (result >> 2);

    return result;
  }

  std::string getShortDescription() {
    switch (_type) {
      case _kTypeMode:
        return 'ColorFilter.mode($_color, $_blendMode)';
      case _kTypeMatrix:
        return 'ColorFilter.matrix($_matrix)';
      case _kTypeLinearToSrgbGamma:
        return 'ColorFilter.linearToSrgbGamma()';
      case _kTypeSrgbToLinearGamma:
        return 'ColorFilter.srgbToLinearGamma()';
      default:
        return 'unknow ColorFilter';
    }
  }

  std::string toString() {
    switch (_type) {
      case _kTypeMode:
        return "ColorFilter.mode(" + _colorToString() + ", " +
               _blendModeToString() + ")";
      case _kTypeMatrix:
        return "ColorFilter.matrix(" + _matrixToString() + ")";
      case _kTypeLinearToSrgbGamma:
        return "ColorFilter.linearToSrgbGamma()";
      case _kTypeSrgbToLinearGamma:
        return "ColorFilter.srgbToLinearGamma()";
      default:
        return "Unknown ColorFilter type. This is an error. If you're seeing "
               "this, please file an issue at "
               "https://github.com/flutter/flutter/issues/new.";
    }
  }
}

// class _ColorFilter {
//  public:
//   static _ColorFilter mode(ColorFilter creator) {
//     assert(creator._type == ColorFilter._kTypeMode) _constructor();
//     _initMode(creator._color !.value, creator._blendMode !.index);
//   }

//   static _ColorFilter matrix(ColorFilter creator) {
//     assert(creator._type == ColorFilter._kTypeMatrix) _constructor();
//     _initMatrix(Float32List.fromList(creator._matrix !));
//   }
//   static _ColorFilter linearToSrgbGamma(ColorFilter creator) {
//     assert(creator._type == ColorFilter._kTypeLinearToSrgbGamma);
//     _constructor();
//     _initLinearToSrgbGamma();
//   }

//   static _ColorFilter srgbToLinearGamma(ColorFilter creator) {
//     assert(creator._type == ColorFilter._kTypeSrgbToLinearGamma);
//     _constructor();
//     _initLinearToSrgbGamma();
//   }

//   ColorFilter creator;

//   void _constructor() { colorFilter = flutter::ColorFilter::Create(); }

//   void _initMode(int color, int blendMode) { colorFilter.initMode(); }

//   void _initMatrix(Float32List matrix) { colorFilter.initMatrix(); }

//   void _initLinearToSrgbGamma() { colorFilter.initLinearToSrgbGamma(); }

//   void _initSrgbToLinearGamma() { colorFilter._initSrgbToLinearGamma(); }

//  private:
//   flutter::ColorFilter colorFilter;
// };

class _ImageFilter;
class ImageFilter {
 public:
  ImageFilter() {}

  static ImageFilter blur(double sigmaX = 0.0,
                          double sigmaY = 0.0,
                          TileMode tileMode = TileMode.clamp) {
    return _GaussianBlurImageFilter(sigmaX : sigmaX, sigmaY : sigmaY,
                                    tileMode : tileMode);
  }

  static ImageFilter dilate(double radiusX = 0.0, double radiusY = 0.0) {
    return _DilateImageFilter(radiusX : radiusX, radiusY : radiusY);
  }

  static ImageFilter erode(double radiusX = 0.0, double radiusY = 0.0) {
    return _ErodeImageFilter(radiusX : radiusX, radiusY : radiusY);
  }

  static ImageFilter matrix(Float64List matrix4,
                            FilterQuality filterQuality = FilterQuality.low) {
    if (matrix4.length != 16) {
      // throw ArgumentError('"matrix4" must have 16 entries.');
      return ImageFilter();
    }
    return _MatrixImageFilter(data : Float64List.fromList(matrix4),
                              filterQuality : filterQuality);
  }

  static ImageFilter compose(ImageFilter outer, ImageFilter inner) {
    return _ComposeImageFilter(innerFilter : inner, outerFilter : outer);
  }

  std::shared_ptr<_ImageFilter> _toNativeImageFilter() {
    return std::make_shared<_ImageFilter>();
  }

  std::string getShortDescription() const { return " "; };
}

class _MatrixImageFilter : public ImageFilter {
 public:
  _MatrixImageFilter(Float64List data, FilterQuality filterQuality)
      : data(data), filterQuality(filterQuality) {}

  _ImageFilter nativeFilter = _ImageFIlter::matrix(this);

  _ImageFilter _toNativeImageFilter() { return nativeFilter; }

  std::string getShortDescription() { return "matrix($data, $filterQuality)"; }

  std::string toString() {
    return "ImageFilter.matrix($data," + filterQualityToString(filterQuality) +
           ")";
  }

  bool operator==(const _MatrixImageFilter& other) {
    return other.filterQuality == filterQuality && other.data == data;
  }

  size_t hashCode() const {
    std::size_t h1 = std::hash<int>{}(static_cast<int>(filterQuality));
    std::size_t h2 = 0;
    for (const auto& val : data) {
      h2 ^= std::hash<double>{}(val) + 0x9e3779b9 + (h2 << 6) + (h2 >> 2);
    }
    return h1 ^ (h2 + 0x9e3779b9 + (h1 << 3) + (h1 >> 3));
  }

  Float64List data;
  FilterQuality filterQuality;
};

class _GaussianBlurImageFilter : public ImageFilter {
 public:
  _GaussianBlurImageFilter(double sigmaX, double sigmaY, TileMode tileMode)
      : sigmaX(sigmaX), sigmaY(sigmaY), tileMode(tileMode) {}

  _ImageFilter nativeFilter = _ImageFilter::blur(this);

  _ImageFilter _toNativeImageFilter() { return nativeFilter; }

  std::string getModeString(TileMode tileMode) {
    switch (tileMode) {
      case TileMode::clamp:
        return "clamp";
      case TileMode::mirror:
        return "mirror";
      case TileMode::repeated:
        return "repeated";
      case TileMode::decal:
        return "decal";
      default:
        return "unknown";
    }
  }

  std::string getShortDescription() {
    return "blur( " + std::to_string(sigmaX) + ", " + std::to_string(sigmaY) +
           ", " + getModeString() + ")";
  }

  std::string toString() {
    return "blur" + std::to_string(sigmaX) + ", " + std::to_string(sigmaY) +
           ", " + getModeString() + ")";
  }

  bool operator==(const _GaussianBlurImageFilter& other) {
    return other.sigmaX == sigmaX && other.sigmaY == sigmaY &&
           other.tileMode == tileMode;
  }

  size_t hashCode() const {
    return std::hash<double>{}(sigmaX) ^ std::hash<double>{}(sigmaY);
  }

  double sigmaX;
  double sigmaY;
  TileMode tileMode;
};

class _DilateImageFilter : public ImageFilter {
  _DilateImageFilter(double radiusX, double radiusY)
      : radiusX(radiusX), radiusY(radiusY) {}

  double radiusX;
  double radiusY;
  _ImageFilter nativeFilter = _ImageFilter::dilate(this);

  _ImageFilter _toNativeImageFilter() { return nativeFilter; }

  std::string getShortDescription() {
    return "dilate( " + std::to_string(sigmaX) + ", " + std::to_string(sigmaY) +
           ")";
  }

  std::string toString() {
    return "ImageFilter.dilate(" + std::to_string(sigmaX) + ", " +
           std::to_string(sigmaY) + ")";
  }

  boo operator==(const _DilateImageFilter& other) {
    return other.radiusX == radiusX && other.radiusY == radiusY;
  }

  size_t hashCode() const {
    return std::hash<double>{}(radiusX) ^ std::hash<double>{}(radiusY);
  }
};

class _ErodeImageFilter : public ImageFilter {
  _ErodeImageFilter(double radiusX, double radiusY)
      : radiusX(radiusX), radiusY(radiusY) {}

  double radiusX;
  double radiusY;

  _ImageFilter nativeFilter = _ImageFilter::erode(this);

  _ImageFilter _toNativeImageFilter() { return nativeFilter; }

  std::string getShortDescription() {
    return "erode( " + std::to_string(radiusX) + ", " +
           std::to_string(radiusY) + ")";
  }

  std::string toString() {
    return "ImageFilter.erode(" + std::to_string(radiusX) + ", " +
           std::to_string(radiusY) + ")";
  }

  bool operator==(const _ErodeImageFilter& other) {
    return other.radiusX == radiusX && other.radiusY == radiusY;
  }

  size_t hashCode() const {
    return std::hash<double>{}(radiusX) ^ std::hash<double>{}(radiusY);
  }
};

class _ComposeImageFilter : public ImageFilter {
  _ComposeImageFilter(const ImageFilter& innerFilter,
                      const ImageFilter& outerFilter)
      : innerFilter(innerFilter), outerFilter(outerFilter) {}

  ImageFilter innerFilter;
  ImageFilter outerFilter;

  _ImageFilter nativeFilter = _ImageFilter::composed(this);

  _ImageFilter _toNativeImageFilter() { return nativeFilter; }

  std::string getShortDescription() {
    return innerFilter.toString() + "->" + outerFilter.toString() + ")";
  }

  std::string toString() {
    return "ImageFilter.compose(source -> " + getShortDescription() +
           "-> result)";
  }

  bool operator==(const _ComposeImageFilter& other) {
    return other.innerFilter == innerFilter && other.outerFilter == outerFilter;
  }

  size_t hashCode() const {
    size_t hashValue = 0;
    hashValue ^= std::hash<ImageFilter>{}(innerFilter);
    hashValue ^= std::hash<ImageFilter>{}(outerFilter);
    return hashValue;
  }
}

using _ImageFilter = ::flutter::ImageFilter

    // class _ImageFilter {
    //  public:
    //   _ImageFilter() {}

    //   static _ImageFilter blur(_GaussianBlurImageFilter filter) {
    //     creator = filter;
    //     _constructor();
    //     _initBlur(filter.sigmaX, filter.sigmaY, filter.tileMode.index);
    //   }

    //   static _ImageFilter dilate(_DilateImageFilter filter) {
    //     creator = filter;
    //     _constructor();
    //     _initDilate(filter.radiusX, filter.radiusY);
    //   }

    //   static _ImageFilter erode(_ErodeImageFilter filter) {
    //     creator = filter;
    //     _constructor();
    //     _initErode(filter.radiusX, filter.radiusY);
    //   }

    //   static _ImageFilter matrix(_MatrixImageFilter filter) {
    //     creator = filter;
    //     if (filter.data.length != 16) {
    //       throw ArgumentError('"matrix4" must have 16 entries.');
    //     }
    //     _constructor();
    //     _initMatrix(filter.data, filter.filterQuality.index);
    //   }

    //   static _ImageFilter fromColorFilter(ColorFilter filter) {
    //     creator = filter;
    //     _constructor();
    //     std::optional<_ColorFilter> nativeFilter =
    //     filter._toNativeColorFilter(); _initColorFilter(nativeFilter);
    //   }

    //   static _ImageFilter composed(_ComposeImageFilter filter) {
    //     creator = filter;
    //     _constructor();
    //     _ImageFilter nativeFilterInner =
    //     filter.innerFilter._toNativeImageFilter(); _ImageFilter
    //     nativeFilterOuter = filter.outerFilter._toNativeImageFilter();
    //     _initComposed(nativeFilterOuter, nativeFilterInner);
    //   }

    //   void _constructor() { imageFilter_ = ImageFilter::Create(); }

    //   void _initBlur(double sigmaX, double sigmaY, int tileMode) {
    //     imageFilter_.initBlur(sigmaX, sigmaY, tileMode);
    //   }

    //   void _initDilta(double radiusX, double radiusY) {
    //     imageFilter_.initDilate(radiusX, radiusY);
    //   }

    //   void _initErode(double radiusX, double radiusY) {
    //     imageFilter_.initErode(radiusX, radiusY);
    //   }

    //   void _initMatrix(Float64List matrix4, int filterQuality) {
    //     imageFilter_.initMatrix(matrix4, filterQuality);
    //   }

    //   void _initColorFilter(std::optional<_ColorFitler> colorFilter) {
    //     flutter::ColorFilter temp = flutter::ColorFilter::Create();
    //     imageFilter_.initColorFilter(&temp);
    //   }

    //   void _initComposed(_ImageFilter outerFilter, _ImageFilter innerFilter)
    //   {
    //     flutter::ImageFilter tempOuterFilter =
    //     flutter::ImageFilter::Create(); flutter::ImageFilter tempInnerFilter
    //     = flutter::ImageFilter::Create();
    //     imageFilter_.initComposeFilter(&tempOuterFilter, &tempInnerFilter);
    //   }

    //   ImageFilter getCreator() { return creator; }

    //  private:
    //   ImageFilter creator;
    //   flutter::ImageFiler imageFilter_;
    // };

    using Shader = ::flutter::Shader;
// class Shader {
//  public:
//   Shader() {}

//   bool getDebugDisposed() const {
//     assert([this]() {
//       disposed = _debugDisposed;
//       return true;
//     }());
//     return disposed;
//   }

//   void dispose() {
//     assert([this]() {
//       assert(!_debugDisposed);
//       _debugDisposed = true;
//       return true;
//     }());
//   }

//   bool _debugDisposed;
// };

enum class TileMode {
  CLAMP,
  REPEATED,
  MIRROR,
  DECAL
}

std::vector<int32_t>
_encodeColorList(const std::vector<Color>& colors) {
  size_t colorCount = colors.size();
  std::vector<int32_t> result(colorCount);

  for (size_t i = 0; i < colorCount; ++i) {
    result[i] = colors[i].getValue();  // Accessing the 'value' via a getter
  }

  return result;
}

Float32List _encodePointList(const std::vector<Offset>& points) {
  size_t pointCount = points.size();
  std::vector<float> result(pointCount * 2);

  for (size_t i = 0; i < pointCount; ++i) {
    const Offset& point = points[i];
    assert(_offsetIsValid(point));
    size_t xIndex = i * 2;
    size_t yIndex = xIndex + 1;
    result[xIndex] = point.dx;
    result[yIndex] = point.dy;
  }

  return result;
}

Float32List _encodeTwoPoints(const Offset& pointA, const Offset& pointB) {
  assert(_offsetIsValid(pointA));
  assert(_offsetIsValid(pointB));

  Float32List result(4);
  result[0] = pointA.dx;
  result[1] = pointA.dy;
  result[2] = pointB.dx;
  result[3] = pointB.dy;

  return result;
}

class Gradient : public Shader {
 public:
  Gradient(const Offset& from,
           const Offset& to,
           const std::vector<Color>& colors,
           std::optional<std::vector<double>> colorStops,
           TileMode tileMode = TileMode::clamp,
           std::optional<Float64List> matrix4) {
    assert(_offsetIsValid(from));
    assert(_offsetIsValid(to));
    assert(matrix4 == std::nullopt || _matrix4IsValid(matrix4))

        _validateColorStops(colors, colorStops);

    std::vector<float> endPointsBuffer = _encodeTwoPoints(from, to);
    std::vector<int> colorsBuffer = _encodeColorList(colors);
    std::vector<float> colorStopsBuffer =
        colorStops == std::nullopt ? std::nullopt
                                   : Float32List.fromList(colorStops);
    _constructor();
    _initLinear(endPointsBuffer, colorsBuffer, colorStopsBuffer,
                static_cast<int>(tileMode), matrix4);
  }

  Gradient(const Offset& center,
           double radius,
           const std::vector<Color>& colors,
           std::optional<std::vector<double>> colorStops,
           TileMode tileMode = TileMode::clamp,
           std::optional<Float64List> matrix4,
           std::optional<Offset> focal,
           double focalRadius = 0.0) {
    assert(_offsetIsValid(center))  // Ensure the center is valid
        assert(matrix4 != std::nullopt);
    assert(_matrix4IsValid(matrix4.value()));

    // Validate color stops (simplified version)
    _validateColorStops(colors, colorStops);

    // Encode colors into a buffer
    std::vector<int> colorsBuffer = _encodeColorList(colors);
    std::optional<std::vector<float>> colorStopsBuffer =
        colorStops != std::nullopt ? encodeFloatList(colorStops.value())
                                   : std::nullopt;

    if (focal == std::nullopt ||
        (focal.value() == center && focalRadius == 0.0)) {
      _constructor();
      _initRadial(center.dx(), center.dy(), radius, colorsBuffer,
                  colorStopsBuffer, static_cast<int>(tileMode), matrix4);
    } else {
      assert(center != Offset::zero || focal.value() != Offset::zero);
      _constructor();
      _initConical(focal.value()->dx(), focal.value()->dy(), focalRadius,
                   center.dx(), center.dy(), radius, colorsBuffer,
                   colorStopsBuffer, static_cast<int>(tileMode), matrix4);
    }
  }

  Gradient(const Offset& center,
           const std::vector<Color>& colors,
           std::optional<std::vector<double>> colorStops,
           TileMode tileMode = TileMode::clamp,
           double startAngle = 0.0,
           double endAngle = M_PI * 2,
           std::optional<Float64List> matrix4) {
    // Validate inputs
    assert(_offsetIsValid(center));
    assert(startAngle < endAngle);
    assert(matrix4 == std::nullopt || _matrix4IsValid(matrix4));
    _validateColorStops(colors, colorStops);
    std::vector<int> colorsBuffer = _encodeColorList(colors);
    std::optional < std::vector<float> colorStopsBuffer >= colorStops ==
            std::nullopt
        ? std::nullopt
        : Float32List.fromList(colorStops);
    ;
    _constructor();
    _initSweep(center.dx(), center.dy(), colorsBuffer, colorStopsBuffer,
               static_cast<int>(tileMode), startAngle, endAngle, matrix4);
  }

  static Gradient linear(const Offset& center,
                         double radius,
                         const std::vector<Color>& colors,
                         std::optional<std::vector<double>> colorStops,
                         TileMode tileMode = TileMode::clamp,
                         std::optional<Float64List> matrix4,
                         std::optional<Offset> focal,
                         double focalRadius = 0.0) {
    return Gradient(center, radius, colors, colorStops, tileMode, matrix4,
                    focal);
  }

  static Gradient radial(const Offset& center,
                         double radius,
                         const std::vector<Color>& colors,
                         std::optional<std::vector<double>> colorStops,
                         TileMode tileMode = TileMode::clamp,
                         std::optional<Float64List> matrix4,
                         std::optional<Offset> focal,
                         double focalRadius = 0.0) {
    return Gradient(center, radius, colors, colorStops, titleMode, matrix4,
                    focal);
  }

  static Gradient sweep(const Offset& center,
                        const std::vector<Color>& colors,
                        std::optional<std::vector<double>> colorStops,
                        TileMode tileMode = TileMode::clamp,
                        double startAngle = 0.0,
                        double endAngle = M_PI * 2,
                        std::optional<Float64List> matrix4) {
    return Gradient(center, colors, colorStops, tileMode, startAngle, endAngle);
  }

  void _constructor() { gradient_ = flutter::Gradient::Create(); }

  void _initLinear(Float32List endPoints,
                   Int32List colors,
                   Float32List colorStops,
                   int tileMode,
                   Float64List matrix4) {
    gradient_.initLinear(endPoints, colors, colorStops, tileMode, matrix4);
  }

  void _initRadial(double centerX,
                   double centerY,
                   double radius,
                   Int32List colors,
                   Float32List colorStops,
                   int tileMode,
                   Float64List matrix4) {
    gradient_.initRadial(centerX, centerY, radius, colors, colorStops, tileMode,
                         matrix4);
  }

  void _initConical(double startX,
                    double startY,
                    double startRadius,
                    double endX,
                    double endY,
                    double endRadius,
                    Int32List colors,
                    Float32List colorStops,
                    int tileMode,
                    Float64List matrix4) {
    gradient_.initConical(startX, startY, startRadius, endX, endY, endRadius,
                          colors, colorStops, tileMode, matrix4);
  }

  void _initSweep(double centerX,
                  double centerY,
                  Int32List colors,
                  Float32List colorStops,
                  int tileMode,
                  double startAngle,
                  double endAngle,
                  Float64List matrix) {
    gradient_.initSweep(centerX, centerY, colors, colorStops, tileMode,
                        startAngle, endAngle, matrix);
  }

  static void _validateColorStops(
      const std::vector<Color> colors,
      std::optional<std::vector<double>> colorStops) {
    if (colorStops == std::nullopt) {
      // If colorStops is null, the length of colors must be 2
      if (colors.size() != 2) {
        // TODO: throw std::invalid_argument("\"colors\" must have length 2 if
        // \"colorStops\" is omitted.");
        return;
      }
    } else {
      // If colorStops is not null, colors and colorStops must have the same
      // length
      if (colors.size() != colorStops->size()) {
        // TODO: throw std::invalid_argument("\"colors\" and \"colorStops\"
        // arguments must have equal length.");
        return;
      }
    }
  }

 private:
  flutter::Gradient gradient_;
};

class ImageShader : public Shader {
  ImageShader(Image image,
              TileMode tmx,
              TileMode tmy,
              Float64List matrix4,
              std::optional<FilterQuality> filterQuality) {
    assert(!image.debugDisposed());

    if (matrix4.size() != 16) {
      // TODO: throw ArgumentError('"matrix4" must have 16 entries.');
      return;
    }
    _constructor();
    int filerQualityIndex = filterQuality.has_valus()
                                ? static_cast<int>(filterQuality.value())
                                : -1;
    std::optional<std::string> error =
        _initWithImage(image.getImage(), static_cast<int>(tmx),
                       static_cast<int>(tmy), filerQualityIndex, matrix4);
    if (error != std::nullopt) {
      // TODO: throw Exception(error);
      return;
    }

    void dispose() {
      Shader::dispose() _dispose();
    }

    void _constructor() {
      imageShader_ = ImageShader::Create();
    }

    std::optional<std::string> _initWithImage(_Image image, int tmx, int tmy,
                                              int filterQualityIndex,
                                              Float64List matrix4) {
      flutter::CanvasImage temp = flutter::CanvasImage::Create();
      return imageShader_.initWithImage(temp, tmx, tmy, filterQualityIndex,
                                        matrix4);
    }

    void _dispose() {
      imageShader_.dispose();
    }

   private:
    flutter::ImageShader imageShader_;
  }
};

using FragmentProgram = ::flutter::FragmentProgram;
// class FragmentProgram {
//  public:
//   static FragmentProgram _fromAsset(const std::string& assetKey) {
//     _constructor();
//     std::string result = _initFromAsset(assetKey);
//     // if (!result.empty()) {
//     // TODO: throw Exception(result);
//     // }
// #ifdef NDEBUG
// // In release mode, we won't set _debugName
// #else
//     assert(_debugName = assetKey, true);
// #endif
//   }

//   std::optional<std::string> _debugName;

//   static std::future<FragmentProgram> fromAsset(const std::string& assetKey)
//   {
//     std::string encodedKey = uri::encode(assetKey);

//     // Check if the program is already in the shader registry
//     auto it = _shaderRegistry.find(encodedKey);
//     if (it != _shaderRegistry.end()) {
//       return std::async(std::launch::deferred, [it]() { return it->second;
//       });
//     }

//     return std::async(std::launch::deferred, [encodedKey]() {
//       FragmentProgram program = FragmentProgram::_fromAsset(encodedKey);
//       _shaderRegistry[encodedKey] = program;
//       return program;
//     });
//   }

//   static std::unordered_map<std::string, FragmentProgram> _shaderRegistry;

//   static void _reinitializeShader(const std::string& assetKey) {
//     // If a shader for the asset isn't already registered, then there's no
//     need
//     // to reinitialize it
//     auto it = _shaderRegistry.find(assetKey);
//     if (it == _shaderRegistry.end()) {
//       return;
//     }

//     FragmentProgram& program = it->second;
//     std::string result = program._initFromAsset(assetKey);
//     if (!result.empty()) {
//       return;
//       // TODO: throw std::runtime_error(result); // Throw the error if the
//       // initialization failed
//     }
//   }

//   int _uniformFloatCount;
//   int _samplerCount;

//   void _constructor() { fragmentProgram = flutter::FragmentProgram::Create();
//   }

//   std::string _initFromAsset(const std::string& assetKey) {
//     fragmentProgram.initFromAsset(assetKey);
//   }

//   std::shared_ptr<FragmentShader> fragmentShader() {
//     return std::make_shared<FragmentShader>(this, _debugName);
//   }

//  private:
//   flutter::FragmentProgram fragmentProgram;
// }

using FragmentShader = ::flutter::ReusableFragmentShader;

// class FragmentShader : public Shader {
//  public:
//   FragmentShader(FragmentProgram program, std::optional<std::string>
//   debugName)
//       : _debugName(debugName){_floats = _constructor(program,
//                                                      program._uniformFloatCount,
//                                                      program._samplerCount)}

//         std::optional<std::string> _debugName;

//   static std::vector<float> _kEmptyFloat32List;
//   std::vector<float> _floats = _kEmptyFloat32List;

//   void setFloat(int index, float value) {
//     assert(!debugDisposed && "Tried to access uniforms on a disposed
//     Shader."); _floats[index] = value;
//   }

//   void setImageSampler(int index, Image& image) {
//     assert(!debugDisposed && "Tried to access uniforms on a disposed
//     Shader."); _setImageSampler(index, image._image);
//   }

//   void dispose() {
//     Shader::dispose();
//     _floats = _kEmptyFloat32List;
//     _dispose();
//   }

//   std::vector<float> _constructor(FragmentProgram program,
//                                   int floatUniforms,
//                                   int samplerUniforms) {
//     reusableFragmentShader = flutter::ReusableFragmentShader::Create();
//   }

//   void _setImageSampler(int index, _Image sampler) {
//     reusableFragmentShader.SetImageSampler(index, sampler);
//   }

//   bool _validateSamplers() { return
//   reusableFragmentShader.ValidateSamplers(); }

//   void _dispose() { reusableFragmentShader.Dispose(); }

//  private:
//   ReusableFragmentShader reusableFragmentShader;
// };

enum VertexMode { TRIANGLES, TRIANGLE_STRIP, TRIANGLE_FAN };

using Vertices = ::flutter::Vertices;
// class Vertices {
//  public:
//   Vertices(VertexMode mode,
//            std::vector<Offset> positions,
//            std::optional<std::vector<Color>> colors,
//            std::optional<std::vector<Offset>> textureCoordinates,
//            std::optional<std::vector<int>> indices) {
//     // TODO: Exception
//     // if (colors != std::nullopt && colors->size() != positions.size()) {
//     //     throw std::invalid_argument("\"positions\" and \"colors\" lengths
//     //     must match.");
//     // }
//     // if (textureCoordinates != std::nullopt && textureCoordinates->size()
//     !=
//     // positions.size()) {
//     //     throw std::invalid_argument("\"positions\" and
//     \"textureCoordinates\"
//     //     lengths must match.");
//     // }
//     // if (indices != std::nullopt) {
//     //     for (size_t index = 0; index < indices.value()->size(); ++index) {
//     //         if (indices.value()->at(index) >= positions.value().size()) {
//     //             throw std::invalid_argument("\"indices\" values must be
//     valid
//     //             indices in the positions list "
//     //                                       "(i.e. numbers in the range 0.."
//     +
//     // std::to_string(positions.size()
//     //                                           - 1) +
//     //                                           "), but indices[" +
//     //                                           std::to_string(index) +
//     //                                           "] is " +
//     // std::to_string(indices->at(index))
//     //                                           +
//     //                                           ", which is too big.");
//     //         }
//     //     }
//     // }

//     std::vector<float> encodedPositions = _encodePointList(positions);
//     std::optional<std::vector<float>> encodedTextureCoordinates =
//         textureCoordinates != std::nullopt
//             ? _encodePointList(*textureCoordinates)
//             : std::nullopt;
//     std::optional<std::vector<int32_t>> encodedColors =
//         colors != std::nullopt ? _encodeColorList(colors) : std::nullopt;
//     std::optional<std::vector<uint16_t>> encodedIndices =
//         indices != std::nullopt
//             ? std::vector<uint16_t>(indices->begin(), indices->end())
//             : std::nullopt;
//     assert(_init(this, static_cast<int>(mode), encodedPositions,
//                  encodedTextureCoordinates, encodedColors,
//                  encodedIndices) == true);

//     // if (!_init(static_cast<int>(mode), encodedPositions,
//     // encodedTextureCoordinates, encodedColors, encodedIndices)) {
//     //     throw std::invalid_argument("Invalid configuration for
//     vertices.");
//     // }
//   }

//   void raw(VertexMode mode,
//            std::vector<float> positions,
//            std::optional<int32_t> colors,
//            std::optional<std::vector<float>> textureCoordinates,
//            std::optional<std::vector<uint16_t>> indices) {
//     // TODO : Exception

//     assert(_init(this, static_cast<int>(mode), encodedPositions,
//                  encodedTextureCoordinates, encodedColors,
//                  encodedIndices) == true);
//   }

//   static bool _init(Vertices outVertices,
//                     int mode,
//                     std::vector<float> positions,
//                     std::optional<std::vector<float>> textureCoordinates,
//                     std::optional<std::vector<int32_t>> colors,
//                     std::optional<std::vector<uint16_t>> indices) {
//     return Vertices::init(positions, textureCoordinates, colors, indices);
//   }

//   void dispose() {
//     assert(!_disposed);
//     _disposed = true;
//     _disopse();
//   }

//   void _dispose() { return vertices_.dispose() }

//   bool _disposed = false;

//   bool debugDisposed() {
//     bool disposed = false;
// #ifndef NDEBUG  // Only execute this code when asserts are enabled
//     disposed = _disposed;
// #else
// // If asserts are disabled, we throw an exception, as per the Dart behavior
// // throw std::logic_error("Vertices.debugDisposed is only available when
// asserts
// // are enabled.");
// #endif
//     return disposed;
//   }

//  private:
//   flutter::Vertices vertices_;  // created by _init
// };

enum PointMode {
  POINTS,   // Draw each point separately.
  LINES,    // Draw each sequence of two points as a line segment.
  POLYGON,  // Draw the entire sequence of points as one line.
};

enum ClipOp {
  DIFFERENCE,  // Subtract the new region from the existing region.
  INTERSECT,   // Intersect the new region from the existing region.
};

// class Canvas {
//   Canvas(PictureRecorder recorder, std::optional<Rect> cullRect) {
//     _NativeCanvas(recorder, cullRect);
//   }
//   void save();
//   void saveLayer(std::optional<Rect> bounds, Paint paint);
//   void restore();
//   void restoreToCount(int count);
//   int getSaveCount();
//   void translate(double dx, double dy);
//   void scale(double sx, std::optional<double> sy);
//   void rotate(double radians);
//   void skew(double sx, double sy);
//   void transform(std::vector<double> matrix4);
//   std::vector<double> getTransform();
//   void clipRect(Rect rect,
//                 ClipOp clipOp = ClipOp.intersect,
//                 bool doAntiAlias = true);
//   void clipRRect(RRect rrect, bool doAntiAlias = true);
//   void clipPath(Path path, bool doAntiAlias = true);
//   Rect getLocalClipBounds();
//   Rect getDestinationClipBounds();
//   void drawColor(Color color, BlendMode blendMode);
//   void drawLine(Offset p1, Offset p2, Paint paint);
//   void drawPaint(Paint paint);
//   void drawRect(Rect rect, Paint paint);
//   void drawRRect(RRect rrect, Paint paint);
//   void drawDRRect(RRect outer, RRect inner, Paint paint);
//   void drawOval(Rect rect, Paint paint);
//   void drawCircle(Offset c, double radius, Paint paint);
//   void drawArc(Rect rect,
//                double startAngle,
//                double sweepAngle,
//                bool useCenter,
//                Paint paint);
//   void drawPath(Path path, Paint paint);
//   void drawImage(Image image, Offset offset, Paint paint);
//   void drawImageRect(Image image, Rect src, Rect dst, Paint paint);
//   void drawImageNine(Image image, Rect center, Rect dst, Paint paint);

//   void drawPicture(Picture picture);
//   void drawParagraph(Paragraph paragraph, Offset offset);
//   void drawPoints(PointMode pointMode, List<Offset> points, Paint paint);
//   void drawRawPoints(PointMode pointMode, Float32List points, Paint paint);

//   void drawVertices(Vertices vertices, BlendMode blendMode, Paint paint);
//   void drawAtlas(Image atlas,
//     List<RSTransform> transforms,
//     List<Rect> rects,
//     List<Color>? colors,
//     BlendMode? blendMode,
//     Rect? cullRect,
//     Paint paint);
//     void drawRawAtlas(Image atlas,
//       Float32List rstTransforms,
//       Float32List rects,
//       Int32List? colors,
//       BlendMode? blendMode,
//       Rect? cullRect,
//       Paint paint);
//     void drawShadow(Path path,
//                     Color color,
//                     double elevation,
//                     bool transparentOccluder);
// };

using _NativeCanvas = ::flutter::Canvas;
// class _NativeCanvas : public Canvas {
//   _NativeCanvas(PictureRecorder recorder, std::optional<Rect> cullRect) {}
// };

using PictureEventCallback = std::function<void(const Picture&)>;

using _NativePicture = ::flutter::Picture;
// class Picture {
//  public:
//   Picture() {}
//   static std::optional<PictureEventCallback> onCreate;
//   static std::optional<PictureEventCallback> onDispose;
//   // std::future<Image> toImage(int width, int height);
//   // Image toImageSync(int width, int height);
//   // void dispose();
//   // bool debugDisposed();
//   // int approximateBytesUsed()
// };

// class _NativePicture : public Picture {
//   _NativePicture() {}

//   std::future<std::shared_ptr<Image>> toImage(int width, int height) {
//     assert(!_disposed);
//     // TODO: Exception
//     // if (width <= 0 || height <= 0) {
//     //     throw std::invalid_argument("Invalid image dimensions.");
//     // }
//     assert(width > 0 && height > 0);
//     return std::async(std::launch::async, [=]() {
//       std::shared_ptr<Image> result;
//       _toImage(width, height, [&](_Image* image) {
//         if (image == nullptr) {
//           result = nullptr;
//         } else {
//           result = std::make_shared<Image>(image, image->width,
//           image->height); delete image;  // Clean up the native image object
//           after use
//         }
//       });
//       return result;
//     });
//   }

//   std::optional<std::string> _toImage(int width,
//                                       int height,
//                                       std::function<void(_Image*)> callback)
//                                       {
//     return Picture::toImage(width, height, callback);
//   }

//   Image toImageSync(int width, int height) {
//     assert(!_disposed);
//     // TODO: Exception
//     // if (width <= 0 || height <= 0) {
//     //   throw Exception('Invalid image dimensions.');
//     // }

//     assert(width > 0 && height > 0);
//     _Image image = _Image();
//     _toImageSync(width, height, image);
//     return Image(image, image.getWidth(), image.getHeight());
//   }

//   void _toImageSync(int width, int height, _Image outImage) {
//     picture_.toImageSync(width, height, outImage);
//   }

//   void dispose() {
//     assert(!_disposed);
//     _disposed = true;
//     if (Picture::onDispose) {
//       onDispose.value()(this);
//     }
//     _dispose();
//   }

//   void _dispose() { picture_.dispose(); }

//   bool _dispose = false;

//   bool debugDisposed {
//     bool disposed;
//     disposed = _disposed;
//     return disposed;
//   }

//   int approximateBytesUsed() { return picture_.GetAllocationSize(); }

//   std::string toString() { return "Picture"; }

//  private:
//   flutter::Picture picture_;
// };

using _NativePictureRecorder = ::flutter::PictureRecorder;

// class PictureRecorder {
//  public:
//   PictureRecorder() { _NativePictureRecorder(); }

//   bool isRecording();
//   Picture endRecording();
// }

// class _NativePictureRecorder : public PictureRecorder {
//  public:
//   _NativePictureRecorder() { _constructor(); }

//   void _constructor() { pictureRecorder_ = PictureRecorder::Create(); }

//   bool isRecording() { return _canvas != std::nullopt; }

//   Picture endRecording() {
//     if (_canvas == std::nullopt) {
//       return Picture();
//       // TODO: Exception
//       // throw StateError('PictureRecorder did not start recording.');
//     }
//     _NativePicture picture = _NativePicture();
//     _endRecording(picture);
//     _canvas !._recorder = null;
//     _canvas = std::nullopt;
//     if (Picture::onCreate) {
//       Picture::onCreate.value()(picture);
//     }
//     return picture;
//   }

//   void _endRecording(_NativePicture outPicture) {
//     pictureRecorder_.endRecording2();
//   }

//   std::optional<_NativePicture> _canvas;

//   std::string toString() {
//     return "PictureRecorder(recording:" + std::to_string(isRecording()) +
//     ")";
//   }

//  private:
//   flutter::PictureRecorder pictureRecorder_;
// };

class Shadow {
  Shadow(Color color = Color(_kColorDefault),
         Offset offset = Offset::zero,
         double blurRadius = 0.0) {
    assert(blurRadius >= 0.0);
  }

  static constexpr int _kColorDefault = 0xFF000000;
  // Constants for shadow encoding.
  static constexpr int _kBytesPerShadow = 16;
  static constexpr int _kColorOffset = 0 << 2;
  static constexpr int _kXOffset = 1 << 2;
  static constexpr int _kYOffset = 2 << 2;
  static constexpr int _kBlurOffset = 3 << 2;

  Color color;
  Offset offset;
  double blurRadius;

  static double convertRadiusToSigma(double radius) {
    return radius > 0 ? radius * 0.57735 + 0.5 : 0;
  }

  double blurSigma() { return convertRadiusToSigma(blurRadius); }

  Paint toPaint() {
    Paint paint;
    paint.setColor(color);
    paint.setMaskFilter(MaskFilter::blur(BlurStyle::Normal, blurSigma));
    return Paint;
  }

  Shadow sacale(double factor) {
    return Shadow(color, offset * factor, blurRadius * factor);
  }

  static std::shared_ptr<Shadow> lerp(const std::shared_ptr<Shadow>& a,
                                      const std::shared_ptr<Shadow>& b,
                                      double t) {
    if (b == nullptr) {
      if (a == nullptr) {
        return nullptr;
      } else {
        // Scale a by (1.0 - t)
        return std::make_shared<Shadow>(
            a->color, Offset(a->offset.x * (1.0 - t), a->offset.y * (1.0 - t)),
            a->blurRadius * (1.0 - t));
      }
    } else {
      if (a == nullptr) {
        // Scale b by t
        return std::make_shared<Shadow>(
            b->color, Offset(b->offset.x * t, b->offset.y * t),
            b->blurRadius * t);
      } else {
        // Interpolate between a and b
        return std::make_shared<Shadow>(
            Color::lerp(&a->color, &b->color, t),
            Offset::lerp(&a->offset, &b->offset, t),
            _lerpDouble(a->blurRadius, b->blurRadius, t));
      }
    }
  }

  static std::vector<std::shared_ptr<Shadow>> lerpList(
      const std::vector<std::shared_ptr<Shadow>>& a,
      const std::vector<std::shared_ptr<Shadow>>& b,
      double t) {
    if (a.empty() && b.empty()) {
      return {};
    }

    std::vector<std::shared_ptr<Shadow>> result;

    std::vector<std::shared_ptr<Shadow>> aCopy =
        a.empty() ? std::vector<std::shared_ptr<Shadow>>{} : a;
    std::vector<std::shared_ptr<Shadow>> bCopy =
        b.empty() ? std::vector<std::shared_ptr<Shadow>>{} : b;

    size_t commonLength = std::min(aCopy.size(), bCopy.size());

    for (size_t i = 0; i < commonLength; ++i) {
      result.push_back(Shadow::lerp(aCopy[i], bCopy[i], t));
    }

    for (size_t i = commonLength; i < aCopy.size(); ++i) {
      result.push_back(aCopy[i]->scale(1.0 - t));
    }

    for (size_t i = commonLength; i < bCopy.size(); ++i) {
      result.push_back(bCopy[i]->scale(t));
    }

    return result;
  }

  bool operator==(const Shadow& other) const {
    return color == other.color && offset == other.offset &&
           blurRadius == other.blurRadius;
  }

  size_t hashCode() {
    return color.hashCode() ^ offset.hashCode() ^
           std::hash<double>{}(blurRadius)
  }

  static ByteData _encodeShadows(std::optional<std::vector<Shadow>> shadows) {
    if (shadows == std::nullopt) {
      return ByteData(0);
    }

    auto shadowsVal = shadows.value()

                          size_t byteCount =
        shadowsVal.size() * _kBytesPerShadow;
    std::vector<uint8_t> shadowsData(byteCount, 0);

    for (size_t shadowIndex = 0; shadowIndex < shadowsVal.size();
         ++shadowIndex) {
      const Shadow& shadow = shadowsVal[shadowIndex];
      size_t shadowOffset = shadowIndex * _kBytesPerShadow;

      shadowsData.setInt32(_kColorOffset + shadowOffset,
                           shadow.color.value ^ Shadow._kColorDefault,
                           _kFakeHostEndian);

      shadowsData.setFloat32(_kXOffset + shadowOffset, shadow.offset.dx,
                             _kFakeHostEndian);

      shadowsData.setFloat32(_kYOffset + shadowOffset, shadow.offset.dy,
                             _kFakeHostEndian);

      // Set blur radius
      double blurSigma = Shadow::convertRadiusToSigma(shadow.blurRadius);
      shadowsData.setFloat32(_kBlurOffset + shadowOffset, blurSigma,
                             _kFakeHostEndian);
    }

    return shadowsData;
  }
  std::string toString() {
    return "TextShadow( " + color.tostring() + ", " + offset.toString() + ", " +
           std::string(blurRadius) + " )";
  }
};

using ImmutableBuffer = ::flutter::ImmutableBuffer;
using _NativeImageDescriptor = ::flutter::ImageDescriptor;
// class ImageDescriptor {
//  public:
//   ImageDescriptor() {}
//   virtual ~ImageDescriptor() {}

//   std::future<std::shared_ptr<ImageDescriptor>> encoded(const
//   ImmutableBuffer& buffer) {
//     auto descriptor = std::make_shared<_NativeImageDescriptor>();
//     return _futurize([descriptor, buffer](std::function<void()> callback) {
//         descriptor->_initEncoded(buffer, callback);
//     }).then([descriptor]() {
//         return descriptor;
//     });
// }

// };

// class _NativeImageDescriptor : public ImageDescriptor {
//  public:
//   _NativeImageDescriptor() : NativeFieldWrapperClass1() {}

//   _NativeImageDescriptor(ImmutableBuffer& buffer,
//                          int width,
//                          int height,
//                          std::optional<int> rowBytes,
//                          int pixelFormat) {
//     _width = width;
//     _height = height;
//     _bytesPerPixel =
//         4;  // We only support 4 byte pixel formats in the PixelFormat enum.
//     _initRaw(this, &buffer, width, height, rowBytes.value_or(-1),
//     pixelFormat);
//   }

//   static std::future<_NativeImageDescriptor> encoded(
//       const ImmutableBuffer& buffer) {
//     auto descriptor = std::make_shared<_NativeImageDescriptor>();
//     std::promise<_NativeImageDescriptor> promise;
//     auto future = promise.get_future();

//     auto callback = [_promise = std::move(promise)]() mutable {
//       _promise.set_value(*_promise.get_future().share().get());
//     };

//     std::string result = _initEncoded(descriptor.get(), &buffer, callback);
//     if (!result.empty()) {
//       promise.set_exception(
//           std::make_exception_ptr(std::runtime_error(result)));
//     } else {
//       callback();
//     }

//     return future;
//   }

//   std::optinal<std::string> _initEncoded(ImmutableBuffer buffer,
//                                          std::function<void> callback) {
//     return ImageDescriptor::initEncoded(buffer, callback);
//   }

//   std::optional<int> _width;

//   std::optional<int> _height;

//   int width() const override {
//     if (_width.has_value()) {
//       return _width.value();
//     }
//     return _getWidth();
//   }

//   int height() const override {
//     if (_height.has_value()) {
//       return _height.value();
//     }
//     return _getHeight();
//   }

//   int _getWidth() { return imageDescriptor.width(); }

//   int _getHeight() { return imageDescriptor.height(); }

//   std::optional<int> _bytesPerPixel;

//   int bytesPerPixel() {
//     if (_bytesPerPixel.has_value()) {
//       return _bytesPerPixel.value();
//     }

//     return _getBytesPerPixel();
//   }

//   int _getBytesPerPixel() const { imageDescriptor.bytesPerPixel() }

//   void dispose() { imageDescriptor.dispose(); }

//   std::future<class Codec> instantiateCodec(int targetWidth,
//                                             int targetHeight) override {
//     if (targetWidth <= 0) {
//       targetWidth = get_width();
//     }
//     if (targetHeight <= 0) {
//       targetHeight = get_height();
//     }
//     if (targetWidth == 0 && targetHeight == 0) {
//       targetWidth = get_width();
//       targetHeight = get_height();
//     } else if (targetWidth == 0 && targetHeight != 0) {
//       targetWidth = static_cast<int>(
//           targetHeight * (static_cast<float>(get_width()) / get_height()));
//     } else if (targetHeight == 0 && targetWidth != 0) {
//       targetHeight = targetWidth / (get_width() / get_height());
//     }

//     assert(targetWidth != 0);
//     assert(targetHeight != 0);

//     auto codec = std::make_shared<class Codec>();
//     std::promise<class Codec> promise;
//     auto future = promise.get_future();

//     _instantiateCodec(codec.get(), targetWidth, targetHeight);

//     // Simulate asynchronous operation
//     std::async(std::launch::async,
//                [promise, codec]() { promise.set_value(*codec); });

//     return future;
//   }

//   void _instantiateCodec(Codec outCodec, int targetWidth, int targetHeight) {
//     imageDescriptor.instantiateCodec(outCodeC, targetWidth, targetHeight);
//   }

//   std::string toString() {
//     std::string widthStr = _width.has_value() ? _width.value() : "";
//     std::string heightStr = _height.hash_value() ? _height.value() : "";
//     return "ImageDescriptor(width:" + std::to_string(_width.has_value() >);
//   }

//  private:
//   flutter::ImageDescriptor imageDescriptor;
// };

class PictureRasterizationException : public std::exception {
 public:
  // Constructor
  PictureRasterizationException(
      const std::string& message,
      const std::optional<std::string>& stack = std::nullopt)
      : message_(message), stack_(stack) {
    constructMessage();
  }

  // Override what() method
  const char* what() const noexcept override { return message_.c_str(); }

 private:
  std::string message_;
  std::optional<StackTrace> stack_;

  // Helper function to construct the full exception message
  void constructMessage() {
    std::ostringstream buffer;
    buffer << "Failed to rasterize a picture: " << message_;
    if (stack_.has_value()) {
      buffer << std::endl;
      buffer << "The callstack when the image was created was:" << std::endl;
      buffer << stack_.value();
    }
    message_ = buffer.str();
  }
};

}  // namespace keels

namespace std {
template <>
struct std::hash<keels::Color> {
  size_t operator()(const keels::Color& color) const {
    return std::hash<uint32_t>()(color.getValue());
  }
};

template <>
struct std::hash<std::shared_ptr<_ColorFilter>> {
  size_t operator()(const std::shared_ptr<_ColorFilter>& ptr) const {
    return std::hash<_ColorFilter>{}(*ptr);
  }
};

template <>
struct hash<ImageFilter> {
  size_t operator()(const ImageFilter& filter) const {
    return std::hash<int>{}(filter.value);
  }
};
}  // namespace std

#endif
