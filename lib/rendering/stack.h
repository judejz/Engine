#ifndef FLUTTER_LIB_RENDERING_STACK_H
#define FLUTTER_LIB_RENDERING_STACK_H

#include <cmath>
#include <optional>
#include <string>
#include <tuple>

#include "flutter/lib/rendering/box.h"
#include "flutter/lib/rendering/layer.h"
#include "flutter/lib/rendering/layout_helper.h"
#include "flutter/lib/rendering/object.h"

namespace keels {

/// An immutable 2D, axis-aligned, floating-point rectangle whose coordinates
/// are given relative to another rectangle's edges, known as the container.
/// Since the dimensions of the rectangle are relative to those of the
/// container, this class has no width and height members. To determine the
/// width or height of the rectangle, convert it to a [Rect] using [toRect()]
/// (passing the container's own Rect), and then examine that object.
class RelativeRect {
public:
    /// Creates a RelativeRect with the given values.
    constexpr RelativeRect(double left, double top, double right, double bottom) noexcept
        : left(left), top(top), right(right), bottom(bottom) {}

    /// Creates a RelativeRect from a Rect and a Size. The Rect (first argument)
    /// and the RelativeRect (the output) are in the coordinate space of the
    /// rectangle described by the Size, with 0,0 being at the top left.
    static RelativeRect fromSize(const Rect& rect, const Size& container) {
        return {
            rect.left,
            rect.top,
            container.width() - rect.right,
            container.height() - rect.bottom
        };
    }

    /// Creates a RelativeRect from two Rects. The second Rect provides the
    /// container, the first provides the rectangle, in the same coordinate space,
    /// that is to be converted to a RelativeRect. The output will be in the
    /// container's coordinate space.
    ///
    /// For example, if the top left of the rect is at 0,0, and the top left of
    /// the container is at 100,100, then the top left of the output will be at
    /// -100,-100.
    ///
    /// If the first rect is actually in the container's coordinate space, then
    /// use [RelativeRect.fromSize] and pass the container's size as the second
    /// argument instead.
    static RelativeRect fromRect(const Rect& rect, const Rect& container) {
        return {
            rect.left - container.left,
            rect.top - container.top,
            container.right - rect.right,
            container.bottom - rect.bottom
        };
    }

    /// Creates a RelativeRect from horizontal position using `start` and `end`
    /// rather than `left` and `right`.
    ///
    /// If `textDirection` is [TextDirection.rtl], then the `start` argument is
    /// used for the [right] property and the `end` argument is used for the
    /// [left] property. Otherwise, if `textDirection` is [TextDirection.ltr],
    /// then the `start` argument is used for the [left] property and the `end`
    /// argument is used for the [right] property.
    static RelativeRect fromDirectional(
        TextDirection textDirection,
        double start,
        double top,
        double end,
        double bottom
    ) {
        const auto [left, right] = (textDirection == TextDirection::RTL)
            ? std::make_tuple(end, start)
            : std::make_tuple(start, end);
        return {left, top, right, bottom};
    }

    /// A rect that covers the entire container.
    static const RelativeRect fill;

    /// Returns whether any of the values are greater than zero.
    ///
    /// This corresponds to one of the sides ([left], [top], [right], or [bottom]) having
    /// some positive inset towards the center.
    constexpr bool hasInsets() const noexcept {
        return left > 0.0 || top > 0.0 || right > 0.0 || bottom > 0.0;
    }

    /// Returns a new rectangle object translated by the given offset.
    RelativeRect shift(const Offset& offset) const {
        return {
            left + offset.dx(),
            top + offset.dy(),
            right - offset.dx(),
            bottom - offset.dy()
        };
    }

    /// Returns a new rectangle with edges moved outwards by the given delta.
    RelativeRect inflate(double delta) const {
        return {left - delta, top - delta, right - delta, bottom - delta};
    }

    /// Returns a new rectangle with edges moved inwards by the given delta.
    RelativeRect deflate(double delta) const {
        return inflate(-delta);
    }

    /// Returns a new rectangle that is the intersection with another rectangle.
    RelativeRect intersect(const RelativeRect& other) const {
        return {
            std::max(left, other.left),
            std::max(top, other.top),
            std::max(right, other.right),
            std::max(bottom, other.bottom)
        };
    }

    // Convert this [RelativeRect] to a [Rect], in the coordinate space of the container.
    ///
    /// See also:
    ///
    ///  * [toSize], which returns the size part of the rect, based on the size of
    ///    the container.
    Rect toRect(const Rect& container) const {
        return Rect::fromLTRB(
            left,
            top,
            container.width() - right,
            container.height() - bottom
        );
    }

    /// Convert this [RelativeRect] to a [Size], assuming a container with the given size.
    ///
    /// See also:
    ///
    ///  * [toRect], which also computes the position relative to the container.
    Size toSize(const Size& container) const {
        return {
            container.width() - left - right,
            container.height() - top - bottom
        };
    }

    /// Linearly interpolate between two RelativeRects.
    ///
    /// If either rect is null, this function interpolates from [RelativeRect.fill].
    static std::optional<RelativeRect> lerp(
        const std::optional<RelativeRect>& a,
        const std::optional<RelativeRect>& b,
        double t
    ) {
        if (!a && !b) return std::nullopt;
        if (a == b) return a;

        const auto& base = a.value_or(fill);
        const auto& target = b.value_or(fill);
        
        return RelativeRect(
            lerpDouble(base.left, target.left, t),
            lerpDouble(base.top, target.top, t),
            lerpDouble(base.right, target.right, t),
            lerpDouble(base.bottom, target.bottom, t)
        );
    }

    /// Equality operator
    bool operator==(const RelativeRect& other) const noexcept {
        return left == other.left &&
                top == other.top &&
                right == other.right &&
                bottom == other.bottom;
    }

    /// String representation
    std::string toString() const {
        std::ostringstream oss;
        oss << "RelativeRect.fromLTRB("
            << std::fixed << std::setprecision(1)
            << left << ", " << top << ", " << right << ", " << bottom << ")";
        return oss.str();
    }

    // FIXME: constexpr requires C++20, using runtime computation for now

    /// Distance from the left side of the container to the left side of this rectangle.
    ///
    /// May be negative if the left side of the rectangle is outside of the container.
    const double left;

    /// Distance from the top side of the container to the top side of this rectangle.
    ///
    /// May be negative if the top side of the rectangle is outside of the container.
    const double top;

    /// Distance from the right side of the container to the right side of this rectangle.
    ///
    /// May be positive if the right side of the rectangle is outside of the container.
    const double right;

    /// Distance from the bottom side of the container to the bottom side of this rectangle.
    ///
    /// May be positive if the bottom side of the rectangle is outside of the container.
    const double bottom;

private:
    static double lerpDouble(double a, double b, double t) noexcept {
        return a + (b - a) * t;
    }
};

constexpr RelativeRect RelativeRect::fill{0.0, 0.0, 0.0, 0.0};

} // namespace keels

#endif // FLUTTER_LIB_RENDERING_STACK_H