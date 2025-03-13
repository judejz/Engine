
#include "flutter/lib/ui/painting.h"
#include "flutter/lib/ui/capsule_future.h"
#include "fml/make_copyable.h"
namespace keels {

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
  //   throw std::runtime_error(error);
  // }

  assert(!error.empty());
  return future;
}

template <typename T>
std::future<T> _futurizeWithError(_CallbackerWithError<T> callbackerWithError) {
  std::promise<T> promise;
  auto future = promise.get_future();

  // If the callback synchronously throws an error, then synchronously
  // rethrow that error instead of adding it to the completer. This
  // prevents the Zone from receiving an uncaught exception.
  bool isSync = true;
  auto callbackWithError = [&promise, &isSync, &future](
                               T* t, const std::string* error) {
    if (t != nullptr) {
      promise.set_value(*t);
    } else {
      // TODO: store Exception
      if (isSync) {
        // TODO: Exception
        // throw std::runtime_error(error ? *error : "operation failed");
        assert(isSync == true);
      } else {
        promise.set_exception(std::make_exception_ptr(
            std::runtime_error(error ? *error : "operation failed")));
      }
    }
    return std::move(future);
  };
  std::string error = callbackerWithError(callbackWithError);
  isSync = false;
  assert(error.empty());
  // TODO : Exception
  // if (!error.empty()) {
  //   throw std::runtime_error(error);
  // }

  return std::move(future);
}

bool _rectIsValid(const keels::Rect& rect) {
  assert(!rect.hasNaN() && "Rect argument contained a NaN value.");
  return true;
}

bool _rrectIsValid(const keels::RRect& rrect) {
  assert(!rrect.hasNaN() && "RRect argument contained a NaN value.");
  return true;
}

bool _offsetIsValid(const keels::Offset& offset) {
  assert(!offset.hasNaN() && "Offset argument contained a NaN value.");
  return true;
}

bool _matrix4IsValid(const keels::Matrix4& matrix4) {
  // assert(matrix4.size() == 16 && "Matrix4 must have 16 entries.");
  for (double x : matrix4) {
    for (double y : matrix4[x])
      assert(std::isfinite(matrix4[x][y]) && "Matrix4 entries must be finite.");
  }
  return true;
}

bool _matrix4IsValid(const std::vector<double>& matrix4) {
  // assert(matrix4.size() == 16 && "Matrix4 must have 16 entries.");
  for (double x : matrix4) {
    assert(std::isfinite(matrix4[x]) && "Matrix4 entries must be finite.");
  }
  return true;
}

bool _radiusIsValid(const keels::Radius& radius) {
  assert(!radius.hasNaN() && "Radius argument contained a NaN value.");
  return true;
}

Color _scaleAlpha(const Color& a, double factor) {
  auto new_alpha =
      _clampInt(static_cast<int32_t>(a.getAlpha() * factor + 0.5), 0, 255);
  return a.withAlpha(new_alpha);
}

Color Color::fromARGB(int32_t a, int32_t r, int32_t g, int32_t b) {
  return Color((a << 24) | (r << 16) | (g << 8) | b);
}

Color Color::fromRGBO(int32_t r, int32_t g, int32_t b, double opacity) {
  int64_t a = static_cast<int64_t>(opacity * 255);
  return fromARGB(a, r, g, b);
}

Color Color::fromHSV(double h, double s, double v) {
  int32_t i = static_cast<int32_t>(h * 6);
  double f = h * 6 - i;
  double p = v * (1 - s);
  double q = v * (1 - f * s);
  double t = v * (1 - (1 - f) * s);
  switch (i % 6) {
    case 0:
      return fromRGBO(static_cast<int32_t>(v * 255),
                      static_cast<int32_t>(t * 255),
                      static_cast<int32_t>(p * 255), 1.0);
    case 1:
      return fromRGBO(static_cast<int32_t>(q * 255),
                      static_cast<int32_t>(v * 255),
                      static_cast<int32_t>(p * 255), 1.0);
    case 2:
      return fromRGBO(static_cast<int32_t>(p * 255),
                      static_cast<int32_t>(v * 255),
                      static_cast<int32_t>(t * 255), 1.0);
    case 3:
      return fromRGBO(static_cast<int32_t>(p * 255),
                      static_cast<int32_t>(q * 255),
                      static_cast<int32_t>(v * 255), 1.0);
    case 4:
      return fromRGBO(static_cast<int32_t>(t * 255),
                      static_cast<int32_t>(p * 255),
                      static_cast<int32_t>(v * 255), 1.0);
    case 5:
      return fromRGBO(static_cast<int32_t>(v * 255),
                      static_cast<int32_t>(p * 255),
                      static_cast<int32_t>(q * 255), 1.0);
    default:
      return fromRGBO(0, 0, 0, 1.0);
  }
}

Color Color::fromAHSV(int32_t a, double h, double s, double v) {
  Color rgb = fromHSV(h, s, v);
  return fromARGB(a, rgb.getValue() >> 16 & 0xFF, rgb.getValue() >> 8 & 0xFF,
                  rgb.getValue() & 0xFF);
}

Color Color::fromHSL(double h, double s, double l) {
  double r, g, b;
  if (s == 0) {
    r = g = b = l;  // achromatic
  } else {
    double q = l < 0.5 ? l * (1 + s) : l + s - l * s;
    double p = 2 * l - q;
    r = hue2rgb(p, q, h + 1.0 / 3.0);
    g = hue2rgb(p, q, h);
    b = hue2rgb(p, q, h - 1.0 / 3.0);
  }
  return fromRGBO(static_cast<int32_t>(r * 255), static_cast<int32_t>(g * 255),
                  static_cast<int32_t>(b * 255), 1.0);
}

Color Color::fromAHSL(int32_t a, double h, double s, double l) {
  Color rgb = fromHSL(h, s, l);
  return fromARGB(a, rgb.getValue() >> 16 & 0xFF, rgb.getValue() >> 8 & 0xFF,
                  rgb.getValue() & 0xFF);
}

double Color::hue2rgb(double p, double q, double t) {
  if (t < 0) {
    t += 1;
  }
  if (t > 1) {
    t -= 1;
  }
  if (t < 1.0 / 6.0) {
    return p + (q - p) * 6 * t;
  }
  if (t < 1.0 / 2.0) {
    return q;
  }
  if (t < 2.0 / 3.0) {
    return p + (q - p) * (2.0 / 3.0 - t) * 6;
  }
  return p;
}

Color Color::withAlpha(int32_t a) const {
  return Color(a, getRed(), getGreen(), getBlue());
}

Color Color::withOpacity(double opacity) const {
  assert(opacity >= 0.0 && opacity <= 1.0);
  return withAlpha(static_cast<int64_t>(255.0 * opacity));
}
Color Color::withRed(int32_t r) const {
  return Color(getAlpha(), r, getGreen(), getBlue());
}

Color Color::withGreen(int32_t g) const {
  return Color(getAlpha(), getRed(), g, getBlue());
}

Color Color::withBlue(int32_t b) const {
  return Color(getAlpha(), getRed(), getGreen(), b);
}

double Color::_linearizeColorComponent(double component) {
  if (component <= 0.03928) {
    return component / 12.92;
  }
  double result = std::pow((component + 0.055) / 1.055, 2.4);
  return result;
}

double Color::computeLuminance() const {
  auto linearize = [](double component) {
    if (component <= 0.03928)
      return component / 12.92;
    return std::pow((component + 0.055) / 1.055, 2.4);
  };

  double R = linearize(getRed() / 0xff);
  double G = linearize(getGreen() / 0xff);
  double B = linearize(getBlue() / 0xff);
  return 0.2126 * R + 0.7152 * G + 0.0722 * B;
}

