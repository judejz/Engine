#ifndef RENDERING_BOX_H
#define RENDERING_BOX_H

#include <optional>
#include <functional>
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/base/matrix4.h"
#include "flutter/lib/gestures/events.h"
#include "flutter/lib/gestures/hit_test.h"
#include "flutter/lib/painting/edge_insets.h"
// #include "flutter/lib/painting/text_painter.h"
#include "flutter/lib/rendering/object.h"

namespace keels {
class BoxHitTestResult;
class BoxHitTestEntry;
class BaselineOffset;
class RenderBox;
class _LayoutCacheStorage;
class _DryLayout;
class _Baseline;

/// Method signature for hit testing a [RenderBox].
///
/// Used by [BoxHitTestResult.addWithPaintTransform] to hit test children
/// of a [RenderBox].
///
/// See also:
///
///  * [RenderBox.hitTest], which documents more details around hit testing
///    [RenderBox]es.
using BoxHitTest = std::function<bool(BoxHitTestResult& result, const Offset& position)>;

/// Method signature for hit testing a [RenderBox] with a manually
/// managed position (one that is passed out-of-band).
///
/// Used by [RenderSliverSingleBoxAdapter.hitTestBoxChild] to hit test
/// [RenderBox] children of a [RenderSliver].
///
/// See also:
///
///  * [RenderBox.hitTest], which documents more details around hit testing
///    [RenderBox]es.
using BoxHitTestWithOutOfBandPosition = std::function<bool(BoxHitTestResult& result)>;

/// An interface that represents a memoized layout computation run by a [RenderBox].
///
/// Each subclass is inhabited by a single object. Each object represents the
/// signature of a memoized layout computation run by [RenderBox]. For instance,
/// the [dryLayout] object of the [_DryLayout] subclass represents the signature
/// of the [RenderBox.computeDryLayout] method: it takes a [BoxConstraints] (the
/// subclass's `Input` type parameter) and returns a [Size] (the subclass's
/// `Output` type parameter).
///
/// Subclasses do not own their own cache storage. Rather, their [memoize]
/// implementation takes a `cacheStorage`. If a prior computation with the same
/// input valus has already been memoized in `cacheStorage`, it returns the
/// memoized value without running `computer`. Otherwise the method runs the
/// `computer` to compute the return value, and caches the result to
/// `cacheStorage`.
///
/// The layout cache storage is typically cleared in `markNeedsLayout`, but is
/// usually kept across [RenderObject.layout] calls because the incoming
/// [BoxConstraints] is always an input of every layout computation.
template <typename Input, typename Output>
class _CachedLayoutCalculation {
public:

    _CachedLayoutCalculation() = default;
    virtual ~_CachedLayoutCalculation() = default;

    virtual Output memoize(_LayoutCacheStorage& cacheStorage, const Input& input, const std::function<Output(const Input&)>& computer) = 0;

    // Debug information that will be used to generate the Timeline event for this type of calculation.
    virtual std::map<std::string, std::string> debugFillTimelineArguments(
        const std::map<std::string, std::string>& timelineArguments,
        const Input& input) = 0;

    virtual std::string eventLabel(const RenderBox& renderBox) = 0;
};

/// Immutable layout constraints for [RenderBox] layout.
///
/// A [Size] respects a [BoxConstraints] if, and only if, all of the following
/// relations hold:
///
/// * [minWidth] <= [Size.width] <= [maxWidth]
/// * [minHeight] <= [Size.height] <= [maxHeight]
///
/// The constraints themselves must satisfy these relations:
///
/// * 0.0 <= [minWidth] <= [maxWidth] <= [double.infinity]
/// * 0.0 <= [minHeight] <= [maxHeight] <= [double.infinity]
///
/// [double.infinity] is a legal value for each constraint.
///
/// ## The box layout model
///
/// Render objects in the Flutter framework are laid out by a one-pass layout
/// model which walks down the render tree passing constraints, then walks back
/// up the render tree passing concrete geometry.
///
/// For boxes, the constraints are [BoxConstraints], which, as described herein,
/// consist of four numbers: a minimum width [minWidth], a maximum width
/// [maxWidth], a minimum height [minHeight], and a maximum height [maxHeight].
///
/// The geometry for boxes consists of a [Size], which must satisfy the
/// constraints described above.
///
/// Each [RenderBox] (the objects that provide the layout models for box
/// widgets) receives [BoxConstraints] from its parent, then lays out each of
/// its children, then picks a [Size] that satisfies the [BoxConstraints].
///
/// Render objects position their children independently of laying them out.
/// Frequently, the parent will use the children's sizes to determine their
/// position. A child does not know its position and will not necessarily be
/// laid out again, or repainted, if its position changes.
///
/// ## Terminology
///
/// When the minimum constraints and the maximum constraint in an axis are the
/// same, that axis is _tightly_ constrained. See: [
/// BoxConstraints.tightFor], [BoxConstraints.tightForFinite], [tighten],
/// [hasTightWidth], [hasTightHeight], [isTight].
///
/// An axis with a minimum constraint of 0.0 is _loose_ (regardless of the
/// maximum constraint; if it is also 0.0, then the axis is simultaneously tight
/// and loose!). See: [BoxConstraints.loose], [loosen].
///
/// An axis whose maximum constraint is not infinite is _bounded_. See:
/// [hasBoundedWidth], [hasBoundedHeight].
///
/// An axis whose maximum constraint is infinite is _unbounded_. An axis is
/// _expanding_ if it is tightly infinite (its minimum and maximum constraints
/// are both infinite). See: [BoxConstraints.expand].
///
/// An axis whose _minimum_ constraint is infinite is just said to be _infinite_
/// (since by definition the maximum constraint must also be infinite in that
/// case). See: [hasInfiniteWidth], [hasInfiniteHeight].
///
/// A size is _constrained_ when it satisfies a [BoxConstraints] description.
/// See: [constrain], [constrainWidth], [constrainHeight],
/// [constrainDimensions], [constrainSizeAndAttemptToPreserveAspectRatio],
/// [isSatisfiedBy].
class BoxConstraints : public Constraints {
public:
    /// Creates box constraints with the given constraints.
    BoxConstraints(double minWidth = 0.0, double maxWidth = std::numeric_limits<double>::infinity(),
                   double minHeight = 0.0, double maxHeight = std::numeric_limits<double>::infinity())
        : minWidth(minWidth), maxWidth(maxWidth), minHeight(minHeight), maxHeight(maxHeight) {}
    BoxConstraints(const BoxConstraints& other)
        : minWidth(other.minWidth), maxWidth(other.maxWidth), minHeight(other.minHeight), maxHeight(other.maxHeight) {}

    /// Creates box constraints that is respected only by the given size.
    static BoxConstraints tight(const Size& size);

    /// Creates box constraints that require the given width or height.
    /// [TODO]: is this Constructor needed?
    static BoxConstraints tightFor(std::optional<double> width = std::nullopt ,std::optional<double> height = std::nullopt);

    /// Creates box constraints that require the given width or height, except if
    /// they are infinite.
    ///
    /// See also:
    ///
    ///  * [BoxConstraints.tightFor], which is similar but instead of being
    ///    tight if the value is not infinite, is tight if the value is non-null.
    static BoxConstraints tightForFinite(double width = std::numeric_limits<double>::infinity(),
        double height = std::numeric_limits<double>::infinity());

    /// Creates box constraints that forbid sizes larger than the given size.
    static BoxConstraints loose(const Size& size);

    /// Creates box constraints that expand to fill another box constraints.
    /// [TODO]: is this Constructor needed?
    static BoxConstraints expand(std::optional<double> width, std::optional<double> height);

    /// Creates box constraints that match the given view constraints.
    static BoxConstraints fromViewConstraints(ViewConstraints constraints);

    /// The minimum width that satisfies the constraints.
    double minWidth;

