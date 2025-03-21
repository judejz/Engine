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
#include "flutter/lib/ui/text_glyphinfo.h"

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

class StackParentData : public ContainerBoxParentData<RenderBox> {
public:
    /// The distance by which the child's top edge is inset from the top of the stack.
    std::optional<double> top;

    /// The distance by which the child's right edge is inset from the right of the stack.
    std::optional<double> right;

    /// The distance by which the child's bottom edge is inset from the bottom of the stack.
    std::optional<double> bottom;

    /// The distance by which the child's left edge is inset from the left of the stack.
    std::optional<double> left;

    /// The child's width.
    ///
    /// Ignored if both left and right are non-null.
    std::optional<double> width;

    /// The child's height.
    ///
    /// Ignored if both top and bottom are non-null.
    std::optional<double> height;

    // Get or set the current values in terms of a RelativeRect object.
    RelativeRect getRect() const;
    void setRect(const RelativeRect& value);

    /// Whether this child is considered positioned.
    ///
    /// A child is positioned if any of the top, right, bottom, or left properties
    /// are non-null. Positioned children do not factor into determining the size
    /// of the stack but are instead placed relative to the non-positioned
    /// children in the stack.
    bool isPositioned() const;

    std::string toString() const override;
};

/// How to size the non-positioned children of a [Stack].
///
/// This enum is used with [Stack.fit] and [RenderStack.fit] to control
/// how the [BoxConstraints] passed from the stack's parent to the stack's child
/// are adjusted.
///
/// See also:
///
///  * [Stack], the widget that uses this.
///  * [RenderStack], the render object that implements the stack algorithm.
enum class StackFit {
    /// The constraints passed to the stack from its parent are loosened.
    ///
    /// For example, if the stack has constraints that force it to 350x600, then
    /// this would allow the non-positioned children of the stack to have any
    /// width from zero to 350 and any height from zero to 600.
    ///
    /// See also:
    ///
    ///  * [Center], which loosens the constraints passed to its child and then
    ///    centers the child in itself.
    ///  * [BoxConstraints.loosen], which implements the loosening of box
    ///    constraints.
    LOOSE,
  
    /// The constraints passed to the stack from its parent are tightened to the
    /// biggest size allowed.
    ///
    /// For example, if the stack has loose constraints with a width in the range
    /// 10 to 100 and a height in the range 0 to 600, then the non-positioned
    /// children of the stack would all be sized as 100 pixels wide and 600 high.
    EXPAND,
  
    /// The constraints passed to the stack from its parent are passed unmodified
    /// to the non-positioned children.
    ///
    /// For example, if a [Stack] is an [Expanded] child of a [Row], the
    /// horizontal constraints will be tight and the vertical constraints will be
    /// loose.
    PASSTHROUGH,
};

/// Implements the stack layout algorithm.
///
/// In a stack layout, the children are positioned on top of each other in the
/// order in which they appear in the child list. First, the non-positioned
/// children (those with null values for top, right, bottom, and left) are
/// laid out and initially placed in the upper-left corner of the stack. The
/// stack is then sized to enclose all of the non-positioned children. If there
/// are no non-positioned children, the stack becomes as large as possible.
///
/// The final location of non-positioned children is determined by the alignment
/// parameter. The left of each non-positioned child becomes the
/// difference between the child's width and the stack's width scaled by
/// alignment.x. The top of each non-positioned child is computed
/// similarly and scaled by alignment.y. So if the alignment x and y properties
/// are 0.0 (the default) then the non-positioned children remain in the
/// upper-left corner. If the alignment x and y properties are 0.5 then the
/// non-positioned children are centered within the stack.
///
/// Next, the positioned children are laid out. If a child has top and bottom
/// values that are both non-null, the child is given a fixed height determined
/// by subtracting the sum of the top and bottom values from the height of the stack.
/// Similarly, if the child has right and left values that are both non-null,
/// the child is given a fixed width derived from the stack's width.
/// Otherwise, the child is given unbounded constraints in the non-fixed dimensions.
///
/// Once the child is laid out, the stack positions the child
/// according to the top, right, bottom, and left properties of their
/// [StackParentData]. For example, if the bottom value is 10.0, the
/// bottom edge of the child will be inset 10.0 pixels from the bottom
/// edge of the stack. If the child extends beyond the bounds of the
/// stack, the stack will clip the child's painting to the bounds of
/// the stack.
///
/// See also:
///
///  * [RenderFlow]
class RenderStack : public RenderBoxContainerDefaultsMixin<RenderBox, RenderBox, StackParentData> {
public:
    RenderStack(
        const std::vector<std::shared_ptr<RenderBox>>& children,
        const std::shared_ptr<AlignmentGeometry> alignment = std::make_shared<AlignmentGeometry>(AlignmentDirectional::topStart),
        TextDirection textDirection = TextDirection::LTR,
        StackFit fit = StackFit::LOOSE,
        Clip clipBehavior = Clip::HARD_EDGE
    ) : _alignment(alignment), _textDirection(textDirection), _fit(fit), _clipBehavior(clipBehavior) {
        // [TODO]
        // ContainerRenderObjectMixin<RenderBox, RenderBox, StackParentData>::addAll(children);
    }

