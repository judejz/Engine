#include "rounded_rectangle_border.h"
#include <cmath>
#include <functional>
#include <string>

RoundedRectangleBorder::RoundedRectangleBorder(const BorderSide& side, const std::string& borderRadius)
    : OutlinedBorder(side), borderRadius_(borderRadius) {}

ShapeBorder* RoundedRectangleBorder::scale(double t) {
    return new RoundedRectangleBorder(side_.lerp(side_, BorderSide::none, t), std::to_string(std::stod(borderRadius_) * t));
}

ShapeBorder* RoundedRectangleBorder::lerpFrom(ShapeBorder* a, double t) {
    if (a == nullptr) {
        return scale(t);
    }
    return new RoundedRectangleBorder(
        side_.lerp(static_cast<RoundedRectangleBorder*>(a)->side_, side_, t),
        std::to_string(lerpDouble(std::stod(static_cast<RoundedRectangleBorder*>(a)->borderRadius_), std::stod(borderRadius_), t)));
}

ShapeBorder* RoundedRectangleBorder::lerpTo(ShapeBorder* b, double t) {
    if (b == nullptr) {
        return scale(1.0 - t);
    }
    return new RoundedRectangleBorder(
        side_.lerp(side_, static_cast<RoundedRectangleBorder*>(b)->side_, t),
        std::to_string(lerpDouble(std::stod(borderRadius_), std::stod(static_cast<RoundedRectangleBorder*>(b)->borderRadius_), t)));
}

RoundedRectangleBorder* RoundedRectangleBorder::lerp(RoundedRectangleBorder* a, RoundedRectangleBorder* b, double t) {
    if (a == b) {
        return a;
    }
    ShapeBorder* result = b ? b->lerpFrom(a, t) : (a ? a->lerpTo(b, t) : nullptr);
    return static_cast<RoundedRectangleBorder*>(result ? result : (t < 0.5 ? a : b));
}

std::string RoundedRectangleBorder::getOuterPath(const std::string& rect, const std::string& textDirection) const {
    return "OuterPath";
}

std::string RoundedRectangleBorder::getInnerPath(const std::string& rect, const std::string& textDirection) const {
    return "InnerPath";
}

void RoundedRectangleBorder::paint(const std::string& canvas, const std::string& rect, const std::string& textDirection) const {
    std::cout << "Painting RoundedRectangleBorder with side: " << side_ << ", borderRadius: " << borderRadius_ << std::endl;
}

std::string RoundedRectangleBorder::toString() const {
    return "RoundedRectangleBorder(side: " + side_.toString() + ", borderRadius: " + borderRadius_ + ")";
}

BorderType RoundedRectangleBorder::getBorderType() const {
    return BorderType::RoundedRectangle;
}

_RoundedRectangleToCircleBorder::_RoundedRectangleToCircleBorder(const BorderSide& side, const std::string& borderRadius, double circularity, double eccentricity)
    : OutlinedBorder(side), borderRadius_(borderRadius), circularity_(circularity), eccentricity_(eccentricity) {}

ShapeBorder* _RoundedRectangleToCircleBorder::scale(double t) {
    return new _RoundedRectangleToCircleBorder(side_.lerp(side_, BorderSide::none, t), std::to_string(std::stod(borderRadius_) * t), lerpDouble(circularity_, 1.0, t), lerpDouble(eccentricity_, 1.0, t));
}

ShapeBorder* _RoundedRectangleToCircleBorder::lerpFrom(ShapeBorder* a, double t) {
    if (a == nullptr) {
        return scale(t);
    }
    return new _RoundedRectangleToCircleBorder(
        side_.lerp(static_cast<_RoundedRectangleToCircleBorder*>(a)->side_, side_, t),
        std::to_string(lerpDouble(std::stod(static_cast<_RoundedRectangleToCircleBorder*>(a)->borderRadius_), std::stod(borderRadius_), t)),
        lerpDouble(static_cast<_RoundedRectangleToCircleBorder*>(a)->circularity_, circularity_, t),
        lerpDouble(static_cast<_RoundedRectangleToCircleBorder*>(a)->eccentricity_, eccentricity_, t));
}

ShapeBorder* _RoundedRectangleToCircleBorder::lerpTo(ShapeBorder* b, double t) {
    if (b == nullptr) {
        return scale(1.0 - t);
    }
    return new _RoundedRectangleToCircleBorder(
        side_.lerp(side_, static_cast<_RoundedRectangleToCircleBorder*>(b)->side_, t),
        std::to_string(lerpDouble(std::stod(borderRadius_), std::stod(static_cast<_RoundedRectangleToCircleBorder*>(b)->borderRadius_), t)),
        lerpDouble(circularity_, static_cast<_RoundedRectangleToCircleBorder*>(b)->circularity_, t),
        lerpDouble(eccentricity_, static_cast<_RoundedRectangleToCircleBorder*>(b)->eccentricity_, t));
}

_RoundedRectangleToCircleBorder* _RoundedRectangleToCircleBorder::lerp(_RoundedRectangleToCircleBorder* a, _RoundedRectangleToCircleBorder* b, double t) {
    if (a == b) {
        return a;
    }
    ShapeBorder* result = b ? b->lerpFrom(a, t) : (a ? a->lerpTo(b, t) : nullptr);
    return static_cast<_RoundedRectangleToCircleBorder*>(result ? result : (t < 0.5 ? a : b));
}

std::string _RoundedRectangleToCircleBorder::getOuterPath(const std::string& rect, const std::string& textDirection) const {
    return "OuterPath";
}

std::string _RoundedRectangleToCircleBorder::getInnerPath(const std::string& rect, const std::string& textDirection) const {
    return "InnerPath";
}

void _RoundedRectangleToCircleBorder::paint(const std::string& canvas, const std::string& rect, const std::string& textDirection) const {
    std::cout << "Painting _RoundedRectangleToCircleBorder with side: " << side_ << ", borderRadius: " << borderRadius_ << ", circularity: " << circularity_ << ", eccentricity: " << eccentricity_ << std::endl;
}

std::string _RoundedRectangleToCircleBorder::toString() const {
    return "_RoundedRectangleToCircleBorder(side: " + side_.toString() + ", borderRadius: " + borderRadius_ + ", circularity: " + std::to_string(circularity_) + ", eccentricity: " + std::to_string(eccentricity_) + ")";
}

BorderType _RoundedRectangleToCircleBorder::getBorderType() const {
    return BorderType::RoundedRectangleToCircle;
}