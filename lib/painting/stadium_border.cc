#include "stadium_border.h"
#include "circle_border.h"
#include "rounded_rectangle_border.h"
#include <flutter/lib/base/lerp.h> // For lerpDouble
#include "flutter/lib/ui/tools.h"
#include "gradient.h"
#include <sstream>
#include <cmath>

namespace keels {

// StadiumBorder Implementation
StadiumBorder::StadiumBorder(const BorderSide& side) : OutlinedBorder(side) {}

std::shared_ptr<ShapeBorder> StadiumBorder::scale(double t) {
    return std::make_shared<StadiumBorder>(side_.scale(t));
}

std::shared_ptr<ShapeBorder> StadiumBorder::lerpFrom(std::shared_ptr<ShapeBorder> a, double t) {
    if (a && a->getBorderType() == BorderType::Stadium) {
        auto aStadium = std::static_pointer_cast<StadiumBorder>(a);
        return std::make_shared<StadiumBorder>(BorderSide::lerp(aStadium->side_, side_, t));
    }
    if (a && a->getBorderType() == BorderType::Circle) {
        auto aCircle = std::static_pointer_cast<CircleBorder>(a);
        return std::make_shared<StadiumToCircleBorder>(
            BorderSide::lerp(aCircle->side_, side_, t),
            1.0 - t,
            aCircle->eccentricity()
        );
    }
    if (a && a->getBorderType() == BorderType::RoundedRectangle) {
        auto aRounded = std::static_pointer_cast<RoundedRectangleBorder>(a);
        return std::make_shared<StadiumToRoundedRectangleBorder>(
            BorderSide::lerp(aRounded->side_, side_, t),
            aRounded->borderRadius(),
            1.0 - t
        );
    }
    return ShapeBorder::lerpFrom(a, t);
}

std::shared_ptr<ShapeBorder> StadiumBorder::lerpTo(std::shared_ptr<ShapeBorder> b, double t) {
    if (b && b->getBorderType() == BorderType::Stadium) {
        auto bStadium = std::static_pointer_cast<StadiumBorder>(b);
        return std::make_shared<StadiumBorder>(BorderSide::lerp(side_, bStadium->side_, t));
    }
    if (b && b->getBorderType() == BorderType::Circle) {
        auto bCircle = std::static_pointer_cast<CircleBorder>(b);
        return std::make_shared<StadiumToCircleBorder>(
            BorderSide::lerp(side_, bCircle->side_, t),
            t,
            bCircle->eccentricity()
        );
    }
    if (b && b->getBorderType() == BorderType::RoundedRectangle) {
        auto bRounded = std::static_pointer_cast<RoundedRectangleBorder>(b);
        return std::make_shared<StadiumToRoundedRectangleBorder>(
            BorderSide::lerp(side_, bRounded->side_, t),
            bRounded->borderRadius(),
            t
        );
    }
    return ShapeBorder::lerpTo(b, t);
}

std::shared_ptr<OutlinedBorder> StadiumBorder::copyWith(const BorderSide& side) {
    return std::make_shared<StadiumBorder>(side);
}

fml::RefPtr<Path> StadiumBorder::getInnerPath(const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    Radius radius = Radius(rect.shortestSide() / 2.0);
    RRect borderRect = RRect::fromRectAndRadius(rect, radius);
    RRect adjustedRect = borderRect.deflate(side_.getStrokeInset());
    fml::RefPtr<Path> path = fml::MakeRefCounted<Path>();
    path->addRRect(convertToFlutterRRect(adjustedRect));
    return path;
}

fml::RefPtr<Path> StadiumBorder::getOuterPath(const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    Radius radius = Radius(rect.shortestSide() / 2.0);
    fml::RefPtr<Path> path = fml::MakeRefCounted<Path>();
    path->addRRect(convertToFlutterRRect(RRect::fromRectAndRadius(rect, radius)));
    return path;
}

void StadiumBorder::paintInterior(flutter::Canvas& canvas, const Rect& rect, const Paint& paint,
                                  const std::optional<TextDirection>& textDirection) const {
    Radius radius = Radius(rect.shortestSide() / 2.0);
    canvas.drawRRect2(RRect::fromRectAndRadius(rect, radius), paint);
}

void StadiumBorder::paint(flutter::Canvas& canvas, const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    switch (side_.style_) {
        case BorderStyle::none:
            break;
        case BorderStyle::solid:
            Radius radius = Radius(rect.shortestSide() / 2.0);
            RRect borderRect = RRect::fromRectAndRadius(rect, radius);
            canvas.drawRRect2(borderRect.inflate(side_.getStrokeOffset() / 2.0), side_.toPaint());
            break;
    }
}

bool StadiumBorder::operator==(const ShapeBorder& other) const {
    if (other.getBorderType() != BorderType::Stadium) {
        return false;
    }
    const StadiumBorder& otherStadium = static_cast<const StadiumBorder&>(other);
    return side_ == otherStadium.side_;
}

size_t StadiumBorder::getHashCode() const {
    size_t seed = 0;
    hash_combine(seed, side_.getHashCode());
    return seed;
}

std::string StadiumBorder::toString() const {
    std::ostringstream oss;
    oss << "StadiumBorder(" << side_.toString() << ")";
    return oss.str();
}

// StadiumToCircleBorder Implementation
StadiumToCircleBorder::StadiumToCircleBorder(const BorderSide& side, double circularity, double eccentricity)
    : OutlinedBorder(side), circularity_(circularity), eccentricity_(eccentricity) {}

std::shared_ptr<ShapeBorder> StadiumToCircleBorder::scale(double t) {
    return std::make_shared<StadiumToCircleBorder>(
        side_.scale(t),
        t,
        eccentricity_
    );
}

std::shared_ptr<ShapeBorder> StadiumToCircleBorder::lerpFrom(std::shared_ptr<ShapeBorder> a, double t) {
    if (a && a->getBorderType() == BorderType::Stadium) {
        auto aStadium = std::static_pointer_cast<StadiumBorder>(a);
        return std::make_shared<StadiumToCircleBorder>(
            BorderSide::lerp(aStadium->side_, side_, t),
            circularity_ * t,
            eccentricity_
        );
    }
    if (a && a->getBorderType() == BorderType::Circle) {
        auto aCircle = std::static_pointer_cast<CircleBorder>(a);
        return std::make_shared<StadiumToCircleBorder>(
            BorderSide::lerp(aCircle->side_, side_, t),
            circularity_ + (1.0 - circularity_) * (1.0 - t),
            aCircle->eccentricity()
        );
    }
    if (a && a->getBorderType() == BorderType::StadiumToCircle) {
        auto aStadiumToCircle = std::static_pointer_cast<StadiumToCircleBorder>(a);
        return std::make_shared<StadiumToCircleBorder>(
            BorderSide::lerp(aStadiumToCircle->side_, side_, t),
            lerpDouble(aStadiumToCircle->circularity_, circularity_, t),
            lerpDouble(aStadiumToCircle->eccentricity_, eccentricity_, t)
        );
    }
    return ShapeBorder::lerpFrom(a, t);
}

std::shared_ptr<ShapeBorder> StadiumToCircleBorder::lerpTo(std::shared_ptr<ShapeBorder> b, double t) {
    if (b && b->getBorderType() == BorderType::Stadium) {
        auto bStadium = std::static_pointer_cast<StadiumBorder>(b);
        return std::make_shared<StadiumToCircleBorder>(
            BorderSide::lerp(side_, bStadium->side_, t),
            circularity_ * (1.0 - t),
            eccentricity_
        );
    }
    if (b && b->getBorderType() == BorderType::Circle) {
        auto bCircle = std::static_pointer_cast<CircleBorder>(b);
        return std::make_shared<StadiumToCircleBorder>(
            BorderSide::lerp(side_, bCircle->side_, t),
            circularity_ + (1.0 - circularity_) * t,
            bCircle->eccentricity()
        );
    }
    if (b && b->getBorderType() == BorderType::StadiumToCircle) {
        auto bStadiumToCircle = std::static_pointer_cast<StadiumToCircleBorder>(b);
        return std::make_shared<StadiumToCircleBorder>(
            BorderSide::lerp(side_, bStadiumToCircle->side_, t),
            lerpDouble(circularity_, bStadiumToCircle->circularity_, t),
            lerpDouble(eccentricity_, bStadiumToCircle->eccentricity_, t)
        );
    }
    return ShapeBorder::lerpTo(b, t);
}

std::shared_ptr<OutlinedBorder> StadiumToCircleBorder::copyWith(const BorderSide& side) {
    return std::make_shared<StadiumToCircleBorder>(side, circularity_, eccentricity_);
}

Rect StadiumToCircleBorder::adjustRect(const Rect& rect) const {
    if (circularity_ == 0.0 || rect.width() == rect.height()) {
        return rect;
    }
    if (rect.width() < rect.height()) {
        double partialDelta = (rect.height() - rect.width()) / 2.0;
        double delta = circularity_ * partialDelta * (1.0 - eccentricity_);
        return Rect::fromLTRB(rect.left, rect.top + delta, rect.right, rect.bottom - delta);
    } else {
        double partialDelta = (rect.width() - rect.height()) / 2.0;
        double delta = circularity_ * partialDelta * (1.0 - eccentricity_);
        return Rect::fromLTRB(rect.left + delta, rect.top, rect.right - delta, rect.bottom);
    }
}

std::shared_ptr<BorderRadiusGeometry> StadiumToCircleBorder::adjustBorderRadius(const Rect& rect) const {
    auto circleRadius = std::make_shared<BorderRadius>(Radius(rect.shortestSide() / 2.0));
    if (eccentricity_ != 0.0) {
        if (rect.width() < rect.height()) {
            return BorderRadius::lerp(
                circleRadius,
                std::make_shared<BorderRadius>(Radius(rect.width() / 2.0, (0.5 + eccentricity_ / 2.0) * rect.height() / 2.0)),
                circularity_
            );
        } else {
            return BorderRadius::lerp(
                circleRadius,
                std::make_shared<BorderRadius>(Radius((0.5 + eccentricity_ / 2.0) * rect.width() / 2.0, rect.height() / 2.0)),
                circularity_
            );
        }
    }
    return circleRadius;
}

fml::RefPtr<Path> StadiumToCircleBorder::getInnerPath(const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    fml::RefPtr<Path> path = fml::MakeRefCounted<Path>();
    // path->addRRect(adjustBorderRadius(rect).toRRect(adjustRect(rect)).deflate(side_.getStrokeInset()));
    return path;
}

fml::RefPtr<Path> StadiumToCircleBorder::getOuterPath(const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    fml::RefPtr<Path> path = fml::MakeRefCounted<Path>();
    // path->addRRect(adjustBorderRadius(rect).toRRect(adjustRect(rect)));
    return path;
}

void StadiumToCircleBorder::paintInterior(flutter::Canvas& canvas, const Rect& rect, const Paint& paint,
                                          const std::optional<TextDirection>& textDirection) const {
    BorderRadius* borderRadius = static_cast<BorderRadius*>(adjustBorderRadius(rect).get());
    canvas.drawRRect2(borderRadius->toRRect(adjustRect(rect)), paint);
}

void StadiumToCircleBorder::paint(flutter::Canvas& canvas, const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    switch (side_.style_) {
        case BorderStyle::none:
            break;
        case BorderStyle::solid:
            Radius radius = Radius(rect.shortestSide() / 2.0);
            RRect borderRect = RRect::fromRectAndRadius(rect, radius);
            canvas.drawRRect2(borderRect.inflate(side_.getStrokeOffset() / 2.0), side_.toPaint());
            break;
    }
}

bool StadiumToCircleBorder::operator==(const ShapeBorder& other) const {
    if (other.getBorderType() != BorderType::StadiumToCircle) {
        return false;
    }
    const StadiumToCircleBorder& otherStadiumToCircle = static_cast<const StadiumToCircleBorder&>(other);
    return side_ == otherStadiumToCircle.side_ && circularity_ == otherStadiumToCircle.circularity_;
}

size_t StadiumToCircleBorder::getHashCode() const {
    size_t seed = 0;
    hash_combine(seed, side_.getHashCode());
    hash_combine(seed, circularity_);
    return seed;
}

std::string StadiumToCircleBorder::toString() const {
    std::ostringstream oss;
    oss << "StadiumBorder(" << side_.toString() << ", " << (circularity_ * 100.0) << "% of the way to being a CircleBorder";
    if (eccentricity_ != 0.0) {
        oss << " that is " << (eccentricity_ * 100.0) << "% oval";
    }
    oss << ")";
    return oss.str();
}

// StadiumToRoundedRectangleBorder Implementation
StadiumToRoundedRectangleBorder::StadiumToRoundedRectangleBorder(const BorderSide& side, const BorderRadius& borderRadius, double rectilinearity)
    : OutlinedBorder(side), borderRadius_(borderRadius), rectilinearity_(rectilinearity) {}

std::shared_ptr<ShapeBorder> StadiumToRoundedRectangleBorder::scale(double t) {
    auto scaledRadius = borderRadius_ * t; // Returns shared_ptr<BorderRadiusGeometry>
    return std::make_shared<StadiumToRoundedRectangleBorder>(
        side_.scale(t),
        *std::static_pointer_cast<BorderRadius>(scaledRadius),
        t
    );
}

std::shared_ptr<ShapeBorder> StadiumToRoundedRectangleBorder::lerpFrom(std::shared_ptr<ShapeBorder> a, double t) {
    if (a && a->getBorderType() == BorderType::Stadium) {
        auto aStadium = std::static_pointer_cast<StadiumBorder>(a);
        return std::make_shared<StadiumToRoundedRectangleBorder>(
            BorderSide::lerp(aStadium->side_, side_, t),
            borderRadius_,
            rectilinearity_ * t
        );
    }
    if (a && a->getBorderType() == BorderType::RoundedRectangle) {
        auto aRounded = std::static_pointer_cast<RoundedRectangleBorder>(a);
        return std::make_shared<StadiumToRoundedRectangleBorder>(
            BorderSide::lerp(aRounded->side_, side_, t),
            borderRadius_,
            rectilinearity_ + (1.0 - rectilinearity_) * (1.0 - t)
        );
    }
    if (a && a->getBorderType() == BorderType::StadiumToRoundedRectangle) {
        auto aStadiumToRounded = std::static_pointer_cast<StadiumToRoundedRectangleBorder>(a);
        auto lerpedRadius = BorderRadiusGeometry::lerp(
            std::make_shared<BorderRadius>(aStadiumToRounded->borderRadius()),
            std::make_shared<BorderRadius>(borderRadius_),
            t
        );
        return std::make_shared<StadiumToRoundedRectangleBorder>(
            BorderSide::lerp(aStadiumToRounded->side_, side_, t),
            lerpedRadius ? *std::static_pointer_cast<BorderRadius>(lerpedRadius) : BorderRadius::zero,
            lerpDouble(aStadiumToRounded->rectilinearity_, rectilinearity_, t)
        );
    }
    return ShapeBorder::lerpFrom(a, t);
}

std::shared_ptr<ShapeBorder> StadiumToRoundedRectangleBorder::lerpTo(std::shared_ptr<ShapeBorder> b, double t) {
    if (b && b->getBorderType() == BorderType::Stadium) {
        auto bStadium = std::static_pointer_cast<StadiumBorder>(b);
        return std::make_shared<StadiumToRoundedRectangleBorder>(
            BorderSide::lerp(side_, bStadium->side_, t),
            borderRadius_,
            rectilinearity_ * (1.0 - t)
        );
    }
    if (b && b->getBorderType() == BorderType::RoundedRectangle) {
        auto bRounded = std::static_pointer_cast<RoundedRectangleBorder>(b);
        return std::make_shared<StadiumToRoundedRectangleBorder>(
            BorderSide::lerp(side_, bRounded->side_, t),
            borderRadius_,
            rectilinearity_ + (1.0 - rectilinearity_) * t
        );
    }
    if (b && b->getBorderType() == BorderType::StadiumToRoundedRectangle) {
        auto bStadiumToRounded = std::static_pointer_cast<StadiumToRoundedRectangleBorder>(b);
        auto lerpedRadius = BorderRadiusGeometry::lerp(
            std::make_shared<BorderRadius>(borderRadius_),
            std::make_shared<BorderRadius>(bStadiumToRounded->borderRadius()),
            t
        );
        return std::make_shared<StadiumToRoundedRectangleBorder>(
            BorderSide::lerp(side_, bStadiumToRounded->side_, t),
            lerpedRadius ? *std::static_pointer_cast<BorderRadius>(lerpedRadius) : BorderRadius::zero,
            lerpDouble(rectilinearity_, bStadiumToRounded->rectilinearity_, t)
        );
    }
    return ShapeBorder::lerpTo(b, t);
}

std::shared_ptr<OutlinedBorder> StadiumToRoundedRectangleBorder::copyWith(const BorderSide& side) {
    return std::make_shared<StadiumToRoundedRectangleBorder>(side, borderRadius_, rectilinearity_);
}

std::shared_ptr<BorderRadiusGeometry> StadiumToRoundedRectangleBorder::adjustBorderRadius(const Rect& rect) const {
    auto lerpedRadius = BorderRadiusGeometry::lerp(
        std::make_shared<BorderRadius>(borderRadius_),
        std::make_shared<BorderRadius>(Radius(rect.shortestSide() / 2.0)),
        1.0 - rectilinearity_
    );
    return lerpedRadius ? std::static_pointer_cast<BorderRadius>(lerpedRadius) : std::make_shared<BorderRadius>(borderRadius_);
}

fml::RefPtr<Path> StadiumToRoundedRectangleBorder::getInnerPath(const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    // RRect borderRect = adjustBorderRadius(rect).toRRect(rect);
    // RRect adjustedRect = borderRect.deflate(side_.getStrokeInset());
    fml::RefPtr<Path> path = fml::MakeRefCounted<Path>();
    // path->addRRect(adjustedRect);
    return path;
}

fml::RefPtr<Path> StadiumToRoundedRectangleBorder::getOuterPath(const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    fml::RefPtr<Path> path = fml::MakeRefCounted<Path>();
    std::shared_ptr<BorderRadiusGeometry> adjustedBorderRadius = adjustBorderRadius(rect);
    BorderRadius* borderRadius = static_cast<BorderRadius*>(adjustedBorderRadius.get());
    path->addRRect(convertToFlutterRRect(borderRadius->toRRect(rect)));
    return path;
}

void StadiumToRoundedRectangleBorder::paintInterior(flutter::Canvas& canvas, const Rect& rect, const Paint& paint,
                                                    const std::optional<TextDirection>& textDirection) const {
    std::shared_ptr<BorderRadiusGeometry> adjustedBorderRadius = adjustBorderRadius(rect);
    BorderRadius* borderRadius = static_cast<BorderRadius*>(adjustedBorderRadius.get());
    if (*borderRadius == BorderRadius::zero) {
        canvas.drawRect2(rect, paint);
    } else {
        canvas.drawRRect2(borderRadius->toRRect(rect), paint);
    }
}

void StadiumToRoundedRectangleBorder::paint(flutter::Canvas& canvas, const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    switch (side_.style_) {
        case BorderStyle::none:
            break;
        case BorderStyle::solid:
            std::shared_ptr<BorderRadiusGeometry> adjustedBorderRadius = adjustBorderRadius(rect);
            BorderRadius* borderRadius = static_cast<BorderRadius*>(adjustedBorderRadius.get());
            RRect borderRect = borderRadius->toRRect(rect);
            canvas.drawRRect2(borderRect.inflate(side_.getStrokeOffset() / 2.0), side_.toPaint());
            break;
    }
}

bool StadiumToRoundedRectangleBorder::operator==(const ShapeBorder& other) const {
    if (other.getBorderType() != BorderType::StadiumToRoundedRectangle) {
        return false;
    }
    const StadiumToRoundedRectangleBorder& otherStadiumToRounded = static_cast<const StadiumToRoundedRectangleBorder&>(other);
    return side_ == otherStadiumToRounded.side_ &&
           borderRadius_ == otherStadiumToRounded.borderRadius_ &&
           rectilinearity_ == otherStadiumToRounded.rectilinearity_;
}

size_t StadiumToRoundedRectangleBorder::getHashCode() const {
    size_t seed = 0;
    hash_combine(seed, side_.getHashCode());
    hash_combine(seed, borderRadius_.hashCode());
    hash_combine(seed, rectilinearity_);
    return seed;
}

std::string StadiumToRoundedRectangleBorder::toString() const {
    std::ostringstream oss;
    oss << "StadiumBorder(" << side_.toString() << ", " << borderRadius_.toString() << ", "
        << (rectilinearity_ * 100.0) << "% of the way to being a RoundedRectangleBorder)";
    return oss.str();
}

} // namespace keels