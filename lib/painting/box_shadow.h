#ifndef BOX_SHADOW_H
#define BOX_SHADOW_H

#include <iostream>
#include <cmath>
#include <cassert>
#include <vector>
#include <string>
#include "colors.h"
namespace keels {
class Offset {
public:
    double dx;
    double dy;

    Offset(double dx, double dy);

    Offset operator*(double factor) const;

    static Offset lerp(const Offset& a, const Offset& b, double t);

    bool operator==(const Offset& other) const;
    bool operator!=(const Offset& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Offset& offset);
};

enum class BlurStyle {
    normal,
    solid,
    outer,
    inner
};

class Shadow {
public:
    Color color;
    Offset offset;
    double blurRadius;

    Shadow(const Color& color, const Offset& offset, double blurRadius);

    virtual Shadow* scale(double factor) const;

    virtual bool operator==(const Shadow& other) const;
    virtual bool operator!=(const Shadow& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Shadow& shadow);
};

class BoxShadow : public Shadow {
public:
    double spreadRadius;
    BlurStyle blurStyle;

    BoxShadow(const Color& color, const Offset& offset, double blurRadius, double spreadRadius, BlurStyle blurStyle);
    virtual ~BoxShadow() = default;

    BoxShadow* scale(double factor) const override;

    static BoxShadow lerp(const BoxShadow& a, const BoxShadow& b, double t);

    static std::vector<BoxShadow> lerpList(const std::vector<BoxShadow>& a, const std::vector<BoxShadow>& b, double t);

    bool operator==(const BoxShadow& other) const;
    bool operator!=(const BoxShadow& other) const;

    friend std::ostream& operator<<(std::ostream& os, const BoxShadow& shadow);
};
} // namespace keels
#endif // BOX_SHADOW_H