std::optional<Color> Color::lerp(const Color* a, const Color* b, double t) {
  if (!b) {
    if (!a) {
      return std::nullopt;
    } else {
      return _scaleAlpha(*a, 1.0 - t);
    }
  } else {
    if (!a) {
      return _scaleAlpha(*b, t);
    } else {
      return std::optional<Color>(
          std::in_place,
          static_cast<uint8_t>(_clampInt(
              static_cast<int64_t>(
                  std::round(_lerpInt(a->getAlpha(), b->getAlpha(), t))),
              0, 255)),
          static_cast<uint8_t>(
              _clampInt(static_cast<int64_t>(
                            std::round(_lerpInt(a->getRed(), b->getRed(), t))),
                        0, 255)),
          static_cast<uint8_t>(_clampInt(
              static_cast<int64_t>(
                  std::round(_lerpInt(a->getGreen(), b->getGreen(), t))),
              0, 255)),
          static_cast<uint8_t>(_clampInt(
              static_cast<int64_t>(
                  std::round(_lerpInt(a->getBlue(), b->getBlue(), t))),
              0, 255)));
    }
  }
}

Color Color::alphaBlend(const Color& foreground, const Color& background) {
  int64_t alpha = foreground.getAlpha();
  if (alpha == 0)
    return background;

  int64_t invAlpha = 0xff - alpha;
  int64_t backAlpha = background.getAlpha();

  if (backAlpha == 255) {
    return Color(
        255,
        (alpha * foreground.getRed() + invAlpha * background.getRed()) / 255,
        (alpha * foreground.getGreen() + invAlpha * background.getGreen()) /
            255,
        (alpha * foreground.getBlue() + invAlpha * background.getBlue()) / 255);
  } else {
    backAlpha = (backAlpha * invAlpha) / 255;
    int64_t outAlpha = alpha + backAlpha;
    assert(outAlpha != 0);
    return Color(
        outAlpha,
        (foreground.getRed() * alpha + background.getRed() * backAlpha) /
            outAlpha,
        (foreground.getGreen() * alpha + background.getGreen() * backAlpha) /
            outAlpha,
        (foreground.getBlue() * alpha + background.getBlue() * backAlpha) /
            outAlpha);
  }
}

int32_t Color::getAlphaFromOpacity(double opacity) {
  return static_cast<int64_t>(clampDouble(opacity, 0.0, 1.0) * 255);
}

size_t Color::hashCode() const {
  return std::hash<int32_t>()(value);
}

std::string Color::toString() const {
  std::ostringstream oss;
  oss << "Color(0x" << std::setw(8) << std::setfill('0') << std::hex << value
      << ")";
  return oss.str();
}

std::string Color::getType() const {
  return "Color";
}

bool Paint::operator==(const Paint& other) const {
  auto shader = _objects[_kShaderIndex];
  auto otherShader = other._objects[_kShaderIndex];
  if (shader.has_value() && otherShader.has_value()) {
    auto shaderValue = std::any_cast<std::shared_ptr<Shader>>(shader);
    auto otherShaderValue = std::any_cast<std::shared_ptr<Shader>>(otherShader);
    if (shaderValue != otherShaderValue) {
      return false;
    }
  }

  auto color = _objects[_kColorIndex];
  auto otherColor = other._objects[_kColorIndex];
  if (color.has_value() && otherColor.has_value()) {
    auto colorValue = std::any_cast<Color>(color);
    auto otherColorValue = std::any_cast<Color>(otherColor);
    if (colorValue != otherColorValue) {
      return false;
    }
  }

  auto colorFilter = _objects[_kColorFilterIndex];
  auto otherColorFilter = other._objects[_kColorFilterIndex];
  if (colorFilter.has_value() && otherColorFilter.has_value()) {
    auto colorFilterValue =
        std::any_cast<fml::RefPtr<_ColorFilter>>(colorFilter);
    auto otherColorFilterValue =
        std::any_cast<fml::RefPtr<_ColorFilter>>(otherColorFilter);
    if (colorFilterValue != otherColorFilterValue) {
      return false;
    }
  }

  auto imageFilter = _objects[_kImageFilterIndex];
  auto otherImageFilter = other._objects[_kImageFilterIndex];
  if (imageFilter.has_value() && otherImageFilter.has_value()) {
    auto imageFilterValue =
        std::any_cast<fml::RefPtr<_ImageFilter>>(imageFilter);
    auto otherImageFilterValue =
        std::any_cast<fml::RefPtr<_ImageFilter>>(otherImageFilter);
    if (imageFilterValue != otherImageFilterValue) {
      return false;
    }
  }

  // if (_data != other._data) {
  //   return false;
  // }

  return true;
}

std::vector<std::any> Paint::_ensureObjectsInitialized() {
  if (_objects.empty()) {
    _objects = std::vector<std::any>(_kObjectCount, std::any{});
  }
  return _objects;
}

bool Paint::isAntiAlias() const {
  return _data.getInt32(_kIsAntiAliasOffset, _kFakeHostEndian) == 0;
}

void Paint::setIsAntiAlias(bool value) {
  int32_t intValue = value ? 1 : 0;
  _data.setInt32(_kIsAntiAliasOffset, intValue, _kFakeHostEndian);
}

std::shared_ptr<Color> Paint::getColor() const {
  int64_t encoded = _data.getInt32(_kColorOffset, _kFakeHostEndian);
  return std::make_shared<Color>(encoded ^ _kColorDefault);
}

void Paint::setColor(std::shared_ptr<Color> value) {
  int64_t encoded = value->getValue() ^ _kColorDefault;
  _data.setInt32(_kColorOffset, encoded, _kFakeHostEndian);
}

BlendMode Paint::getBlendMode() const {
  int64_t encoded = _data.getInt32(_kBlendModeOffset, _kFakeHostEndian);
  return static_cast<BlendMode>(encoded ^ _kBlendModeDefault);
}

void Paint::setBlendMode(BlendMode value) {
  int64_t encoded = static_cast<int64_t>(value) ^ _kBlendModeDefault;
  _data.setInt32(_kBlendModeOffset, encoded, _kFakeHostEndian);
}

PaintingStyle Paint::getStyle() const {
  int64_t encoded = _data.getInt32(_kStyleOffset, _kFakeHostEndian);
  return static_cast<PaintingStyle>(encoded);
}

void Paint::setStyle(PaintingStyle value) {
  int64_t encoded = static_cast<int64_t>(value);
  _data.setInt32(_kStyleOffset, encoded, _kFakeHostEndian);
}

double Paint::getStrokeWidth() const {
  return static_cast<double>(
      _data.getFloat32(_kStrokeWidthOffset, Endianness::LITTLE));
}

void Paint::setStrokeWidth(double value) {
  _data.setFloat32(_kStrokeWidthOffset, static_cast<float>(value),
                   Endianness::LITTLE);
}

StrokeCap Paint::getStrokeCap() const {
  int64_t encoded = _data.getInt32(_kStrokeCapOffset, _kFakeHostEndian);
  return static_cast<StrokeCap>(encoded);
}

void Paint::setStrokeCap(StrokeCap value) {
  int64_t encoded = static_cast<int64_t>(value);
  _data.setInt32(_kStrokeCapOffset, encoded, _kFakeHostEndian);
}

StrokeJoin Paint::getStrokeJoin() const {
  int64_t encoded = _data.getInt32(_kStrokeJoinOffset, _kFakeHostEndian);
  return static_cast<StrokeJoin>(encoded);
}

void Paint::setStrokeJoin(StrokeJoin value) {
  int64_t encoded = static_cast<int64_t>(value);
  _data.setInt32(_kStrokeJoinOffset, encoded, _kFakeHostEndian);
};

float Paint::getStrokeMiterLimit() const {
  return _data.getFloat32(_kStrokeMiterLimitOffset, _kFakeHostEndian);
}

void Paint::setStrokeMiterLimit(double value) {
  double encoded = value - _kStrokeMiterLimitDefault;
  _data.setFloat32(_kStrokeMiterLimitOffset, static_cast<float>(encoded),
                   _kFakeHostEndian);
}

std::optional<MaskFilter> Paint::getMaskFilter() const {
  switch (_data.getInt32(_kMaskFilterOffset, _kFakeHostEndian)) {
    case MaskFilter::_TypeNone:
      return std::nullopt;
    case MaskFilter::_TypeBlur:
      return MaskFilter::blur(
          static_cast<BlurStyle>(
              _data.getInt32(_kMaskFilterBlurStyleOffset, _kFakeHostEndian)),
          _data.getFloat32(_kMaskFilterSigmaOffset, _kFakeHostEndian));
  }
  return std::nullopt;
}

