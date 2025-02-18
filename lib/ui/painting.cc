
#include "painting.h"
namespace keels {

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

bool _radiusIsValid(const keels::Radius& radius) {
  assert(!radius.hasNaN() && "Radius argument contained a NaN value.");
  return true;
}

Color _scaleAlpha(const Color& a, double factor) {
  auto new_alpha =
      _clampInt(static_cast<int64_t>(a.getAlpha() * factor + 0.5), 0, 255);
  return a.withAlpha(new_alpha);
}

Color Color::fromARGB(int64_t a, int64_t r, int64_t g, int64_t b) {
  return Color((a << 24) | (r << 16) | (g << 8) | b);
}

Color Color::fromRGBO(int64_t r, int64_t g, int64_t b, double opacity) {
  int64_t a = static_cast<int64_t>(opacity * 255);
  return fromARGB(a, r, g, b);
}

Color Color::fromHSV(double h, double s, double v) {
  int64_t i = static_cast<int64_t>(h * 6);
  double f = h * 6 - i;
  double p = v * (1 - s);
  double q = v * (1 - f * s);
  double t = v * (1 - (1 - f) * s);
  switch (i % 6) {
    case 0:
      return fromRGBO(static_cast<int64_t>(v * 255),
                      static_cast<int64_t>(t * 255),
                      static_cast<int64_t>(p * 255), 1.0);
    case 1:
      return fromRGBO(static_cast<int64_t>(q * 255),
                      static_cast<int64_t>(v * 255),
                      static_cast<int64_t>(p * 255), 1.0);
    case 2:
      return fromRGBO(static_cast<int64_t>(p * 255),
                      static_cast<int64_t>(v * 255),
                      static_cast<int64_t>(t * 255), 1.0);
    case 3:
      return fromRGBO(static_cast<int64_t>(p * 255),
                      static_cast<int64_t>(q * 255),
                      static_cast<int64_t>(v * 255), 1.0);
    case 4:
      return fromRGBO(static_cast<int64_t>(t * 255),
                      static_cast<int64_t>(p * 255),
                      static_cast<int64_t>(v * 255), 1.0);
    case 5:
      return fromRGBO(static_cast<int64_t>(v * 255),
                      static_cast<int64_t>(p * 255),
                      static_cast<int64_t>(q * 255), 1.0);
    default:
      return fromRGBO(0, 0, 0, 1.0);
  }
}

Color Color::fromAHSV(int64_t a, double h, double s, double v) {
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
  return fromRGBO(static_cast<int64_t>(r * 255), static_cast<int64_t>(g * 255),
                  static_cast<int64_t>(b * 255), 1.0);
}

Color Color::fromAHSL(int64_t a, double h, double s, double l) {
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

Color Color::withAlpha(int64_t a) const {
  return Color(a, getRed(), getGreen(), getBlue());
}

Color Color::withOpacity(double opacity) const {
  assert(opacity >= 0.0 && opacity <= 1.0);
  return withAlpha(static_cast<int64_t>(255.0 * opacity));
}
Color Color::withRed(int64_t r) const {
  return Color(getAlpha(), r, getGreen(), getBlue());
}

Color Color::withGreen(int64_t g) const {
  return Color(getAlpha(), getRed(), g, getBlue());
}

Color Color::withBlue(int64_t b) const {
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

int64_t Color::getAlphaFromOpacity(double opacity) {
  return static_cast<int64_t>(clampDouble(opacity, 0.0, 1.0) * 255);
}
int64_t Color::hashCode() const {
  return std::hash<int64_t>()(value);
}
std::string Color::toString() const {
  std::ostringstream oss;
  oss << "Color(0x" << std::setw(8) << std::setfill('0') << std::hex << value
      << ")";
  return oss.str();
}

std::vector<std::optional<std::any>> Paint::_ensureObjectsInitialized() {
  if (_objects.empty()) {
    _objects =
        std::vector<std::optional<std::any>>(_kObjectCount, std::nullopt);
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

Color Paint::getColor() const {
  int64_t encoded = _data.getInt32(_kColorOffset, _kFakeHostEndian);
  return Color(encoded ^ _kColorDefault);
}

void Paint::setColor(const Color& value) {
  int64_t encoded = value.getValue() ^ _kColorDefault;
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
      _data.getFloat32(_kStrokeWidthOffset, Endianness::little));
}

void Paint::setStrokeWidth(double value) {
  _data.setFloat32(_kStrokeWidthOffset, static_cast<float>(value),
                   Endianness::little);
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
                   static_cast<int64_t>(value.value().style()),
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

std::optional<_Shader> Paint::getShader() const {
  if (_objects.size() > _kShaderIndex && _objects[_kShaderIndex]) {
    // try {
    _Shader shader = std::any_cast<_Shader>(_objects[_kShaderIndex].value());
    return shader;
    // }
    // catch (const std::bad_any_cast& e) {
    //   throw std::runtime_error("Object at _kShaderIndex is not a Shader");
    // }
  }
  return std::nullopt;
}

void Paint::setShader(std::optional<_Shader*> value) {
  // Assertion for disposed shader
  assert([&]() {
    if (value && value.value()->getDebugDisposed()) {
      return false;
      // throw std::runtime_error("Attempted to set a disposed shader.");
    }
    return true;
  }());

  assert([&]() {
    if (auto fragShader = static_cast<_FragmentShader*>(value.value())) {
      if (!fragShader->_validateSamplers()) {
        return false;
        // throw std::runtime_error("Invalid FragmentShader: missing
        // sampler");
      }
    }

    return true;
  }());
  _ensureObjectsInitialized()[_kShaderIndex] = value;
}

std::optional<AColorFilter> Paint::getColorFilter() const {
  if (_objects.size() > _kColorFilterIndex) {
    if (auto nativeFilter = std::any_cast<std::optional<_ColorFilter>>(
            &_objects[_kColorFilterIndex])) {
      return nativeFilter.value().getCreator();
    }
  }
  return std::nullopt;  // If there is no valid filter
}

void Paint::setColorFilter(std::optional<AColorFilter> value) {
  // Setter: Convert ColorFilter to _ColorFilter and update
  // _objects[_kColorFilterIndex]
  std::optional<_ColorFilter*> nativeFilter =
      value.has_value() ? value.value()._toNativeColorFilter() : std::nullopt;

  if (!nativeFilter) {
    if (!_objects.empty()) {
      _objects[_kColorFilterIndex] = std::nullopt;
    }
  } else {
    _ensureObjectsInitialized();
    _objects[_kColorFilterIndex] = nativeFilter;
  }
}

std::optional<AImageFilter> Paint::getImageFilter() const {
  if (_objects.size() > _kImageFilterIndex) {
    if (auto nativeFilter = std::any_cast<std::optional<_ImageFilter>>(
            &_objects[_kImageFilterIndex])) {
      return nativeFilter.value().getCreator();
    }
  }
  return std::nullopt;
}

void Paint::setImageFilter(std::optional<AImageFilter> value) {
  if (!value.has_value()) {
    if (_objects.size() > _kImageFilterIndex) {
      _objects[_kImageFilterIndex] = std::nullopt;
    }
  } else {
    _ensureObjectsInitialized();
    if (_objects.size() > _kImageFilterIndex) {
      if (auto existingFilter = std::any_cast<std::optional<_ImageFilter>>(
              &_objects[_kImageFilterIndex])) {
        if (existingFilter && existingFilter.has_value() &&
            existingFilter.value().getCreator() != (value.value())) {
          _objects[_kImageFilterIndex] = value.value()._toNativeImageFilter();
        }
      } else {
        _objects[_kImageFilterIndex] = value.value()._toNativeImageFilter();
      }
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
  if (getStyle() == PaintingStyle::stroke) {
    oss << "stroke";
    if (getStrokeWidth() != 0.0) {
      oss << " " << std::to_string(getStrokeWidth());
    } else {
      oss << " hairline";
    }
    if (getStrokeCap() != StrokeCap::butt) {
      oss << " " << getStrokeCapString(getStrokeCap());
    }
    if (getStrokeJoin() == StrokeJoin::miter) {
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
  if (getColor() != Color(_kColorDefault)) {
    oss << semicolon << getColor().toString();
    semicolon = "; ";
  }

  // Handle blendMode
  if (static_cast<int64_t>(getBlendMode()) != _kBlendModeDefault) {
    oss << semicolon << getBlendModeString(getBlendMode());
    semicolon = "; ";
  }
  if (getColorFilter().has_value()) {
    oss << semicolon << "colorFilter: " << getColorFilter().value().toString();
    semicolon = "; ";
  }
  if (getMaskFilter().has_value()) {
    oss << semicolon << "maskFilter: " << getMaskFilter().value().toString();
    semicolon = "; ";
  }
  if (getFilterQuality() != FilterQuality::none) {
    oss << semicolon
        << "filterQuality: " << getFilterQualityString(getFilterQuality());
    semicolon = "; ";
  }
  if (getShader().has_value()) {
    oss << semicolon << "shader: " << getShader().value().toString();
    semicolon = "; ";
  }
  if (getImageFilter().has_value()) {
    oss << semicolon << "imageFilter: " << getImageFilter().value().toString();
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
    case StrokeCap::butt:
      return "butt";
    case StrokeCap::round:
      return "round";
    case StrokeCap::square:
      return "square";
    default:
      return "";
  }
}

std::string Paint::getStrokeJoinString(StrokeJoin join) const {
  switch (join) {
    case StrokeJoin::miter:
      return "miter";
    case StrokeJoin::round:
      return "round";
    case StrokeJoin::bevel:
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
    CASE_BLEND_MODE(clear)
    CASE_BLEND_MODE(dst)
    CASE_BLEND_MODE(srcOver)
    CASE_BLEND_MODE(dstOver)
    CASE_BLEND_MODE(srcIn)
    CASE_BLEND_MODE(dstIn)
    CASE_BLEND_MODE(srcOut)
    CASE_BLEND_MODE(dstOut)
    CASE_BLEND_MODE(srcATop)
    CASE_BLEND_MODE(dstATop)
    CASE_BLEND_MODE(xor_)
    CASE_BLEND_MODE(plus)
    CASE_BLEND_MODE(modulate)
    CASE_BLEND_MODE(screen)
    CASE_BLEND_MODE(overlay)
    CASE_BLEND_MODE(darken)
    CASE_BLEND_MODE(lighten)
    CASE_BLEND_MODE(colorDodge)
    CASE_BLEND_MODE(colorBurn)
    CASE_BLEND_MODE(hardLight)
    CASE_BLEND_MODE(softLight)
    CASE_BLEND_MODE(difference)
    CASE_BLEND_MODE(exclusion)
    CASE_BLEND_MODE(multiply)
    CASE_BLEND_MODE(hue)
    CASE_BLEND_MODE(saturation)
    CASE_BLEND_MODE(color)
    CASE_BLEND_MODE(luminosity)
    default:
      return "unknown";
  }
}

std::string Paint::getFilterQualityString(FilterQuality quality) const {
  switch (quality) {
    case FilterQuality::none:
      return "none";
    case FilterQuality::low:
      return "low";
    case FilterQuality::medium:
      return "medium";
    case FilterQuality::high:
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
    case BlurStyle::normal:
      return "normal";
    case BlurStyle::solid:
      return "solid";
    case BlurStyle::outer:
      return "outer";
    case BlurStyle::inner:
      return "inner";
    default:
      return "unknown";
  }
}

void Image::dispose() {
  if (_disposed) {
    return;
  }
  if (onDispose) {
    onDispose(*this);
  }
  _disposed = true;
  auto it =
      std::find(_image->handles().begin(), _image->handles().end(), this);
  assert(it != _image->handles().end());
  _image->handles().erase(it);

  if (_image->handles().empty()) {
    _image->dispose();
  }
}

bool Image::debugDisposed() const {
  assert(!_disposed);
  return _disposed;
}

std::future<ByteData> Image::toByteData(
  ImageByteFormat format = ImageByteFormat::RAW_RGBA) const {
assert(!_disposed && !_image->getDisposed());
return _image->toByteData(format);
}

ColorSpace Image::getColorSpace() const {
  int64_t colorSpaceValue = _image->colorSpace();
  return static_cast<ColorSpace>(colorSpaceValue);
}

std::optional<std::vector<std::shared_ptr<StackTrace>>>
Image::debugGetOpenHandleStackTraces() const {
  std::vector<std::shared_ptr<StackTrace>> stacks;
  for (const auto& handle : _image->handles()) {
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
  assert(!_image->getDisposed());
  return std::make_shared<Image>(_image, width, height);
}

bool Image::isCloneOf(const std::shared_ptr<Image>& other) const {
  return other->_image == _image;
}

std::string Image::toString() const {
  if (_image) {
    _image->toString();
  }
}

Image _wrapImage(_Image image) {
  return Image(image, image.width(), image.height());
}


>>>>>>> 113e7074d8 (ui/painting.dart 2 cpp)
}  // namespace keels
