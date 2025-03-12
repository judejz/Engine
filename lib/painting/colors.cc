#include "colors.h"
namespace keels {

double dartFmod(double a, double b) {
    double result = std::fmod(a, b);
    if (result < 0 && b > 0) {
        result += b;
    } else if (result > 0 && b < 0){
         result += b;
    }
    return result;
}   

// Helper function to calculate hue
double _getHue(double red, double green, double blue, double max, double delta) {
    double hue = 0.0;
    if (max == 0.0) {
        hue = 0.0;
    } else if (max == red) {
        hue = 60.0 * dartFmod(((green - blue) / delta), 6.0);
    } else if (max == green) {
        hue = 60.0 * (((blue - red) / delta) + 2.0);
    } else if (max == blue) {
        hue = 60.0 * (((red - green) / delta) + 4.0);
    }
    hue = std::isnan(hue) ? 0.0 : hue;
    return dartFmod(hue, 360.0);
}

// Helper function to create a Color from hue
Color _colorFromHue(double alpha, double hue, double chroma, double secondary, double match) {
    double red = 0.0, green = 0.0, blue = 0.0;

    if (hue < 60.0) {
        red = chroma;
        green = secondary;
        blue = 0.0;
    } else if (hue < 120.0) {
        red = secondary;
        green = chroma;
        blue = 0.0;
    } else if (hue < 180.0) {
        red = 0.0;
        green = chroma;
        blue = secondary;
    } else if (hue < 240.0) {
        red = 0.0;
        green = secondary;
        blue = chroma;
    } else if (hue < 300.0) {
        red = secondary;
        green = 0.0;
        blue = chroma;
    } else {
        red = chroma;
        green = 0.0;
        blue = secondary;
    }

    return Color(
        std::round(alpha * 255),
        std::round((red + match) * 255),
        std::round((green + match) * 255),
        std::round((blue + match) * 255)
    );
}

// HSVColor implementation
HSVColor HSVColor::fromColor(const Color& color) {
    double red = color.getRed() / 255.0;
    double green = color.getGreen() / 255.0;
    double blue = color.getBlue() / 255.0;

    double max = std::max(red, std::max(green, blue));
    double min = std::min(red, std::min(green, blue));
    double delta = max - min;

    double alpha = color.getAlpha() / 255.0;
    double hue = _getHue(red, green, blue, max, delta);
    double saturation = max == 0.0 ? 0.0 : delta / max;

    return HSVColor(alpha, hue, saturation, max);
}

Color HSVColor::toColor() const {
    double chroma = saturation * value;
    double secondary = chroma * (1.0 - std::abs(dartFmod((hue / 60.0), 2.0) - 1.0));
    double match = value - chroma;

    return _colorFromHue(alpha, hue, chroma, secondary, match);
}

std::optional<HSVColor> HSVColor::lerp(const HSVColor* a, const HSVColor* b, double t) {
    if (a == b) {
        return a ? std::make_optional(*a) : std::nullopt;
    }
    if (!a) {
        return b->withAlpha(b->alpha * t);
    }
    if (!b) {
        return a->withAlpha(a->alpha * (1.0 - t));
    }

    double newAlpha = std::clamp(a->alpha + (b->alpha - a->alpha) * t, 0.0, 1.0);
    double newHue = dartFmod(a->hue + (b->hue - a->hue) * t, 360.0);
    double newSaturation = std::clamp(a->saturation + (b->saturation - a->saturation) * t, 0.0, 1.0);
    double newValue = std::clamp(a->value + (b->value - a->value) * t, 0.0, 1.0);

    return HSVColor(newAlpha, newHue, newSaturation, newValue);
}

bool HSVColor::operator==(const HSVColor& other) const {
    return alpha == other.alpha &&
           hue == other.hue &&
           saturation == other.saturation &&
           value == other.value;
}

// HSLColor implementation
HSLColor HSLColor::fromColor(const Color& color) {
    double red = color.getRed() / 255.0;
    double green = color.getGreen() / 255.0;
    double blue = color.getBlue() / 255.0;

    double max = std::max(red, std::max(green, blue));
    double min = std::min(red, std::min(green, blue));
    double delta = max - min;

    double alpha = color.getAlpha() / 255.0;
    // precision may be lost when converting from int to double
    double hue = std::round(_getHue(red, green, blue, max, delta));
    double lightness = (max + min) / 2.0;
    double saturation = lightness == 1.0 ? 0.0 : clampDouble(delta / (1.0 - std::abs(2.0 * lightness - 1.0)), 0.0, 1.0);

    return HSLColor(alpha, hue, saturation, lightness);
}

Color HSLColor::toColor() const {
    double chroma = (1.0 - std::abs(2.0 * lightness - 1.0)) * saturation;
    double secondary = chroma * (1.0 - std::abs(dartFmod((hue / 60.0), 2.0) - 1.0));
    double match = lightness - chroma / 2.0;

    return _colorFromHue(alpha, hue, chroma, secondary, match);
}

std::optional<HSLColor> HSLColor::lerp(const HSLColor* a, const HSLColor* b, double t) {
    if (a == b) {
        return a ? std::make_optional(*a) : std::nullopt;
    }
    if (!a) {
        return b->withAlpha(b->alpha * t);
    }
    if (!b) {
        return a->withAlpha(a->alpha * (1.0 - t));
    }

    double newAlpha = std::clamp(a->alpha + (b->alpha - a->alpha) * t, 0.0, 1.0);
    double newHue = dartFmod(a->hue + (b->hue - a->hue) * t, 360.0);
    double newSaturation = std::clamp(a->saturation + (b->saturation - a->saturation) * t, 0.0, 1.0);
    double newLightness = std::clamp(a->lightness + (b->lightness - a->lightness) * t, 0.0, 1.0);

    return HSLColor(newAlpha, newHue, newSaturation, newLightness);
}

bool HSLColor::operator==(const HSLColor& other) const {
    return alpha == other.alpha &&
           hue == other.hue &&
           saturation == other.saturation &&
           lightness == other.lightness;
}

ColorProperty::ColorProperty(const std::string& name,
                             const Color& value,
                             bool showName,
                             std::optional<Color> defaultValue,
                             DiagnosticsTreeStyle style,
                             DiagnosticLevel level)
    : DiagnosticsProperty<Color>(name,
                                 std::move(value),
                                 std::nullopt,
                                 std::nullopt,
                                 std::nullopt,
                                 showName,
                                 true,
                                 std::move(defaultValue),
                                 std::nullopt,
                                 false,
                                 std::nullopt,
                                 false,
                                 true,
                                 true,
                                 style,
                                 level) {}

std::map<std::string, std::optional<std::any>> ColorProperty::toJsonMap(
    const std::shared_ptr<DiagnosticsSerializationDelegate>& delegate) {
  auto json = DiagnosticsProperty<Color>::toJsonMap(delegate);
  if (getValue().has_value()){
    std::map<std::string, int64_t> valueProperties = {
        {"red", static_cast<int64_t>(value.getRed())},
        {"green", static_cast<int64_t>(value.getGreen())},
        {"blue", static_cast<int64_t>(value.getBlue())},
        {"alpha", static_cast<int64_t>(value.getAlpha())}};
    json["valueProperties"] = valueProperties;
  } else {
    json["valueProperties"] = std::nullopt;
  }
  return json;
}

} // namespace keels
