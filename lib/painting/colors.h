#ifndef COLORS_H
#define COLORS_H

#include <iostream>
#include <map>
#include <cmath>
#include <cassert>
#include <algorithm>
namespace keels {
class Color {
public:
    int red;
    int green;
    int blue;
    int alpha;

    Color(int red, int green, int blue, int alpha);
    static Color lerp(const Color& a, const Color& b, double t);
    bool operator==(const Color& other) const;
    bool operator!=(const Color& other) const;
    friend std::ostream& operator<<(std::ostream& os, const Color& color);
};

class HSVColor {
public:
    double alpha;
    double hue;
    double saturation;
    double value;
    Color color;

    HSVColor(double alpha, double hue, double saturation, double value);

    HSVColor withAlpha(double alpha) const;
    HSVColor withHue(double hue) const;
    HSVColor withSaturation(double saturation) const;
    HSVColor withValue(double value) const;

    void updateRGB();

    static HSVColor lerp(const HSVColor& a, const HSVColor& b, double t);

    bool operator==(const HSVColor& other) const;
    bool operator!=(const HSVColor& other) const;

    friend std::ostream& operator<<(std::ostream& os, const HSVColor& color);
};

template <typename T>
class ColorSwatch {
public:
    Color primary;
    std::map<T, Color> swatch;

    ColorSwatch(const Color& primary, const std::map<T, Color>& swatch);

    Color operator[](const T& index) const;

    bool operator==(const ColorSwatch& other) const;
    bool operator!=(const ColorSwatch& other) const;

    friend std::ostream& operator<<(std::ostream& os, const ColorSwatch<T>& swatch);
};
} // namespace keels
#endif // COLORS_H