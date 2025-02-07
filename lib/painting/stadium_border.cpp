#include "stadium_border.h"
#include <cmath>
#include <functional>
#include <string>
#include <memory>

namespace keels {

StadiumBorder::StadiumBorder(const BorderSide& side) : OutlinedBorder(side) {}

std::shared_ptr<ShapeBorder> StadiumBorder::scale(double t) {
    return std::make_shared<StadiumBorder>(side_.lerp(side_, BorderSide::none, t));
}

std::shared_ptr<ShapeBorder> StadiumBorder::lerpFrom(std::shared_ptr<ShapeBorder> a, double t) {
    if (a == nullptr) {
        return scale(t);
    }
    return nullptr;
}

std::shared_ptr<ShapeBorder> StadiumBorder::lerpTo(std::shared_ptr<ShapeBorder> b, double t) {
    if (b == nullptr) {
        return scale(1.0 - t);
    }
    return nullptr;
}

std::shared_ptr<StadiumBorder> StadiumBorder::lerp(std::shared_ptr<StadiumBorder> a, std::shared_ptr<StadiumBorder> b, double t) {
    if (a == b) {
        return a;
    }
    std::shared_ptr<ShapeBorder> result = b ? b->lerpFrom(a, t) : (a ? a->lerpTo(b, t) : nullptr);
    return std::static_pointer_cast<StadiumBorder>(result ? result : (t < 0.5 ? a : b));
}

std::string StadiumBorder::getOuterPath(const std::string& rect, const std::string& textDirection) const {
    return "OuterPath";
}

std::string StadiumBorder::getInnerPath(const std::string& rect, const std::string& textDirection) const {
    return "InnerPath";
}

void StadiumBorder::paint(const std::string& canvas, const std::string& rect, const std::string& textDirection) const {
    // TODO: Implement painting logic
}

std::string StadiumBorder::toString() const {
    return "StadiumBorder(side: " + side_.toString() + ")";
}

BorderType StadiumBorder::getBorderType() const {
    return BorderType::Stadium;
}

_StadiumToCircleBorder::_StadiumToCircleBorder(const BorderSide& side, double circularity, double eccentricity)
    : OutlinedBorder(side), circularity_(circularity), eccentricity_(eccentricity) {}

std::shared_ptr<ShapeBorder> _StadiumToCircleBorder::scale(double t) {
    return std::make_shared<_StadiumToCircleBorder>(side_.lerp(side_, BorderSide::none, t), lerpDouble(circularity_, 1.0, t), lerpDouble(eccentricity_, 1.0, t));
}

std::shared_ptr<ShapeBorder> _StadiumToCircleBorder::lerpFrom(std::shared_ptr<ShapeBorder> a, double t) {
    if (a == nullptr) {
        return scale(t);
    }
    auto aCast = std::static_pointer_cast<_StadiumToCircleBorder>(a);
    return std::make_shared<_StadiumToCircleBorder>(
        side_.lerp(aCast->side_, side_, t),
        lerpDouble(aCast->circularity_, circularity_, t),
        lerpDouble(aCast->eccentricity_, eccentricity_, t));
}

std::shared_ptr<ShapeBorder> _StadiumToCircleBorder::lerpTo(std::shared_ptr<ShapeBorder> b, double t) {
    if (b == nullptr) {
        return scale(1.0 - t);
    }
    auto bCast = std::static_pointer_cast<_StadiumToCircleBorder>(b);
    return std::make_shared<_StadiumToCircleBorder>(
        side_.lerp(side_, bCast->side_, t),
        lerpDouble(circularity_, bCast->circularity_, t),
        lerpDouble(eccentricity_, bCast->eccentricity_, t));
}

std::shared_ptr<_StadiumToCircleBorder> _StadiumToCircleBorder::lerp(std::shared_ptr<_StadiumToCircleBorder> a, std::shared_ptr<_StadiumToCircleBorder> b, double t) {
    if (a == b) {
        return a;
    }
    std::shared_ptr<ShapeBorder> result = b ? b->lerpFrom(a, t) : (a ? a->lerpTo(b, t) : nullptr);
    return std::static_pointer_cast<_StadiumToCircleBorder>(result ? result : (t < 0.5 ? a : b));
}

std::string _StadiumToCircleBorder::getOuterPath(const std::string& rect, const std::string& textDirection) const {
    return "OuterPath";
}

std::string _StadiumToCircleBorder::getInnerPath(const std::string& rect, const std::string& textDirection) const {
    return "InnerPath";
}

void _StadiumToCircleBorder::paint(const std::string& canvas, const std::string& rect, const std::string& textDirection) const {
    // TODO: Implement painting logic
}

std::string _StadiumToCircleBorder::toString() const {
    return "_StadiumToCircleBorder(side: " + side_.toString() + ", circularity: " + std::to_string(circularity_) + ", eccentricity: " + std::to_string(eccentricity_) + ")";
}

BorderType _StadiumToCircleBorder::getBorderType() const {
    return BorderType::StadiumToCircle;
}

_StadiumToRoundedRectangleBorder::_StadiumToRoundedRectangleBorder(const BorderSide& side, const std::string& borderRadius, double rectilinearity)
    : OutlinedBorder(side), borderRadius_(borderRadius), rectilinearity_(rectilinearity) {}

std::shared_ptr<ShapeBorder> _StadiumToRoundedRectangleBorder::scale(double t) {
    return std::make_shared<_StadiumToRoundedRectangleBorder>(side_.lerp(side_, BorderSide::none, t), borderRadius_, lerpDouble(rectilinearity_, 1.0, t));
}

std::shared_ptr<ShapeBorder> _StadiumToRoundedRectangleBorder::lerpFrom(std::shared_ptr<ShapeBorder> a, double t) {
    if (a == nullptr) {
        return scale(t);
    }
    auto aCast = std::static_pointer_cast<_StadiumToRoundedRectangleBorder>(a);
    return std::make_shared<_StadiumToRoundedRectangleBorder>(
        side_.lerp(aCast->side_, side_, t),
        borderRadius_,
        lerpDouble(aCast->rectilinearity_, rectilinearity_, t));
}

std::shared_ptr<ShapeBorder> _StadiumToRoundedRectangleBorder::lerpTo(std::shared_ptr<ShapeBorder> b, double t) {
    if (b == nullptr) {
        return scale(1.0 - t);
    }
    auto bCast = std::static_pointer_cast<_StadiumToRoundedRectangleBorder>(b);
    return std::make_shared<_StadiumToRoundedRectangleBorder>(
        side_.lerp(side_, bCast->side_, t),
        borderRadius_,
        lerpDouble(rectilinearity_, bCast->rectilinearity_, t));
}

std::shared_ptr<_StadiumToRoundedRectangleBorder> _StadiumToRoundedRectangleBorder::lerp(std::shared_ptr<_StadiumToRoundedRectangleBorder> a, std::shared_ptr<_StadiumToRoundedRectangleBorder> b, double t) {
    if (a == b) {
        return a;
    }
    std::shared_ptr<ShapeBorder> result = b ? b->lerpFrom(a, t) : (a ? a->lerpTo(b, t) : nullptr);
    return std::static_pointer_cast<_StadiumToRoundedRectangleBorder>(result ? result : (t < 0.5 ? a : b));
}

std::string _StadiumToRoundedRectangleBorder::getOuterPath(const std::string& rect, const std::string& textDirection) const {
    return "OuterPath";
}

std::string _StadiumToRoundedRectangleBorder::getInnerPath(const std::string& rect, const std::string& textDirection) const {
    return "InnerPath";
}

void _StadiumToRoundedRectangleBorder::paint(const std::string& canvas, const std::string& rect, const std::string& textDirection) const {
    // TODO: Implement painting logic
}

std::string _StadiumToRoundedRectangleBorder::toString() const {
    return "_StadiumToRoundedRectangleBorder(side: " + side_.toString() + ", borderRadius: " + borderRadius_ + ", rectilinearity: " + std::to_string(rectilinearity_) + ")";
}

BorderType _StadiumToRoundedRectangleBorder::getBorderType() const {
    return BorderType::StadiumToRoundedRectangle;
}

} // namespace keels