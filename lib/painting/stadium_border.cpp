#include "stadium_border.h"
#include <cmath>
#include <functional>
#include <string>

StadiumBorder::StadiumBorder(const BorderSide& side) : OutlinedBorder(side) {}

ShapeBorder* StadiumBorder::scale(double t) {
    return new StadiumBorder(side_.lerp(side_, BorderSide::none, t));
}

ShapeBorder* StadiumBorder::lerpFrom(ShapeBorder* a, double t) {
    if (a == nullptr) {
        return scale(t);
    }
    return nullptr;
}

ShapeBorder* StadiumBorder::lerpTo(ShapeBorder* b, double t) {
    if (b == nullptr) {
        return scale(1.0 - t);
    }
    return nullptr;
}

StadiumBorder* StadiumBorder::lerp(StadiumBorder* a, StadiumBorder* b, double t) {
    if (a == b) {
        return a;
    }
    ShapeBorder* result = b ? b->lerpFrom(a, t) : (a ? a->lerpTo(b, t) : nullptr);
    return static_cast<StadiumBorder*>(result ? result : (t < 0.5 ? a : b));
}

std::string StadiumBorder::getOuterPath(const std::string& rect, const std::string& textDirection) const {
    return "OuterPath";
}

std::string StadiumBorder::getInnerPath(const std::string& rect, const std::string& textDirection) const {
    return "InnerPath";
}

void StadiumBorder::paint(const std::string& canvas, const std::string& rect, const std::string& textDirection) const {
    std::cout << "Painting StadiumBorder with side: " << side_ << std::endl;
}

std::string StadiumBorder::toString() const {
    return "StadiumBorder(side: " + side_.toString() + ")";
}

BorderType StadiumBorder::getBorderType() const {
    return BorderType::Stadium;
}

_StadiumToCircleBorder::_StadiumToCircleBorder(const BorderSide& side, double circularity, double eccentricity)
    : OutlinedBorder(side), circularity_(circularity), eccentricity_(eccentricity) {}

ShapeBorder* _StadiumToCircleBorder::scale(double t) {
    return new _StadiumToCircleBorder(side_.lerp(side_, BorderSide::none, t), lerpDouble(circularity_, 1.0, t), lerpDouble(eccentricity_, 1.0, t));
}

ShapeBorder* _StadiumToCircleBorder::lerpFrom(ShapeBorder* a, double t) {
    if (a == nullptr) {
        return scale(t);
    }
    return new _StadiumToCircleBorder(
        side_.lerp(static_cast<_StadiumToCircleBorder*>(a)->side_, side_, t),
        lerpDouble(static_cast<_StadiumToCircleBorder*>(a)->circularity_, circularity_, t),
        lerpDouble(static_cast<_StadiumToCircleBorder*>(a)->eccentricity_, eccentricity_, t));
}

ShapeBorder* _StadiumToCircleBorder::lerpTo(ShapeBorder* b, double t) {
    if (b == nullptr) {
        return scale(1.0 - t);
    }
    return new _StadiumToCircleBorder(
        side_.lerp(side_, static_cast<_StadiumToCircleBorder*>(b)->side_, t),
        lerpDouble(circularity_, static_cast<_StadiumToCircleBorder*>(b)->circularity_, t),
        lerpDouble(eccentricity_, static_cast<_StadiumToCircleBorder*>(b)->eccentricity_, t));
}

_StadiumToCircleBorder* _StadiumToCircleBorder::lerp(_StadiumToCircleBorder* a, _StadiumToCircleBorder* b, double t) {
    if (a == b) {
        return a;
    }
    ShapeBorder* result = b ? b->lerpFrom(a, t) : (a ? a->lerpTo(b, t) : nullptr);
    return static_cast<_StadiumToCircleBorder*>(result ? result : (t < 0.5 ? a : b));
}

std::string _StadiumToCircleBorder::getOuterPath(const std::string& rect, const std::string& textDirection) const {
    return "OuterPath";
}