    /// The maximum width that satisfies the constraints.
    ///
    /// Might be [double.infinity].
    double maxWidth;

    /// The minimum height that satisfies the constraints.
    double minHeight;

    /// The maximum height that satisfies the constraints.
    ///
    /// Might be [double.infinity].
    double maxHeight;

    /// Creates a copy of this box constraints but with the given fields replaced with the new values.
    BoxConstraints copyWith(std::optional<double> minWidthArg,
                            std::optional<double> maxWidthArg,
                            std::optional<double> minHeightArg,
                            std::optional<double> maxHeightArg) const;

    /// Returns new box constraints that are smaller by the given edge dimensions.
    BoxConstraints deflate(const EdgeInsetsGeometry& edges) const;

    /// Returns new box constraints that remove the minimum width and height requirements.
    BoxConstraints loosen() const;

    /// Returns new box constraints that respect the given constraints while being
    /// as close as possible to the original constraints.
    BoxConstraints enforce(const BoxConstraints& constraints) const;

    /// Returns new box constraints with a tight width and/or height as close to
    /// the given width and height as possible while still respecting the original
    /// box constraints.
    BoxConstraints tighten(std::optional<double> width, std::optional<double> height) const;

    /// A box constraints with the width and height constraints flipped.
    BoxConstraints flipped() const;

    /// Returns box constraints with the same width constraints but with
    /// unconstrained height.
    BoxConstraints widthConstraints() const;

    /// Returns box constraints with the same height constraints but with
    /// unconstrained width.
    BoxConstraints heightConstraints() const;

    /// Returns the width that both satisfies the constraints and is as close as
    /// possible to the given width.
    double constrainWidth(double width = std::numeric_limits<double>::infinity()) const;

    /// Returns the height that both satisfies the constraints and is as close as
    /// possible to the given height.
    double constrainHeight(double height = std::numeric_limits<double>::infinity()) const;

    /// Returns the size that both satisfies the constraints and is as close as
    /// possible to the given width and height.
    Size constrainDimensions(double width, double height) const;

    /// [TODO]: Debug is not supported for now
    // Size _debugPropagateDebugSize(Size size, Size result) {

    /// Returns the size that both satisfies the constraints and is as close as
    /// possible to the given size.
    ///
    /// See also:
    ///
    ///  * [constrainDimensions], which applies the same algorithm to
    ///    separately provided widths and heights.
    Size constrain(const Size& size) const;

    /// Returns the size that both satisfies the constraints and is as close as
    /// possible to the given width and height.
    ///
    /// When you already have a [Size], prefer [constrain], which applies the same
    /// algorithm to a [Size] directly.
    Size constrainDimensions(double width, double height) {
      return Size(constrainWidth(width), constrainHeight(height));
    }

    /// Returns a size that attempts to meet the following conditions, in order:
    ///  * The size must satisfy these constraints.
    ///  * The aspect ratio of the returned size matches the aspect ratio of the
    ///    given size.
    ///  * The returned size is as big as possible while still being equal to or
    ///    smaller than the given size.
    Size constrainSizeAndAttemptToPreserveAspectRatio(const Size& size) const;

    /// The biggest size that satisfies the constraints.
    Size biggest() const;

    /// The smallest size that satisfies the constraints.
    Size smallest() const;

    /// Whether there is exactly one width value that satisfies the constraints.
    bool hasTightWidth() const;

    /// Whether there is exactly one height value that satisfies the constraints.
    bool hasTightHeight() const;

    /// Whether there is exactly one size that satisfies the constraints.
    bool isTight() const override;

    /// Whether there is an upper bound on the maximum width.
    ///
    /// See also:
    ///
    ///  * [hasBoundedHeight], the equivalent for the vertical axis.
    ///  * [hasInfiniteWidth], which describes whether the minimum width
    ///    constraint is infinite.
    bool hasBoundedWidth() const;

    /// Whether there is an upper bound on the maximum height.
    ///
    /// See also:
    ///
    ///  * [hasBoundedHeight], the equivalent for the vertical axis.
    ///  * [hasInfiniteWidth], which describes whether the minimum width
    ///    constraint is infinite.
    bool hasBoundedHeight() const;

    /// Whether the width constraint is infinite.
    ///
    /// Such a constraint is used to indicate that a box should grow as large as
    /// some other constraint (in this case, horizontally). If constraints are
    /// infinite, then they must have other (non-infinite) constraints [enforce]d
    /// upon them, or must be [tighten]ed, before they can be used to derive a
    /// [Size] for a [RenderBox.size].
    ///
    /// See also:
    ///
    ///  * [hasInfiniteHeight], the equivalent for the vertical axis.
    ///  * [hasBoundedWidth], which describes whether the maximum width
    ///    constraint is finite.
    bool hasInfiniteWidth() const;

    /// Whether the height constraint is infinite.
    ///
    /// Such a constraint is used to indicate that a box should grow as large as
    /// some other constraint (in this case, vertically). If constraints are
    /// infinite, then they must have other (non-infinite) constraints [enforce]d
    /// upon them, or must be [tighten]ed, before they can be used to derive a
    /// [Size] for a [RenderBox.size].
    ///
    /// See also:
    ///
    ///  * [hasInfiniteWidth], the equivalent for the horizontal axis.
    ///  * [hasBoundedHeight], which describes whether the maximum height
    ///    constraint is finite.
    bool hasInfiniteHeight() const;

    /// Whether the given size satisfies the constraints.
    bool isSatisfiedBy(const Size& size) const;

    /// Scales each constraint parameter by the given factor.
    BoxConstraints operator*(double factor) const;

    /// Scales each constraint parameter by the inverse of the given factor.
    BoxConstraints operator/(double factor) const;

    /// Scales each constraint parameter by the inverse of the given factor, rounded to the nearest integer.
    BoxConstraints integerDivide(double factor) const;

    /// Computes the remainder of each constraint parameter by the given value.
    BoxConstraints operator%(double value) const;

    /// Linearly interpolate between two BoxConstraints.
    ///
    /// If either is null, this function interpolates from a [BoxConstraints]
    /// object whose fields are all set to 0.0.
    ///
    /// {@macro dart.ui.shadow.lerp}
    static std::shared_ptr<BoxConstraints> lerp(std::shared_ptr<BoxConstraints> a, std::shared_ptr<BoxConstraints> b, double t);

    /// Returns whether the object's constraints are normalized.
    /// Constraints are normalized if the minimums are less than or
    /// equal to the corresponding maximums.
    ///
    /// For example, a BoxConstraints object with a minWidth of 100.0
    /// and a maxWidth of 90.0 is not normalized.
    ///
    /// Most of the APIs on BoxConstraints expect the constraints to be
    /// normalized and have undefined behavior when they are not. In
    /// debug mode, many of these APIs will assert if the constraints
    /// are not normalized.
    bool isNormalized() const override;

    // [TODO]: debug is not supported for now
    // override bool debugAssertIsValid

    /// Returns a box constraints that [isNormalized].
    ///
    /// The returned [maxWidth] is at least as large as the [minWidth]. Similarly,
    /// the returned [maxHeight] is at least as large as the [minHeight].
    BoxConstraints normalize() const;

    bool operator==(const BoxConstraints& other) const;
    bool operator!=(const BoxConstraints& other) const;

    // [TODO]
    // int get hashCode

    std::string toString() const;

    // [FIXME] Providing a compare method for map key
    bool operator<(const BoxConstraints& other) const { return this < &other; }
};

class RenderBox : public RenderObject {
public:
    RenderBox();
    virtual ~RenderBox() = default;

    virtual RenderObjectKind getRenderObjectKind() const override { return RenderObjectKind::BOX; }