void Paint::setMaskFilter(std::optional<MaskFilter> value) {
  if (value == std::nullopt) {
    _data.setInt32(_kMaskFilterOffset, MaskFilter::_TypeNone, _kFakeHostEndian);
    _data.setInt32(_kMaskFilterBlurStyleOffset, 0, _kFakeHostEndian);
    _data.setFloat32(_kMaskFilterSigmaOffset, 0.0, _kFakeHostEndian);
  } else {
    // For now we only support one kind of MaskFilter, so we don't need to
    // check what the type is if it's not null.
    _data.setInt32(_kMaskFilterOffset, MaskFilter::_TypeBlur, _kFakeHostEndian);
    _data.setInt32(_kMaskFilterBlurStyleOffset,
                   static_cast<int32_t>(value.value().style()),
                   _kFakeHostEndian);
    _data.setFloat32(_kMaskFilterSigmaOffset,
                     static_cast<float>(value.value().sigma()),
                     _kFakeHostEndian);
  }
}

FilterQuality Paint::getFilterQuality() const {
  int64_t encoded = _data.getInt32(_kFilterQualityOffset, _kFakeHostEndian);
  return static_cast<FilterQuality>(encoded);
}
void Paint::setFilterQuality(FilterQuality value) {
  int64_t encoded = static_cast<int64_t>(value);
  _data.setInt32(_kFilterQualityOffset, encoded, _kFakeHostEndian);
}

std::shared_ptr<Shader> Paint::getShader() const {
  if (_objects.size() > _kShaderIndex && _objects[_kShaderIndex].has_value()) {
    // TODO： Exception
    // try {
    auto shader =
        std::any_cast<std::shared_ptr<Shader>>(_objects[_kShaderIndex]);
    return shader;
    // }
    // catch (const std::bad_any_cast& e) {
    //   throw std::runtime_error("Object at _kShaderIndex is not a
    //   Shader");
    // }
  }
  return nullptr;
}

void Paint::setShader(std::shared_ptr<Shader> value) {
  // assert([&]() {
  //   if (value && value.value()->getDebugDisposed()) {
  //     return false;
  //     // throw std::runtime_error("Attempted to set a disposed
  //     shader.");
  //   }
  //   return true;
  // }());

  assert([&]() {
    if (auto fragShader = static_cast<FragmentShader*>(value.get())) {
      if (!fragShader->ValidateSamplers()) {
        return false;
        // throw std::runtime_error("Invalid FragmentShader: missing
        // sampler");
      }
    }
    return true;
  }());
  _ensureObjectsInitialized()[_kShaderIndex] = value;
}

fml::RefPtr<_ColorFilter> Paint::getColorFilter() const {
  if (_objects.size() > _kColorFilterIndex &&
      _objects[_kColorFilterIndex].has_value()) {
    if (auto nativeFilter = std::any_cast<fml::RefPtr<_ColorFilter>>(
            _objects[_kColorFilterIndex])) {
      return nativeFilter;
    }
  }
  return nullptr;
}

void Paint::setColorFilter(fml::RefPtr<_ColorFilter> value) {
  // Setter: Convert ColorFilter to _ColorFilter and update
  // _objects[_kColorFilterIndex]
  // std::optional<_ColorFilter> nativeFilter = value;

  if (value) {
    _ensureObjectsInitialized();
    _objects[_kColorFilterIndex] = value;
  }
}

fml::RefPtr<_ImageFilter> Paint::getImageFilter() const {
  if (_objects.size() > _kImageFilterIndex &&
      _objects[_kImageFilterIndex].has_value()) {
    if (auto nativeFilter = std::any_cast<fml::RefPtr<_ImageFilter>>(
            _objects[_kImageFilterIndex])) {
      return nativeFilter;
    }
  }
  return nullptr;
}

void Paint::setImageFilter(fml::RefPtr<_ImageFilter> value) {
  if (value) {
    _ensureObjectsInitialized();
    if (_objects.size() > _kImageFilterIndex) {
      _objects[_kImageFilterIndex] = value;
    }
  }
}

bool Paint::getInvertColors() const {
  return _data.getInt32(_kInvertColorOffset, _kFakeHostEndian) == 1;
}

void Paint::setInvertColors(bool value) {
  _data.setInt32(_kInvertColorOffset, value ? 1 : 0, _kFakeHostEndian);
}

std::string Paint::toString() const {
  std::ostringstream oss;
  std::string semicolon = "";
  oss << "Paint(";
  if (getStyle() == PaintingStyle::STROKE) {
    oss << "stroke";
    if (getStrokeWidth() != 0.0) {
      oss << " " << std::to_string(getStrokeWidth());
    } else {
      oss << " hairline";
    }
    if (getStrokeCap() != StrokeCap::BUTT) {
      oss << " " << getStrokeCapString(getStrokeCap());
    }
    if (getStrokeJoin() == StrokeJoin::MITER) {
      if (getStrokeMiterLimit() != _kStrokeMiterLimitDefault) {
        oss << " " << getStrokeJoinString(getStrokeJoin()) << " up to "
            << std::to_string(getStrokeMiterLimit());
      }
    } else {
      oss << " " << std::fixed << std::setprecision(1)
          << getStrokeJoinString(getStrokeJoin());
    }
    semicolon = "; ";
  }
  if (!isAntiAlias()) {
    oss << semicolon << "antialias off";
    semicolon = "; ";
  }
  if (getColor()->getValue() != _kColorDefault) {
    oss << semicolon << getColor()->toString();
    semicolon = "; ";
  }

  // Handle blendMode
  if (static_cast<int64_t>(getBlendMode()) != _kBlendModeDefault) {
    oss << semicolon << getBlendModeString(getBlendMode());
    semicolon = "; ";
  }
  if (getColorFilter()) {
    oss << semicolon << "colorFilter: ";
    semicolon = "; ";
  }
  if (getMaskFilter()) {
    oss << semicolon << "maskFilter: " << getMaskFilter().value().toString();
    semicolon = "; ";
  }
  if (getFilterQuality() != FilterQuality::NONE) {
    oss << semicolon
        << "filterQuality: " << getFilterQualityString(getFilterQuality());
    semicolon = "; ";
  }
  if (getShader()) {
    oss << semicolon << "shader: ";
    semicolon = "; ";
  }
  if (getImageFilter()) {
    oss << semicolon << "imageFilter: ";
    semicolon = "; ";
  }
  if (getInvertColors()) {
    oss << semicolon << "invert: true";
  }
  oss << ")";
  return oss.str();
}

std::string Paint::getStrokeCapString(StrokeCap cap) const {
  switch (cap) {
    case StrokeCap::BUTT:
      return "butt";
    case StrokeCap::ROUND:
      return "round";
    case StrokeCap::SQUARE:
      return "square";
    default:
      return "";
  }
}

std::string Paint::getStrokeJoinString(StrokeJoin join) const {
  switch (join) {
    case StrokeJoin::MITER:
      return "miter";
    case StrokeJoin::ROUND:
      return "round";
    case StrokeJoin::BEVEL:
      return "bevel";
    default:
      return "";
  }
}

#define CASE_BLEND_MODE(mode) \
  case BlendMode::mode:       \
    return #mode;

std::string Paint::getBlendModeString(BlendMode mode) const {
  switch (mode) {
    CASE_BLEND_MODE(CLEAR)
    CASE_BLEND_MODE(SRC)
    CASE_BLEND_MODE(DST)
    CASE_BLEND_MODE(SRC_OVER)
    CASE_BLEND_MODE(DST_OVER)
    CASE_BLEND_MODE(SRC_IN)
    CASE_BLEND_MODE(DST_IN)
    CASE_BLEND_MODE(SRC_OUT)
    CASE_BLEND_MODE(DST_OUT)
    CASE_BLEND_MODE(SRC_ATOP)
    CASE_BLEND_MODE(DST_ATOP)
    CASE_BLEND_MODE(XOR_)
    CASE_BLEND_MODE(PLUS)
    CASE_BLEND_MODE(MODULATE)
    CASE_BLEND_MODE(SCREEN)
    CASE_BLEND_MODE(OVERLAY)
    CASE_BLEND_MODE(DARKEN)
    CASE_BLEND_MODE(LIGHTEN)
    CASE_BLEND_MODE(COLOR_DODGE)
    CASE_BLEND_MODE(COLOR_BURN)
    CASE_BLEND_MODE(HARD_LIGHT)
    CASE_BLEND_MODE(SOFT_LIGHT)
    CASE_BLEND_MODE(DIFFERENCE)
    CASE_BLEND_MODE(EXCLUSION)
    CASE_BLEND_MODE(MULTIPLY)
    CASE_BLEND_MODE(HUE)
    CASE_BLEND_MODE(SATURATION)
    CASE_BLEND_MODE(COLOR)
    CASE_BLEND_MODE(LUMINOSITY)
    default:
      return "unknown";
  }
}