    // [TODO] RenderObject is RenderBox
    void setupParentData(RenderObject& child) override;

    /// How to align the non-positioned or partially-positioned children in the stack.
    ///
    /// The non-positioned children are placed relative to each other such that
    /// the points determined by [alignment] are co-located. For example, if the
    /// [alignment] is [Alignment.topLeft], then the top left corner of
    /// each non-positioned child will be located at the same global coordinate.
    ///
    /// Partially-positioned children, those that do not specify an alignment in a
    /// particular axis (e.g. that have neither `top` nor `bottom` set), use the
    /// alignment to determine how they should be positioned in that
    /// under-specified axis.
    ///
    /// If this is set to an [AlignmentDirectional] object, then [textDirection]
    /// must not be null.
    const std::shared_ptr<AlignmentGeometry>& getAlignment() const;
    void setAlignment(const std::shared_ptr<AlignmentGeometry>& value);

    /// The text direction with which to resolve [alignment].
    ///
    /// This may be changed to null, but only after the [alignment] has been changed
    /// to a value that does not depend on the direction.
    TextDirection getTextDirection() const;
    void setTextDirection(TextDirection value);

    /// How to size the non-positioned children in the stack.
    ///
    /// The constraints passed into the [RenderStack] from its parent are either
    /// loosened ([StackFit.loose]) or tightened to their biggest size ([StackFit.expand]).
    StackFit getFit() const;
    void setFit(StackFit value);

    /// {@macro flutter.material.Material.clipBehavior}
    ///
    /// Defaults to [Clip.hardEdge], and must not be null.
    Clip getClipBehavior() const;
    void setClipBehavior(Clip value);

    /// Helper function for calculating the intrinsics metrics of a Stack.
    
    static double getIntrinsicDimension(const std::shared_ptr<RenderBox>& firstChild,
                                        std::function<double(std::shared_ptr<RenderBox>&)> mainChildSizeGetter);
    double computeMinIntrinsicWidth(double height) override;
    double computeMaxIntrinsicWidth(double height) override;
    double computeMinIntrinsicHeight(double width) override;
    double computeMaxIntrinsicHeight(double width) override;
    std::optional<double> computeDistanceToActualBaseline(TextBaseline baseline) override;

    /// Lays out the positioned `child` according to `alignment` within a Stack of `size`.
    ///
    /// Returns true when the child has visual overflow.
    static bool layoutPositionedChild(RenderBox& child, StackParentData& childParentData, Size size, Alignment alignment);
  
    Size computeDryLayout(const Constraints& constraints) override;
    void performLayout() override;
    bool hitTestChildren(BoxHitTestResult& result, const Offset& position) override;
    void paint(PaintingContext& context, const Offset& offset) override;
    void dispose() override;
    std::optional<Rect> describeApproximatePaintClip(RenderObject* child) const override;
    void debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) override;

protected:
    /// Override in subclasses to customize how the stack paints.
    ///
    /// By default, the stack uses [defaultPaint]. This function is called by
    /// [paint] after potentially applying a clip to contain visual overflow.
    void paintStack(PaintingContext& context, const Offset& offset);
private:
    bool _hasVisualOverflow = false;
    std::optional<Alignment> _resolvedAlignment;
    std::shared_ptr<AlignmentGeometry> _alignment;
    TextDirection _textDirection;
    StackFit _fit;
    Clip _clipBehavior = Clip::HARD_EDGE;
    LayerHandle<ClipRectLayer> _clipRectLayer = LayerHandle<ClipRectLayer>();

    void _resolve();
    void _markNeedResolution();
    Size _computeSize(const BoxConstraints& constraints, ChildLayouter layoutChild);
};

} // namespace keels

#endif // FLUTTER_LIB_RENDERING_STACK_H