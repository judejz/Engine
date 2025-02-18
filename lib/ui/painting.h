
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

class Color {
 public:
  Color() {}
  Color(int64_t value) : value(value & 0xFFFFFFFF) {}
  Color(int64_t a, int64_t r, int64_t g, int64_t b)
      : value((((a & 0xff) << 24) | ((r & 0xff) << 16) | ((g & 0xff) << 8) |
               ((b & 0xff) << 0)) &
              0xFFFFFFFF) {}

  static Color fromARGB(int64_t a, int64_t r, int64_t g, int64_t b);
  static Color fromRGBO(int64_t r, int64_t g, int64_t b, double opacity);
  static Color fromHSV(double h, double s, double v);
  static Color fromAHSV(int64_t a, double h, double s, double v);
  static Color fromHSL(double h, double s, double l);
  static Color fromAHSL(int64_t a, double h, double s, double l);

  int64_t getValue() const { return value; }
  int64_t getAlpha() const { return (0xff000000 & value) >> 24; }
  double getOpacity() const { return getAlpha() / 0xff; }
  int64_t getRed() const { return (0x00ff0000 & value) >> 16; }
  int64_t getGreen() const { return (0x0000ff00 & value) >> 8; }
  int64_t getBlue() const { return (0x000000ff & value) >> 0; }

  Color withAlpha(int64_t a) const;
  Color withOpacity(double opacity) const;
  Color withRed(int64_t r) const;
  Color withGreen(int64_t g) const;
  Color withBlue(int64_t b) const;

  static double _linearizeColorComponent(double component);
  double computeLuminance() const;
  static std::optional<Color> lerp(const Color* a, const Color* b, double t);
  static Color alphaBlend(const Color& foreground, const Color& background);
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

  bool isAntiAlias() const;
  void setIsAntiAlias(bool value);

  Color getColor() const;
  void setColor(const Color& value);
  BlendMode getBlendMode() const;
  void setBlendMode(BlendMode value);
  PaintingStyle getStyle() const;
  void setStyle(PaintingStyle value);
  double getStrokeWidth() const;
  void setStrokeWidth(double value);
  StrokeCap getStrokeCap() const;
  void setStrokeCap(StrokeCap value);
  StrokeJoin getStrokeJoin() const;
  void setStrokeJoin(StrokeJoin value);
  float getStrokeMiterLimit() const;
  void setStrokeMiterLimit(double value);
  std::optional<MaskFilter> getMaskFilter() const;
  void setMaskFilter(std::optional<MaskFilter> value);
  FilterQuality getFilterQuality() const;
  void setFilterQuality(FilterQuality value);
  std::optional<_Shader> getShader() const;
  void setShader(std::optional<keels::_Shader*> value);
  std::optional<AColorFilter> getColorFilter() const;
  void setColorFilter(std::optional<AColorFilter> value);
  std::optional<AImageFilter> getImageFilter() const;
  void setImageFilter(std::optional<AImageFilter> value);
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

// using ImageEventCallback = std::function<void(Image)>;

enum class BlurStyle { normal, solid, outer, inner };

class MaskFilter {
 public:
  MaskFilter(BlurStyle style, double sigma) : _style(style), _sigma(sigma) {}

  static constexpr int64_t _TypeNone = 0;
  static constexpr int64_t _TypeBlur = 1;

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