std::string Paint::getFilterQualityString(FilterQuality quality) const {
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
      return "";
  }
}

MaskFilter MaskFilter::blur(BlurStyle style, double sigma) {
  return MaskFilter(style, sigma);
}

bool MaskFilter::operator==(const MaskFilter& other) const {
  return _style == other._style &&
         std::abs(_sigma - other._sigma) <
             1e-6;  // tolerance for floating-point comparison
}

bool MaskFilter::operator!=(const MaskFilter& other) const {
  return !(*this == other);
}

int64_t MaskFilter::hashCode() const {
  return std::hash<int64_t>{}(static_cast<int64_t>(_style)) ^
         std::hash<double>{}(_sigma);
}

std::string MaskFilter::toString() const {
  return "MaskFilter.blur(" + blurStyleToString(_style) + ", " +
         std::to_string(_sigma) + ")";
}

std::string MaskFilter::blurStyleToString(BlurStyle style) const {
  switch (style) {
    case BlurStyle::NORMAL:
      return "normal";
    case BlurStyle::SOLID:
      return "solid";
    case BlurStyle::OUTER:
      return "outer";
    case BlurStyle::INNER:
      return "inner";
    default:
      return "unknown";
  }
}

void Image::dispose() {
  std::cout << "Image::dispose" << std::endl;
  if (onDispose.has_value()) {
    onDispose.value()(*this);
  }

  assert(!_disposed && !_image->isDisposed());

  _disposed = true;
  auto it = std::find(_image->_handles.begin(), _image->_handles.end(),
                      shared_from_this());
  assert(it != _image->_handles.end());
  if (it != _image->_handles.end()) {
    _image->_handles.erase(it);
  }
  if (_image->_handles.empty()) {
    _image->dispose();
  }
}

bool Image::debugDisposed() const {
  assert(!_disposed);
  return _disposed;
}

std::future<ByteData> Image::toByteData(ImageByteFormat format) const {
  assert(!_disposed && !_image->isDisposed());
  return _futurizeWithError<ByteData>(
      [format, this](_CallbackWithError<ByteData> callback) {
        return _image->toByteData(
            static_cast<int>(format),
            [callback](std::optional<std::vector<uint8_t>> encoded,
                       const std::string* error) {
              if (error == nullptr && encoded.has_value()) {
                ByteData byteData(encoded.value());
                callback(&byteData, nullptr);
              } else {
                callback(nullptr, error);
              }
            });
      });
}

ColorSpace Image::getColorSpace() const {
  int64_t colorSpaceValue = _image->colorSpace();
  return static_cast<ColorSpace>(colorSpaceValue);
}

std::optional<std::vector<std::shared_ptr<LifeStackTrace>>>
Image::debugGetOpenHandleStackTraces() const {
  std::vector<std::shared_ptr<LifeStackTrace>> stacks;
  for (const auto& handle : _image->_handles) {
    if (handle->_debugStack) {
      stacks.push_back(handle->_debugStack);
    }
  }
  return stacks;
}

std::shared_ptr<Image> Image::clone() {
  if (_disposed) {
    // TODO: throw std::runtime_error("Cannot clone a disposed image.");
    return nullptr;
  }
  assert(_image ? !_image->isDisposed() : true);
  return Image::Create(_image, width, height);
}

bool Image::isCloneOf(const std::shared_ptr<Image>& other) const {
  return other->_image == _image;
}

std::string Image::toString() const {
  if (_image) {
    return "Image: " + std::to_string(width) + ", " + std::to_string(height);
  }
  return "Image: ";
}

std::optional<ImageEventCallback> Image::onCreate = std::nullopt;
std::optional<ImageEventCallback> Image::onDispose = std::nullopt;

std::shared_ptr<Image> Image::Create(fml::RefPtr<_Image> image,
                                     int64_t width,
                                     int64_t height) {
  auto ptr = std::shared_ptr<Image>(new Image(image, width, height));
  if (image) {
    image->_handles.insert(ptr);
  }
  if (Image::onCreate.has_value()) {
    Image::onCreate.value()(*ptr);
  }
  return ptr;
}

std::shared_ptr<Image> Image::Create(fml::RefPtr<_Image> image) {
  auto ptr = std::shared_ptr<Image>(new Image(image, image ? image->width() : 0,
                                              image ? image->height() : 0));
  if (image) {
    image->_handles.insert(ptr);
  }
  if (Image::onCreate.has_value()) {
    Image::onCreate.value()(*ptr);
  }
  return ptr;
}

Image::Image(fml::RefPtr<_Image> image, int64_t width, int64_t height)
    : _image(std::move(image)), width(width), height(height) {
  _debugStack = keels::currentStackTrace;
}

std::shared_ptr<Image> _wrapImage(fml::RefPtr<_Image> image) {
  return Image::Create(image, image->width(), image->height());
}

FrameInfo::FrameInfo(Duration duration, fml::RefPtr<_Image> img)
    : duration(duration), image(Image::Create(img)) {}

FrameInfo::FrameInfo(Duration duration, std::shared_ptr<Image> img)
    : duration(duration), image(img) {}

TargetImageSize::TargetImageSize(std::optional<int64_t> width,
                                 std::optional<int64_t> height)
    : width_(width), height_(height) {
  assert(width == std::nullopt || width > 0);
  assert(height == std::nullopt || height > 0);
}