    /// Sets up the parent data for the given child.
    /// If the child's parent data is not of type [BoxParentData], it is replaced with a new [BoxParentData].
    // TODO: make arg to shared_ptr
    // virtual void setupParentData(std::shared_ptr<RenderObject> child) override;
    virtual void setupParentData(const std::shared_ptr<RenderObject>& child) override;

    /// Returns the minimum width that this box could be without failing to
    /// correctly paint its contents within itself, without clipping.
    ///
    /// The height argument may give a specific height to assume. The given height
    /// can be infinite, meaning that the intrinsic width in an unconstrained
    /// environment is being requested. The given height should never be negative
    /// or null.
    ///
    /// This function should only be called on one's children. Calling this
    /// function couples the child with the parent so that when the child's layout
    /// changes, the parent is notified (via [markNeedsLayout]).
    ///
    /// Calling this function is expensive as it can result in O(N^2) behavior.
    ///
    /// Do not override this method. Instead, implement [computeMinIntrinsicWidth].
    double getMinIntrinsicWidth(double height);

    /// Computes the value returned by [getMinIntrinsicWidth]. Do not call this
    /// function directly, instead, call [getMinIntrinsicWidth].
    ///
    /// Override in subclasses that implement [performLayout]. This method should
    /// return the minimum width that this box could be without failing to
    /// correctly paint its contents within itself, without clipping.
    ///
    /// If the layout algorithm is independent of the context (e.g. it always
    /// tries to be a particular size), or if the layout algorithm is
    /// width-in-height-out, or if the layout algorithm uses both the incoming
    /// width and height constraints (e.g. it always sizes itself to
    /// [BoxConstraints.biggest]), then the `height` argument should be ignored.
    ///
    /// If the layout algorithm is strictly height-in-width-out, or is
    /// height-in-width-out when the width is unconstrained, then the height
    /// argument is the height to use.
    ///
    /// The `height` argument will never be negative or null. It may be infinite.
    ///
    /// If this algorithm depends on the intrinsic dimensions of a child, the
    /// intrinsic dimensions of that child should be obtained using the functions
    /// whose names start with `get`, not `compute`.
    ///
    /// This function should never return a negative or infinite value.
    ///
    /// Be sure to set [debugCheckIntrinsicSizes] to true in your unit tests if
    /// you do override this method, which will add additional checks to help
    /// validate your implementation.
    virtual double computeMinIntrinsicWidth(double height);

    /// Returns the smallest width beyond which increasing the width never
    /// decreases the preferred height. The preferred height is the value that
    /// would be returned by [getMinIntrinsicHeight] for that width.
    ///
    /// The height argument may give a specific height to assume. The given height
    /// can be infinite, meaning that the intrinsic width in an unconstrained
    /// environment is being requested. The given height should never be negative
    /// or null.
    ///
    /// This function should only be called on one's children. Calling this
    /// function couples the child with the parent so that when the child's layout
    /// changes, the parent is notified (via [markNeedsLayout]).
    ///
    /// Calling this function is expensive as it can result in O(N^2) behavior.
    ///
    /// Do not override this method. Instead, implement [computeMaxIntrinsicWidth].
    double getMaxIntrinsicWidth(double height);

    /// Computes the value returned by [getMaxIntrinsicWidth]. Do not call this
    /// function directly, instead, call [getMaxIntrinsicWidth].
    ///
    /// Override in subclasses that implement [performLayout]. This should return
    /// the smallest width beyond which increasing the width never decreases the
    /// preferred height. The preferred height is the value that would be returned
    /// by [computeMinIntrinsicHeight] for that width.
    ///
    /// If the layout algorithm is strictly height-in-width-out, or is
    /// height-in-width-out when the width is unconstrained, then this should
    /// return the same value as [computeMinIntrinsicWidth] for the same height.
    ///
    /// Otherwise, the height argument should be ignored, and the returned value
    /// should be equal to or bigger than the value returned by
    /// [computeMinIntrinsicWidth].
    ///
    /// The `height` argument will never be negative or null. It may be infinite.
    ///
    /// The value returned by this method might not match the size that the object
    /// would actually take. For example, a [RenderBox] subclass that always
    /// exactly sizes itself using [BoxConstraints.biggest] might well size itself
    /// bigger than its max intrinsic size.
    ///
    /// If this algorithm depends on the intrinsic dimensions of a child, the
    /// intrinsic dimensions of that child should be obtained using the functions
    /// whose names start with `get`, not `compute`.
    ///
    /// This function should never return a negative or infinite value.
    ///
    /// Be sure to set [debugCheckIntrinsicSizes] to true in your unit tests if
    /// you do override this method, which will add additional checks to help
    /// validate your implementation.
    virtual double computeMaxIntrinsicWidth(double height);

    /// Returns the minimum height that this box could be without failing to
    /// correctly paint its contents within itself, without clipping.
    ///
    /// The width argument may give a specific width to assume. The given width
    /// can be infinite, meaning that the intrinsic height in an unconstrained
    /// environment is being requested. The given width should never be negative
    /// or null.
    ///
    /// This function should only be called on one's children. Calling this
    /// function couples the child with the parent so that when the child's layout
    /// changes, the parent is notified (via [markNeedsLayout]).
    ///
    /// Calling this function is expensive as it can result in O(N^2) behavior.
    ///
    /// Do not override this method. Instead, implement [computeMinIntrinsicHeight].
    double getMinIntrinsicHeight(double width);

    /// Computes the value returned by [getMinIntrinsicHeight]. Do not call this
    /// function directly, instead, call [getMinIntrinsicHeight].
    ///
    /// Override in subclasses that implement [performLayout]. Should return the
    /// minimum height that this box could be without failing to correctly paint
    /// its contents within itself, without clipping.
    ///
    /// If the layout algorithm is independent of the context (e.g. it always
    /// tries to be a particular size), or if the layout algorithm is
    /// height-in-width-out, or if the layout algorithm uses both the incoming
    /// height and width constraints (e.g. it always sizes itself to
    /// [BoxConstraints.biggest]), then the `width` argument should be ignored.
    ///
    /// If the layout algorithm is strictly width-in-height-out, or is
    /// width-in-height-out when the height is unconstrained, then the width
    /// argument is the width to use.
    ///
    /// The `width` argument will never be negative or null. It may be infinite.
    ///
    /// If this algorithm depends on the intrinsic dimensions of a child, the
    /// intrinsic dimensions of that child should be obtained using the functions
    /// whose names start with `get`, not `compute`.
    ///
    /// This function should never return a negative or infinite value.
    ///
    /// Be sure to set [debugCheckIntrinsicSizes] to true in your unit tests if
    /// you do override this method, which will add additional checks to help
    /// validate your implementation.
    virtual double computeMinIntrinsicHeight(double width);

    /// Returns the smallest height beyond which increasing the height never
    /// decreases the preferred width. The preferred width is the value that
    /// would be returned by [getMinIntrinsicWidth] for that height.
    ///
    /// The width argument may give a specific width to assume. The given width
    /// can be infinite, meaning that the intrinsic height in an unconstrained
    /// environment is being requested. The given width should never be negative
    /// or null.
    ///
    /// This function should only be called on one's children. Calling this
    /// function couples the child with the parent so that when the child's layout
    /// changes, the parent is notified (via [markNeedsLayout]).
    ///
    /// Calling this function is expensive as it can result in O(N^2) behavior.
    ///
    /// Do not override this method. Instead, implement [computeMaxIntrinsicHeight].
    double getMaxIntrinsicHeight(double width);

