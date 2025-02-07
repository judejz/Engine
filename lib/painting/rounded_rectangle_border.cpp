#include "rounded_rectangle_border.h"
#include <cmath>
#include <functional>
#include <string>
#include <memory>

namespace keels {

RoundedRectangleBorder::RoundedRectangleBorder(const BorderSide& side, const std::string& borderRadius)
    : OutlinedBorder(side), borderRadius_(borderRadius) {}

std::shared_ptr<ShapeBorder> RoundedRectangleBorder::scale(double t) {
    return std::make_shared<RoundedRectangleBorder>(side_.lerp(side_, BorderSide::none, t), std::to_string(std::stod(borderRadius_) * t));
}

std::shared_ptr<ShapeBorder> RoundedRectangleBorder::lerpFrom(std::shared_ptr<ShapeBorder> a, double t) {
    if (a == nullptr) {
        return scale(t);
    }
    auto aCast = std::static_pointer_cast<RoundedRectangleBorder>(a);
    return std::make_shared<RoundedRectangleBorder>(
        side_.lerp(aCast->side_, side_, t),
        std::to_string(lerpDouble(std::stod(aCast->borderRadius_), std::stod(borderRadius_), t)));
}

std::shared_ptr<ShapeBorder> RoundedRectangleBorder::lerpTo(std::shared_ptr<ShapeBorder> b, double t) {
    if (b == nullptr) {
        return scale(1.0 - t);
    }
    auto bCast = std::static_pointer_cast<RoundedRectangleBorder>(b);
    return std::make_shared<RoundedRectangleBorder>(
        side_.lerp(side_, bCast->side_, t),
        std::to_string(lerpDouble(std::stod(borderRadius_), std::stod(bCast->borderRadius_), t)));
}

std::shared_ptr<RoundedRectangleBorder> RoundedRectangleBorder::lerp(std::shared_ptr<RoundedRectangleBorder> a, std::shared_ptr<RoundedRectangleBorder> b, double t) {
    if (a == b) {
        return a;
    }
    std::shared_ptr<ShapeBorder> result = b ? b->lerpFrom(a, t) : (a ? a->lerpTo(b, t) : nullptr);
    return std::static_pointer_cast<RoundedRectangleBorder>(result ? result : (t < 0.5 ? a : b));
}

std::string RoundedRectangleBorder::getOuterPath(const std::string& rect, const std::string& textDirection) const {
    return "OuterPath";
}

std::string RoundedRectangleBorder::getInnerPath(const std::string& rect, const std::string& textDirection) const {
    return "InnerPath";
}

void RoundedRectangleBorder::paint(const std::string& canvas, const std::string& rect, const std::string& textDirection) const {
    // TODO: Implement painting logic
}

std::string RoundedRectangleBorder::toString() const {
    return "RoundedRectangleBorder(side: " + side_.toString() + ", borderRadius: " + borderRadius_ + ")";
}

BorderType RoundedRectangleBorder::getBorderType() const {
    return BorderType::RoundedRectangle;
}

_RoundedRectangleToCircleBorder::_RoundedRectangleToCircleBorder(const BorderSide& side, const std::string& borderRadius, double circularity, double eccentricity)
    : OutlinedBorder(side), borderRadius_(borderRadius), circularity_(circularity), eccentricity_(eccentricity) {}

std::shared_ptr<ShapeBorder> _RoundedRectangleToCircleBorder::scale(double t) {
    return std::make_shared<_RoundedRectangleToCircleBorder>(side_.lerp(side_, BorderSide::none, t), std::to_string(std::stod(borderRadius_) * t), lerpDouble(circularity_, 1.0, t), lerpDouble(eccentricity_, 1.0, t));
}

std::shared_ptr<ShapeBorder> _RoundedRectangleToCircleBorder::lerpFrom(std::shared_ptr<ShapeBorder> a, double t) {
    if (a == nullptr) {
        return scale(t);
    }
    auto aCast = std::static_pointer_cast<_RoundedRectangleToCircleBorder>(a);
    return std::make_shared<_RoundedRectangleToCircleBorder>(
        side_.lerp(aCast->side_, side_, t),
        std::to_string(lerpDouble(std::stod(aCast->borderRadius_), std::stod(borderRadius_), t)),
        lerpDouble(aCast->circularity_, circularity_, t),
        lerpDouble(aCast->eccentricity_, eccentricity_, t));
}

std::shared_ptr<ShapeBorder> _RoundedRectangleToCircleBorder::lerpTo(std::shared_ptr<ShapeBorder> b, double t) {
    if (b == nullptr) {
        return scale(1.0 - t);
    }
    auto bCast = std::static_pointer_cast<_RoundedRectangleToCircleBorder>(b);
    return std::make_shared<_RoundedRectangleToCircleBorder>(
        side_.lerp(side_, bCast->side_, t),
        std::to_string(lerpDouble(std::stod(borderRadius_), std::stod(bCast->borderRadius_), t)),
        lerpDouble(circularity_, bCast->circularity_, t),
        lerpDouble(eccentricity_, bCast->eccentricity_, t));
}

std::shared_ptr<_RoundedRectangleToCircleBorder> _RoundedRectangleToCircleBorder::lerp(std::shared_ptr<_RoundedRectangleToCircleBorder> a, std::shared_ptr<_RoundedRectangleToCircleBorder> b, double t) {
    if (a == b) {
        return a;
    }
    std::shared_ptr<ShapeBorder> result = b ? b->lerpFrom(a, t) : (a ? a->lerpTo(b, t) : nullptr);
    return std::static_pointer_cast<_RoundedRectangleToCircleBorder>(result ? result : (t < 0.5 ? a : b));
}

std::string _RoundedRectangleToCircleBorder::getOuterPath(const std::string& rect, const std::string& textDirection) const {
    return "OuterPath";
}

std::string _RoundedRectangleToCircleBorder::getInnerPath(const std::string& rect, const std::string& textDirection) const {
    return "InnerPath";
}

void _RoundedRectangleToCircleBorder::paint(const std::string& canvas, const std::string& rect, const std::string& textDirection) const {
    // TODO: Implement painting logic
}

std::string _RoundedRectangleToCircleBorder::toString() const {
    return "_RoundedRectangleToCircleBorder(side: " + side_.toString() + ", borderRadius: " + borderRadius_ + ", circularity: " + std::to_string(circularity_) + ", eccentricity: " + std::to_string(eccentricity_) + ")";
}

BorderType _RoundedRectangleToCircleBorder::getBorderType() const {
    return BorderType::RoundedRectangleToCircle;
}

} // namespace keels