
#ifndef KEELS_LIB_UI_PAINTING_H_
#define KEELS_LIB_UI_PAINTING_H_

#include <any>
#include <array>
#include <cassert>
#include <chrono>
#include <cmath>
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
#include "flutter/lib/base/duration.h"
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/base/matrix4.h"
#include "flutter/lib/ui/painting/canvas.h"
#include "flutter/lib/ui/painting/codec.h"
#include "flutter/lib/ui/painting/color_filter.h"
#include "flutter/lib/ui/painting/engine_layer.h"
#include "flutter/lib/ui/painting/fragment_shader.h"
#include "flutter/lib/ui/painting/gradient.h"
#include "flutter/lib/ui/painting/image.h"
#include "flutter/lib/ui/painting/image_descriptor.h"
#include "flutter/lib/ui/painting/image_filter.h"
#include "flutter/lib/ui/painting/immutable_buffer.h"
#include "flutter/lib/ui/painting/path.h"
#include "flutter/lib/ui/painting/path_measure.h"
#include "flutter/lib/ui/painting/picture.h"
#include "flutter/lib/ui/painting/picture_recorder.h"
#include "flutter/lib/ui/painting/shader.h"
#include "flutter/lib/ui/painting/vertices.h"

namespace keels {

using Path = flutter::CanvasPath;

using Uint8List = std::vector<uint8_t>;
class Color;
static constexpr Endianness _kFakeHostEndian = Endianness::LITTLE;
bool _rectIsValid(const keels::Rect& rect);
bool _rrectIsValid(const keels::RRect& rrect);
bool _offsetIsValid(const keels::Offset& offset);
bool _matrix4IsValid(const keels::Matrix4& matrix4);
bool _radiusIsValid(const keels::Radius& radius);
Color _scaleAlpha(const Color& a, double factor);

template <typename T, typename = std::enable_if_t<!std::is_void_v<T>>>
using _Callback = std::function<void(T)>;

template <typename T>
using _CallbackVoid = std::function<void()>;

// Typedef for _CallbackWithError<T>
template <typename T>
using _CallbackWithError =
    std::function<void(T* result, const std::string* error)>;

// Typedef for _Callbacker<T>
template <typename T>
using _Callbacker = std::function<std::string(_Callback<T>)>;

// Typedef for _CallbackerWithError<T>
template <typename T>
using _CallbackerWithError = std::function<std::string(_CallbackWithError<T>)>;

template <typename T>
std::future<T> _futurize(_Callbacker<T> callbacker);

// Function to futurize a _CallbackerWithError<T>
template <typename T>
std::future<T> _futurizeWithError(_CallbackerWithError<T> callbackerWithError);

/// An immutable 32 bit color value in ARGB format.
class Color {
 public:
  Color() {}
  Color(const Color& c) : value(c.value) {}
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
  constexpr Color(int32_t value) : value(value & 0xFFFFFFFF) {}
  Color(int32_t a, int32_t r, int32_t g, int32_t b)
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
  static Color fromARGB(int32_t a, int32_t r, int32_t g, int32_t b);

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
  static Color fromRGBO(int32_t r, int32_t g, int32_t b, double opacity);
  static Color fromHSV(double h, double s, double v);
  static Color fromAHSV(int32_t a, double h, double s, double v);
  static Color fromHSL(double h, double s, double l);
  static Color fromAHSL(int32_t a, double h, double s, double l);

  int32_t getValue() const { return value; }

  /// The alpha channel of this color in an 8 bit value.
  ///
  /// A value of 0 means this color is fully transparent. A value of 255 means
  /// this color is fully opaque.
  int32_t getAlpha() const { return (0xff000000 & value) >> 24; }

  /// The alpha channel of this color as a double.
  ///
  /// A value of 0.0 means this color is fully transparent. A value of 1.0 means
  /// this color is fully opaque.
  double getOpacity() const { return getAlpha() / 0xff; }

  /// The red channel of this color in an 8 bit value.
  int32_t getRed() const { return (0x00ff0000 & value) >> 16; }