    /// Computes the value returned by [getMaxIntrinsicHeight]. Do not call this
    /// function directly, instead, call [getMaxIntrinsicHeight].
    ///
    /// Override in subclasses that implement [performLayout]. Should return the
    /// smallest height beyond which increasing the height never decreases the
    /// preferred width. The preferred width is the value that would be returned
    /// by [computeMinIntrinsicWidth] for that height.
    ///
    /// If the layout algorithm is strictly width-in-height-out, or is
    /// width-in-height-out when the height is unconstrained, then this should
    /// return the same value as [computeMinIntrinsicHeight] for the same width.
    ///
    /// Otherwise, the width argument should be ignored, and the returned value
    /// should be equal to or bigger than the value returned by
    /// [computeMinIntrinsicHeight].
    ///
    /// The `width` argument will never be negative or null. It may be infinite.
    ///
    /// The value returned by this method might not match the size that the object
    /// would actually take. For example, a [RenderBox] subclass that always
    /// exactly sizes itself using [BoxConstraints.biggest] might well size itself
    /// bigger than its max intrinsic size.
    ///
    /// If this algorithm depends on the intrinsic dimensions of a child, the
    /// intrinsic dimensions of that child should be obtained using the functions
    /// whose names start with `get`, not `compute`.
    ///
    /// This function should never return a negative or infinite value.
    ///
    /// Be sure to set [debugCheckIntrinsicSizes] to true in your unit tests if
    /// you do override this method, which will add additional checks to help
    /// validate your implementation.
    virtual double computeMaxIntrinsicHeight(double width);

    /// Returns the [Size] that this [RenderBox] would like to be given the
    /// provided [BoxConstraints].
    ///
    /// The size returned by this method is guaranteed to be the same size that
    /// this [RenderBox] computes for itself during layout given the same
    /// constraints.
    ///
    /// This function should only be called on one's children. Calling this
    /// function couples the child with the parent so that when the child's layout
    /// changes, the parent is notified (via [markNeedsLayout]).
    ///
    /// This layout is called "dry" layout as opposed to the regular "wet" layout
    /// run performed by [performLayout] because it computes the desired size for
    /// the given constraints without changing any internal state.
    ///
    /// Calling this function is expensive as it can result in O(N^2) behavior.
    ///
    /// Do not override this method. Instead, implement [computeDryLayout].
    Size getDryLayout(const BoxConstraints& constraints);

    /// Computes the value returned by [getDryLayout]. Do not call this
    /// function directly, instead, call [getDryLayout].
    ///
    /// Override in subclasses that implement [performLayout] or [performResize]
    /// or when setting [sizedByParent] to true without overriding
    /// [performResize]. This method should return the [Size] that this
    /// [RenderBox] would like to be given the provided [BoxConstraints].
    ///
    /// The size returned by this method must match the [size] that the
    /// [RenderBox] will compute for itself in [performLayout] (or
    /// [performResize], if [sizedByParent] is true).
    ///
    /// If this algorithm depends on the size of a child, the size of that child
    /// should be obtained using its [getDryLayout] method.
    ///
    /// This layout is called "dry" layout as opposed to the regular "wet" layout
    /// run performed by [performLayout] because it computes the desired size for
    /// the given constraints without changing any internal state.
    ///
    /// ### When the size cannot be known
    ///
    /// There are cases where render objects do not have an efficient way to
    /// compute their size. For example, the size may computed by a callback about
    /// which the render object cannot reason.
    ///
    /// In such cases, it may be impossible (or at least impractical) to actually
    /// return a valid answer. In such cases, the function should call
    /// [debugCannotComputeDryLayout] from within an assert and return a dummy
    /// value of `const Size(0, 0)`.
    virtual Size computeDryLayout(const Constraints& constraints);

    Size _computeDryLayout(const BoxConstraints& constraints);

    /// Returns the distance from the top of the box to the first baseline of the
    /// box's contents for the given `constraints`, or `null` if this [RenderBox]
    /// does not have any baselines.
    ///
    /// This method calls [computeDryBaseline] under the hood and caches the result.
    /// [RenderBox] subclasses typically don't overridden [getDryBaseline]. Instead,
    /// consider overriding [computeDryBaseline] such that it returns a baseline
    /// location that is consistent with [getDistanceToActualBaseline]. See the
    /// documentation for the [computeDryBaseline] method for more details.
    ///
    /// This method is usually called by the [computeDryBaseline] or the
    /// [computeDryLayout] implementation of a parent [RenderBox] to get the
    /// baseline location of a [RenderBox] child. Unlike [getDistanceToBaseline],
    /// this method takes a [BoxConstraints] as an argument and computes the
    /// baseline location as if the [RenderBox] was laid out by the parent using
    /// that [BoxConstraints].
    ///
    /// The "dry" in the method name means this method, like [getDryLayout], has
    /// no observable side effects when called, as opposed to "wet" layout methods
    /// such as [performLayout] (which changes this [RenderBox]'s [size], and the
    /// offsets of its children if any). Since this method does not depend on the
    /// current layout, unlike [getDistanceToBaseline], it's ok to call this method
    /// when this [RenderBox]'s layout is outdated.
    ///
    /// Similar to the intrinsic width/height and [getDryLayout], calling this
    /// function in [performLayout] is expensive, as it can result in O(N^2) layout
    /// performance, where N is the number of render objects in the render subtree.
    /// Typically this method should be only called by the parent [RenderBox]'s
    /// [computeDryBaseline] or [computeDryLayout] implementation.
    std::optional<double> getDryBaseline(const BoxConstraints& constraints, TextBaseline baseline);

    BaselineOffset _computeDryBaseline(const std::pair<BoxConstraints, TextBaseline>& pair);

    /// Computes the value returned by [getDryBaseline].
    ///
    /// This method is for overriding only and shouldn't be called directly. To
    /// get this [RenderBox]'s speculative baseline location for the given
    /// `constraints`, call [getDryBaseline] instead.
    ///
    /// The "dry" in the method name means the implementation must not produce
    /// observable side effects when called. For example, it must not change the
    /// [size] of the [RenderBox], or its children's paint offsets, otherwise that
    /// would results in UI changes when [paint] is called, or hit-testing behavior
    /// changes when [hitTest] is called. Moreover, accessing the current layout
    /// of this [RenderBox] or child [RenderBox]es (including accessing [size], or
    /// `child.size`) usually indicates a bug in the implementation, as the current
    /// layout is typically calculated using a set of [BoxConstraints] that's
    /// different from the `constraints` given as the first parameter. To get the
    /// size of this [RenderBox] or a child [RenderBox] in this method's
    /// implementation, use the [getDryLayout] method instead.
    ///
    /// The implementation must return a value that represents the distance from
    /// the top of the box to the first baseline of the box's contents, for the
    /// given `constraints`, or `null` if the [RenderBox] has no baselines. It's
    /// the same exact value [RenderBox.computeDistanceToActualBaseline] would
    /// return, when this [RenderBox] was laid out at `constraints` in the same
    /// exact state.
    ///
    /// Not all [RenderBox]es support dry baseline computation. For example, to
    /// compute the dry baseline of a [LayoutBuilder], its `builder` may have to
    /// be called with different constraints, which may have side effects such as
    /// updating the widget tree, violating the "dry" contract. In such cases the
    /// [RenderBox] must call [debugCannotComputeDryLayout] in an assert, and
    /// return a dummy baseline offset value (such as `null`).
    virtual std::optional<double> computeDryBaseline(const BoxConstraints& constraints, TextBaseline baseline);

    /// Whether this render object has undergone layout and has a [size].
    bool hasSize() const;

    /// The size of this render box computed during layout.
    ///
    /// This value is stale whenever this object is marked as needing layout.
    /// During [performLayout], do not read the size of a child unless you pass
    /// true for parentUsesSize when calling the child's [layout] function.
    ///
    /// The size of a box should be set only during the box's [performLayout] or
    /// [performResize] functions. If you wish to change the size of a box outside
    /// of those functions, call [markNeedsLayout] instead to schedule a layout of
    /// the box.
    Size getSize() const;

