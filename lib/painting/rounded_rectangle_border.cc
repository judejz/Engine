#include "rounded_rectangle_border.h"
#include "circle_border.h"
#include "gradient.h"
#include <flutter/lib/base/lerp.h> // For lerpDouble
#include "flutter/lib/ui/tools.h"
#include <sstream>
#include <cmath>

namespace keels {

// RoundedRectangleBorder Implementation
RoundedRectangleBorder::RoundedRectangleBorder(const BorderSide& side, const BorderRadius& borderRadius)
    : OutlinedBorder(side), borderRadius_(borderRadius) {}

std::shared_ptr<ShapeBorder> RoundedRectangleBorder::scale(double t) {
    auto scaledRadius = borderRadius_ * t; // Returns shared_ptr<BorderRadiusGeometry>
    return std::make_shared<RoundedRectangleBorder>(
        side_.scale(t),
        *std::static_pointer_cast<BorderRadius>(scaledRadius)
    );
}

std::shared_ptr<ShapeBorder> RoundedRectangleBorder::lerpFrom(std::shared_ptr<ShapeBorder> a, double t) {
    if (a && a->getBorderType() == BorderType::RoundedRectangle) {
        auto aRounded = std::static_pointer_cast<RoundedRectangleBorder>(a);
        auto lerpedRadius = BorderRadiusGeometry::lerp(
            std::make_shared<BorderRadius>(aRounded->borderRadius()),
            std::make_shared<BorderRadius>(borderRadius_),
            t
        );
        return std::make_shared<RoundedRectangleBorder>(
            BorderSide::lerp(aRounded->side_, side_, t),
            lerpedRadius ? *std::static_pointer_cast<BorderRadius>(lerpedRadius) : BorderRadius::zero
        );
    }
    if (a && a->getBorderType() == BorderType::Circle) {
        auto aCircle = std::static_pointer_cast<CircleBorder>(a);
        return std::make_shared<RoundedRectangleToCircleBorder>(
            BorderSide::lerp(aCircle->side_, side_, t),
            borderRadius_,
            1.0 - t,
            aCircle->eccentricity()
        );
    }
    return ShapeBorder::lerpFrom(a, t);
}

std::shared_ptr<ShapeBorder> RoundedRectangleBorder::lerpTo(std::shared_ptr<ShapeBorder> b, double t) {
    if (b && b->getBorderType() == BorderType::RoundedRectangle) {
        auto bRounded = std::static_pointer_cast<RoundedRectangleBorder>(b);
        auto lerpedRadius = BorderRadiusGeometry::lerp(
            std::make_shared<BorderRadius>(borderRadius_),
            std::make_shared<BorderRadius>(bRounded->borderRadius()),
            t
        );
        return std::make_shared<RoundedRectangleBorder>(
            BorderSide::lerp(side_, bRounded->side_, t),
            lerpedRadius ? *std::static_pointer_cast<BorderRadius>(lerpedRadius) : BorderRadius::zero
        );
    }
    if (b && b->getBorderType() == BorderType::Circle) {
        auto bCircle = std::static_pointer_cast<CircleBorder>(b);
        return std::make_shared<RoundedRectangleToCircleBorder>(
            BorderSide::lerp(side_, bCircle->side_, t),
            borderRadius_,
            t,
            bCircle->eccentricity()
        );
    }
    return ShapeBorder::lerpTo(b, t);
}

std::shared_ptr<OutlinedBorder> RoundedRectangleBorder::copyWith(const BorderSide& side) {
    return std::make_shared<RoundedRectangleBorder>(side, borderRadius_);
}

std::shared_ptr<OutlinedBorder> RoundedRectangleBorder::copyWith(std::optional<BorderSide> side, std::optional<BorderRadius> radius) {
    auto bd = side.value_or(side_);
    auto rd = radius.value_or(borderRadius_);
    return std::make_shared<RoundedRectangleBorder>(bd, rd);
}

fml::RefPtr<Path> RoundedRectangleBorder::getInnerPath(const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    RRect borderRect = borderRadius_.resolve(textDirection.value_or(TextDirection::LTR))->toRRect(rect);
    auto adjustedRect = borderRect.deflate(side_.getStrokeInset());
    fml::RefPtr<Path> path = fml::MakeRefCounted<Path>();
    path->addRRect(convertToFlutterRRect(adjustedRect));
    return path;
}

fml::RefPtr<Path> RoundedRectangleBorder::getOuterPath(const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    fml::RefPtr<Path> path = fml::MakeRefCounted<Path>();
    auto flutterRrect = convertToFlutterRRect(borderRadius_.resolve(textDirection.value_or(TextDirection::LTR))->toRRect(rect));
    path->addRRect(flutterRrect);
    return path;
}

void RoundedRectangleBorder::paintInterior(flutter::Canvas& canvas, const Rect& rect, const Paint& paint,
                                           const std::optional<TextDirection>& textDirection) const {
    if (borderRadius_ == BorderRadius::zero) {
        canvas.drawRect(rect, paint);
    } else {
        canvas.drawRRect(borderRadius_.resolve(textDirection.value_or(TextDirection::LTR))->toRRect(rect), paint);
    }
}

void RoundedRectangleBorder::paint(flutter::Canvas& canvas, const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    switch (side_.style_) {
        case BorderStyle::none:
            break;
        case BorderStyle::solid:
            if (side_.width_ == 0.0) {
                canvas.drawRRect(borderRadius_.resolve(textDirection.value_or(TextDirection::LTR))->toRRect(rect), side_.toPaint());
            } else {
                Paint paint;
                paint.setColor(std::make_shared<Color>(side_.color_));
                RRect borderRect = borderRadius_.resolve(textDirection.value_or(TextDirection::LTR))->toRRect(rect);
                RRect inner = borderRect.deflate(side_.getStrokeInset());
                RRect outer = borderRect.inflate(side_.getStrokeOutset());
                canvas.drawDRRect(outer, inner, paint);
            }
            break;
    }
}

bool RoundedRectangleBorder::operator==(const ShapeBorder& other) const {
    if (other.getBorderType() != BorderType::RoundedRectangle) {
        return false;
    }
    const RoundedRectangleBorder& otherRounded = static_cast<const RoundedRectangleBorder&>(other);
    return side_ == otherRounded.side_ && borderRadius_ == otherRounded.borderRadius_;
}

size_t RoundedRectangleBorder::getHashCode() const {
    size_t seed = 0;
    hash_combine(seed, side_.getHashCode());
    hash_combine(seed, borderRadius_.hashCode());
    return seed;
}

std::string RoundedRectangleBorder::toString() const {
    std::ostringstream oss;
    oss << "RoundedRectangleBorder(" << side_.toString() << ", " << borderRadius_.toString() << ")";
    return oss.str();
}

// RoundedRectangleToCircleBorder Implementation
RoundedRectangleToCircleBorder::RoundedRectangleToCircleBorder(const BorderSide& side, const BorderRadius& borderRadius,
                                                               double circularity, double eccentricity)
    : OutlinedBorder(side), borderRadius_(borderRadius), circularity_(circularity), eccentricity_(eccentricity) {}

std::shared_ptr<ShapeBorder> RoundedRectangleToCircleBorder::scale(double t) {
    auto scaledRadius = borderRadius_ * t; // Returns shared_ptr<BorderRadiusGeometry>
    return std::make_shared<RoundedRectangleToCircleBorder>(
        side_.scale(t),
        *std::static_pointer_cast<BorderRadius>(scaledRadius),
        t,
        eccentricity_
    );
}

std::shared_ptr<ShapeBorder> RoundedRectangleToCircleBorder::lerpFrom(std::shared_ptr<ShapeBorder> a, double t) {
    if (a && a->getBorderType() == BorderType::RoundedRectangle) {
        auto aRounded = std::static_pointer_cast<RoundedRectangleBorder>(a);
        auto lerpedRadius = BorderRadiusGeometry::lerp(
            std::make_shared<BorderRadius>(aRounded->borderRadius()),
            std::make_shared<BorderRadius>(borderRadius_),
            t
        );
        return std::make_shared<RoundedRectangleToCircleBorder>(
            BorderSide::lerp(aRounded->side_, side_, t),
            lerpedRadius ? *std::static_pointer_cast<BorderRadius>(lerpedRadius) : BorderRadius::zero,
            circularity_ * t,
            eccentricity_
        );
    }
    if (a && a->getBorderType() == BorderType::Circle) {
        auto aCircle = std::static_pointer_cast<CircleBorder>(a);
        return std::make_shared<RoundedRectangleToCircleBorder>(
            BorderSide::lerp(aCircle->side_, side_, t),
            borderRadius_,
            circularity_ + (1.0 - circularity_) * (1.0 - t),
            aCircle->eccentricity()
        );
    }
    if (a && a->getBorderType() == BorderType::RoundedRectangleToCircle) {
        auto aRoundedToCircle = std::static_pointer_cast<RoundedRectangleToCircleBorder>(a);
        auto lerpedRadius = BorderRadiusGeometry::lerp(
            std::make_shared<BorderRadius>(aRoundedToCircle->borderRadius()),
            std::make_shared<BorderRadius>(borderRadius_),
            t
        );
        return std::make_shared<RoundedRectangleToCircleBorder>(
            BorderSide::lerp(aRoundedToCircle->side_, side_, t),
            lerpedRadius ? *std::static_pointer_cast<BorderRadius>(lerpedRadius) : BorderRadius::zero,
            lerpDouble(aRoundedToCircle->circularity_, circularity_, t),
            eccentricity_
        );
    }
    return ShapeBorder::lerpFrom(a, t);
}

std::shared_ptr<ShapeBorder> RoundedRectangleToCircleBorder::lerpTo(std::shared_ptr<ShapeBorder> b, double t) {
    if (b && b->getBorderType() == BorderType::RoundedRectangle) {
        auto bRounded = std::static_pointer_cast<RoundedRectangleBorder>(b);
        auto lerpedRadius = BorderRadiusGeometry::lerp(
            std::make_shared<BorderRadius>(borderRadius_),
            std::make_shared<BorderRadius>(bRounded->borderRadius()),
            t
        );
        return std::make_shared<RoundedRectangleToCircleBorder>(
            BorderSide::lerp(side_, bRounded->side_, t),
            lerpedRadius ? *std::static_pointer_cast<BorderRadius>(lerpedRadius) : BorderRadius::zero,
            circularity_ * (1.0 - t),
            eccentricity_
        );
    }
    if (b && b->getBorderType() == BorderType::Circle) {
        auto bCircle = std::static_pointer_cast<CircleBorder>(b);
        return std::make_shared<RoundedRectangleToCircleBorder>(
            BorderSide::lerp(side_, bCircle->side_, t),
            borderRadius_,
            circularity_ + (1.0 - circularity_) * t,
            bCircle->eccentricity()
        );
    }
    if (b && b->getBorderType() == BorderType::RoundedRectangleToCircle) {
        auto bRoundedToCircle = std::static_pointer_cast<RoundedRectangleToCircleBorder>(b);
        auto lerpedRadius = BorderRadiusGeometry::lerp(
            std::make_shared<BorderRadius>(borderRadius_),
            std::make_shared<BorderRadius>(bRoundedToCircle->borderRadius()),
            t
        );
        return std::make_shared<RoundedRectangleToCircleBorder>(
            BorderSide::lerp(side_, bRoundedToCircle->side_, t),
            lerpedRadius ? *std::static_pointer_cast<BorderRadius>(lerpedRadius) : BorderRadius::zero,
            lerpDouble(circularity_, bRoundedToCircle->circularity_, t),
            eccentricity_
        );
    }
    return ShapeBorder::lerpTo(b, t);
}

std::shared_ptr<OutlinedBorder> RoundedRectangleToCircleBorder::copyWith(const BorderSide& side) {
    return std::make_shared<RoundedRectangleToCircleBorder>(side, borderRadius_, circularity_, eccentricity_);
}

Rect RoundedRectangleToCircleBorder::adjustRect(const Rect& rect) const {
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

std::shared_ptr<BorderRadiusGeometry> RoundedRectangleToCircleBorder::adjustBorderRadius(const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    auto resolvedRadius = borderRadius_.resolve(textDirection.value_or(TextDirection::LTR));
    if (circularity_ == 0.0) {
        return resolvedRadius;
    }
    if (eccentricity_ != 0.0) {
        if (rect.width() < rect.height()) {
            return BorderRadius::lerp(
                resolvedRadius,
                std::make_shared<BorderRadius>(Radius(rect.width() / 2.0, (0.5 + eccentricity_ / 2.0) * rect.height() / 2.0)),
                circularity_
            );
        } else {
            return BorderRadius::lerp(
                resolvedRadius,
                std::make_shared<BorderRadius>(Radius((0.5 + eccentricity_ / 2.0) * rect.width() / 2.0, rect.height() / 2.0)),
                circularity_
            );
        }
    }
    return BorderRadius::lerp(resolvedRadius, std::make_shared<BorderRadius>(Radius(rect.shortestSide() / 2.0)), circularity_);
}

fml::RefPtr<Path> RoundedRectangleToCircleBorder::getInnerPath(const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    RRect borderRect = borderRadius_.resolve(textDirection.value_or(TextDirection::LTR))->toRRect(rect);
    RRect adjustedRect = borderRect.deflate(side_.getStrokeInset());
    fml::RefPtr<Path> path = fml::MakeRefCounted<Path>();
    path->addRRect(convertToFlutterRRect(adjustedRect));
    return path;
}

fml::RefPtr<Path> RoundedRectangleToCircleBorder::getOuterPath(const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    fml::RefPtr<Path> path = fml::MakeRefCounted<Path>();
    BorderRadius* borderRadius = static_cast<BorderRadius*>(adjustBorderRadius(rect, textDirection).get());
    path->addRRect(convertToFlutterRRect(borderRadius->toRRect(adjustRect(rect))));
    return path;
}

void RoundedRectangleToCircleBorder::paintInterior(flutter::Canvas& canvas, const Rect& rect, const Paint& paint,
                                                   const std::optional<TextDirection>& textDirection) const {
    std::shared_ptr<BorderRadiusGeometry> adjustedBorderRadius = adjustBorderRadius(rect, textDirection);
    BorderRadius* borderRadius = static_cast<BorderRadius*>(adjustedBorderRadius.get());
    if (*borderRadius == BorderRadius::zero) {
        canvas.drawRect(rect, paint);
    } else {
        canvas.drawRRect(borderRadius->toRRect(adjustRect(rect)), paint);
    }
}

void RoundedRectangleToCircleBorder::paint(flutter::Canvas& canvas, const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    switch (side_.style_) {
        case BorderStyle::none:
            break;
        case BorderStyle::solid:
            if (side_.width_ == 0.0) {
                RRect rrect = borderRadius_.resolve(textDirection.value_or(TextDirection::LTR))->toRRect(rect);
                canvas.drawRRect(rrect, side_.toPaint());
            } else {
                Paint paint;
                paint.setColor(std::make_shared<Color>(side_.color_));
                RRect borderRect = borderRadius_.resolve(textDirection.value_or(TextDirection::LTR))->toRRect(rect);
                RRect inner = borderRect.deflate(side_.getStrokeInset());
                RRect outer = borderRect.inflate(side_.getStrokeOutset());
                canvas.drawDRRect(outer, inner, paint);
            }
            break;
    }
}

bool RoundedRectangleToCircleBorder::operator==(const ShapeBorder& other) const {
    if (other.getBorderType() != BorderType::RoundedRectangleToCircle) {
        return false;
    }
    const RoundedRectangleToCircleBorder& otherRoundedToCircle = static_cast<const RoundedRectangleToCircleBorder&>(other);
    return side_ == otherRoundedToCircle.side_ &&
           borderRadius_ == otherRoundedToCircle.borderRadius_ &&
           circularity_ == otherRoundedToCircle.circularity_;
}

size_t RoundedRectangleToCircleBorder::getHashCode() const {
    size_t seed = 0;
    hash_combine(seed, side_.getHashCode());
    hash_combine(seed, borderRadius_.hashCode());
    hash_combine(seed, circularity_);
    return seed;
}

std::string RoundedRectangleToCircleBorder::toString() const {
    std::ostringstream oss;
    oss << "RoundedRectangleBorder(" << side_.toString() << ", " << borderRadius_.toString() << ", "
        << (circularity_ * 100.0) << "% of the way to being a CircleBorder";
    if (eccentricity_ != 0.0) {
        oss << " that is " << (eccentricity_ * 100.0) << "% oval";
    }
    oss << ")";
    return oss.str();
}

} // namespace keels
