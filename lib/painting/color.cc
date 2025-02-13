#include "color.h"
#include <iostream>
#include <cmath>
#include <algorithm>
#include <cassert>
#include <iomanip>
#include <sstream>

namespace keels {
static int _clampInt(int value, int min, int max) {
    return std::clamp(value, min, max);
}
static double _lerpInt(int a, int b, double t) {
    return a * (1.0 - t) + b * t;
}

static Color _scaleAlpha(const Color& color, double factor) {
    return color.withAlpha(_clampInt(static_cast<int>(std::round(color.getAlpha() * factor)), 0, 255));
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
            return std::optional<Color>(std::in_place,
                static_cast<uint8_t>(_clampInt(static_cast<int>(std::round(_lerpInt(a->getAlpha(), b->getAlpha(), t))), 0, 255)),
                static_cast<uint8_t>(_clampInt(static_cast<int>(std::round(_lerpInt(a->getRed(), b->getRed(), t))), 0, 255)),
                static_cast<uint8_t>(_clampInt(static_cast<int>(std::round(_lerpInt(a->getGreen(), b->getGreen(), t))), 0, 255)),
                static_cast<uint8_t>(_clampInt(static_cast<int>(std::round(_lerpInt(a->getBlue(), b->getBlue(), t))), 0, 255))
            );
        }
    }
}

Color Color::alphaBlend(Color foreground, Color background) {
    int alpha = foreground.getAlpha();
    if (alpha == 0x00) { // Foreground completely transparent.
        return background;
    }
    int invAlpha = 0xff - alpha;
    int backAlpha = background.getAlpha();
    if (backAlpha == 0xff) { // Opaque background case
        return Color(
            0xff,
            (alpha * foreground.getRed() + invAlpha * background.getRed()) / 0xff,
            (alpha * foreground.getGreen() + invAlpha * background.getGreen()) / 0xff,
            (alpha * foreground.getBlue() + invAlpha * background.getBlue()) / 0xff
        );
    } else { // General case
        backAlpha = (backAlpha * invAlpha) / 0xff;
        int outAlpha = alpha + backAlpha;
        assert(outAlpha != 0x00);
        return Color(
            outAlpha,
            (foreground.getRed() * alpha + background.getRed() * backAlpha) / outAlpha,
            (foreground.getGreen() * alpha + background.getGreen() * backAlpha) / outAlpha,
            (foreground.getBlue() * alpha + background.getBlue() * backAlpha) / outAlpha
        );
    }
}

Color Color::fromARGB(int a, int r, int g, int b) {
    return Color((a << 24) | (r << 16) | (g << 8) | b);
}

Color Color::fromRGBO(int r, int g, int b, double opacity) {
    int a = static_cast<int>(opacity * 255);
    return fromARGB(a, r, g, b);
}

Color Color::fromHSV(double h, double s, double v) {
    int i = static_cast<int>(h * 6);
    double f = h * 6 - i;
    double p = v * (1 - s);
    double q = v * (1 - f * s);
    double t = v * (1 - (1 - f) * s);

    switch (i % 6) {
        case 0: return fromRGBO(static_cast<int>(v * 255), static_cast<int>(t * 255), static_cast<int>(p * 255), 1.0);
        case 1: return fromRGBO(static_cast<int>(q * 255), static_cast<int>(v * 255), static_cast<int>(p * 255), 1.0);
        case 2: return fromRGBO(static_cast<int>(p * 255), static_cast<int>(v * 255), static_cast<int>(t * 255), 1.0);
        case 3: return fromRGBO(static_cast<int>(p * 255), static_cast<int>(q * 255), static_cast<int>(v * 255), 1.0);
        case 4: return fromRGBO(static_cast<int>(t * 255), static_cast<int>(p * 255), static_cast<int>(v * 255), 1.0);
        case 5: return fromRGBO(static_cast<int>(v * 255), static_cast<int>(p * 255), static_cast<int>(q * 255), 1.0);
        default: return fromRGBO(0, 0, 0, 1.0);
    }
}

Color Color::fromAHSV(int a, double h, double s, double v) {
    Color rgb = fromHSV(h, s, v);
    return fromARGB(a, rgb.getValue() >> 16 & 0xFF, rgb.getValue() >> 8 & 0xFF, rgb.getValue() & 0xFF);
}

Color Color::fromHSL(double h, double s, double l) {
    double r, g, b;

    if (s == 0) {
        r = g = b = l; // achromatic
    } else {
        double q = l < 0.5 ? l * (1 + s) : l + s - l * s;
        double p = 2 * l - q;
        r = hue2rgb(p, q, h + 1.0 / 3.0);
        g = hue2rgb(p, q, h);
        b = hue2rgb(p, q, h - 1.0 / 3.0);
    }

    return fromRGBO(static_cast<int>(r * 255), static_cast<int>(g * 255), static_cast<int>(b * 255), 1.0);
}

Color Color::fromAHSL(int a, double h, double s, double l) {
    Color rgb = fromHSL(h, s, l);
    return fromARGB(a, rgb.getValue() >> 16 & 0xFF, rgb.getValue() >> 8 & 0xFF, rgb.getValue() & 0xFF);
}

double Color::hue2rgb(double p, double q, double t) {
    if (t < 0) t += 1;
    if (t > 1) t -= 1;
    if (t < 1.0 / 6.0) return p + (q - p) * 6 * t;
    if (t < 1.0 / 2.0) return q;
    if (t < 2.0 / 3.0) return p + (q - p) * (2.0 / 3.0 - t) * 6;
    return p;
}

bool Color::operator==(const Color& other) const {
    return value == other.value;
}

bool Color::operator!=(const Color& other) const {
    return value != other.value;
}

double Color::computeLuminance() const {
    auto linearizeColorComponent = [](double component) {
        if (component <= 0.03928) {
            return component / 12.92;
        }
        return std::pow((component + 0.055) / 1.055, 2.4);
    };

    double R = linearizeColorComponent(getRed() / 255.0);
    double G = linearizeColorComponent(getGreen() / 255.0);
    double B = linearizeColorComponent(getBlue() / 255.0);

    return 0.2126 * R + 0.7152 * G + 0.0722 * B;
}

std::string Color::toString() const {
    std::stringstream stream;
    stream << "Color(0x" << std::hex << std::setw(8) << std::setfill('0') << getValue() << ")";
    return stream.str();
}

} // namespace keels