    /// Setting the size, in debug mode, triggers some analysis of the render box,
    /// as implemented by [debugAssertDoesMeetConstraints], including calling the intrinsic
    /// sizing methods and checking that they meet certain invariants.
    void setSize(const Size& value);

    /// Returns the [Rect] that represents the semantic bounds of this render box.
    Rect getSemanticBounds() const override;

    void debugResetSize() override;

    static bool _debugSetDoingBaseline(bool value);

    /// Returns the distance from the y-coordinate of the position of the box to
    /// the y-coordinate of the first given baseline in the box's contents.
    ///
    /// Used by certain layout models to align adjacent boxes on a common
    /// baseline, regardless of padding, font size differences, etc. If there is
    /// no baseline, this function returns the distance from the y-coordinate of
    /// the position of the box to the y-coordinate of the bottom of the box
    /// (i.e., the height of the box) unless the caller passes true
    /// for `onlyReal`, in which case the function returns null.
    ///
    /// Only call this function after calling [layout] on this box. You
    /// are only allowed to call this from the parent of this box during
    /// that parent's [performLayout] or [paint] functions.
    ///
    /// When implementing a [RenderBox] subclass, to override the baseline
    /// computation, override [computeDistanceToActualBaseline].
    ///
    /// See also:
    ///
    ///  * [getDryBaseline], which returns the baseline location of this
    ///    [RenderBox] at a certain [BoxConstraints].
    std::optional<double> getDistanceToBaseline(TextBaseline baseline, bool onlyReal = false);

    /// Calls [computeDistanceToActualBaseline] and caches the result.
    ///
    /// This function must only be called from [getDistanceToBaseline] and
    /// [computeDistanceToActualBaseline]. Do not call this function directly from
    /// outside those two methods.
    std::optional<double> getDistanceToActualBaseline(TextBaseline baseline);

    /// Returns the distance from the y-coordinate of the position of the box to
    /// the y-coordinate of the first given baseline in the box's contents, if
    /// any, or null otherwise.
    ///
    /// Do not call this function directly. If you need to know the baseline of a
    /// child from an invocation of [performLayout] or [paint], call
    /// [getDistanceToBaseline].
    ///
    /// Subclasses should override this method to supply the distances to their
    /// baselines. When implementing this method, there are generally three
    /// strategies:
    ///
    ///  * For classes that use the [ContainerRenderObjectMixin] child model,
    ///    consider mixing in the [RenderBoxContainerDefaultsMixin] class and
    ///    using
    ///    [RenderBoxContainerDefaultsMixin.defaultComputeDistanceToFirstActualBaseline].
    ///
    ///  * For classes that define a particular baseline themselves, return that
    ///    value directly.
    ///
    ///  * For classes that have a child to which they wish to defer the
    ///    computation, call [getDistanceToActualBaseline] on the child (not
    ///    [computeDistanceToActualBaseline], the internal implementation, and not
    ///    [getDistanceToBaseline], the public entry point for this API).
    virtual std::optional<double> computeDistanceToActualBaseline(TextBaseline baseline) { return std::nullopt; }

    /// The box constraints most recently received from the parent.
    std::shared_ptr<const Constraints> constraints() const override;

    /// Asserts that this render box meets its constraints.
    void debugAssertDoesMeetConstraints() const override;

    /// Marks this render box as needing layout.
    void markNeedsLayout() override;

    /// Performs the resize operation for this render box.
    void performResize() override;

    /// Performs the layout operation for this render box.
    void performLayout() override;

    /// Determines the set of render objects located at the given position.
    ///
    /// Returns true, and adds any render objects that contain the point to the
    /// given hit test result, if this render object or one of its descendants
    /// absorbs the hit (preventing objects below this one from being hit).
    /// Returns false if the hit can continue to other objects below this one.
    ///
    /// The caller is responsible for transforming [position] from global
    /// coordinates to its location relative to the origin of this [RenderBox].
    /// This [RenderBox] is responsible for checking whether the given position is
    /// within its bounds.
    ///
    /// If transforming is necessary, [BoxHitTestResult.addWithPaintTransform],
    /// [BoxHitTestResult.addWithPaintOffset], or
    /// [BoxHitTestResult.addWithRawTransform] need to be invoked by the caller
    /// to record the required transform operations in the [HitTestResult]. These
    /// methods will also help with applying the transform to `position`.
    ///
    /// Hit testing requires layout to be up-to-date but does not require painting
    /// to be up-to-date. That means a render object can rely upon [performLayout]
    /// having been called in [hitTest] but cannot rely upon [paint] having been
    /// called. For example, a render object might be a child of a [RenderOpacity]
    /// object, which calls [hitTest] on its children when its opacity is zero
    /// even though it does not [paint] its children.
    virtual bool hitTest(BoxHitTestResult& result, const Offset& position);

    /// Override this method if this render object can be hit even if its
    /// children were not hit.
    ///
    /// Returns true if the specified `position` should be considered a hit
    /// on this render object.
    ///
    /// The caller is responsible for transforming [position] from global
    /// coordinates to its location relative to the origin of this [RenderBox].
    /// This [RenderBox] is responsible for checking whether the given position is
    /// within its bounds.
    ///
    /// Used by [hitTest]. If you override [hitTest] and do not call this
    /// function, then you don't need to implement this function.
    virtual bool hitTestSelf(const Offset& position);

    /// Override this method to check whether any children are located at the
    /// given position.
    ///
    /// Subclasses should return true if at least one child reported a hit at the
    /// specified position.
    ///
    /// Typically children should be hit-tested in reverse paint order so that
    /// hit tests at locations where children overlap hit the child that is
    /// visually "on top" (i.e., paints later).
    ///
    /// The caller is responsible for transforming [position] from global
    /// coordinates to its location relative to the origin of this [RenderBox].
    /// Likewise, this [RenderBox] is responsible for transforming the position
    /// that it passes to its children when it calls [hitTest] on each child.
    ///
    /// If transforming is necessary, [BoxHitTestResult.addWithPaintTransform],
    /// [BoxHitTestResult.addWithPaintOffset], or
    /// [BoxHitTestResult.addWithRawTransform] need to be invoked by subclasses to
    /// record the required transform operations in the [BoxHitTestResult]. These
    /// methods will also help with applying the transform to `position`.
    ///
    /// Used by [hitTest]. If you override [hitTest] and do not call this
    /// function, then you don't need to implement this function.
    virtual bool hitTestChildren(BoxHitTestResult& result, const Offset& position);

    /// Multiply the transform from the parent's coordinate system to this box's
    /// coordinate system into the given transform.
    ///
    /// This function is used to convert coordinate systems between boxes.
    /// Subclasses that apply transforms during painting should override this
    /// function to factor those transforms into the calculation.
    ///
    /// The [RenderBox] implementation takes care of adjusting the matrix for the
    /// position of the given child as determined during layout and stored on the
    /// child's [parentData] in the [BoxParentData.offset] field.
    void applyPaintTransform(const RenderObject& child, Matrix4& transform) override;

    /// Convert the given point from the global coordinate system in logical pixels
    /// to the local coordinate system for this box.
    ///
    /// This method will un-project the point from the screen onto the widget,
    /// which makes it different from [MatrixUtils.transformPoint].
    ///
    /// If the transform from global coordinates to local coordinates is
    /// degenerate, this function returns [Offset.zero].
    ///
    /// If `ancestor` is non-null, this function converts the given point from the
    /// coordinate system of `ancestor` (which must be an ancestor of this render
    /// object) instead of from the global coordinate system.
    ///
    /// This method is implemented in terms of [getTransformTo].
    Offset globalToLocal(const Offset& point, RenderObject* ancestor = nullptr);