  /// The green channel of this color in an 8 bit value.
  int32_t getGreen() const { return (0x0000ff00 & value) >> 8; }

  /// The blue channel of this color in an 8 bit value.
  int32_t getBlue() const { return (0x000000ff & value) >> 0; }

  /// Returns a new color that matches this color with the alpha channel
  /// replaced with `a` (which ranges from 0 to 255).
  ///
  /// Out of range values will have unexpected effects.
  Color withAlpha(int32_t a) const;

  /// Returns a new color that matches this color with the alpha channel
  /// replaced with the given `opacity` (which ranges from 0.0 to 1.0).
  ///
  /// Out of range values will have unexpected effects.
  Color withOpacity(double opacity) const;

  /// Returns a new color that matches this color with the red channel replaced
  /// with `r` (which ranges from 0 to 255).
  ///
  /// Out of range values will have unexpected effect
  Color withRed(int32_t r) const;

  /// Returns a new color that matches this color with the green channel
  /// replaced with `g` (which ranges from 0 to 255).
  ///
  /// Out of range values will have unexpected effects.
  Color withGreen(int32_t g) const;

  /// Returns a new color that matches this color with the blue channel replaced
  /// with `b` (which ranges from 0 to 255).
  ///
  /// Out of range values will have unexpected effects.
  Color withBlue(int32_t b) const;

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
  static int32_t getAlphaFromOpacity(double opacity);

  bool operator==(const Color& other) const { return value == other.value; }
  bool operator!=(const Color& other) const { return !(*this == other); }
  bool operator<(const Color& other) const { return value < other.value; }
  size_t hashCode() const;
  std::string toString() const;

  std::string getType() const;

