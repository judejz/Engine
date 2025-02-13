#ifndef COLOR_H
#define COLOR_H

#include <cstdint>
#include <cmath>
#include <functional>
#include <iostream>
#include <optional>

namespace keels {
class Color {
public:
    Color(uint32_t value) : value(value & 0xFFFFFFFF) {}
    Color() : value(0xFF000000) {}
    Color(int a, int r, int g, int b)
        : value(((a & 0xff) << 24) | ((r & 0xff) << 16) | ((g & 0xff) << 8) | (b & 0xff)) {}

    uint32_t getValue() const { return value; }

    static std::optional<Color> lerp(const Color* a, const Color* b, double t);
    static Color alphaBlend(Color foreground, Color background);

    static Color fromARGB(int a, int r, int g, int b);

    static Color fromRGBO(int r, int g, int b, double opacity);

    static Color fromHSV(double h, double s, double v);

    static Color fromAHSV(int a, double h, double s, double v);

    static Color fromHSL(double h, double s, double l);

    static Color fromAHSL(int a, double h, double s, double l);

    bool operator==(const Color& other) const;

    bool operator!=(const Color& other) const;

    int getAlpha() const { return (value >> 24) & 0xFF; }
    double getOpacity() const { return getAlpha() / 255.0; }
    int getRed() const { return (value >> 16) & 0xFF; }
    int getGreen() const { return (value >> 8) & 0xFF; }
    int getBlue() const { return value & 0xFF; }

    Color withAlpha(int a) const {
        return Color(a, getRed(), getGreen(), getBlue());
    }

    Color withOpacity(double opacity) const {
        return withAlpha(static_cast<int>(opacity * 255));
    }

    Color withRed(int r) const {
        return Color(getAlpha(), r, getGreen(), getBlue());
    }

    Color withGreen(int g) const {
        return Color(getAlpha(), getRed(), g, getBlue());
    }

    Color withBlue(int b) const {
        return Color(getAlpha(), getRed(), getGreen(), b);
    }

    double computeLuminance() const;

    std::string toString() const;

private:
    static double hue2rgb(double p, double q, double t);

    uint32_t value;
};
} // namespace keels

namespace std {
    template <>
    struct hash<keels::Color> {
        size_t operator()(const keels::Color& color) const {
            return std::hash<uint32_t>()(color.getValue());
        }
    };
}

#endif // COLOR_H