    /// Convert the given point from the local coordinate system for this box to
    /// the global coordinate system in logical pixels.
    ///
    /// If `ancestor` is non-null, this function converts the given point to the
    /// coordinate system of `ancestor` (which must be an ancestor of this render
    /// object) instead of to the global coordinate system.
    ///
    /// This method is implemented in terms of [getTransformTo]. If the transform
    /// matrix puts the given `point` on the line at infinity (for instance, when
    /// the transform matrix is the zero matrix), this method returns (NaN, NaN).
    Offset localToGlobal(const Offset& point, RenderObject* ancestor = nullptr);

    /// Returns a rectangle that contains all the pixels painted by this box.
    ///
    /// The paint bounds can be larger or smaller than [size], which is the amount
    /// of space this box takes up during layout. For example, if this box casts a
    /// shadow, that shadow might extend beyond the space allocated to this box
    /// during layout.
    ///
    /// The paint bounds are used to size the buffers into which this box paints.
    /// If the box attempts to paints outside its paint bounds, there might not be
    /// enough memory allocated to represent the box's visual appearance, which
    /// can lead to undefined behavior.
    ///
    /// The returned paint bounds are in the local coordinate system of this box.
    Rect getPaintBounds() const override;

    /// Override this method to handle pointer events that hit this render object.
    ///
    /// For [RenderBox] objects, the `entry` argument is a [BoxHitTestEntry]. From this
    /// object you can determine the [PointerDownEvent]'s position in local coordinates.
    /// (This is useful because [PointerEvent.position] is in global coordinates.)
    ///
    /// Implementations of this method should call [debugHandleEvent] as follows,
    /// so that they support [debugPaintPointersEnabled]:
    ///
    /// ```dart
    /// class RenderFoo extends RenderBox {
    ///   // ...
    ///
    ///   @override
    ///   void handleEvent(PointerEvent event, HitTestEntry<HitTestTarget> entry) {
    ///     assert(debugHandleEvent(event, entry));
    ///     // ... handle the event ...
    ///   }
    ///
    ///   // ...
    /// }
    /// ```
    void handleEvent(std::shared_ptr<PointerEvent> event, const HitTestEntry<HitTestTarget>& entry) override;

    /// Implements the [debugPaintPointersEnabled] debugging feature.
    ///
    /// [RenderBox] subclasses that implement [handleEvent] should call
    /// [debugHandleEvent] from their [handleEvent] method, as follows:
    ///
    /// ```dart
    /// class RenderFoo extends RenderBox {
    ///   // ...
    ///
    ///   @override
    ///   void handleEvent(PointerEvent event, HitTestEntry<HitTestTarget> entry) {
    ///     assert(debugHandleEvent(event, entry));
    ///     // ... handle the event ...
    ///   }
    ///
    ///   // ...
    /// }
    /// ```
    ///
    /// If you call this for a [PointerDownEvent], make sure you also call it for
    /// the corresponding [PointerUpEvent] or [PointerCancelEvent].
    bool debugHandleEvent(PointerEvent& event, const HitTestEntry<HitTestTarget>& entry);

    /// In debug mode, paints a border around this render box.
    ///
    /// Called for every [RenderBox] when [debugPaintSizeEnabled] is true.
    // [TODO]: rely on PaintingContext
    // void debugPaint(PaintingContext& context, const Offset& offset) override;

    /// In debug mode, paints a border around this render box.
    ///
    /// Called for every [RenderBox] when [debugPaintSizeEnabled] is true.
    // [TODO]: rely on PaintingContext
    // void debugPaintSize(PaintingContext& context, const Offset& offset);

    /// In debug mode, paints a line for each baseline.
    ///
    /// Called for every [RenderBox] when [debugPaintBaselinesEnabled] is true.
    // [TODO]: rely on PaintingContext
    // void debugPaintBaselines(PaintingContext& context, const Offset& offset);

    /// In debug mode, paints a rectangle if this render box has counted more
    /// pointer downs than pointer up events.
    ///
    /// Called for every [RenderBox] when [debugPaintPointersEnabled] is true.
    ///
    /// By default, events are not counted. For details on how to ensure that
    /// events are counted for your class, see [debugHandleEvent].
    // [TODO]: rely on PaintingContext
    // void debugPaintPointers(PaintingContext& context, const Offset& offset);

    /// Fills the diagnostic properties for this render box.
    // [TODO]: rely on DiagnosticPropertiesBuilder
    void debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) override;

protected:
    /// Called from [computeDryLayout] or [computeDryBaseline] within an assert if
    /// the given [RenderBox] subclass does not support calculating a dry layout.
    ///
    /// When asserts are enabled and [debugCheckingIntrinsics] is not true, this
    /// method will either throw the provided [FlutterError] or it will create and
    /// throw a [FlutterError] with the provided `reason`. Otherwise, it will
    /// return true.
    ///
    /// One of the arguments has to be provided.
    ///
    /// See also:
    ///
    ///  * [computeDryLayout], which lists some reasons why it may not be feasible
    ///    to compute the dry layout.
    // [TODO]: debug info is not supported for now
    // bool debugCannotComputeDryLayout(const std::string& reason = "", const FlutterError& error = FlutterError());
    std::optional<Size> _size;
    std::unique_ptr<_LayoutCacheStorage> _layoutCacheStorage;
    static int _debugIntrinsicsDepth;
    int _debugActivePointers = 0;
    bool _computingThisDryLayout = false;
    bool _computingThisDryBaseline = false;
    static bool _debugDryLayoutCalculationValid;
    static bool _debugDoingBaseline;

    template <typename Input, typename Output>
    Output _computeIntrinsics(
        _CachedLayoutCalculation<Input, Output>& type,
        const Input& input,
        const std::function<Output(const Input&)>& computer) {

        assert(RenderObject::debugCheckingIntrinsics || !getDebugDoingThisResize());
        bool shouldCache = true;
        // [TODO]: branch on debug mode
        // assert([this, &shouldCache]() {
               // we don't want the checked-mode intrinsic tests to affect
               // who gets marked dirty, etc.
        //     shouldCache = !RenderObject::debugCheckingIntrinsics;
        //     return true;
        // }());
        return shouldCache ? _computeWithTimeline(type, input, computer) : computer(input);
    }

    template <typename Input, typename Output>
    Output _computeWithTimeline(
        _CachedLayoutCalculation<Input, Output>& type,
        const Input& input,
        const std::function<Output(const Input&)>& computer
    ) {
        // [FIXME]: Is map a proper data struct here?
        std::map<std::string, std::string> debugTimelineArguments;
        // assert([this, &debugTimelineArguments, &type, &input]() {
        //     std::map<std::string, std::string> arguments = debugEnhanceLayoutTimelineArguments
        //         ? toDiagnosticsNode().toTimelineArguments()
        //         : std::map<std::string, std::string>();
        //     debugTimelineArguments = type.debugFillTimelineArguments(arguments, input);
        //     return true;
        // }());
        // [TODO] debug mode is not supported for now
        // if (!kReleaseMode) {
        //     if (debugProfileLayoutsEnabled || _debugIntrinsicsDepth == 0) {
        //         // [TODO]: FlutterTimeline in foundation
        //         // FlutterTimeline::startSync(type.eventLabel(this), debugTimelineArguments);
        //     }
        //     _debugIntrinsicsDepth++;
        // }
        Output result = type.memoize(*_layoutCacheStorage, input, computer);
        // [TODO] debug mode is not supported for now
        // if (!kReleaseMode) {
        //     _debugIntrinsicsDepth--;
        //     if (debugProfileLayoutsEnabled || _debugIntrinsicsDepth == 0) {
        //         // [TODO]: FlutterTimeline in foundation
        //         // FlutterTimeline::finishSync();
        //     }
        // }
        return result;
    }

    Size _computeDryLayoutInternal(const BoxConstraints& constraints);
    BaselineOffset _computeDryBaselineInternal(const std::pair<BoxConstraints, TextBaseline>& pair);
};