 private:
  int32_t value{0};  // 32-bit ARGB value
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

inline std::string blendModeToString(BlendMode mode) {
  switch (mode) {
    case BlendMode::CLEAR:
      return "CLEAR";
    case BlendMode::SRC:
      return "SRC";
    case BlendMode::DST:
      return "DST";
    case BlendMode::SRC_OVER:
      return "SRC_OVER";
    case BlendMode::DST_OVER:
      return "DST_OVER";
    case BlendMode::SRC_IN:
      return "SRC_IN";
    case BlendMode::DST_IN:
      return "DST_IN";
    case BlendMode::SRC_OUT:
      return "SRC_OUT";
    case BlendMode::DST_OUT:
      return "DST_OUT";
    case BlendMode::SRC_ATOP:
      return "SRC_ATOP";
    case BlendMode::DST_ATOP:
      return "DST_ATOP";
    case BlendMode::XOR_:
      return "XOR_";
    case BlendMode::PLUS:
      return "PLUS";
    case BlendMode::MODULATE:
      return "MODULATE";
    case BlendMode::SCREEN:
      return "SCREEN";
    case BlendMode::OVERLAY:
      return "OVERLAY";
    case BlendMode::DARKEN:
      return "DARKEN";
    case BlendMode::LIGHTEN:
      return "LIGHTEN";
    case BlendMode::COLOR_DODGE:
      return "COLOR_DODGE";
    case BlendMode::COLOR_BURN:
      return "COLOR_BURN";
    case BlendMode::HARD_LIGHT:
      return "HARD_LIGHT";
    case BlendMode::SOFT_LIGHT:
      return "SOFT_LIGHT";
    case BlendMode::DIFFERENCE:
      return "DIFFERENCE";
    case BlendMode::EXCLUSION:
      return "EXCLUSION";
    case BlendMode::MULTIPLY:
      return "MULTIPLY";
    case BlendMode::HUE:
      return "HUE";
    case BlendMode::SATURATION:
      return "SATURATION";
    case BlendMode::COLOR:
      return "COLOR";
    case BlendMode::LUMINOSITY:
      return "LUMINOSITY";
    default:
      return "Unknown BlendMode";
  }
}

enum class FilterQuality { NONE, LOW, MEDIUM, HIGH };

inline std::string filterQualityToString(FilterQuality quality) {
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

enum class StrokeCap { BUTT, ROUND, SQUARE };
enum class StrokeJoin { MITER, ROUND, BEVEL };
enum class PaintingStyle { FILL, STROKE };
enum class Clip { NONE, HARD_EDGE, ANTI_ALIAS, ANTI_ALIAS_WITH_SAVE_LAYER };

using _ColorFilter = ::flutter::ColorFilter;
using _ImageFilter = ::flutter::ImageFilter;
using Shader = ::flutter::Shader;
using FragmentShader = ::flutter::ReusableFragmentShader;

using Float64List = std::vector<double>;
using Int32List = std::vector<int32_t>;
using Int64List = std::vector<int64_t>;
using Float32List = std::vector<float>;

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
  static constexpr int32_t _kColorDefault = 0xFF000000;
  static constexpr double _kStrokeMiterLimitDefault = 4.0;
  static constexpr int64_t _kBlendModeDefault =
      static_cast<int64_t>(BlendMode::SRC_OVER);

  std::vector<std::any> _ensureObjectsInitialized();

  /// Whether to apply anti-aliasing to lines and images drawn on the
  /// canvas.
  /// Defaults to true.
  bool isAntiAlias() const;
  void setIsAntiAlias(bool value);

  /// The color to use when stroking or filling a shape.
  ///
  /// Defaults to opaque black.
  std::shared_ptr<Color> getColor() const;
  void setColor(std::shared_ptr<Color> value);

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
  std::shared_ptr<Shader> getShader() const;
  void setShader(std::shared_ptr<Shader> value);

  /// A color filter to apply when a shape is drawn or when a layer is
  /// composited.
  /// See [ColorFilter] for details.
  fml::RefPtr<_ColorFilter> getColorFilter() const;
  void setColorFilter(fml::RefPtr<_ColorFilter> value);

  /// The [ImageFilter] to use when drawing raster images
  /// See [ImageFilter] for details.
  fml::RefPtr<_ImageFilter> getImageFilter() const;
  void setImageFilter(fml::RefPtr<_ImageFilter> value);

  /// Whether the colors of the image are inverted when drawn.
  ///
  /// Inverting the colors of an image applies a new color filter that will
  /// be composed with any user provided color filters. This is primarily
  /// used for implementing smart invert on iOS.
  bool getInvertColors() const;
  void setInvertColors(bool value);

  std::string toString() const;
  const ByteData& getData() const { return _data; }
  const std::vector<std::any>& getObjects() const { return _objects; }

  bool operator==(const Paint& other) const;

  ::keels::ByteData _data = ::keels::ByteData(_kDataByteCount);
  std::vector<std::any> _objects;

 private:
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
using _Image = ::flutter::CanvasImage;

/// Signature for [Image] lifecycle events.
using LifeStackTrace = std::stack<std::string>;

static std::shared_ptr<LifeStackTrace> currentStackTrace =
    std::make_shared<LifeStackTrace>();


using ImageEventCallback = std::function<void(Image&)>;
class Image {
 public:
  static std::shared_ptr<Image> Create(fml::RefPtr<_Image> image, int64_t width, int64_t height);
  static std::shared_ptr<Image> Create(fml::RefPtr<_Image> image);

  static std::optional<ImageEventCallback> onCreate;
  static std::optional<ImageEventCallback> onDispose;

  virtual ~Image() = default;
  virtual void dispose();

  bool debugDisposed() const;

  std::future<ByteData> toByteData(
      ImageByteFormat format = ImageByteFormat::RAW_RGBA) const;

  ColorSpace getColorSpace() const;

  std::optional<std::vector<std::shared_ptr<LifeStackTrace>>>
  debugGetOpenHandleStackTraces() const;

  virtual std::shared_ptr<Image> clone();

  virtual bool isCloneOf(const std::shared_ptr<Image>& other) const;

  std::string toString() const;

  int64_t getWidth() const { return width; }
  void setWidth(int64_t width) { this->width = width; }
  int64_t getHeight() const { return height; }
  void setHeight(int64_t height) { this->height = height; }
  bool getDisposed() const { return _disposed; }
  void setDisposed(bool disposed) { _disposed = disposed; }

  fml::RefPtr<_Image> _image;

protected:
  Image(fml::RefPtr<_Image> image, int64_t width, int64_t height);

private:
  int64_t width;
  int64_t height;
  bool _disposed = false;
  std::shared_ptr<LifeStackTrace> _debugStack;
};

inline std::shared_ptr<Image> _wrapImage(fml::RefPtr<_Image> image);

/// Callback signature for [decodeImageFromList].
using ImageDecoderCallback = std::function<void(std::shared_ptr<Image> img)>;
class FrameInfo {
 public:
  /// This class is created by the engine, and should not be instantiated
  /// or extended directly.
  /// To obtain an instance of the [FrameInfo] interface, see
  /// [Codec.getNextFrame].
  FrameInfo(Duration duration, fml::RefPtr<_Image> image);
  FrameInfo(Duration duration, std::shared_ptr<Image> image);
  virtual ~FrameInfo()=default;
  virtual std::shared_ptr<Image> getImage() const { return image; }
  Duration getDuration() const { return duration; }

 private:
  Duration duration;
  std::shared_ptr<Image> image;
};

using Codec = ::flutter::Codec;

class ImmutableBuffer;

class TargetImageSize {
 public:
  TargetImageSize(std::optional<int64_t> width = std::nullopt,
                  std::optional<int64_t> height = std::nullopt);
  std::optional<int64_t> width() const { return width_; }
  std::optional<int64_t> height() const { return height_; }

  std::string toString() const;

 private:
  std::optional<int64_t> width_;
  std::optional<int64_t> height_;
};

using TargetImageSizeCallback =
    std::function<TargetImageSize(int64_t, int64_t)>;

TargetImageSize _getDefaultImageSize(int64_t intrinsicWidth,
                                     int64_t intrinsicHeight);

using ImageDescriptor = ::flutter::ImageDescriptor;

std::future<fml::RefPtr<Codec>> instantiateImageCodecWithSize(
    fml::RefPtr<flutter::ImmutableBuffer> buffer,
    std::optional<TargetImageSizeCallback> getTargetSize =
        _getDefaultImageSize);
std::future<fml::RefPtr<Codec>> instantiateImageCodecFromBuffer(
    fml::RefPtr<flutter::ImmutableBuffer> buffer,
    std::optional<int64_t> targetWidth = std::nullopt,
    std::optional<int64_t> targetHeight = std::nullopt,
    bool allowUpscaling = true);

std::future<fml::RefPtr<Codec>> instantiateImageCodec(
    const std::vector<uint8_t>& list,
    std::optional<int64_t> targetWidth = 0,
    std::optional<int64_t> targetHeight = 0,
    bool allowUpscaling = true);

std::future<FrameInfo> getNextFrame(Codec* codec);

void _decodeImageFromListAsync(const std::vector<uint8_t>& list,
                               ImageDecoderCallback callback);

void decodeImageFromList(Uint8List list, keels::ImageDecoderCallback callback);

void decodeImageFromPixels(const Uint8List& pixels,
                           int64_t width,
                           int64_t height,
                           PixelFormat format,
                           ImageDecoderCallback callback,
                           std::optional<int64_t> rowBytes,
                           std::optional<int64_t> targetWidth,
                           std::optional<int64_t> targetHeight,
                           bool allowUpscaling = true);

enum class PathFillType { NONZERO, EVENODD };

enum class PathOperation {
  DIFFERENCE,  ///< Subtract the second path from the first path.
  INTERSECT,   ///< Create a new path that is the intersection of the two paths.
  UNION,  ///< Create a new path that is the union (inclusive-or) of the two
          ///< paths.
  XOR,    ///< Create a new path that is the exclusive-or of the two paths.
  REVERSE_DIFFERENCE  ///< Subtract the first path from the second path.
};

using EngineLayer = ::flutter::EngineLayer;

class Tangent {
 public:
  Tangent(const Offset& position, const Offset& vector);

  static Tangent fromAngle(const Offset& position, double angle);

  double getAngle() const;

  Offset position;
  Offset vector;
};

class PathMetricIterator;
using _PathMeasure = ::flutter::CanvasPathMeasure;

class PathMetrics {
 public:
  PathMetrics(std::shared_ptr<Path> path, bool forceClosed);
  std::shared_ptr<PathMetricIterator> _iterator;
};

class PathMetric {
 public:
  PathMetric(fml::RefPtr<_PathMeasure> _measure);

  double length;
  bool isClosed;
  int64_t contourIndex;
  std::shared_ptr<_PathMeasure> _measure;

  std::optional<Tangent> getTangentForOffset(double distance);
  fml::RefPtr<Path> extractPath(double start,
                                double end,
                                bool startWithMoveTo = true);
  std::string toString();
};

class PathMetricIterator {
 public:
  using iterator_category = std::input_iterator_tag;  // Iterator category
  using value_type = PathMetric;                      // Value type
  using difference_type = std::ptrdiff_t;             // Difference type
  using pointer = PathMetric*;                        // Pointer type
  using reference = PathMetric&;                      // Reference type

  PathMetricIterator(fml::RefPtr<_PathMeasure> pathMeasure);

  PathMetricIterator& operator++();
  bool operator!=(const PathMetricIterator& other) const;
  PathMetric& operator*();

  PathMetric getCurrent();
  bool moveNext();

 private:
  std::shared_ptr<PathMetric> _pathMetric;
  fml::RefPtr<_PathMeasure> _pathMeasure;
  size_t _index;
};

enum class BlurStyle { NORMAL, SOLID, OUTER, INNER };

/// A mask filter to apply to shapes as they are painted. A mask filter is a
/// function that takes a bitmap of color pixels, and returns another bitmap
/// of color pixels.
class MaskFilter {
 public:
  MaskFilter(BlurStyle style, double sigma);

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

enum class TileMode { CLAMP, REPEATED, MIRROR, DECAL };

class ImageFilter {
 public:
  ImageFilter() {}
  virtual ~ImageFilter() {}
  virtual bool operator==(const ImageFilter& other) const { return false; }
  virtual fml::RefPtr<_ImageFilter> _toNativeImageFilter() const {
    return nullptr;
  }
  virtual size_t hashCode() const { return 0; }
  virtual std::string toString() { return "ImageFilter"; }
};

class ColorFilter : public ImageFilter {
 public:
  ColorFilter(Color color, BlendMode blendMode);

  ColorFilter(std::optional<Color> color,
              std::optional<BlendMode> blendMode,
              std::optional<std::vector<double>> matrix,
              int64_t type);

  static ColorFilter mode(Color color, BlendMode blendMode);
  static ColorFilter matrix(std::vector<double> matrix);
  static ColorFilter linearToSrgbGamma();
  static ColorFilter srgbToLinearGamma();
  std::optional<Color> _color;
  std::optional<BlendMode> _blendMode;
  std::optional<std::vector<double>> _matrix;
  int64_t _type;

  static constexpr int64_t _kTypeMode = 1;    // MakeModeFilter
  static constexpr int64_t _kTypeMatrix = 2;  // MakeMatrixFilterRowMajor255
  static constexpr int64_t _kTypeLinearToSrgbGamma =
      3;  // MakeLinearToSRGBGamma
  static constexpr int64_t _kTypeSrgbToLinearGamma =
      4;  // MakeSRGBToLinearGamma

  fml::RefPtr<_ImageFilter> _toNativeImageFilter() const override;

  fml::RefPtr<_ColorFilter> _toNativeColorFilter() const;

  bool operator==(const ColorFilter& other) const;

  size_t hashCode() const override;

  std::string getShortDescription();
  std::string toString() override;

 private:
  std::string doubleListToString(
      const std::optional<std::vector<double>>& matrix);
};

class _MatrixImageFilter : public ImageFilter {
 public:
  _MatrixImageFilter(Float64List data, FilterQuality filterQuality);
  fml::RefPtr<_ImageFilter> nativeFilter;

  fml::RefPtr<_ImageFilter> _toNativeImageFilter() const override;

  std::string getShortDescription();

  std::string toString() override;

  bool operator==(const _MatrixImageFilter& other) const;

  size_t hashCode() const override;

  Float64List data;
  FilterQuality filterQuality;
};

class _GaussianBlurImageFilter : public ImageFilter {
 public:
  _GaussianBlurImageFilter(double sigmaX, double sigmaY, TileMode tileMode);
  fml::RefPtr<_ImageFilter> nativeFilter;

  fml::RefPtr<_ImageFilter> _toNativeImageFilter() const override;

  std::string getModeString(TileMode tileMode);

  std::string getShortDescription();

  std::string toString() override;

  bool operator==(const _GaussianBlurImageFilter& other) const;

  size_t hashCode() const override;

  double sigmaX;
  double sigmaY;
  TileMode tileMode;
};

class _DilateImageFilter : public ImageFilter {
  _DilateImageFilter(double radiusX, double radiusY);

  double radiusX;
  double radiusY;
  fml::RefPtr<_ImageFilter> nativeFilter;

  fml::RefPtr<_ImageFilter> _toNativeImageFilter() const override;

  std::string getShortDescription();
  std::string toString() override;

  bool operator==(const _DilateImageFilter& other) const;

  size_t hashCode() const override;
};

class _ErodeImageFilter : public ImageFilter {
  _ErodeImageFilter(double radiusX, double radiusY);

  double radiusX;
  double radiusY;

  fml::RefPtr<_ImageFilter> nativeFilter;

  fml::RefPtr<_ImageFilter> _toNativeImageFilter() const override;

  std::string getShortDescription();

  std::string toString() override;

  bool operator==(const _ErodeImageFilter& other) const;

  size_t hashCode() const override;
};

class _ComposeImageFilter : public ImageFilter {
  _ComposeImageFilter(const ImageFilter& innerFilter,
                      const ImageFilter& outerFilter);

  ImageFilter innerFilter;
  ImageFilter outerFilter;

  fml::RefPtr<_ImageFilter> nativeFilter;

  fml::RefPtr<_ImageFilter> _toNativeImageFilter() const override;

  std::string getShortDescription();

  std::string toString() override;

  bool operator==(const _ComposeImageFilter& other) const;

  size_t hashCode() const override;
};

inline std::vector<int32_t> _encodeColorList(const std::vector<Color>& colors);

inline Float32List _encodePointList(const std::vector<Offset>& points);

inline Float32List _encodeTwoPoints(const Offset& pointA, const Offset& pointB);

class UIGradient : public Shader {  // class Gradient
 public:
  fml::RefPtr<::flutter::CanvasGradient> linear(
      const Offset& from,
      const Offset& to,
      std::vector<Color> colors,
      std::optional<std::vector<float>> colorStops,
      TileMode tileMode = TileMode::CLAMP,
      std::optional<std::vector<double>> matrix4 = std::nullopt);

  fml::RefPtr<::flutter::CanvasGradient> radial(
      const Offset& center,
      double radius,
      std::vector<Color> colors,
      std::optional<std::vector<float>> colorStops,
      TileMode tileMode = TileMode::CLAMP,
      std::optional<std::vector<double>> matrix4 = std::nullopt,
      std::optional<Offset> focal = std::nullopt,
      double focalRadius = 0.0);

  fml::RefPtr<::flutter::CanvasGradient> sweep(
      const Offset& center,
      double radius,
      std::vector<Color> colors,
      std::optional<std::vector<float>> colorStops,
      TileMode tileMode = TileMode::CLAMP,
      double startAngle = 0.0,
      double endAngle = M_PI * 2,
      std::optional<std::vector<double>> matrix4 = std::nullopt);

  static void _validateColorStops(std::vector<Color> colors,
                                  std::optional<std::vector<float>> colorStops);
};

// need to call the 'initWithImage2' function when creating 'ImageShader'
using ImageShader = ::flutter::ImageShader;

class FragmentProgram : public ::flutter::FragmentProgram {
 public:
  std::string debugName;

  static std::future<fml::RefPtr<::flutter::FragmentProgram>> fromAsset(
      const std::string& assetKey);

  static std::unordered_map<std::string,
                            fml::RefPtr<::flutter::FragmentProgram>>
      _shaderRegistry;

  static void _reinitializeShader(const std::string& assetKey);

  int _uniformFloatCount;
  int _samplerCount;

  fml::RefPtr<FragmentShader> fragmentShader();

 private:
  static fml::RefPtr<::flutter::FragmentProgram> _fromAsset(
      const std::string& assetKey);
};

enum VertexMode { TRIANGLES, TRIANGLE_STRIP, TRIANGLE_FAN };

using Vertices = ::flutter::Vertices;

enum PointMode {
  POINTS,   // Draw each point separately.
  LINES,    // Draw each sequence of two points as a line segment.
  POLYGON,  // Draw the entire sequence of points as one line.
};

enum ClipOp {
  DIFFERENCE,  // Subtract the new region from the existing region.
  INTERSECT,   // Intersect the new region from the existing region.
};

using Canvas = ::flutter::Canvas;
using PictureRecorder = ::flutter::PictureRecorder;

using Picture = ::flutter::Picture;
using PictureEventCallback = std::function<void(const Picture&)>;

class UIShadow {
 public:
  UIShadow(std::shared_ptr<Color> color =
               std::make_shared<Color>(UIShadow::_kColorDefault),
           Offset offset = Offset::zero,
           double blurRadius = 0.0);

  static constexpr int64_t _kColorDefault = 0xFF000000;
  // Constants for shadow encoding.
  static constexpr int64_t _kBytesPerShadow = 16;
  static constexpr int64_t _kColorOffset = 0 << 2;
  static constexpr int64_t _kXOffset = 1 << 2;
  static constexpr int64_t _kYOffset = 2 << 2;
  static constexpr int64_t _kBlurOffset = 3 << 2;

  std::shared_ptr<Color> color;
  Offset offset;
  double blurRadius;

  static double convertRadiusToSigma(double radius);
  double blurSigma();
  Paint toPaint();
  std::shared_ptr<UIShadow> scale(double factor);

  static std::shared_ptr<UIShadow> lerp(const std::shared_ptr<UIShadow>& a,
                                        const std::shared_ptr<UIShadow>& b,
                                        double t);

  static std::vector<std::shared_ptr<UIShadow>> lerpList(
      const std::vector<std::shared_ptr<UIShadow>>& a,
      const std::vector<std::shared_ptr<UIShadow>>& b,
      double t);
  bool operator==(const UIShadow& other) const;
  size_t hashCode();
  static ByteData _encodeShadows(std::optional<std::vector<UIShadow>> shadows);

  std::string toString() const;
};

class ImmutableBuffer {
 public:
  static std::future<fml::RefPtr<::flutter::ImmutableBuffer>> fromUint8List(
      const std::vector<uint8_t>& list);

  static std::future<fml::RefPtr<::flutter::ImmutableBuffer>> fromAsset(
      const std::string& assetKey);

  static std::future<fml::RefPtr<::flutter::ImmutableBuffer>> fromFilePath(
      const std::string& path);

  bool _debugDisposed = false;
  bool getDebugDisposed() const { return _debugDisposed; }

  static std::string urlEncode(const std::string& str);
};

class PictureRasterizationException : public std::exception {
 public:
  PictureRasterizationException(
      const std::string& message,
      const std::optional<LifeStackTrace>& stack = std::nullopt);

  const char* what() const noexcept override;

 private:
  std::string message_;
  std::optional<LifeStackTrace> stack_;

  void constructMessage();
};

}  // namespace keels

namespace std {
template <>
struct std::hash<keels::Color> {
  size_t operator()(const keels::Color& color) const {
    return std::hash<uint32_t>()(color.getValue());
  }
};
}  // namespace std

#endif
