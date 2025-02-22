
#ifndef KEELS_LIB_UI_PAINTING_H_
#define KEELS_LIB_UI_PAINTING_H_

#include <any>
#include <array>
#include <cassert>
#include <cstdint>
#include <functional>
#include <iomanip>
#include <optional>
#include <sstream>
#include <string>
#include "flutter/lib/base/bytedata.h"
#include "flutter/lib/base/clamp.h"
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/base/matrix4.h"
#include "painting/color_filter.h"
#include "painting/fragment_shader.h"
#include "painting/image_filter.h"

namespace keels {
class Color;
static constexpr Endianness _kFakeHostEndian = Endianness::little;
bool _rectIsValid(const keels::Rect& rect);
bool _rrectIsValid(const keels::RRect& rrect);
bool _offsetIsValid(const keels::Offset& offset);
bool _matrix4IsValid(const keels::Matrix4& matrix4);
bool _radiusIsValid(const keels::Radius& radius);
Color _scaleAlpha(const Color& a, double factor);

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
  bool operator < (const Color& other) const { return value < other.value; }
  int64_t hashCode() const;
  std::string toString() const;

 private:
  int64_t value{0};  // 32-bit ARGB value
  static double hue2rgb(double p, double q, double t);
};

enum class BlendMode {
  clear,
  src,
  dst,
  srcOver,
  dstOver,
  srcIn,
  dstIn,
  srcOut,
  dstOut,
  srcATop,
  dstATop,
  xor_,
  plus,
  modulate,
  screen,
  overlay,
  darken,
  lighten,
  colorDodge,
  colorBurn,
  hardLight,
  softLight,
  difference,
  exclusion,
  multiply,
  hue,
  saturation,
  color,
  luminosity
};
enum class FilterQuality { none, low, medium, high };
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

  /// Controls the performance vs quality trade-off to use when sampling bitmaps,
  /// as with an [ImageShader], or when drawing images, as with [Canvas.drawImage],
  /// [Canvas.drawImageRect], [Canvas.drawImageNine] or [Canvas.drawAtlas].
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

enum class ColorSpace { sRGB, extendedSRGB };
enum class ImageByteFormat {
  rawRgba,
  rawStraightRgba,
  rawUnmodified,
  rawExtendedRgba128,
  png
};
enum class PixelFormat { rgba8888, bgra8888, rgbaFloat32 };

/// Signature for [Image] lifecycle events.
// using ImageEventCallback = std::function<void(Image)>;

enum class BlurStyle { normal, solid, outer, inner };

/// A mask filter to apply to shapes as they are painted. A mask filter is a
/// function that takes a bitmap of color pixels, and returns another bitmap of
/// color pixels.
class MaskFilter {
 public:
  MaskFilter(BlurStyle style, double sigma) : _style(style), _sigma(sigma) {}

  static constexpr int64_t _TypeNone = 0;
  static constexpr int64_t _TypeBlur = 1;

  /// Creates a mask filter that takes the shape being drawn and blurs it.
  ///
  /// This is commonly used to approximate shadows.
  ///
  /// The `style` argument controls the kind of effect to draw; see [BlurStyle].
  ///
  /// The `sigma` argument controls the size of the effect. It is the standard
  /// deviation of the Gaussian blur to apply. The value must be greater than
  /// zero. The sigma corresponds to very roughly half the radius of the effect
  /// in pixels.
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

// TODO: base class Shader extends NativeFieldWrapperClass1 {
class _Shader {
 public:
  _Shader() {}
  virtual ~_Shader() {}

  bool getDebugDisposed() const { return _debugDisposed; }
  std::string toString() const { return " "; }

 private:
  bool _debugDisposed = false;
};

class _FragmentShader : public _Shader {
 public:
  _FragmentShader(flutter::ReusableFragmentShader* shader)
      : _Shader(), shader(shader) {}
  virtual ~_FragmentShader() = default;

  bool _validateSamplers() {
    return shader ? shader->ValidateSamplers() : false;
  }

 private:
  flutter::ReusableFragmentShader* shader{nullptr};
};

class _ImageFilter;
// TODO: abstract class ImageFilter
class AImageFilter {
 public:
  AImageFilter() {}

  std::shared_ptr<_ImageFilter> _toNativeImageFilter() {
    // TODO: Implement the function
    return std::make_shared<_ImageFilter>();
  }

  bool operator==(const AImageFilter& other) const {
    return _shortDescription != other._shortDescription;
  }

  bool operator!=(const AImageFilter& other) const { return !(*this == other); }

  std::string toString() const { return " "; }

 private:
  std::string _shortDescription;
};

// TODO: base class _ImageFilter extends NativeFieldWrapperClass1
class _ImageFilter {
 public:
  _ImageFilter() {}
  AImageFilter getCreator() { return creator; }

 private:
  AImageFilter creator;
};

// TODO: _MatrixImageFilter
class _MatrixImageFilter : public AImageFilter {
  _MatrixImageFilter() {}
};

class _ColorFilter;
// TODO：class ColorFilter implements ImageFilter
class AColorFilter : public AImageFilter {
 public:
  std::optional<_ColorFilter*> _toNativeColorFilter() {
    return std::optional<_ColorFilter*>{std::nullopt};
  }

  bool operator==(const AColorFilter& other) const {
    if (_type != other._type) {
      return false;
    }
    if (_matrix != other._matrix) {
      return false;
    }
    if (_color != other._color) {
      return false;
    }
    if (_blendMode != other._blendMode) {
      return false;
    }
    return true;
  }

  bool operator!=(const AColorFilter& other) const { return !(*this == other); }

 private:
  std::optional<Color> _color;
  std::optional<BlendMode> _blendMode;
  std::optional<std::vector<double>> _matrix;
  int64_t _type;
};

// TODO: base class _ColorFilter extends NativeFieldWrapperClass1
class _ColorFilter {
 public:
  _ColorFilter() {}
  AColorFilter getCreator() { return creator; }

 private:
  AColorFilter creator;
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
