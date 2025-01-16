#include "colors.h"
namespace keels {
Color::Color(int red, int green, int blue, int alpha)
    : red(red), green(green), blue(blue), alpha(alpha) {}

bool Color::operator==(const Color& other) const {
    return red == other.red && green == other.green && blue == other.blue && alpha == other.alpha;
}

bool Color::operator!=(const Color& other) const {
    return !(*this == other);
}

Color Color::lerp(const Color& a, const Color& b, double t) {
    int red = static_cast<int>(a.red + t * (b.red - a.red));
    int green = static_cast<int>(a.green + t * (b.green - a.green));
    int blue = static_cast<int>(a.blue + t * (b.blue - a.blue));
    int alpha = static_cast<int>(a.alpha + t * (b.alpha - a.alpha));
    return Color(red, green, blue, alpha);
}

std::ostream& operator<<(std::ostream& os, const Color& color) {
    os << "Color(" << color.red << ", " << color.green << ", " << color.blue << ", " << color.alpha << ")";
    return os;
}

HSVColor::HSVColor(double alpha, double hue, double saturation, double value)
    : alpha(alpha), hue(hue), saturation(saturation), value(value), color(0, 0, 0, static_cast<int>(alpha * 255)) {
    assert(alpha >= 0.0 && alpha <= 1.0);
    assert(hue >= 0.0 && hue <= 360.0);
    assert(saturation >= 0.0 && saturation <= 1.0);
    assert(value >= 0.0 && value <= 1.0);
    updateRGB();
}

HSVColor HSVColor::withAlpha(double alpha) const {
    return HSVColor(alpha, hue, saturation, value);
}

HSVColor HSVColor::withHue(double hue) const {
    return HSVColor(this->alpha, hue, saturation, value);
}

HSVColor HSVColor::withSaturation(double saturation) const {
    return HSVColor(this->alpha, hue, saturation, value);
}

HSVColor HSVColor::withValue(double value) const {
    return HSVColor(this->alpha, hue, saturation, value);
}

void HSVColor::updateRGB() {
    double chroma = saturation * value;
    double secondary = chroma * (1.0 - std::abs(std::fmod(hue / 60.0, 2.0) - 1.0));
    double match = value - chroma;

    if (hue < 60.0) {
        color.red = static_cast<int>((chroma + match) * 255);
        color.green = static_cast<int>((secondary + match) * 255);
        color.blue = static_cast<int>(match * 255);
    } else if (hue < 120.0) {
        color.red = static_cast<int>((secondary + match) * 255);
        color.green = static_cast<int>((chroma + match) * 255);
        color.blue = static_cast<int>(match * 255);
    } else if (hue < 180.0) {
        color.red = static_cast<int>(match * 255);
        color.green = static_cast<int>((chroma + match) * 255);
        color.blue = static_cast<int>((secondary + match) * 255);
    } else if (hue < 240.0) {
        color.red = static_cast<int>(match * 255);
        color.green = static_cast<int>((secondary + match) * 255);
        color.blue = static_cast<int>((chroma + match) * 255);
    } else if (hue < 300.0) {
        color.red = static_cast<int>((secondary + match) * 255);
        color.green = static_cast<int>(match * 255);
        color.blue = static_cast<int>((chroma + match) * 255);
    } else {
        color.red = static_cast<int>((chroma + match) * 255);
        color.green = static_cast<int>(match * 255);
        color.blue = static_cast<int>((secondary + match) * 255);
    }
}

HSVColor HSVColor::lerp(const HSVColor& a, const HSVColor& b, double t) {
    double alpha = std::clamp(a.alpha + t * (b.alpha - a.alpha), 0.0, 1.0);
    double hue = std::fmod(a.hue + t * (b.hue - a.hue), 360.0);
    double saturation = std::clamp(a.saturation + t * (b.saturation - a.saturation), 0.0, 1.0);
    double value = std::clamp(a.value + t * (b.value - a.value), 0.0, 1.0);
    return HSVColor(alpha, hue, saturation, value);
}

bool HSVColor::operator==(const HSVColor& other) const {
    return alpha == other.alpha && hue == other.hue && saturation == other.saturation && value == other.value;
}

bool HSVColor::operator!=(const HSVColor& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const HSVColor& color) {
    os << "HSVColor(" << color.alpha << ", " << color.hue << ", " << color.saturation << ", " << color.value << ")";
    return os;
}

template <typename T>
ColorSwatch<T>::ColorSwatch(const Color& primary, const std::map<T, Color>& swatch)
    : primary(primary), swatch(swatch) {}

template <typename T>
Color ColorSwatch<T>::operator[](const T& index) const {
    auto it = swatch.find(index);
    if (it != swatch.end()) {
        return it->second;
    }
    return Color(0, 0, 0, 0); // Return black if index is not found
}

template <typename T>
bool ColorSwatch<T>::operator==(const ColorSwatch& other) const {
    return primary == other.primary && swatch == other.swatch;
}

template <typename T>
bool ColorSwatch<T>::operator!=(const ColorSwatch& other) const {
    return !(*this == other);
}

template <typename T>
std::ostream& operator<<(std::ostream& os, const ColorSwatch<T>& swatch) {
    os << "ColorSwatch(primary value: " << swatch.primary << ")";
    return os;
}
} // namespace keels