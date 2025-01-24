#include "box_shadow.h"

namespace keels {
Offset::Offset(double dx, double dy) : dx(dx), dy(dy) {}

Offset Offset::operator*(double factor) const {
    return Offset(dx * factor, dy * factor);
}

Offset Offset::lerp(const Offset& a, const Offset& b, double t) {
    double dx = a.dx + t * (b.dx - a.dx);
    double dy = a.dy + t * (b.dy - a.dy);
    return Offset(dx, dy);
}

bool Offset::operator==(const Offset& other) const {
    return dx == other.dx && dy == other.dy;
}

bool Offset::operator!=(const Offset& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const Offset& offset) {
    os << "Offset(" << offset.dx << ", " << offset.dy << ")";
    return os;
}

Shadow::Shadow(const Color& color, const Offset& offset, double blurRadius)
    : color(color), offset(offset), blurRadius(blurRadius) {}

Shadow* Shadow::scale(double factor) const {
    return new Shadow(color, offset * factor, blurRadius * factor);
}

bool Shadow::operator==(const Shadow& other) const {
    return color == other.color && offset == other.offset && blurRadius == other.blurRadius;
}

bool Shadow::operator!=(const Shadow& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const Shadow& shadow) {
    os << "Shadow(" << shadow.color << ", " << shadow.offset << ", " << shadow.blurRadius << ")";
    return os;
}

BoxShadow::BoxShadow(const Color& color, const Offset& offset, double blurRadius, double spreadRadius, BlurStyle blurStyle)
    : Shadow(color, offset, blurRadius), spreadRadius(spreadRadius), blurStyle(blurStyle) {}

BoxShadow* BoxShadow::scale(double factor) const {
    return new BoxShadow(color, offset * factor, blurRadius * factor, spreadRadius * factor, blurStyle);
}

BoxShadow BoxShadow::lerp(const BoxShadow& a, const BoxShadow& b, double t) {
    Color newColor = Color::lerp(a.color, b.color, t);
    Offset newOffset = Offset::lerp(a.offset, b.offset, t);
    double newBlurRadius = a.blurRadius + t * (b.blurRadius - a.blurRadius);
    double newSpreadRadius = a.spreadRadius + t * (b.spreadRadius - a.spreadRadius);
    BlurStyle newBlurStyle = a.blurStyle == BlurStyle::normal ? b.blurStyle : a.blurStyle;
    return BoxShadow(newColor, newOffset, newBlurRadius, newSpreadRadius, newBlurStyle);
}

std::vector<BoxShadow> BoxShadow::lerpList(const std::vector<BoxShadow>& a, const std::vector<BoxShadow>& b, double t) {
    std::vector<BoxShadow> result;
    size_t commonLength = std::min(a.size(), b.size());
    for (size_t i = 0; i < commonLength; ++i) {
        result.push_back(BoxShadow::lerp(a[i], b[i], t));
    }
    for (size_t i = commonLength; i < a.size(); ++i) {
        result.push_back(*a[i].scale(1.0 - t));
    }
    for (size_t i = commonLength; i < b.size(); ++i) {
        result.push_back(*b[i].scale(t));
    }
    return result;
}

bool BoxShadow::operator==(const BoxShadow& other) const {
    return Shadow::operator==(other) && spreadRadius == other.spreadRadius && blurStyle == other.blurStyle;
}

bool BoxShadow::operator!=(const BoxShadow& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const BoxShadow& shadow) {
    os << "BoxShadow(" << shadow.color << ", " << shadow.offset << ", " << shadow.blurRadius << ", " << shadow.spreadRadius << ", " << static_cast<int>(shadow.blurStyle) << ")";
    return os;
}
} // namespace keels