/// The result of performing a hit test on [RenderBox]es.
///
/// An instance of this class is provided to [RenderBox.hitTest] to record the
/// result of the hit test.
class BoxHitTestResult : public HitTestResult {
public:
    /// Creates an empty hit test result for hit testing on [RenderBox].
    BoxHitTestResult() : HitTestResult() {}

    /// Wraps `result` to create a [HitTestResult] that implements the
    /// [BoxHitTestResult] protocol for hit testing on [RenderBox]es.
    ///
    /// This method is used by [RenderObject]s that adapt between the
    /// [RenderBox]-world and the non-[RenderBox]-world to convert a (subtype of)
    /// [HitTestResult] to a [BoxHitTestResult] for hit testing on [RenderBox]es.
    ///
    /// The [HitTestEntry] instances added to the returned [BoxHitTestResult] are
    /// also added to the wrapped `result` (both share the same underlying data
    /// structure to store [HitTestEntry] instances).
    ///
    /// See also:
    ///
    ///  * [HitTestResult.wrap], which turns a [BoxHitTestResult] back into a
    ///    generic [HitTestResult].
    ///  * [SliverHitTestResult.wrap], which turns a [BoxHitTestResult] into a
    ///    [SliverHitTestResult] for hit testing on [RenderSliver] children.
    static BoxHitTestResult wrap(const HitTestResult& other) {
        return HitTestResult::wrap<BoxHitTestResult>(other);
    }

    /// Transforms `position` to the local coordinate system of a child for
    /// hit-testing the child.
    ///
    /// The actual hit testing of the child needs to be implemented in the
    /// provided `hitTest` callback, which is invoked with the transformed
    /// `position` as argument.
    ///
    /// The provided paint `transform` (which describes the transform from the
    /// child to the parent in 3D) is processed by
    /// [PointerEvent.removePerspectiveTransform] to remove the
    /// perspective component and inverted before it is used to transform
    /// `position` from the coordinate system of the parent to the system of the
    /// child.
    ///
    /// If `transform` is null it will be treated as the identity transform and
    /// `position` is provided to the `hitTest` callback as-is. If `transform`
    /// cannot be inverted, the `hitTest` callback is not invoked and false is
    /// returned. Otherwise, the return value of the `hitTest` callback is
    /// returned.
    ///
    /// The `position` argument may be null, which will be forwarded to the
    /// `hitTest` callback as-is. Using null as the position can be useful if
    /// the child speaks a different hit test protocol than the parent and the
    /// position is not required to do the actual hit testing in that protocol.
    ///
    /// The function returns the return value of the `hitTest` callback.
    bool addWithPaintTransform(
        const std::shared_ptr<Matrix4> transform,
        const Offset& position,
        const BoxHitTest& hitTest
    );

    /// Convenience method for hit testing children, that are translated by
    /// an [Offset].
    ///
    /// The actual hit testing of the child needs to be implemented in the
    /// provided `hitTest` callback, which is invoked with the transformed
    /// `position` as argument.
    ///
    /// This method can be used as a convenience over [addWithPaintTransform] if
    /// a parent paints a child at an `offset`.
    ///
    /// A null value for `offset` is treated as if [Offset.zero] was provided.
    ///
    /// The function returns the return value of the `hitTest` callback.
    bool addWithPaintOffset(
        const std::shared_ptr<Offset> offset,
        const Offset& position,
        const BoxHitTest& hitTest
    );

    /// Transforms `position` to the local coordinate system of a child for
    /// hit-testing the child.
    ///
    /// The actual hit testing of the child needs to be implemented in the
    /// provided `hitTest` callback, which is invoked with the transformed
    /// `position` as argument.
    ///
    /// Unlike [addWithPaintTransform], the provided `transform` matrix is used
    /// directly to transform `position` without any pre-processing.
    ///
    /// If `transform` is null it will be treated as the identity transform ad
    /// `position` is provided to the `hitTest` callback as-is.
    ///
    /// The function returns the return value of the `hitTest` callback.
    bool addWithRawTransform(
        const std::shared_ptr<Matrix4> transform,
        const Offset& position,
        const BoxHitTest& hitTest
    );

    /// Pass-through method for adding a hit test while manually managing
    /// the position transformation logic.
    ///
    /// The actual hit testing of the child needs to be implemented in the
    /// provided `hitTest` callback. The position needs to be handled by
    /// the caller.
    ///
    /// The function returns the return value of the `hitTest` callback.
    ///
    /// A `paintOffset`, `paintTransform`, or `rawTransform` should be
    /// passed to the method to update the hit test stack.
    ///
    ///  * `paintOffset` has the semantics of the `offset` passed to
    ///    [addWithPaintOffset].
    ///
    ///  * `paintTransform` has the semantics of the `transform` passed to
    ///    [addWithPaintTransform], except that it must be invertible; it
    ///    is the responsibility of the caller to ensure this.
    ///
    ///  * `rawTransform` has the semantics of the `transform` passed to
    ///    [addWithRawTransform].
    ///
    /// Exactly one of these must be non-null.
    bool addWithOutOfBandPosition(
        const std::shared_ptr<Offset> paintOffset,
        const std::shared_ptr<Matrix4> paintTransform,
        const std::shared_ptr<Matrix4> rawTransform,
        const BoxHitTestWithOutOfBandPosition& hitTest
    );
};

/// A hit test entry used by [RenderBox].
/// [FIXME]: HitTestEntry should be a template class
// class BoxHitTestEntry : public HitTestEntry<HitTestTarget><HitTestTarget><RenderBox> {
class BoxHitTestEntry : public HitTestEntry<HitTestTarget> {
public:
    /// Creates a box hit test entry.
    BoxHitTestEntry(std::shared_ptr<HitTestTarget> target, std::shared_ptr<Offset> localPosition)
        : HitTestEntry(target), localPosition(localPosition) {}

    /// The position of the hit test in the local coordinates of [target].
    std::shared_ptr<Offset> localPosition;

    // [FIXME]: this should be a override method
    std::string toString() const;
};


/// Parent data used by [RenderBox] and its subclasses.
///
/// {@tool dartpad}
/// Parent data is used to communicate to a render object about its
/// children. In this example, there are two render objects that perform
/// text layout. They use parent data to identify the kind of child they
/// are laying out, and space the children accordingly.
///
/// ** See code in examples/api/lib/rendering/box/parent_data.0.dart **
/// {@end-tool}
class BoxParentData : public ParentData {
public:
    BoxParentData() { parentDataKind = ParentDataKind::BOX; }
    /// The offset at which to paint the child in the parent's coordinate system.
    Offset offset = Offset::zero;

    std::string toString() const override { return "offset=" + offset.toString(); }
};

/// Abstract [ParentData] subclass for [RenderBox] subclasses that want the
/// [ContainerRenderObjectMixin].
///
/// This is a convenience class that mixes in the relevant classes with
/// the relevant type arguments.
template <typename ChildType>
class ContainerBoxParentData : public ContainerParentDataMixin<BoxParentData, ChildType> {
public:

    ContainerBoxParentData() {}
    virtual ~ContainerBoxParentData() = default;

    // Ensure no copying or moving to avoid slicing and ensure proper ownership
    ContainerBoxParentData(const ContainerBoxParentData&) = delete;
    ContainerBoxParentData& operator=(const ContainerBoxParentData&) = delete;
    ContainerBoxParentData(ContainerBoxParentData&&) = delete;
    ContainerBoxParentData& operator=(ContainerBoxParentData&&) = delete;
};

/// [FIXME]: BaselineOffset in dart is a "extension type"
/// which can only be compeletly represented by extending std::optional<double>
/// A wrapper that represents the baseline location of a `RenderBox`.
class BaselineOffset {
public:
    /// Constructs a BaselineOffset with the given offset.
    BaselineOffset(std::optional<double> offset) : offset_(offset) {}
    BaselineOffset(const BaselineOffset& other) : offset_(other.offset_) {}

