#include "beveled_rectangle_border.h"
#include "gradient.h"
#include <algorithm>
#include <sstream>

namespace keels {

BeveledRectangleBorder::BeveledRectangleBorder(const BorderSide& side, const BorderRadius& borderRadius)
    : OutlinedBorder(side), borderRadius_(borderRadius) {}

std::shared_ptr<ShapeBorder> BeveledRectangleBorder::scale(double t) {
    auto scaledRadius = borderRadius_ * t;
    return std::make_shared<BeveledRectangleBorder>(
        side_.scale(t),
        *std::static_pointer_cast<BorderRadius>(scaledRadius)  // Cast to BorderRadius
    );
}

std::shared_ptr<ShapeBorder> BeveledRectangleBorder::lerpFrom(std::shared_ptr<ShapeBorder> a, double t) {
    if (a && a->getBorderType() == BorderType::BeveledRectangleBorder) {
        auto aBeveled = std::static_pointer_cast<BeveledRectangleBorder>(a);
        auto lerpedRadius = BorderRadiusGeometry::lerp(
            std::make_shared<BorderRadius>(aBeveled->borderRadius_),
            std::make_shared<BorderRadius>(borderRadius_),
            t
        );
        return std::make_shared<BeveledRectangleBorder>(
            BorderSide::lerp(aBeveled->side_, side_, t),
            lerpedRadius ? *std::static_pointer_cast<BorderRadius>(lerpedRadius) : BorderRadius::zero
        );
    }
    return ShapeBorder::lerpFrom(a, t);
}

std::shared_ptr<ShapeBorder> BeveledRectangleBorder::lerpTo(std::shared_ptr<ShapeBorder> b, double t) {
    if (b && b->getBorderType() == BorderType::BeveledRectangleBorder) {
        auto bBeveled = std::static_pointer_cast<BeveledRectangleBorder>(b);
        auto lerpedRadius = BorderRadiusGeometry::lerp(
            std::make_shared<BorderRadius>(borderRadius_),
            std::make_shared<BorderRadius>(bBeveled->borderRadius_),
            t
        );
        return std::make_shared<BeveledRectangleBorder>(
            BorderSide::lerp(side_, bBeveled->side_, t),
            lerpedRadius ? *std::static_pointer_cast<BorderRadius>(lerpedRadius) : BorderRadius::zero
        );
    }
    return ShapeBorder::lerpTo(b, t);
}

std::shared_ptr<OutlinedBorder> BeveledRectangleBorder::copyWith(const BorderSide& side) {
    return std::make_shared<BeveledRectangleBorder>(side, borderRadius_);
}

std::shared_ptr<OutlinedBorder> BeveledRectangleBorder::copyWith(std::optional<BorderSide> side, std::optional<BorderRadius> borderRadius) {
    auto sd = side.value_or(side_);
    auto br = borderRadius.value_or(borderRadius_);
    return std::make_shared<BeveledRectangleBorder>(sd, br);
}

fml::RefPtr<Path> BeveledRectangleBorder::getPath(const RRect& rrect) const {
    Offset centerLeft(rrect.left, rrect.center().dy());
    Offset centerRight(rrect.right, rrect.center().dy());
    Offset centerTop(rrect.center().dx(), rrect.top);
    Offset centerBottom(rrect.center().dx(), rrect.bottom);

    double tlRadiusX = std::max(0.0, rrect.tlRadius().x);
    double tlRadiusY = std::max(0.0, rrect.tlRadius().y);
    double trRadiusX = std::max(0.0, rrect.trRadius().x);
    double trRadiusY = std::max(0.0, rrect.trRadius().y);
    double blRadiusX = std::max(0.0, rrect.blRadius().x);
    double blRadiusY = std::max(0.0, rrect.blRadius().y);
    double brRadiusX = std::max(0.0, rrect.brRadius().x);
    double brRadiusY = std::max(0.0, rrect.brRadius().y);

    std::vector<Offset> vertices = {
        Offset(rrect.left, std::min(centerLeft.dy(), rrect.top + tlRadiusY)),
        Offset(std::min(centerTop.dx(), rrect.left + tlRadiusX), rrect.top),
        Offset(std::max(centerTop.dx(), rrect.right - trRadiusX), rrect.top),
        Offset(rrect.right, std::min(centerRight.dy(), rrect.top + trRadiusY)),
        Offset(rrect.right, std::max(centerRight.dy(), rrect.bottom - brRadiusY)),
        Offset(std::max(centerBottom.dx(), rrect.right - brRadiusX), rrect.bottom),
        Offset(std::min(centerBottom.dx(), rrect.left + blRadiusX), rrect.bottom),
        Offset(rrect.left, std::max(centerLeft.dy(), rrect.bottom - blRadiusY)),
    };
    fml::RefPtr<Path> path = Path::Create();
    path->addPolygon(vertices, true);
    return path;
}

fml::RefPtr<Path> BeveledRectangleBorder::getInnerPath(const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    return getPath(borderRadius_.resolve(textDirection.value_or(TextDirection::LTR))->toRRect(rect).deflate(side_.getStrokeInset()));
}

fml::RefPtr<Path> BeveledRectangleBorder::getOuterPath(const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    return getPath(borderRadius_.resolve(textDirection.value_or(TextDirection::LTR))->toRRect(rect));
}

void BeveledRectangleBorder::paint(flutter::Canvas& canvas, const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    if (rect.isEmpty()) {
        return;
    }
    switch (side_.style_) {
        case BorderStyle::none:
            break;
        case BorderStyle::solid:
            RRect borderRect = borderRadius_.resolve(textDirection.value_or(TextDirection::LTR))->toRRect(rect);
            RRect adjustedRect = borderRect.inflate(side_.getStrokeOutset());
            fml::RefPtr<Path> path = getPath(adjustedRect);
            auto tempOffset = ::keels::Offset(0.0, 0.0);
            path->addPath(getInnerPath(rect, textDirection).get(),tempOffset);
            // dart handle call
            canvas.drawPath(path.get(), side_.toPaint());
            break;
    }
}

bool BeveledRectangleBorder::operator==(const ShapeBorder& other) const {
    if (other.getBorderType() != BorderType::BeveledRectangleBorder) {
        return false;
    }
    const BeveledRectangleBorder& otherBeveled = static_cast<const BeveledRectangleBorder&>(other);
    return side_ == otherBeveled.side_ && borderRadius_ == otherBeveled.borderRadius_;
}

size_t BeveledRectangleBorder::getHashCode() const {
    size_t seed = 0;
    hash_combine(seed, side_.getHashCode());
    hash_combine(seed, borderRadius_.hashCode());
    return seed;
}

std::string BeveledRectangleBorder::toString() const {
    std::ostringstream oss;
    oss << "BeveledRectangleBorder(" << side_.toString() << ", " << borderRadius_.toString() << ")";
    return oss.str();
}

} // namespace keels