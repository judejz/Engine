#ifndef COLOR_H
#define COLOR_H

#include <cstdint>
#include <cmath>
#include <functional>
namespace keels {
class Color {
public:
    Color(uint32_t value) : value(value) {}
    Color() : value(0xFF000000) {}

    uint32_t getValue() const { return value; }

    static Color lerp(const Color& a, const Color& b, double t);

    static Color fromARGB(int a, int r, int g, int b);

    static Color fromRGBO(int r, int g, int b, double opacity);

    static Color fromHSV(double h, double s, double v);

    static Color fromAHSV(int a, double h, double s, double v);

    static Color fromHSL(double h, double s, double l);

    static Color fromAHSL(int a, double h, double s, double l);

    bool operator==(const Color& other) const;

    bool operator!=(const Color& other) const;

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