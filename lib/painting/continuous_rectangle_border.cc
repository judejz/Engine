#include "continuous_rectangle_border.h"
#include "gradient.h"
#include <algorithm>
#include <sstream>
#include <cmath>

namespace keels {

ContinuousRectangleBorder::ContinuousRectangleBorder(const BorderSide& side, const BorderRadius& borderRadius)
    : OutlinedBorder(side), borderRadius_(borderRadius) {}

std::shared_ptr<EdgeInsetsGeometry> ContinuousRectangleBorder::getDimensions() const {
    return std::make_shared<EdgeInsets>(side_.width_);
}

std::shared_ptr<ShapeBorder> ContinuousRectangleBorder::scale(double t) {
    auto scaledRadius = borderRadius_ * t;
    return std::make_shared<ContinuousRectangleBorder>(
        side_.scale(t),
        *std::static_pointer_cast<BorderRadius>(scaledRadius)
    );
}

std::shared_ptr<ShapeBorder> ContinuousRectangleBorder::lerpFrom(std::shared_ptr<ShapeBorder> a, double t) {
    if (a && a->getBorderType() == BorderType::ContinuousRectangleBorder) {
        auto aContinuous = std::static_pointer_cast<ContinuousRectangleBorder>(a);
        auto lerpedRadius = BorderRadiusGeometry::lerp(
            std::make_shared<BorderRadius>(aContinuous->borderRadius_),
            std::make_shared<BorderRadius>(borderRadius_),
            t
        );
        return std::make_shared<ContinuousRectangleBorder>(
            BorderSide::lerp(aContinuous->side_, side_, t),
            lerpedRadius ? *std::static_pointer_cast<BorderRadius>(lerpedRadius) : BorderRadius::zero
        );
    }
    return ShapeBorder::lerpFrom(a, t);
}

std::shared_ptr<ShapeBorder> ContinuousRectangleBorder::lerpTo(std::shared_ptr<ShapeBorder> b, double t) {
    if (b && b->getBorderType() == BorderType::ContinuousRectangleBorder) {
        auto bContinuous = std::static_pointer_cast<ContinuousRectangleBorder>(b);
        auto lerpedRadius = BorderRadiusGeometry::lerp(
            std::make_shared<BorderRadius>(borderRadius_),
            std::make_shared<BorderRadius>(bContinuous->borderRadius_),
            t
        );
        return std::make_shared<ContinuousRectangleBorder>(
            BorderSide::lerp(side_, bContinuous->side_, t),
            lerpedRadius ? *std::static_pointer_cast<BorderRadius>(lerpedRadius) : BorderRadius::zero
        );
    }
    return ShapeBorder::lerpTo(b, t);
}

std::shared_ptr<OutlinedBorder> ContinuousRectangleBorder::copyWith(const BorderSide& side) {
    return std::make_shared<ContinuousRectangleBorder>(side, borderRadius_);
}

std::shared_ptr<OutlinedBorder> ContinuousRectangleBorder::copyWith(std::optional<BorderSide> side, std::optional<BorderRadius> radius) {
    auto sd = side.value_or(side_);
    auto br = radius.value_or(borderRadius_);
    return std::make_shared<ContinuousRectangleBorder>(sd, br);
}

double ContinuousRectangleBorder::clampToShortest(const RRect& rrect, double value) const {
    return value > rrect.shortestSide() ? rrect.shortestSide() : value;
}

fml::RefPtr<Path> ContinuousRectangleBorder::getPath(const RRect& rrect) const {
    double left = rrect.left;
    double right = rrect.right;
    double top = rrect.top;
    double bottom = rrect.bottom;

    double tlRadiusX = std::max(0.0, clampToShortest(rrect, rrect.tlRadius().x));
    double tlRadiusY = std::max(0.0, clampToShortest(rrect, rrect.tlRadius().y));
    double trRadiusX = std::max(0.0, clampToShortest(rrect, rrect.trRadius().x));
    double trRadiusY = std::max(0.0, clampToShortest(rrect, rrect.trRadius().y));
    double blRadiusX = std::max(0.0, clampToShortest(rrect, rrect.blRadius().x));
    double blRadiusY = std::max(0.0, clampToShortest(rrect, rrect.blRadius().y));
    double brRadiusX = std::max(0.0, clampToShortest(rrect, rrect.brRadius().x));
    double brRadiusY = std::max(0.0, clampToShortest(rrect, rrect.brRadius().y));

    fml::RefPtr<Path> path = fml::MakeRefCounted<Path>();
    path->moveTo(left, top + tlRadiusX);
    path->cubicTo(left, top, left, top, left + tlRadiusY, top);
    path->lineTo(right - trRadiusX, top);
    path->cubicTo(right, top, right, top, right, top + trRadiusY);
    path->lineTo(right, bottom - brRadiusX);
    path->cubicTo(right, bottom, right, bottom, right - brRadiusY, bottom);
    path->lineTo(left + blRadiusX, bottom);
    path->cubicTo(left, bottom, left, bottom, left, bottom - blRadiusY);
    path->close();
    return path;
}

fml::RefPtr<Path> ContinuousRectangleBorder::getInnerPath(const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    return getPath(borderRadius_.resolve(textDirection.value_or(TextDirection::LTR))->toRRect(rect).deflate(side_.width_));
}

fml::RefPtr<Path> ContinuousRectangleBorder::getOuterPath(const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    return getPath(borderRadius_.resolve(textDirection.value_or(TextDirection::LTR))->toRRect(rect));
}

void ContinuousRectangleBorder::paint(flutter::Canvas& canvas, const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    if (rect.isEmpty()) {
        return;
    }
    switch (side_.style_) {
        case BorderStyle::none:
            break;
        case BorderStyle::solid:
            canvas.drawPath(getOuterPath(rect, textDirection).get(), side_.toPaint());
            break;
    }
}

bool ContinuousRectangleBorder::operator==(const ShapeBorder& other) const {
    if (other.getBorderType() != BorderType::ContinuousRectangleBorder) {
        return false;
    }
    const ContinuousRectangleBorder& otherContinuous = static_cast<const ContinuousRectangleBorder&>(other);
    return side_ == otherContinuous.side_ && borderRadius_ == otherContinuous.borderRadius_;
}

size_t ContinuousRectangleBorder::getHashCode() const {
    size_t seed = 0;
    hash_combine(seed, side_.getHashCode());
    hash_combine(seed, borderRadius_.hashCode());
    return seed;
}

std::string ContinuousRectangleBorder::toString() const {
    std::ostringstream oss;
    oss << "ContinuousRectangleBorder(" << side_.toString() << ", " << borderRadius_.toString() << ")";
    return oss.str();
}

} // namespace keels