    /// A value that indicates that the associated `RenderBox` does not have any
    /// baselines.
    ///
    /// [BaselineOffset.noBaseline] is an identity element in most binary
    /// operations involving two [BaselineOffset]s (such as [minOf]), for render
    /// objects with no baselines typically do not contribute to the baseline
    /// offset of their parents.
    static const BaselineOffset noBaseline;

    /// Returns a new baseline location that is `offset` pixels further away from
    /// the origin than `this`, or unchanged if `this` is [noBaseline].
    BaselineOffset operator+(double offset) const;

    /// Compares this [BaselineOffset] and `other`, and returns whichever is closer
    /// to the origin.
    ///
    /// When both `this` and `other` are [noBaseline], this method returns
    /// [noBaseline]. When one of them is [noBaseline], this method returns the
    /// other operand that's not [noBaseline].
    BaselineOffset minOf(const BaselineOffset& other) const;

    std::optional<double> offset_;
};

class _DryLayout : public _CachedLayoutCalculation<BoxConstraints, Size> {
public:
    _DryLayout() = default;

    static _DryLayout dryLayout;

    Size memoize(_LayoutCacheStorage& cacheStorage, const BoxConstraints& input, const std::function<Size(const BoxConstraints&)>& computer) override;

    std::map<std::string, std::string> debugFillTimelineArguments(const std::map<std::string, std::string>& timelineArguments, const BoxConstraints& input) override;

    std::string eventLabel(const RenderBox& renderBox) override;
};

class _Baseline : public _CachedLayoutCalculation<std::pair<BoxConstraints, TextBaseline>, BaselineOffset> {
public:
    _Baseline() = default;

    static _Baseline baseline;

    BaselineOffset memoize(
        _LayoutCacheStorage& cacheStorage,
        const std::pair<BoxConstraints, TextBaseline>& input,
        const std::function<BaselineOffset(const std::pair<BoxConstraints, TextBaseline>&)>& computer) override;

    std::map<std::string, std::string> debugFillTimelineArguments(const std::map<std::string, std::string>& timelineArguments, const std::pair<BoxConstraints, TextBaseline>& input) override;

    std::string eventLabel(const RenderBox& renderBox) override;
};

// Enum for intrinsic dimension types.
enum class _IntrinsicDimensionType {
    minWidth,
    maxWidth,
    minHeight,
    maxHeight
};

// Intrinsic dimension calculation that computes the intrinsic width given the
// max height, or the intrinsic height given the max width.
class _IntrinsicDimension : public _CachedLayoutCalculation<double, double> {
public:
    explicit _IntrinsicDimension(_IntrinsicDimensionType dimension) : _dimension(dimension) {}

    // Memoizes the result of an intrinsic dimension calculation.
    double memoize(_LayoutCacheStorage& cacheStorage, const double& input, const std::function<double(const double&)>& computer) override;

    // Fills the timeline arguments with debug information for intrinsic dimension calculations.
    std::map<std::string, std::string> debugFillTimelineArguments(
        const std::map<std::string, std::string>& timelineArguments,
        const double& input) override;

    // Returns the event label for the given render box.
    std::string eventLabel(const RenderBox& renderBox) override;

    // [FIXME] Providing a compare method for map key
    bool operator<(const _IntrinsicDimension& other) const { return this < &other; }

private:
    _IntrinsicDimensionType _dimension;
};

class _LayoutCacheStorage {
public:
    // Returns a boolean indicating whether the cache storage has cached
    // intrinsics / dry layout data in it.
    bool clear();

    std::unique_ptr<std::map<std::pair<_IntrinsicDimension, double>, double>> _cachedIntrinsicDimensions;
    std::unique_ptr<std::map<BoxConstraints, Size>> _cachedDryLayoutSizes;
    std::unique_ptr<std::map<BoxConstraints, BaselineOffset>> _cachedAlphabeticBaseline;
    std::unique_ptr<std::map<BoxConstraints, BaselineOffset>> _cachedIdeoBaseline;
};

// A mixin that provides useful default behaviors for boxes with children
// managed by the [ContainerRenderObjectMixin] mixin.
//
// By convention, this class doesn't override any members of the superclass.
// Instead, it provides helpful functions that subclasses can call as
// appropriate.
template <typename SuperClass, typename ChildType, typename ParentDataType>
class RenderBoxContainerDefaultsMixin : public ContainerRenderObjectMixin<SuperClass, ChildType, ParentDataType> {
static_assert(std::is_base_of_v<RenderBox, SuperClass>);
static_assert(std::is_base_of_v<RenderBox, ChildType>);
public:
    /// Returns the baseline of the first child with a baseline.
    ///
    /// Useful when the children are displayed vertically in the same order they
    /// appear in the child list.
    std::optional<double> defaultComputeDistanceToFirstActualBaseline(TextBaseline baseline) {
        assert(!this->debugNeedsLayout());
        auto child = this->getFirstChild();
        while (child) {
            auto childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
            auto result = child->getDistanceToActualBaseline(baseline);
            if (result.has_value()) {
                return result.value() + childParentData->offset.dy();
            }
            child = childParentData->nextSibling;
        }
        return std::nullopt;
    }

    /// Returns the minimum baseline value among every child.
    ///
    /// Useful when the vertical position of the children isn't determined by the
    /// order in the child list.
    std::optional<double> defaultComputeDistanceToHighestActualBaseline(TextBaseline baseline) {
        assert(!this->debugNeedsLayout());
        BaselineOffset minBaseline = BaselineOffset::noBaseline;
        auto child = this->getFirstChild();
        while (child) {
            auto childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
            BaselineOffset candidate = BaselineOffset(child->getDistanceToActualBaseline(baseline)) + childParentData->offset.dy();
            minBaseline = minBaseline.minOf(candidate);
            child = childParentData->nextSibling;
        }
        return minBaseline.offset_;
    }

    /// Performs a hit test on each child by walking the child list backwards.
    ///
    /// Stops walking once after the first child reports that it contains the
    /// given point. Returns whether any children contain the given point.
    ///
    /// See also:
    ///
    ///  * [defaultPaint], which paints the children appropriate for this
    ///    hit-testing strategy.
    bool defaultHitTestChildren(BoxHitTestResult& result, const Offset& position) {
        auto child = this->getLastChild();
        while (child) {
            auto childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
            bool isHit = result.addWithPaintOffset(
                std::make_shared<Offset>(childParentData->offset),
                position,
                [&child, &position, childParentData](BoxHitTestResult& result, const Offset& transformed) {
                    assert(transformed == position - childParentData->offset);
                    (void)position;
                    return child->hitTest(result, transformed);
                }
            );
            if (isHit) {
                return true;
            }
            child = childParentData->previousSibling;
        }
        return false;
    }

    /// Paints each child by walking the child list forwards.
    ///
    /// See also:
    ///
    ///  * [defaultHitTestChildren], which implements hit-testing of the children
    ///    in a manner appropriate for this painting strategy.
    void defaultPaint(PaintingContext& context, const Offset& offset) {
        auto child = this->getFirstChild();
        while (child) {
            auto childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
            context.paintChild(*child.get(), childParentData->offset + offset);
            child = childParentData->nextSibling;
        }
    }

    /// Returns a list containing the children of this render object.
    ///
    /// This function is useful when you need random-access to the children of
    /// this render object. If you're accessing the children in order, consider
    /// walking the child list directly.
    std::vector<std::shared_ptr<ChildType>> getChildrenAsList() {
        std::vector<std::shared_ptr<ChildType>> result;
        auto child = this->getFirstChild();
        while (child) {
            auto childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
            result.push_back(child);
            child = childParentData->nextSibling;
        }
        return result;
    }
};

} // namespace keels
#endif // RENDERING_BOX_H