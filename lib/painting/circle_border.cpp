#include "circle_border.h"
#include "gradient.h"
#include <algorithm>
#include <sstream>
#include <cmath>

namespace keels {

CircleBorder::CircleBorder(const BorderSide& side, double eccentricity)
    : OutlinedBorder(side), eccentricity_(eccentricity) {
    assert(eccentricity >= 0.0 && "The eccentricity argument must be greater than or equal to zero.");
    assert(eccentricity <= 1.0 && "The eccentricity argument must be less than or equal to one.");
}

std::shared_ptr<ShapeBorder> CircleBorder::scale(double t) {
    return std::make_shared<CircleBorder>(
        side_.scale(t),
        eccentricity_
    );
}

std::shared_ptr<ShapeBorder> CircleBorder::lerpFrom(std::shared_ptr<ShapeBorder> a, double t) {
    if (a && a->getBorderType() == BorderType::Circle) {
        auto aCircle = std::static_pointer_cast<CircleBorder>(a);
        double lerpedEccentricity = std::clamp(lerpDouble(aCircle->eccentricity_, eccentricity_, t), 0.0, 1.0);
        return std::make_shared<CircleBorder>(
            BorderSide::lerp(aCircle->side_, side_, t),
            lerpedEccentricity
        );
    }
    return ShapeBorder::lerpFrom(a, t);
}

std::shared_ptr<ShapeBorder> CircleBorder::lerpTo(std::shared_ptr<ShapeBorder> b, double t) {
    if (b && b->getBorderType() == BorderType::Circle) {
        auto bCircle = std::static_pointer_cast<CircleBorder>(b);
        double lerpedEccentricity = std::clamp(lerpDouble(eccentricity_, bCircle->eccentricity_, t), 0.0, 1.0);
        return std::make_shared<CircleBorder>(
            BorderSide::lerp(side_, bCircle->side_, t),
            lerpedEccentricity
        );
    }
    return ShapeBorder::lerpTo(b, t);
}

std::shared_ptr<OutlinedBorder> CircleBorder::copyWith(const BorderSide& side) {
    return std::make_shared<CircleBorder>(side, eccentricity_);
}

std::shared_ptr<OutlinedBorder> CircleBorder::copyWith(std::optional<BorderSide> side, std::optional<double> eccentricity) {
    auto sd = side.value_or(side_);
    auto ec = eccentricity.value_or(eccentricity_);
    return std::make_shared<CircleBorder>(sd, ec);
}

Rect CircleBorder::adjustRect(const Rect& rect) const {
    if (eccentricity_ == 0.0 || rect.width() == rect.height()) {
        return Rect::fromCircle(rect.center(), rect.shortestSide() / 2.0);
    }
    if (rect.width() < rect.height()) {
        double delta = (1.0 - eccentricity_) * (rect.height() - rect.width()) / 2.0;
        return Rect::fromLTRB(rect.left, rect.top + delta, rect.right, rect.bottom - delta);
    } else {
        double delta = (1.0 - eccentricity_) * (rect.width() - rect.height()) / 2.0;
        return Rect::fromLTRB(rect.left + delta, rect.top, rect.right - delta, rect.bottom);
    }
}

fml::RefPtr<Path> CircleBorder::getInnerPath(const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    fml::RefPtr<Path> path = fml::MakeRefCounted<Path>();
    auto tRect = adjustRect(rect).deflate(side_.getStrokeInset());
    path->addOval(tRect);
    return path;
}

fml::RefPtr<Path> CircleBorder::getOuterPath(const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    fml::RefPtr<Path> path = fml::MakeRefCounted<Path>();
    auto tRect = adjustRect(rect);
    path->addOval(tRect);
    return path;
}

void CircleBorder::paintInterior(flutter::Canvas& canvas, const Rect& rect, const Paint& paint,
                                 const std::optional<TextDirection>& textDirection) const {
    if (eccentricity_ == 0.0) {
        canvas.drawCircle(rect.center(), rect.shortestSide() / 2.0, paint);
    } else {
        canvas.drawOval(adjustRect(rect), paint);
    }
}

void CircleBorder::paint(flutter::Canvas& canvas, const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    if (rect.isEmpty()) {
        return;
    }
    switch (side_.style_) {
        case BorderStyle::none:
            break;
        case BorderStyle::solid:
            if (eccentricity_ == 0.0) {
                canvas.drawCircle(rect.center(), (rect.shortestSide() + side_.getStrokeOffset()) / 2.0, side_.toPaint());
            } else {
                Rect borderRect = adjustRect(rect);
                canvas.drawOval(borderRect.inflate(side_.getStrokeOffset() / 2.0), side_.toPaint());
            }
            break;
    }
}

bool CircleBorder::operator==(const ShapeBorder& other) const {
    if (other.getBorderType() != BorderType::Circle) {
        return false;
    }
    const CircleBorder& otherCircle = static_cast<const CircleBorder&>(other);
    return side_ == otherCircle.side_ && eccentricity_ == otherCircle.eccentricity_;
}

size_t CircleBorder::getHashCode() const {
    size_t seed = 0;
    hash_combine(seed, side_.getHashCode());
    hash_combine(seed, eccentricity());
    return seed;
}

std::string CircleBorder::toString() const {
    std::ostringstream oss;
    oss << "CircleBorder(" << side_.toString();
    if (eccentricity_ != 0.0) {
        oss << ", eccentricity: " << eccentricity_;
    }
    oss << ")";
    return oss.str();
}
} // namespace keels