std::string _StadiumToCircleBorder::getInnerPath(const std::string& rect, const std::string& textDirection) const {
    return "InnerPath";
}

void _StadiumToCircleBorder::paint(const std::string& canvas, const std::string& rect, const std::string& textDirection) const {
    std::cout << "Painting _StadiumToCircleBorder with side: " << side_ << ", circularity: " << circularity_ << ", eccentricity: " << eccentricity_ << std::endl;
}

std::string _StadiumToCircleBorder::toString() const {
    return "_StadiumToCircleBorder(side: " + side_.toString() + ", circularity: " + std::to_string(circularity_) + ", eccentricity: " + std::to_string(eccentricity_) + ")";
}

BorderType _StadiumToCircleBorder::getBorderType() const {
    return BorderType::StadiumToCircle;
}

_StadiumToRoundedRectangleBorder::_StadiumToRoundedRectangleBorder(const BorderSide& side, const std::string& borderRadius, double rectilinearity)
    : OutlinedBorder(side), borderRadius_(borderRadius), rectilinearity_(rectilinearity) {}

ShapeBorder* _StadiumToRoundedRectangleBorder::scale(double t) {
    return new _StadiumToRoundedRectangleBorder(side_.lerp(side_, BorderSide::none, t), borderRadius_, lerpDouble(rectilinearity_, 1.0, t));
}

ShapeBorder* _StadiumToRoundedRectangleBorder::lerpFrom(ShapeBorder* a, double t) {
    if (a == nullptr) {
        return scale(t);
    }
    return new _StadiumToRoundedRectangleBorder(
        side_.lerp(static_cast<_StadiumToRoundedRectangleBorder*>(a)->side_, side_, t),
        borderRadius_,
        lerpDouble(static_cast<_StadiumToRoundedRectangleBorder*>(a)->rectilinearity_, rectilinearity_, t));
}

ShapeBorder* _StadiumToRoundedRectangleBorder::lerpTo(ShapeBorder* b, double t) {
    if (b == nullptr) {
        return scale(1.0 - t);
    }
    return new _StadiumToRoundedRectangleBorder(
        side_.lerp(side_, static_cast<_StadiumToRoundedRectangleBorder*>(b)->side_, t),
        borderRadius_,
        lerpDouble(rectilinearity_, static_cast<_StadiumToRoundedRectangleBorder*>(b)->rectilinearity_, t));
}

_StadiumToRoundedRectangleBorder* _StadiumToRoundedRectangleBorder::lerp(_StadiumToRoundedRectangleBorder* a, _StadiumToRoundedRectangleBorder* b, double t) {
    if (a == b) {
        return a;
    }
    ShapeBorder* result = b ? b->lerpFrom(a, t) : (a ? a->lerpTo(b, t) : nullptr);
    return static_cast<_StadiumToRoundedRectangleBorder*>(result ? result : (t < 0.5 ? a : b));
}

std::string _StadiumToRoundedRectangleBorder::getOuterPath(const std::string& rect, const std::string& textDirection) const {
    return "OuterPath";
}

std::string _StadiumToRoundedRectangleBorder::getInnerPath(const std::string& rect, const std::string& textDirection) const {
    return "InnerPath";
}

void _StadiumToRoundedRectangleBorder::paint(const std::string& canvas, const std::string& rect, const std::string& textDirection) const {
    std::cout << "Painting _StadiumToRoundedRectangleBorder with side: " << side_ << ", borderRadius: " << borderRadius_ << ", rectilinearity: " << rectilinearity_ << std::endl;
}

std::string _StadiumToRoundedRectangleBorder::toString() const {
    return "_StadiumToRoundedRectangleBorder(side: " + side_.toString() + ", borderRadius: " + borderRadius_ + ", rectilinearity: " + std::to_string(rectilinearity_) + ")";
}

BorderType _StadiumToRoundedRectangleBorder::getBorderType() const {
    return BorderType::StadiumToRoundedRectangle;
}

// Helper function for lerpDouble
double lerpDouble(double a, double b, double t) {
    return a + (b - a) * t;
}