std::string TargetImageSize::toString() const {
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

TargetImageSize _getDefaultImageSize(int64_t intrinsicWidth,
                                     int64_t intrinsicHeight) {
  return TargetImageSize();
}

std::future<fml::RefPtr<Codec>> instantiateImageCodecWithSize(
    fml::RefPtr<flutter::ImmutableBuffer> buffer,
    std::optional<TargetImageSizeCallback> getTargetSize) {
  std::function<fml::RefPtr<Codec>()> fn = [&buffer, &getTargetSize]() {
    auto descriptor = ImageDescriptor::initEncoded(buffer.get());
    // try {
    TargetImageSize targetSize =
        getTargetSize.value()(descriptor->width(), descriptor->height());

    assert(targetSize.width() == std::nullopt ||
           targetSize.width().value() > 0);
    assert(targetSize.height() == std::nullopt ||
           targetSize.height().value() > 0);

    auto codec = descriptor->instantiateCodec(targetSize.width().value(),
                                              targetSize.height().value());
    return codec;
    // } finally {
    // buffer->dispose();
    // }
  };
  return ::keels::CapsuleFuture::PostTask(fn);
}

std::future<fml::RefPtr<Codec>> instantiateImageCodecFromBuffer(
    fml::RefPtr<::flutter::ImmutableBuffer> buffer,
    std::optional<int64_t> targetWidth,
    std::optional<int64_t> targetHeight,
    bool allowUpscaling) {
  return instantiateImageCodecWithSize(
      buffer, [&targetWidth, &targetHeight, &allowUpscaling](
                  int64_t intrinsicWidth, int64_t intrinsicHeight) {
        int64_t finalWidth = targetWidth.value_or(intrinsicWidth);
        int64_t finalHeight = targetHeight.value_or(intrinsicHeight);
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

std::future<fml::RefPtr<Codec>> instantiateImageCodec(
    const std::vector<uint8_t>& list,
    std::optional<int64_t> targetWidth,
    std::optional<int64_t> targetHeight,
    bool allowUpscaling) {
  auto buffer = ::keels::ImmutableBuffer::fromUint8List(list);
  return instantiateImageCodecFromBuffer(buffer, targetWidth, targetHeight,
                                         allowUpscaling);
};

std::future<FrameInfo> getNextFrame(fml::RefPtr<::keels::Codec> codec) {
  std::function<FrameInfo()> fn = fml::MakeCopyable([&codec]() {
    std::promise<FrameInfo> promise;
    std::future<FrameInfo> future = promise.get_future();
    fml::RefPtr<_Image> img = flutter::CanvasImage::Create();
    int dur = 0;
    auto fc =
        fml::MakeCopyable([&img, &dur, &promise](fml::RefPtr<_Image> image,
                                                 int durationMilliseconds,
                                                 const std::string& error) {
          if (error.empty()) {
            img = image;
            dur = durationMilliseconds;
          }
          promise.set_value(FrameInfo(Duration(dur), img));
        });
    std::cout << "getNextFrame" << std::endl;
    codec->getNextFrame(fc);
    std::cout << "getNextFrame:finish" << std::endl;
    return future.get();
  });
  auto x = CapsuleFuture::PostTask(fn, ::keels::CapsuleFuture::TaskType::IO);
  x.get();
  std::cout << "fn:finish" << std::endl;
  return x;
}

void _decodeImageFromListAsync(const std::vector<uint8_t>& list,
                               ImageDecoderCallback callback) {
  auto codec = instantiateImageCodec(list).get();
  auto frameInfo = getNextFrame(codec);
  auto img = frameInfo.get().getImage();
  callback(img);
}

void decodeImageFromList(Uint8List list, keels::ImageDecoderCallback callback) {
  _decodeImageFromListAsync(list, callback);
}

void decodeImageFromPixels(const Uint8List& pixels,
                           int64_t width,
                           int64_t height,
                           PixelFormat format,
                           ImageDecoderCallback callback,
                           std::optional<int64_t> rowBytes,
                           std::optional<int64_t> targetWidth,
                           std::optional<int64_t> targetHeight,
                           bool allowUpscaling) {
  if (targetWidth != std::nullopt) {
    assert(allowUpscaling || targetWidth <= width);
  }
  if (targetHeight != std::nullopt) {
    assert(allowUpscaling || targetHeight <= height);
  }
  FML_DLOG(WARNING) << "2222";
  auto buffer = ::flutter::ImmutableBuffer::Create(pixels.size());
  FML_DLOG(WARNING) << "2222";
  fml::RefPtr<flutter::ImageDescriptor> descriptor =
      flutter::ImageDescriptor::initRaw(
          buffer, width, height, rowBytes.has_value() ? rowBytes.value() : -1,
          static_cast<int>(format));
  FML_DLOG(WARNING) << "2222";
  if (!allowUpscaling) {
    if (targetWidth != std::nullopt && targetWidth > descriptor->width()) {
      targetWidth = descriptor->width();
    }
    if (targetHeight != std::nullopt && targetHeight > descriptor->height()) {
      targetHeight = descriptor->height();
    }
  }
  FML_DLOG(WARNING) << "2222";
  auto codec = descriptor->instantiateCodec(targetWidth, targetHeight);
  FML_DLOG(WARNING) << "2222";
  std::future<FrameInfo> frameInfoFuture = getNextFrame(codec);
  std::shared_ptr<Image> img = frameInfoFuture.get().getImage();
  codec->dispose();
  descriptor->dispose();
  buffer->dispose();
  callback(img);
}

Tangent::Tangent(const Offset& position, const Offset& vector)
    : position(position), vector(vector) {}

Tangent Tangent::fromAngle(const Offset& position, double angle) {
  Offset vector(std::cos(angle), std::sin(angle));
  return Tangent(position, vector);
}

double Tangent::getAngle() const {
  return -std::atan2(vector.dy(), vector.dx());
}

PathMetrics::PathMetrics(std::shared_ptr<Path> path, bool forceClosed) {
  auto tempPathMeasure = _PathMeasure::Create(path.get(), forceClosed);
  _iterator = std::make_shared<PathMetricIterator>(tempPathMeasure);
}

PathMetric::PathMetric(fml::RefPtr<_PathMeasure> _measure)
    : length(_measure->getLength(_measure->currentContourIndex)),
      isClosed(_measure->isClosed(_measure->currentContourIndex)),
      contourIndex(_measure->currentContourIndex) {}

std::optional<Tangent> PathMetric::getTangentForOffset(double distance) {
  auto posTan = _measure->getPosTan(contourIndex, distance);
  if (posTan[0] == 0.0) {
    return std::nullopt;
  } else {
    return Tangent(Offset(posTan[1], posTan[2]), Offset(posTan[3], posTan[4]));
  }
}

fml::RefPtr<Path> PathMetric::extractPath(double start,
                                          double end,
                                          bool startWithMoveTo) {
  return _measure->getSegment(contourIndex, start, end, startWithMoveTo);
}

std::string PathMetric::toString() {
  return "PathMetric(length: " + std::to_string(length) +
         ", isClosed:" + std::to_string(isClosed) +
         ", contourIndex: " + std::to_string(contourIndex);
}

PathMetricIterator::PathMetricIterator(fml::RefPtr<_PathMeasure> pathMeasure)
    : _pathMeasure(pathMeasure), _index(0) {}

PathMetricIterator& PathMetricIterator::operator++() {
  ++_index;
  return *this;
}

bool PathMetricIterator::operator!=(const PathMetricIterator& other) const {
  return _index != other._index;
}

PathMetric& PathMetricIterator::operator*() {
  // 返回当前 PathMetric 元素
  return *_pathMetric;
}

PathMetric PathMetricIterator::getCurrent() {
  std::shared_ptr<PathMetric> currentMetric = _pathMetric;
  assert(currentMetric != nullptr);
  // if (currentMetric == std::nullopt) {
  // TODO: throw exception
  // throw RangeError(
  //   'PathMetricIterator is not pointing to a PathMetric. This can
  //   happen in two situations:\n'
  //   '- The iteration has not started yet. If so, call "moveNext" to
  //   start iteration.\n'
  //   '- The iterator ran out of elements. If so, check that "moveNext"
  //   returns true prior to calling "current".'
  // );
  // }
  return *currentMetric;
}

bool PathMetricIterator::moveNext() {
  if (_pathMetric && _pathMeasure->nextContour()) {
    _pathMetric = std::make_shared<PathMetric>(_pathMeasure);
    return true;
  }
  _pathMetric = nullptr;
  return false;
}

MaskFilter::MaskFilter(BlurStyle style, double sigma)
    : _style(style), _sigma(sigma) {}

ColorFilter::ColorFilter(Color color, BlendMode blendMode)
    : _color(color), _blendMode(blendMode), _matrix(std::nullopt) {}

ColorFilter::ColorFilter(std::optional<Color> color,
                         std::optional<BlendMode> blendMode,
                         std::optional<std::vector<double>> matrix,
                         int64_t type)
    : _color(color), _blendMode(blendMode), _matrix(matrix), _type(type) {}

ColorFilter ColorFilter::mode(Color color, BlendMode blendMode) {
  return ColorFilter(color, blendMode, std::nullopt, _kTypeMode);
}

ColorFilter ColorFilter::matrix(std::vector<double> matrix) {
  return ColorFilter(std::nullopt, std::nullopt, matrix, _kTypeMatrix);
}

ColorFilter ColorFilter::linearToSrgbGamma() {
  return ColorFilter(std::nullopt, std::nullopt, std::nullopt,
                     _kTypeLinearToSrgbGamma);
}

ColorFilter ColorFilter::srgbToLinearGamma() {
  return ColorFilter(std::nullopt, std::nullopt, std::nullopt,
                     _kTypeSrgbToLinearGamma);
}

fml::RefPtr<_ImageFilter> ColorFilter::_toNativeImageFilter() const {
  auto imageFilter = _ImageFilter::Create();
  fml::RefPtr<_ColorFilter> nativeFilter = _toNativeColorFilter();
  imageFilter->initColorFilter(nativeFilter.get());
  // _ImageFilter.fromColorFilter(this);
  return imageFilter;
}

fml::RefPtr<_ColorFilter> ColorFilter::_toNativeColorFilter() const {
  switch (_type) {
    case _kTypeMode: {
      if (_color == std::nullopt || _blendMode == std::nullopt) {
        return nullptr;
      }
      auto tempfilter = _ColorFilter::Create();
      tempfilter->initMode(_color.value().getValue(),
                           static_cast<int>(_blendMode.value()));
      return tempfilter;
    }
    case _kTypeMatrix: {
      if (_matrix.value().empty()) {
        return nullptr;
      }
      assert(_matrix.value().size() == 20 &&
             "Color Matrix must have 20 entries.");
      auto tempfilter = _ColorFilter::Create();
      tempfilter->initMatrix(_matrix.value());
      return tempfilter;
    }
    case _kTypeLinearToSrgbGamma: {
      auto tempfilter = _ColorFilter::Create();
      tempfilter->initLinearToSrgbGamma();
      return tempfilter;
    }
    case _kTypeSrgbToLinearGamma: {
      auto tempfilter = _ColorFilter::Create();
      tempfilter->initSrgbToLinearGamma();
      return tempfilter;
    }
    default: {
      // TODO: throw std::runtime_error("Unknown mode for ColorFilter.");
      return nullptr;
    }
  }
}

bool ColorFilter::operator==(const ColorFilter& other) const {
  return other._type == _type && other._matrix == _matrix &&
         other._color == _color && other._blendMode == _blendMode;
}

size_t ColorFilter::hashCode() const {
  size_t result = 0;
  if (_color.has_value()) {
    result ^= _color.value().hashCode();
  }
  if (_blendMode.has_value()) {
    result ^= std::hash<int>{}(static_cast<int>(_blendMode.value())) +
              0x9e3779b9 + (result << 6) + (result >> 2);
  }
  if (_matrix.has_value() && !_matrix.value().empty()) {
    for (auto value : _matrix.value()) {
      result ^= std::hash<double>{}(value) + 0x9e3779b9 + (result << 6) +
                (result >> 2);
    }
  }
  result ^=
      std::hash<int>{}(_type) + 0x9e3779b9 + (result << 6) + (result >> 2);
  return result;
}

std::string ColorFilter::getShortDescription() {
  switch (_type) {
    case _kTypeMode:
      return "ColorFilter.mode($_color, $_blendMode)";
    case _kTypeMatrix:
      return "ColorFilter.matrix($_matrix)";
    case _kTypeLinearToSrgbGamma:
      return "ColorFilter.linearToSrgbGamma()";
    case _kTypeSrgbToLinearGamma:
      return "ColorFilter.srgbToLinearGamma()";
    default:
      return "unknow ColorFilter";
  }
}

std::string ColorFilter::toString() {
  switch (_type) {
    case _kTypeMode:
      return "ColorFilter.mode(" + _color.value().toString() + ", " +
             blendModeToString(_blendMode.value()) + ")";
    case _kTypeMatrix:
      return "ColorFilter.matrix(" + doubleListToString(_matrix.value()) + ")";
    case _kTypeLinearToSrgbGamma:
      return "ColorFilter.linearToSrgbGamma()";
    case _kTypeSrgbToLinearGamma:
      return "ColorFilter.srgbToLinearGamma()";
    default:
      return "Unknown ColorFilter type. This is an error. If you're "
             "seeing "
             "this, please file an issue at "
             "https://github.com/flutter/flutter/issues/new.";
  }
}

std::string ColorFilter::doubleListToString(
    const std::optional<std::vector<double>>& matrix) {
  if (!matrix.has_value()) {
    return "nullopt";
  }

  std::stringstream ss;
  ss << "[";
  for (size_t i = 0; i < matrix->size(); ++i) {
    ss << matrix->at(i);
    if (i != matrix->size() - 1) {
      ss << ", ";
    }
  }
  ss << "]";
  return ss.str();
}

_MatrixImageFilter::_MatrixImageFilter(Float64List data,
                                       FilterQuality filterQuality)
    : data(data), filterQuality(filterQuality) {
  auto imageFilter = flutter::ImageFilter::Create();
  imageFilter->initMatrix(data, static_cast<int64_t>(filterQuality));
  nativeFilter = imageFilter;
}

fml::RefPtr<_ImageFilter> _MatrixImageFilter::_toNativeImageFilter() const {
  return nativeFilter;
}

std::string _MatrixImageFilter::getShortDescription() {
  return "matrix($data, $filterQuality)";
}

std::string _MatrixImageFilter::toString() {
  return "ImageFilter.matrix($data," + filterQualityToString(filterQuality) +
         ")";
}

bool _MatrixImageFilter::operator==(const _MatrixImageFilter& other) const {
  return other.filterQuality == filterQuality && other.data == data;
}

size_t _MatrixImageFilter::hashCode() const {
  std::size_t h1 = std::hash<int>{}(static_cast<int>(filterQuality));
  std::size_t h2 = 0;
  for (const auto& val : data) {
    h2 ^= std::hash<double>{}(val) + 0x9e3779b9 + (h2 << 6) + (h2 >> 2);
  }
  return h1 ^ (h2 + 0x9e3779b9 + (h1 << 3) + (h1 >> 3));
}

_GaussianBlurImageFilter::_GaussianBlurImageFilter(double sigmaX,
                                                   double sigmaY,
                                                   TileMode tileMode)
    : sigmaX(sigmaX), sigmaY(sigmaY), tileMode(tileMode) {
  auto imageFilter = flutter::ImageFilter::Create();
  imageFilter->initBlur(sigmaX, sigmaY, static_cast<int>(tileMode));
  nativeFilter = imageFilter;
}

fml::RefPtr<_ImageFilter> _GaussianBlurImageFilter::_toNativeImageFilter()
    const {
  return nativeFilter;
}

std::string _GaussianBlurImageFilter::getModeString(TileMode tileMode) {
  switch (tileMode) {
    case TileMode::CLAMP:
      return "clamp";
    case TileMode::MIRROR:
      return "mirror";
    case TileMode::REPEATED:
      return "repeated";
    case TileMode::DECAL:
      return "decal";
    default:
      return "unknown";
  }
}

std::string _GaussianBlurImageFilter::getShortDescription() {
  return "blur( " + std::to_string(sigmaX) + ", " + std::to_string(sigmaY) +
         ", " + getModeString(tileMode) + ")";
}

std::string _GaussianBlurImageFilter::toString() {
  return "blur" + std::to_string(sigmaX) + ", " + std::to_string(sigmaY) +
         ", " + getModeString(tileMode) + ")";
}

bool _GaussianBlurImageFilter::operator==(
    const _GaussianBlurImageFilter& other) const {
  return other.sigmaX == sigmaX && other.sigmaY == sigmaY &&
         other.tileMode == tileMode;
}

size_t _GaussianBlurImageFilter::hashCode() const {
  return std::hash<double>{}(sigmaX) ^ std::hash<double>{}(sigmaY);
}

_DilateImageFilter::_DilateImageFilter(double radiusX, double radiusY)
    : radiusX(radiusX), radiusY(radiusY) {
  auto imageFilter = flutter::ImageFilter::Create();
  imageFilter->initDilate(radiusX, radiusY);
  nativeFilter = imageFilter;
}

fml::RefPtr<_ImageFilter> _DilateImageFilter::_toNativeImageFilter() const {
  return nativeFilter;
}

std::string _DilateImageFilter::getShortDescription() {
  return "dilate( " + std::to_string(radiusX) + ", " + std::to_string(radiusY) +
         ")";
}

std::string _DilateImageFilter::toString() {
  return "ImageFilter.dilate(" + std::to_string(radiusX) + ", " +
         std::to_string(radiusY) + ")";
}

bool _DilateImageFilter::operator==(const _DilateImageFilter& other) const {
  return other.radiusX == radiusX && other.radiusY == radiusY;
}

size_t _DilateImageFilter::hashCode() const {
  return std::hash<double>{}(radiusX) ^ std::hash<double>{}(radiusY);
}

_ErodeImageFilter::_ErodeImageFilter(double radiusX, double radiusY)
    : radiusX(radiusX), radiusY(radiusY) {
  auto imageFilter = flutter::ImageFilter::Create();
  imageFilter->initErode(radiusX, radiusY);
  nativeFilter = imageFilter;
}

fml::RefPtr<_ImageFilter> _ErodeImageFilter::_toNativeImageFilter() const {
  return nativeFilter;
}

std::string _ErodeImageFilter::getShortDescription() {
  return "erode( " + std::to_string(radiusX) + ", " + std::to_string(radiusY) +
         ")";
}

std::string _ErodeImageFilter::toString() {
  return "ImageFilter.erode(" + std::to_string(radiusX) + ", " +
         std::to_string(radiusY) + ")";
}

bool _ErodeImageFilter::operator==(const _ErodeImageFilter& other) const {
  return other.radiusX == radiusX && other.radiusY == radiusY;
}

size_t _ErodeImageFilter::hashCode() const {
  return std::hash<double>{}(radiusX) ^ std::hash<double>{}(radiusY);
}

_ComposeImageFilter::_ComposeImageFilter(const ImageFilter& innerFilter,
                                         const ImageFilter& outerFilter)
    : innerFilter(innerFilter), outerFilter(outerFilter) {
  auto imageFilter = flutter::ImageFilter::Create();
  auto innerFilterNative = innerFilter._toNativeImageFilter().get();
  auto outerFilterNative = outerFilter._toNativeImageFilter().get();
  imageFilter->initComposeFilter(innerFilterNative, outerFilterNative);
  nativeFilter = imageFilter;
}

fml::RefPtr<_ImageFilter> _ComposeImageFilter::_toNativeImageFilter() const {
  return nativeFilter;
}

std::string _ComposeImageFilter::getShortDescription() {
  return innerFilter.toString() + "->" + outerFilter.toString() + ")";
}

std::string _ComposeImageFilter::toString() {
  return "ImageFilter.compose(source -> " + getShortDescription() +
         "-> result)";
}

bool _ComposeImageFilter::operator==(const _ComposeImageFilter& other) const {
  return other.innerFilter == innerFilter && other.outerFilter == outerFilter;
}

size_t _ComposeImageFilter::hashCode() const {
  size_t hashValue = 0;
  hashValue ^= innerFilter.hashCode();
  hashValue ^= outerFilter.hashCode();
  return hashValue;
}

std::vector<int32_t> _encodeColorList(const std::vector<Color>& colors) {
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
    result[xIndex] = static_cast<float>(point.dx());
    result[yIndex] = static_cast<float>(point.dy());
  }

  return result;
}

Float32List _encodeTwoPoints(const Offset& pointA, const Offset& pointB) {
  assert(_offsetIsValid(pointA));
  assert(_offsetIsValid(pointB));

  Float32List result(4);
  result[0] = static_cast<float>(pointA.dx());
  result[1] = static_cast<float>(pointA.dy());
  result[2] = static_cast<float>(pointB.dx());
  result[3] = static_cast<float>(pointB.dy());

  return result;
}

UIShadow::UIShadow(std::shared_ptr<Color> color,
                   Offset offset,
                   double blurRadius)
    : color(color), offset(offset), blurRadius(blurRadius) {
  assert(blurRadius >= 0.0);
}

double UIShadow::convertRadiusToSigma(double radius) {
  return radius > 0 ? radius * 0.57735 + 0.5 : 0;
}

double UIShadow::blurSigma() {
  return convertRadiusToSigma(blurRadius);
}

Paint UIShadow::toPaint() {
  Paint paint;
  paint.setColor(color);
  paint.setMaskFilter(MaskFilter::blur(BlurStyle::NORMAL, blurSigma()));
  return paint;
}

std::shared_ptr<UIShadow> UIShadow::scale(double factor) {
  return std::make_shared<UIShadow>(color, offset * factor,
                                    blurRadius * factor);
}

std::shared_ptr<UIShadow> UIShadow::lerp(const std::shared_ptr<UIShadow>& a,
                                         const std::shared_ptr<UIShadow>& b,
                                         double t) {
  if (b == nullptr) {
    if (a == nullptr) {
      return nullptr;
    } else {
      // Scale a by (1.0 - t)
      return std::make_shared<UIShadow>(
          a->color,
          Offset(a->offset.dx() * (1.0 - t), a->offset.dy() * (1.0 - t)),
          a->blurRadius * (1.0 - t));
    }
  } else {
    if (a == nullptr) {
      // Scale b by t
      return std::make_shared<UIShadow>(
          b->color, Offset(b->offset.dx() * t, b->offset.dy() * t),
          b->blurRadius * t);
    } else {
      // Interpolate between a and b
      return std::make_shared<UIShadow>(
          std::make_shared<Color>(
              Color::lerp(a->color.get(), b->color.get(), t).value()),
          Offset::lerp(&a->offset, &b->offset, t),
          _lerpDouble(a->blurRadius, b->blurRadius, t));
    }
  }
}

std::vector<std::shared_ptr<UIShadow>> UIShadow::lerpList(
    const std::vector<std::shared_ptr<UIShadow>>& a,
    const std::vector<std::shared_ptr<UIShadow>>& b,
    double t) {
  if (a.empty() && b.empty()) {
    return {};
  }

  std::vector<std::shared_ptr<UIShadow>> result;
  std::vector<std::shared_ptr<UIShadow>> aCopy =
      a.empty() ? std::vector<std::shared_ptr<UIShadow>>{} : a;
  std::vector<std::shared_ptr<UIShadow>> bCopy =
      b.empty() ? std::vector<std::shared_ptr<UIShadow>>{} : b;

  size_t commonLength = std::min(aCopy.size(), bCopy.size());

  for (size_t i = 0; i < commonLength; ++i) {
    result.push_back(UIShadow::lerp(aCopy[i], bCopy[i], t));
  }

  for (size_t i = commonLength; i < aCopy.size(); ++i) {
    result.push_back(aCopy[i]->scale(1.0 - t));
  }

  for (size_t i = commonLength; i < bCopy.size(); ++i) {
    result.push_back(bCopy[i]->scale(t));
  }

  return result;
}

bool UIShadow::operator==(const UIShadow& other) const {
  return color == other.color && offset == other.offset &&
         blurRadius == other.blurRadius;
}

size_t UIShadow::hashCode() {
  return color->hashCode() ^ offset.hashCode() ^
         std::hash<double>{}(blurRadius);
}

ByteData UIShadow::_encodeShadows(
    std::optional<std::vector<UIShadow>> shadows) {
  if (shadows == std::nullopt) {
    return ByteData(0);
  }

  auto shadowsVal = shadows.value();

  size_t byteCount = shadowsVal.size() * _kBytesPerShadow;
  ByteData shadowsData(byteCount);

  for (size_t shadowIndex = 0; shadowIndex < shadowsVal.size(); ++shadowIndex) {
    const UIShadow& shadow = shadowsVal[shadowIndex];
    size_t shadowOffset = shadowIndex * _kBytesPerShadow;

    shadowsData.setInt32(_kColorOffset + shadowOffset,
                         shadow.color->getValue() ^ UIShadow::_kColorDefault,
                         _kFakeHostEndian);

    shadowsData.setFloat32(_kXOffset + shadowOffset,
                           static_cast<float>(shadow.offset.dx()),
                           _kFakeHostEndian);

    shadowsData.setFloat32(_kYOffset + shadowOffset,
                           static_cast<float>(shadow.offset.dy()),
                           _kFakeHostEndian);

    // Set blur radius
    double blurSigma = UIShadow::convertRadiusToSigma(shadow.blurRadius);
    shadowsData.setFloat32(_kBlurOffset + shadowOffset,
                           static_cast<float>(blurSigma), _kFakeHostEndian);
  }

  return shadowsData;
}

std::string UIShadow::toString() const {
  return "TextShadow( " + color->toString() + ", " + offset.toString() + ", " +
         std::to_string(blurRadius) + " )";
}

PictureRasterizationException::PictureRasterizationException(
    const std::string& message,
    const std::optional<LifeStackTrace>& stack)
    : message_(message), stack_(stack) {
  constructMessage();
}

const char* PictureRasterizationException::what() const noexcept {
  return message_.c_str();
}

void PictureRasterizationException::constructMessage() {
  std::ostringstream buffer;
  std::vector<std::string> temp;
  auto tempStack = stack_;
  while (tempStack.has_value() && !tempStack.value().empty()) {
    temp.push_back(tempStack.value().top());
    tempStack.value().pop();
  }

  buffer << "Failed to rasterize a picture: " << message_;
  if (stack_.has_value()) {
    buffer << std::endl;
    buffer << "The callstack when the image was created was:" << std::endl;
    for (auto it = temp.rbegin(); it != temp.rend(); ++it) {
      buffer << *it << "\n";
    }
  }
  message_ = buffer.str();
}

fml::RefPtr<::flutter::CanvasGradient> UIGradient::linear(
    const Offset& from,
    const Offset& to,
    std::vector<Color> colors,
    std::optional<std::vector<float>> colorStops,
    TileMode tileMode,
    std::optional<std::vector<double>> matrix4) {
  assert(_offsetIsValid(from));
  assert(_offsetIsValid(to));
  assert(matrix4 == std::nullopt || _matrix4IsValid(matrix4.value()));
  _validateColorStops(colors, colorStops);
  std::vector<float> endPointsBuffer = _encodeTwoPoints(from, to);
  std::vector<int32_t> colorsBuffer = _encodeColorList(colors);
  std::vector<float> colorStopsBuffer =
      colorStops.has_value() ? colorStops.value() : std::vector<float>{};
  auto gradient = ::flutter::CanvasGradient::Create();
  gradient->initLinear(
      endPointsBuffer, colorsBuffer, colorStopsBuffer,
      static_cast<int>(tileMode),
      matrix4.has_value() ? matrix4.value() : std::vector<double>{});
  return gradient;
}

fml::RefPtr<::flutter::CanvasGradient> UIGradient::radial(
    const Offset& center,
    double radius,
    std::vector<Color> colors,
    std::optional<std::vector<float>> colorStops,
    TileMode tileMode,
    std::optional<std::vector<double>> matrix4,
    std::optional<Offset> focal,
    double focalRadius) {
  assert(_offsetIsValid(center));
  assert(matrix4 == std::nullopt || _matrix4IsValid(matrix4.value()));
  _validateColorStops(colors, colorStops);
  std::vector<int32_t> colorsBuffer = _encodeColorList(colors);
  std::optional<std::vector<float>> colorStopsBuffer = colorStops;
  if (focal == std::nullopt || (focal == center && focalRadius == 0.0)) {
    auto gradient = ::flutter::CanvasGradient::Create();
    gradient->initRadial(
        center.dx(), center.dy(), focalRadius, colorsBuffer,
        colorStopsBuffer.has_value() ? colorStopsBuffer.value()
                                     : std::vector<float>{},
        static_cast<int>(tileMode),
        matrix4.has_value() ? matrix4.value() : std::vector<double>{});
    return gradient;
  } else {
    assert(center != Offset::zero || focal.value() != Offset::zero);
    auto gradient = ::flutter::CanvasGradient::Create();
    gradient->initTwoPointConical(
        focal.value().dx(), focal.value().dy(), focalRadius, center.dx(),
        center.dy(), radius, colorsBuffer,
        colorStopsBuffer.has_value() ? colorStopsBuffer.value()
                                     : std::vector<float>{},
        static_cast<int>(tileMode),
        matrix4.has_value() ? matrix4.value() : std::vector<double>{});
    return gradient;
  }
}

fml::RefPtr<::flutter::CanvasGradient> UIGradient::sweep(
    const Offset& center,
    double radius,
    std::vector<Color> colors,
    std::optional<std::vector<float>> colorStops,
    TileMode tileMode,
    double startAngle,
    double endAngle,
    std::optional<std::vector<double>> matrix4) {
  assert(_offsetIsValid(center));
  assert(startAngle < endAngle);
  assert(matrix4 == std::nullopt || _matrix4IsValid(matrix4.value()));
  _validateColorStops(colors, colorStops);
  auto colorsBuffer = _encodeColorList(colors);
  auto colorStopsBuffer =
      colorStops == std::nullopt ? std::vector<float>{} : colorStops.value();
  auto gradient = ::flutter::CanvasGradient::Create();
  gradient->initSweep(
      center.dx(), center.dy(), colorsBuffer, colorStopsBuffer,
      static_cast<int>(tileMode), startAngle, endAngle,
      matrix4.has_value() ? matrix4.value() : std::vector<double>{});
  return gradient;
}

void UIGradient::_validateColorStops(
    std::vector<Color> colors,
    std::optional<std::vector<float>> colorStops) {
  if (colorStops == std::nullopt) {
    if (colors.size() != 2) {
      // throw std::invalid_argument(
      //     "'colors' must have length 2 if 'colorStops' is omitted.");
      return;
    }
  } else {
    if (colors.size() != colorStops.value().size()) {
      // throw std::invalid_argument(
      //     "'colors' and colorStops' arguments must have equal
      //     length.");
      return;
    }
  }
}

fml::RefPtr<::flutter::ImmutableBuffer> ImmutableBuffer::fromUint8List(
    const std::vector<uint8_t>& list) {
  FML_DLOG(WARNING) << "1111";
  auto instance = ::flutter::ImmutableBuffer::Create(list.size());
  // std::prmoise<fml::RefPtr<ImmutableBuffer>> promise;
  // promise.set_value(std::move(instance));
  // instance->init(list, []() {});
  FML_DLOG(WARNING) << "1111";
  return instance;
}

std::string ImmutableBuffer::urlEncode(const std::string& str) {
  std::ostringstream encodedStream;
  for (char c : str) {
    if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
      encodedStream << c;  // Safe characters
    } else {
      encodedStream << "%" << std::setw(2) << std::setfill('0') << std::hex
                    << (int)c;  // Encode others
    }
  }
  return encodedStream.str();
}

std::future<fml::RefPtr<::flutter::ImmutableBuffer>> ImmutableBuffer::fromAsset(
    const std::string& assetKey) {
  std::string encodedKey = ImmutableBuffer::urlEncode(assetKey);
  auto instance = ::flutter::ImmutableBuffer::Create(0);
  std::promise<fml::RefPtr<::flutter::ImmutableBuffer>> promise;
  std::future<fml::RefPtr<::flutter::ImmutableBuffer>> future =
      promise.get_future();
  instance->initFromAsset(encodedKey, [&instance, &promise](int length) {
    if (length == -1) {
      promise.set_exception(
          std::make_exception_ptr(std::runtime_error("Asset not found")));
    } else {
      instance->setLength(length);
      promise.set_value(instance);
    }
  });
  return future;
}

std::future<fml::RefPtr<::flutter::ImmutableBuffer>>
ImmutableBuffer::fromFilePath(const std::string& path) {
  auto instance = ::flutter::ImmutableBuffer::Create(0);
  std::promise<fml::RefPtr<::flutter::ImmutableBuffer>> promise;
  std::future<fml::RefPtr<::flutter::ImmutableBuffer>> future =
      promise.get_future();

  instance->initFromFile(path, [&instance, &promise](int length) {
    if (length == -1) {
      promise.set_exception(
          std::make_exception_ptr(std::runtime_error("Asset not found")));
    } else {
      instance->setLength(length);
      promise.set_value(instance);
    }
  });
  return future;
}

fml::RefPtr<::flutter::FragmentProgram> FragmentProgram::_fromAsset(
    const std::string& assetKey) {
  auto fragmentProgram = ::flutter::FragmentProgram::Create();
  std::string result = fragmentProgram->initFromAsset(assetKey);
  if (!result.empty()) {
    // TODO: Exception result;
    return nullptr;
  }
  return fragmentProgram;
}

std::string debugName;

std::future<fml::RefPtr<::flutter::FragmentProgram>> FragmentProgram::fromAsset(
    const std::string& assetKey) {
  std::string encodedKey = ImmutableBuffer::urlEncode(assetKey);
  auto it = _shaderRegistry.find(encodedKey);
  if (it != _shaderRegistry.end()) {
    return std::async(std::launch::deferred,
                      [program = it->second]() { return program; });
  }

  return std::async(std::launch::async, [encodedKey]() {
    auto program = FragmentProgram::_fromAsset(encodedKey);
    _shaderRegistry[encodedKey] = program;
    return program;
  });
}

std::unordered_map<std::string, fml::RefPtr<::flutter::FragmentProgram>>
    FragmentProgram::_shaderRegistry = {};

void FragmentProgram::_reinitializeShader(const std::string& assetKey) {
  auto program = _shaderRegistry[assetKey];
  if (!program) {
    return;
  }

  std::string result = program->initFromAsset(assetKey);
  if (!result.empty()) {
    // TODO: Exception result;
    return;
  }
}

fml::RefPtr<FragmentShader> FragmentProgram::fragmentShader() {
  return FragmentShader::Create(fml::Ref(this), _uniformFloatCount,
                                _samplerCount);
}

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

std::string blendModeToString(BlendMode mode) {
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

}  // namespace keels
