#ifndef FLUTTER_LIB_RENDERING_SLIVER_H
#define FLUTTER_LIB_RENDERING_SLIVER_H

#include <string>
#include <functional>
#include <cassert>
#include <cmath>
#include <type_traits>
#include <memory>
#include <stack>
#include <stdexcept>
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/base/matrix4.h"
#include "flutter/lib/painting/basic_types.h"
#include "flutter/lib/rendering/box.h"
#include "flutter/lib/rendering/object.h"
#include "flutter/lib/rendering/viewport_offset.h"

namespace keels {

/// The direction in which a sliver's contents are ordered, relative to the
/// scroll offset axis.
///
/// For example, a vertical alphabetical list that is going [AxisDirection.down]
/// with a [GrowthDirection.forward] would have the A at the top and the Z at
/// the bottom, with the A adjacent to the origin, as would such a list going
/// [AxisDirection.up] with a [GrowthDirection.reverse]. On the other hand, a
/// vertical alphabetical list that is going [AxisDirection.down] with a
/// [GrowthDirection.reverse] would have the Z at the top (at scroll offset
/// zero) and the A below it.
///
/// {@template flutter.rendering.GrowthDirection.sample}
/// Most scroll views by default are ordered [GrowthDirection.forward].
/// Changing the default values of [ScrollView.anchor],
/// [ScrollView.center], or both, can configure a scroll view for
/// [GrowthDirection.reverse].
///
/// {@tool dartpad}
/// This sample shows a [CustomScrollView], with [Radio] buttons in the
/// [AppBar.bottom] that change the [AxisDirection] to illustrate different
/// configurations. The [CustomScrollView.anchor] and [CustomScrollView.center]
/// properties are also set to have the 0 scroll offset positioned in the middle
/// of the viewport, with [GrowthDirection.forward] and [GrowthDirection.reverse]
/// illustrated on either side. The sliver that shares the
/// [CustomScrollView.center] key is positioned at the [CustomScrollView.anchor].
///
/// ** See code in examples/api/lib/rendering/growth_direction/growth_direction.0.dart **
/// {@end-tool}
/// {@endtemplate}
///
/// See also:
///
///   * [applyGrowthDirectionToAxisDirection], which returns the direction in
///     which the scroll offset increases.
enum class GrowthDirection {
    /// This sliver's contents are ordered in the same direction as the
    /// [AxisDirection]. For example, a vertical alphabetical list that is going
    /// [AxisDirection.down] with a [GrowthDirection.forward] would have the A at
    /// the top and the Z at the bottom, with the A adjacent to the origin.
    ///
    /// See also:
    ///
    ///   * [applyGrowthDirectionToAxisDirection], which returns the direction in
    ///     which the scroll offset increases.
    FORWARD,

    /// This sliver's contents are ordered in the opposite direction of the
    /// [AxisDirection].
    ///
    /// See also:
    ///
    ///   * [applyGrowthDirectionToAxisDirection], which returns the direction in
    ///     which the scroll offset increases.
    REVERSE,
};

/// Flips the [AxisDirection] if the [GrowthDirection] is [GrowthDirection.reverse].
///
/// Specifically, returns `axisDirection` if `growthDirection` is
/// [GrowthDirection.forward], otherwise returns [flipAxisDirection] applied to
/// `axisDirection`.
///
/// This function is useful in [RenderSliver] subclasses that are given both an
/// [AxisDirection] and a [GrowthDirection] and wish to compute the
/// [AxisDirection] in which growth will occur.
AxisDirection applyGrowthDirectionToAxisDirection(AxisDirection axisDirection, GrowthDirection growthDirection);

/// Flips the [ScrollDirection] if the [GrowthDirection] is
/// [GrowthDirection.reverse].
///
/// Specifically, returns `scrollDirection` if `scrollDirection` is
/// [GrowthDirection.forward], otherwise returns [flipScrollDirection] applied
/// to `scrollDirection`.
///
/// This function is useful in [RenderSliver] subclasses that are given both an
/// [ScrollDirection] and a [GrowthDirection] and wish to compute the
/// [ScrollDirection] in which growth will occur.
ScrollDirection applyGrowthDirectionToScrollDirection(ScrollDirection scrollDirection, GrowthDirection growthDirection);

class SliverConstraints : public Constraints {
public:
    /// Creates sliver constraints with the given information.
    SliverConstraints(AxisDirection axisDirection,
                      GrowthDirection growthDirection,
                      ScrollDirection userScrollDirection,
                      double scrollOffset,
                      double precedingScrollExtent,
                      double overlap,
                      double remainingPaintExtent,
                      double crossAxisExtent,
                      AxisDirection crossAxisDirection,
                      double viewportMainAxisExtent,
                      double remainingCacheExtent,
                      double cacheOrigin);

    /// Creates a copy of this object but with the given fields replaced with the
    /// new values.
    SliverConstraints copyWith(std::optional<AxisDirection> &axisDirection,
                               std::optional<GrowthDirection> &growthDirection,
                               std::optional<ScrollDirection> &userScrollDirection,
                               std::optional<double> &scrollOffset,
                               std::optional<double> &precedingScrollExtent,
                               std::optional<double> &overlap,
                               std::optional<double> &remainingPaintExtent,
                               std::optional<double> &crossAxisExtent,
                               std::optional<AxisDirection> &crossAxisDirection,
                               std::optional<double> &viewportMainAxisExtent,
                               std::optional<double> &remainingCacheExtent,
                               std::optional<double> &cacheOrigin) const;

    /// The direction in which the [scrollOffset] and [remainingPaintExtent]
    /// increase.
    ///
    /// {@tool dartpad}
    /// This sample shows a [CustomScrollView], with [Radio] buttons in the
    /// [AppBar.bottom] that change the [AxisDirection] to illustrate different
    /// configurations.
    ///
    /// ** See code in examples/api/lib/painting/axis_direction/axis_direction.0.dart **
    /// {@end-tool}
    const AxisDirection axisDirection;

    /// The direction in which the contents of slivers are ordered, relative to
    /// the [axisDirection].
    ///
    /// For example, if the [axisDirection] is [AxisDirection.up], and the
    /// [growthDirection] is [GrowthDirection.forward], then an alphabetical list
    /// will have A at the bottom, then B, then C, and so forth, with Z at the
    /// top, with the bottom of the A at scroll offset zero, and the top of the Z
    /// at the highest scroll offset.
    ///
    /// If a viewport has an overall [AxisDirection] of [AxisDirection.down], then
    /// slivers above the absolute zero offset will have an axis of
    /// [AxisDirection.up] and a growth direction of [GrowthDirection.reverse],
    /// while slivers below the absolute zero offset will have the same axis
    /// direction as the viewport and a growth direction of
    /// [GrowthDirection.forward]. (The slivers with a reverse growth direction
    /// still see only positive scroll offsets; the scroll offsets are reversed as
    /// well, with zero at the absolute zero point, and positive numbers going
    /// away from there.)
    ///
    /// Normally, the absolute zero offset is determined by the viewport's
    /// [RenderViewport.center] and [RenderViewport.anchor] properties.
    ///
    /// {@macro flutter.rendering.GrowthDirection.sample}
    const GrowthDirection growthDirection;

    /// The direction in which the user is attempting to scroll, relative to the
    /// [axisDirection] and [growthDirection].
    ///
    /// For example, if [growthDirection] is [GrowthDirection.forward] and
    /// [axisDirection] is [AxisDirection.down], then a
    /// [ScrollDirection.reverse] means that the user is scrolling down, in the
    /// positive [scrollOffset] direction.
    ///
    /// If the _user_ is not scrolling, this will return [ScrollDirection.idle]
    /// even if there is (for example) a [ScrollActivity] currently animating the
    /// position.
    ///
    /// This is used by some slivers to determine how to react to a change in
    /// scroll offset. For example, [RenderSliverFloatingPersistentHeader] will
    /// only expand a floating app bar when the [userScrollDirection] is in the
    /// positive scroll offset direction.
    ///
    /// {@macro flutter.rendering.ScrollDirection.sample}
    const ScrollDirection userScrollDirection;

    /// {@template flutter.rendering.SliverConstraints.scrollOffset}
    /// The scroll offset, in this sliver's coordinate system, that corresponds to
    /// the earliest visible part of this sliver in the [AxisDirection] if
    /// [SliverConstraints.growthDirection] is [GrowthDirection.forward] or in the opposite
    /// [AxisDirection] direction if [SliverConstraints.growthDirection] is [GrowthDirection.reverse].
    ///
    /// For example, if [AxisDirection] is [AxisDirection.down] and [SliverConstraints.growthDirection]
    /// is [GrowthDirection.forward], then scroll offset is the amount the top of
    /// the sliver has been scrolled past the top of the viewport.
    ///
    /// This value is typically used to compute whether this sliver should still
    /// protrude into the viewport via [SliverGeometry.paintExtent] and
    /// [SliverGeometry.layoutExtent] considering how far the beginning of the
    /// sliver is above the beginning of the viewport.
    ///
    /// For slivers whose top is not past the top of the viewport, the
    /// [scrollOffset] is `0` when [AxisDirection] is [AxisDirection.down] and
    /// [SliverConstraints.growthDirection] is [GrowthDirection.forward]. The set of slivers with
    /// [scrollOffset] `0` includes all the slivers that are below the bottom of the
    /// viewport.
    ///
    /// [SliverConstraints.remainingPaintExtent] is typically used to accomplish
    /// the same goal of computing whether scrolled out slivers should still
    /// partially 'protrude in' from the bottom of the viewport.
    ///
    /// Whether this corresponds to the beginning or the end of the sliver's
    /// contents depends on the [SliverConstraints.growthDirection].
    /// {@endtemplate}
    const double scrollOffset;

    /// {@template flutter.rendering.SliverConstraints.precedingScrollExtent}
    /// The scroll distance that has been consumed by all [RenderSliver]s that
    /// came before this [RenderSliver].
    ///
    /// # Edge Cases
    ///
    /// [RenderSliver]s often lazily create their internal content as layout
    /// occurs, e.g., [SliverList]. In this case, when [RenderSliver]s exceed the
    /// viewport, their children are built lazily, and the [RenderSliver] does not
    /// have enough information to estimate its total extent,
    /// [precedingScrollExtent] will be [double.infinity] for all [RenderSliver]s
    /// that appear after the lazily constructed child. This is because a total
    /// [SliverGeometry.scrollExtent] cannot be calculated unless all inner
    /// children have been created and sized, or the number of children and
    /// estimated extents are provided. The infinite [SliverGeometry.scrollExtent]
    /// will become finite as soon as enough information is available to estimate
    /// the overall extent of all children within the given [RenderSliver].
    ///
    /// [RenderSliver]s may legitimately be infinite, meaning that they can scroll
    /// content forever without reaching the end. For any [RenderSliver]s that
    /// appear after the infinite [RenderSliver], the [precedingScrollExtent] will
    /// be [double.infinity].
    /// {@endtemplate}
    const double precedingScrollExtent;

    /// The number of pixels from where the pixels corresponding to the
    /// [scrollOffset] will be painted up to the first pixel that has not yet been
    /// painted on by an earlier sliver, in the [axisDirection].
    ///
    /// For example, if the previous sliver had a [SliverGeometry.paintExtent] of
    /// 100.0 pixels but a [SliverGeometry.layoutExtent] of only 50.0 pixels,
    /// then the [overlap] of this sliver will be 50.0.
    ///
    /// This is typically ignored unless the sliver is itself going to be pinned
    /// or floating and wants to avoid doing so under the previous sliver.
    const double overlap;

    /// The number of pixels of content that the sliver should consider providing.
    /// (Providing more pixels than this is inefficient.)
    ///
    /// The actual number of pixels provided should be specified in the
    /// [RenderSliver.geometry] as [SliverGeometry.paintExtent].
    ///
    /// This value may be infinite, for example if the viewport is an
    /// unconstrained [RenderShrinkWrappingViewport].
    ///
    /// This value may be 0.0, for example if the sliver is scrolled off the
    /// bottom of a downwards vertical viewport.
    const double remainingPaintExtent;

    /// The number of pixels in the cross-axis.
    ///
    /// For a vertical list, this is the width of the sliver.
    const double crossAxisExtent;

    /// The direction in which children should be placed in the cross axis.
    ///
    /// Typically used in vertical lists to describe whether the ambient
    /// [TextDirection] is [TextDirection.rtl] or [TextDirection.ltr].
    const AxisDirection crossAxisDirection;

    /// The number of pixels the viewport can display in the main axis.
    ///
    /// For a vertical list, this is the height of the viewport.
    const double viewportMainAxisExtent;

    /// Describes how much content the sliver should provide starting from the
    /// [cacheOrigin].
    ///
    /// Not all content in the [remainingCacheExtent] will be visible as some
    /// of it might fall into the cache area of the viewport.
    ///
    /// Each sliver should start laying out content at the [cacheOrigin] and
    /// try to provide as much content as the [remainingCacheExtent] allows.
    ///
    /// The [remainingCacheExtent] is always larger or equal to the
    /// [remainingPaintExtent]. Content, that falls in the [remainingCacheExtent],
    /// but is outside of the [remainingPaintExtent] is currently not visible
    /// in the viewport.
    ///
    /// See also:
    ///
    ///  * [RenderViewport.cacheExtent] for a description of a viewport's cache area.
    const double remainingCacheExtent;

    /// Where the cache area starts relative to the [scrollOffset].
    ///
    /// Slivers that fall into the cache area located before the leading edge and
    /// after the trailing edge of the viewport should still render content
    /// because they are about to become visible when the user scrolls.
    ///
    /// The [cacheOrigin] describes where the [remainingCacheExtent] starts relative
    /// to the [scrollOffset]. A cache origin of 0 means that the sliver does not
    /// have to provide any content before the current [scrollOffset]. A
    /// [cacheOrigin] of -250.0 means that even though the first visible part of
    /// the sliver will be at the provided [scrollOffset], the sliver should
    /// render content starting 250.0 before the [scrollOffset] to fill the
    /// cache area of the viewport.
    ///
    /// The [cacheOrigin] is always negative or zero and will never exceed
    /// -[scrollOffset]. In other words, a sliver is never asked to provide
    /// content before its zero [scrollOffset].
    ///
    /// See also:
    ///
    ///  * [RenderViewport.cacheExtent] for a description of a viewport's cache area.
    const double cacheOrigin;

    /// The axis along which the [scrollOffset] and [remainingPaintExtent] are measured.
    Axis getAxis() const;

    /// Return what the [growthDirection] would be if the [axisDirection] was
    /// either [AxisDirection.down] or [AxisDirection.right].
    ///
    /// This is the same as [growthDirection] unless the [axisDirection] is either
    /// [AxisDirection.up] or [AxisDirection.left], in which case it is the
    /// opposite growth direction.
    ///
    /// This can be useful in combination with [axis] to view the [axisDirection]
    /// and [growthDirection] in different terms.
    GrowthDirection getNormalizedGrowthDirection() const;

    bool isTight() const override
    {
        return false;
    }

    bool isNormalized() const override;

    BoxConstraints asBoxConstraints(double minExtent = 0.0,
                                    double maxExtent = std::numeric_limits<double>::infinity(),
                                    std::optional<double> crossAxisExtent = std::nullopt) const;

    bool operator==(const SliverConstraints &other) const;
    bool operator!=(const SliverConstraints &other) const;

    // [TODO]
    // int get hashCode

    std::string toString() const;

    // [TODO]: debug do not support now
    // bool debugAssertIsValid()
};

/// Describes the amount of space occupied by a [RenderSliver].
///
/// A sliver can occupy space in several different ways, which is why this class
/// contains multiple values.
class SliverGeometry : public Diagnosticable {
public:
    /// Creates an object that describes the amount of space occupied by a sliver.
    ///
    /// If the [layoutExtent] argument is null, [layoutExtent] defaults to the
    /// [paintExtent]. If the [hitTestExtent] argument is null, [hitTestExtent]
    /// defaults to the [paintExtent]. If [visible] is null, [visible] defaults to
    /// whether [paintExtent] is greater than zero.
    SliverGeometry(std::optional<double> layoutExtent,
                   std::optional<double> hitTestExtent,
                   std::optional<bool> visible,
                   std::optional<double> cacheExtent,
                   double scrollExtent = 0.0,
                   double paintExtent = 0.0,
                   double paintOrigin = 0.0,
                   double maxPaintExtent = 0.0,
                   double maxScrollObstructionExtent = 0.0,
                   double crossAxisExtent = 0.0,
                   bool hasVisualOverflow = false,
                   std::optional<double> scrollOffsetCorrection = std::nullopt);

    SliverGeometry() = default;

    /// Creates a copy of this object but with the given fields replaced with the
    /// new values.
    SliverGeometry copyWith(std::optional<double> scrollExtent,
                            std::optional<double> paintExtent,
                            std::optional<double> paintOrigin,
                            std::optional<double> layoutExtent,
                            std::optional<double> maxPaintExtent,
                            std::optional<double> maxScrollObstructionExtent,
                            std::optional<double> crossAxisExtent,
                            std::optional<double> hitTestExtent,
                            std::optional<bool> visible,
                            std::optional<bool> hasVisualOverflow,
                            std::optional<double> cacheExtent) const;

    /// A sliver that occupies no space at all.
    static std::shared_ptr<SliverGeometry> zero;

    /// The (estimated) total scrollable extent that this sliver has content for.
    ///
    /// This is the amount of scrolling the user needs to do to get from the
    /// beginning of this sliver to the end of this sliver.
    ///
    /// The value is used to calculate the [SliverConstraints.scrollOffset] of
    /// all slivers in the scrollable and thus should be provided whether the
    /// sliver is currently in the viewport or not.
    ///
    /// In a typical scrolling scenario, the [scrollExtent] is constant for a
    /// sliver throughout the scrolling while [paintExtent] and [layoutExtent]
    /// will progress from `0` when offscreen to between `0` and [scrollExtent]
    /// as the sliver scrolls partially into and out of the screen and is
    /// equal to [scrollExtent] while the sliver is entirely on screen. However,
    /// these relationships can be customized to achieve more special effects.
    ///
    /// This value must be accurate if the [paintExtent] is less than the
    /// [SliverConstraints.remainingPaintExtent] provided during layout.
    double scrollExtent() const
    {
        return scrollExtent_;
    }

    /// The visual location of the first visible part of this sliver relative to
    /// its layout position.
    ///
    /// For example, if the sliver wishes to paint visually before its layout
    /// position, the [paintOrigin] is negative. The coordinate system this sliver
    /// uses for painting is relative to this [paintOrigin]. In other words,
    /// when [RenderSliver.paint] is called, the (0, 0) position of the [Offset]
    /// given to it is at this [paintOrigin].
    ///
    /// The coordinate system used for the [paintOrigin] itself is relative
    /// to the start of this sliver's layout position rather than relative to
    /// its current position on the viewport. In other words, in a typical
    /// scrolling scenario, [paintOrigin] remains constant at 0.0 rather than
    /// tracking from 0.0 to [SliverConstraints.viewportMainAxisExtent] as the
    /// sliver scrolls past the viewport.
    ///
    /// This value does not affect the layout of subsequent slivers. The next
    /// sliver is still placed at [layoutExtent] after this sliver's layout
    /// position. This value does affect where the [paintExtent] extent is
    /// measured from when computing the [SliverConstraints.overlap] for the next
    /// sliver.
    ///
    /// Defaults to 0.0, which means slivers start painting at their layout
    /// position by default.
    double paintOrigin() const
    {
        return paintOrigin_;
    }

    /// The amount of currently visible visual space that was taken by the sliver
    /// to render the subset of the sliver that covers all or part of the
    /// [SliverConstraints.remainingPaintExtent] in the current viewport.
    ///
    /// This value does not affect how the next sliver is positioned. In other
    /// words, if this value was 100 and [layoutExtent] was 0, typical slivers
    /// placed after it would end up drawing in the same 100 pixel space while
    /// painting.
    ///
    /// This must be between zero and [SliverConstraints.remainingPaintExtent].
    ///
    /// This value is typically 0 when outside of the viewport and grows or
    /// shrinks from 0 or to 0 as the sliver is being scrolled into and out of the
    /// viewport unless the sliver wants to achieve a special effect and paint
    /// even when scrolled away.
    ///
    /// This contributes to the calculation for the next sliver's
    /// [SliverConstraints.overlap].
    double paintExtent() const
    {
        return paintExtent_;
    }

    /// The distance from the first visible part of this sliver to the first
    /// visible part of the next sliver, assuming the next sliver's
    /// [SliverConstraints.scrollOffset] is zero.
    ///
    /// This must be between zero and [paintExtent]. It defaults to [paintExtent].
    ///
    /// This value is typically 0 when outside of the viewport and grows or
    /// shrinks from 0 or to 0 as the sliver is being scrolled into and out of the
    /// viewport unless the sliver wants to achieve a special effect and push
    /// down the layout start position of subsequent slivers before the sliver is
    /// even scrolled into the viewport.
    double layoutExtent() const
    {
        return layoutExtent_;
    }

    /// The (estimated) total paint extent that this sliver would be able to
    /// provide if the [SliverConstraints.remainingPaintExtent] was infinite.
    ///
    /// This is used by viewports that implement shrink-wrapping.
    ///
    /// By definition, this cannot be less than [paintExtent].
    double maxPaintExtent() const
    {
        return maxPaintExtent_;
    }

    /// The maximum extent by which this sliver can reduce the area in which
    /// content can scroll if the sliver were pinned at the edge.
    ///
    /// Slivers that never get pinned at the edge, should return zero.
    ///
    /// A pinned app bar is an example for a sliver that would use this setting:
    /// When the app bar is pinned to the top, the area in which content can
    /// actually scroll is reduced by the height of the app bar.
    double maxScrollObstructionExtent() const
    {
        return maxScrollObstructionExtent_;
    }

    /// The distance from where this sliver started painting to the bottom of
    /// where it should accept hits.
    ///
    /// This must be between zero and [paintExtent]. It defaults to [paintExtent].
    double hitTestExtent() const
    {
        return hitTestExtent_;
    }

    /// Whether this sliver should be painted.
    ///
    /// By default, this is true if [paintExtent] is greater than zero, and
    /// false if [paintExtent] is zero.
    bool visible() const
    {
        return visible_;
    }

    /// Whether this sliver has visual overflow.
    ///
    /// By default, this is false, which means the viewport does not need to clip
    /// its children. If any slivers have visual overflow, the viewport will apply
    /// a clip to its children.
    bool hasVisualOverflow() const
    {
        return hasVisualOverflow_;
    }

    /// If this is non-zero after [RenderSliver.performLayout] returns, the scroll
    /// offset will be adjusted by the parent and then the entire layout of the
    /// parent will be rerun.
    ///
    /// When the value is non-zero, the [RenderSliver] does not need to compute
    /// the rest of the values when constructing the [SliverGeometry] or call
    /// [RenderObject.layout] on its children since [RenderSliver.performLayout]
    /// will be called again on this sliver in the same frame after the
    /// [SliverConstraints.scrollOffset] correction has been applied, when the
    /// proper [SliverGeometry] and layout of its children can be computed.
    ///
    /// If the parent is also a [RenderSliver], it must propagate this value
    /// in its own [RenderSliver.geometry] property until a viewport which adjusts
    /// its offset based on this value.
    std::optional<double> scrollOffsetCorrection() const
    {
        return scrollOffsetCorrection_;
    }

    /// How many pixels the sliver has consumed in the
    /// [SliverConstraints.remainingCacheExtent].
    ///
    /// This value should be equal to or larger than the [layoutExtent] because
    /// the sliver always consumes at least the [layoutExtent] from the
    /// [SliverConstraints.remainingCacheExtent] and possibly more if it falls
    /// into the cache area of the viewport.
    ///
    /// See also:
    ///
    ///  * [RenderViewport.cacheExtent] for a description of a viewport's cache area.
    double cacheExtent() const
    {
        return cacheExtent_;
    }

    /// The amount of space allocated to the cross axis.
    ///
    /// This value will be typically null unless it is different from
    /// [SliverConstraints.crossAxisExtent]. If null, then the cross axis extent of
    /// the sliver is assumed to be the same as the [SliverConstraints.crossAxisExtent].
    /// This is because slivers typically consume all of the extent that is available
    /// in the cross axis.
    ///
    /// See also:
    ///
    ///  * [SliverConstrainedCrossAxis] for an example of a sliver which takes up
    ///    a smaller cross axis extent than the provided constraint.
    ///  * [SliverCrossAxisGroup] for an example of a sliver which makes use of this
    ///  [crossAxisExtent] to lay out their children.
    double crossAxisExtent() const
    {
        return crossAxisExtent_;
    }

    // [TODO]: debug do not support now
    // bool debugAssertIsValid();

    // [TODO]: debug do not support now
    // void debugFillProperties();

    // [TODO]: debug do not support now
    // String toStringShort();

private:
    double layoutExtent_;
    double hitTestExtent_;
    bool visible_;
    double cacheExtent_;
    double scrollExtent_;
    double paintExtent_;
    double paintOrigin_;
    double maxPaintExtent_;
    double maxScrollObstructionExtent_;
    double crossAxisExtent_;
    bool hasVisualOverflow_;
    std::optional<double> scrollOffsetCorrection_;
};

class SliverHitTestResult;

/// Method signature for hit testing a [RenderSliver].
///
/// Used by [SliverHitTestResult.addWithAxisOffset] to hit test [RenderSliver]
/// children.
///
/// See also:
///
///  * [RenderSliver.hitTest], which documents more details around hit testing
///    [RenderSliver]s.
using SliverHitTest =
    std::function<bool(SliverHitTestResult result, double mainAxisPosition, double crossAxisPosition)>;

class SliverHitTestResult : public HitTestResult {
public:
    /// Creates an empty hit test result for hit testing on [RenderSliver].
    SliverHitTestResult() = default;

    /// Wraps `result` to create a [HitTestResult] that implements the
    /// [SliverHitTestResult] protocol for hit testing on [RenderSliver]s.
    ///
    /// This method is used by [RenderObject]s that adapt between the
    /// [RenderSliver]-world and the non-[RenderSliver]-world to convert a
    /// (subtype of) [HitTestResult] to a [SliverHitTestResult] for hit testing on
    /// [RenderSliver]s.
    ///
    /// The [HitTestEntry] instances added to the returned [SliverHitTestResult]
    /// are also added to the wrapped `result` (both share the same underlying
    /// data structure to store [HitTestEntry] instances).
    ///
    /// See also:
    ///
    ///  * [HitTestResult.wrap], which turns a [SliverHitTestResult] back into a
    ///    generic [HitTestResult].
    ///  * [BoxHitTestResult.wrap], which turns a [SliverHitTestResult] into a
    ///    [BoxHitTestResult] for hit testing on [RenderBox] children.
    static SliverHitTestResult wrap(const HitTestResult &other)
    {
        return HitTestResult::wrap<SliverHitTestResult>(other);
    }

    /// Transforms `mainAxisPosition` and `crossAxisPosition` to the local
    /// coordinate system of a child for hit-testing the child.
    ///
    /// The actual hit testing of the child needs to be implemented in the
    /// provided `hitTest` callback, which is invoked with the transformed
    /// `position` as argument.
    ///
    /// For the transform `mainAxisOffset` is subtracted from `mainAxisPosition`
    /// and `crossAxisOffset` is subtracted from `crossAxisPosition`.
    ///
    /// The `paintOffset` describes how the paint position of a point painted at
    /// the provided `mainAxisPosition` and `crossAxisPosition` would change after
    /// `mainAxisOffset` and `crossAxisOffset` have been applied. This
    /// `paintOffset` is used to properly convert [PointerEvent]s to the local
    /// coordinate system of the event receiver.
    ///
    /// The `paintOffset` may be null if `mainAxisOffset` and `crossAxisOffset` are
    /// both zero.
    ///
    /// The function returns the return value of `hitTest`.
    bool addWithAxisOffset(std::shared_ptr<Offset> &paintOffset,
                           double mainAxisOffset,
                           double crossAxisOffset,
                           double mainAxisPosition,
                           double crossAxisPosition,
                           SliverHitTest hitTest);
};

class SliverHitTestEntry : public HitTestEntry<HitTestTarget> {
public:
    /// Creates a sliver hit test entry.
    SliverHitTestEntry(std::shared_ptr<HitTestTarget> target, double mainAxisPosition, double crossAxisPosition)
        : HitTestEntry(target), mainAxisPosition_(mainAxisPosition), crossAxisPosition_(crossAxisPosition) {}

    double mainAxisPosition() const { return mainAxisPosition_; }

    double crossAxisPosition() const { return crossAxisPosition_; }

    // [FIXME]: this should be a override method
    std::string toString() const;

private:
    const double mainAxisPosition_;
    const double crossAxisPosition_;
};

// Abstract class representing a sliver in the render tree
//
// Slivers are specialized render objects designed for scrollable lists in a single
// dimension. This class handles the core layout algorithms and geometry calculations
// required for scroll effects.
class RenderSliver : public RenderObject {
public:
    // layout input
    std::shared_ptr<const Constraints> constraints() const override;

    /// The amount of space this sliver occupies.
    ///
    /// This value is stale whenever this object is marked as needing layout.
    /// During [performLayout], do not read the [geometry] of a child unless you
    /// pass true for parentUsesSize when calling the child's [layout] function.
    ///
    /// The geometry of a sliver should be set only during the sliver's
    /// [performLayout] or [performResize] functions. If you wish to change the
    /// geometry of a sliver outside of those functions, call [markNeedsLayout]
    /// instead to schedule a layout of the sliver.
    std::shared_ptr<SliverGeometry> getGeometry() const
    {
        return geometry_;
    }

    void setGeometry(std::shared_ptr<SliverGeometry> &value);

    /// The bounds of this sliver for semantic purposes
    Rect getSemanticBounds() const override;

    /// The bounds of this sliver for painting purposes
    Rect getPaintBounds() const override;

    /// Reset size information during debugging
    void debugResetSize() override {}

    // [TODO]: debug do not support now
    // void debugAssertDoesMeetConstraints();

    void performResize() override
    {
        assert(false && "RenderSliver does not support performResize()");
    }

    /// For a center sliver, the distance before the absolute zero scroll offset
    /// that this sliver can cover.
    ///
    /// For example, if an [AxisDirection.down] viewport with an
    /// [RenderViewport.anchor] of 0.5 has a single sliver with a height of 100.0
    /// and its [centerOffsetAdjustment] returns 50.0, then the sliver will be
    /// centered in the viewport when the scroll offset is 0.0.
    ///
    /// The distance here is in the opposite direction of the
    /// [RenderViewport.axisDirection], so values will typically be positive.
    virtual double getCenterOffsetAdjustment() const
    {
        return 0.0;
    }

    /// Determines the set of render objects located at the given position.
    ///
    /// Returns true if the given point is contained in this render object or one
    /// of its descendants. Adds any render objects that contain the point to the
    /// given hit test result.
    ///
    /// The caller is responsible for providing the position in the local
    /// coordinate space of the callee. The callee is responsible for checking
    /// whether the given position is within its bounds.
    ///
    /// Hit testing requires layout to be up-to-date but does not require painting
    /// to be up-to-date. That means a render object can rely upon [performLayout]
    /// having been called in [hitTest] but cannot rely upon [paint] having been
    /// called. For example, a render object might be a child of a [RenderOpacity]
    /// object, which calls [hitTest] on its children when its opacity is zero
    /// even though it does not [paint] its children.
    ///
    /// ## Coordinates for RenderSliver objects
    ///
    /// The `mainAxisPosition` is the distance in the [AxisDirection] (after
    /// applying the [GrowthDirection]) from the edge of the sliver's painted
    /// area. This can be an unusual direction, for example in the
    /// [AxisDirection.up] case this is a distance from the _bottom_ of the
    /// sliver's painted area.
    ///
    /// The `crossAxisPosition` is the distance in the other axis. If the cross
    /// axis is horizontal (i.e. the [SliverConstraints.axisDirection] is either
    /// [AxisDirection.down] or [AxisDirection.up]), then the `crossAxisPosition`
    /// is a distance from the left edge of the sliver. If the cross axis is
    /// vertical (i.e. the [SliverConstraints.axisDirection] is either
    /// [AxisDirection.right] or [AxisDirection.left]), then the
    /// `crossAxisPosition` is a distance from the top edge of the sliver.
    ///
    /// ## Implementing hit testing for slivers
    ///
    /// The most straight-forward way to implement hit testing for a new sliver
    /// render object is to override its [hitTestSelf] and [hitTestChildren]
    /// methods.
    bool hitTest(SliverHitTestResult &result, double mainAxisPosition, double crossAxisPosition);

    /// Computes the portion of the region from `from` to `to` that is visible,
    /// assuming that only the region from the [SliverConstraints.scrollOffset]
    /// that is [SliverConstraints.remainingPaintExtent] high is visible, and that
    /// the relationship between scroll offsets and paint offsets is linear.
    ///
    /// For example, if the constraints have a scroll offset of 100 and a
    /// remaining paint extent of 100, and the arguments to this method describe
    /// the region 50..150, then the returned value would be 50 (from scroll
    /// offset 100 to scroll offset 150).
    ///
    /// This method is not useful if there is not a 1:1 relationship between
    /// consumed scroll offset and consumed paint extent. For example, if the
    /// sliver always paints the same amount but consumes a scroll offset extent
    /// that is proportional to the [SliverConstraints.scrollOffset], then this
    /// function's results will not be consistent.
    // This could be a static method but isn't, because it would be less convenient
    // to call it from subclasses if it was.
    double calculatePaintOffset(const SliverConstraints &constraints, double from, double to);

    /// Computes the portion of the region from `from` to `to` that is within
    /// the cache extent of the viewport, assuming that only the region from the
    /// [SliverConstraints.cacheOrigin] that is
    /// [SliverConstraints.remainingCacheExtent] high is visible, and that
    /// the relationship between scroll offsets and paint offsets is linear.
    ///
    /// This method is not useful if there is not a 1:1 relationship between
    /// consumed scroll offset and consumed cache extent.
    double calculateCacheOffset(const SliverConstraints &constraints, double from, double to);

    /// Override this method if this render object can be hit even if its
    /// children were not hit.
    ///
    /// Used by [hitTest]. If you override [hitTest] and do not call this
    /// function, then you don't need to implement this function.
    ///
    /// For a discussion of the semantics of the arguments, see [hitTest].
    virtual bool hitTestSelf(double mainAxisPosition, double crossAxisPosition)
    {
        return false;
    }

    /// Override this method to check whether any children are located at the
    /// given position.
    ///
    /// Typically children should be hit-tested in reverse paint order so that
    /// hit tests at locations where children overlap hit the child that is
    /// visually "on top" (i.e., paints later).
    ///
    /// Used by [hitTest]. If you override [hitTest] and do not call this
    /// function, then you don't need to implement this function.
    ///
    /// For a discussion of the semantics of the arguments, see [hitTest].
    virtual bool hitTestChildren(SliverHitTestResult& result, double mainAxisPosition, double crossAxisPosition)
    {
        return false;
    }

    /// Returns the distance from the leading _visible_ edge of the sliver to the
    /// side of the given child closest to that edge.
    ///
    /// For example, if the [constraints] describe this sliver as having an axis
    /// direction of [AxisDirection.down], then this is the distance from the top
    /// of the visible portion of the sliver to the top of the child. On the other
    /// hand, if the [constraints] describe this sliver as having an axis
    /// direction of [AxisDirection.up], then this is the distance from the bottom
    /// of the visible portion of the sliver to the bottom of the child. In both
    /// cases, this is the direction of increasing
    /// [SliverConstraints.scrollOffset] and
    /// [SliverLogicalParentData.layoutOffset].
    ///
    /// For children that are [RenderSliver]s, the leading edge of the _child_
    /// will be the leading _visible_ edge of the child, not the part of the child
    /// that would locally be a scroll offset 0.0. For children that are not
    /// [RenderSliver]s, for example a [RenderBox] child, it's the actual distance
    /// to the edge of the box, since those boxes do not know how to handle being
    /// scrolled.
    ///
    /// This method differs from [childScrollOffset] in that
    /// [childMainAxisPosition] gives the distance from the leading _visible_ edge
    /// of the sliver whereas [childScrollOffset] gives the distance from the
    /// sliver's zero scroll offset.
    ///
    /// Calling this for a child that is not visible is not valid.
    virtual double childMainAxisPosition(const std::shared_ptr<RenderObject> &child)
    {
        assert(false && "RenderSliver subclass must implement childMainAxisPosition");
        return 0.0;
    }

    /// Returns the distance along the cross axis from the zero of the cross axis
    /// in this sliver's [paint] coordinate space to the nearest side of the given
    /// child.
    ///
    /// For example, if the [constraints] describe this sliver as having an axis
    /// direction of [AxisDirection.down], then this is the distance from the left
    /// of the sliver to the left of the child. Similarly, if the [constraints]
    /// describe this sliver as having an axis direction of [AxisDirection.up],
    /// then this is value is the same. If the axis direction is
    /// [AxisDirection.left] or [AxisDirection.right], then it is the distance
    /// from the top of the sliver to the top of the child.
    ///
    /// Calling this for a child that is not visible is not valid.
    virtual double childCrossAxisPosition(const RenderObject &child) const
    {
        return 0.0;
    }

    /// Returns the scroll offset for the leading edge of the given child.
    ///
    /// The `child` must be a child of this sliver.
    ///
    /// This method differs from [childMainAxisPosition] in that
    /// [childMainAxisPosition] gives the distance from the leading _visible_ edge
    /// of the sliver whereas [childScrollOffset] gives the distance from sliver's
    /// zero scroll offset.
    virtual double childScrollOffset(const RenderObject &child) const
    {
        assert(child.getParent() == this);
        return 0.0;
    }

    void applyPaintTransform(const RenderObject &child, Matrix4 &transform) override
    {
        assert(false && "RenderSliver subclass must implement applyPaintTransform");
    }

    /// This returns a [Size] with dimensions relative to the leading edge of the
    /// sliver, specifically the same offset that is given to the [paint] method.
    /// This means that the dimensions may be negative.
    ///
    /// This is only valid after [layout] has completed.
    ///
    /// See also:
    ///
    ///  * [getAbsoluteSize], which returns absolute size.
    Size getAbsoluteSizeRelativeToOrigin() const;

    /// This returns the absolute [Size] of the sliver.
    ///
    /// The dimensions are always positive and calling this is only valid after
    /// [layout] has completed.
    ///
    /// See also:
    ///
    ///  * [getAbsoluteSizeRelativeToOrigin], which returns the size relative to
    ///    the leading edge of the sliver.
    Size getAbsoluteSize() const;

    // [TODO]: debug do not support now
    // void _debugDrawArrow(Canvas canvas, Paint paint, Offset p0, Offset p1, GrowthDirection direction);

    // [TODO]: debug do not support now
    // void debugPaint(PaintingContext& context, const Offset& offset);

    // This override exists only to change the type of the second argument.
    void handleEvent(std::shared_ptr<PointerEvent> event, const HitTestEntry<HitTestTarget> &entry) override {}

    // [TODO]: debug do not support now
    // void debugFillProperties(DiagnosticPropertiesBuilder& properties);

private:
    // FIXME: Using unique_ptr adds indirection which may impact performance in
    // layout hot paths. Consider using value semantics if geometry objects are small.
    std::shared_ptr<SliverGeometry> geometry_;
};

/// Parent data structure used by parents of slivers that position their
/// children using layout offsets.
///
/// This data structure is optimized for fast layout. It is best used by parents
/// that expect to have many children whose relative positions don't change even
/// when the scroll offset does.
class SliverLogicalParentData : public ParentData {
public:
    ParentDataKind getParentDataKind() override { return ParentDataKind::SLIVER_LOGICAL; }
    /// The position of the child relative to the zero scroll offset.
    ///
    /// The number of pixels from the zero scroll offset of the parent sliver
    /// (the line at which its [SliverConstraints.scrollOffset] is zero) to the
    /// side of the child closest to that offset. A [layoutOffset] can be null
    /// when it cannot be determined. The value will be set after layout.
    ///
    /// In a typical list, this does not change as the parent is scrolled.
    ///
    /// Defaults to null.
    std::optional<double> layoutOffset = std::nullopt;

    std::string toString() const override;
};

class SliverLogicalContainerParentData : public ContainerParentDataMixin<ParentData, RenderBox> {
    SliverLogicalContainerParentData () = default;
    virtual ~SliverLogicalContainerParentData () = default;
};

/// Mixin for [RenderSliver] subclasses that provides some utility functions.
template<typename SuperClass>
class RenderSliverHelpers : public SuperClass {
// mixin RenderSliverHelpers implements RenderSliver
public:
    /// Utility function for [hitTestChildren] for use when the children are
    /// [RenderBox] widgets.
    ///
    /// This function takes care of converting the position from the sliver
    /// coordinate system to the Cartesian coordinate system used by [RenderBox].
    ///
    /// This function relies on [childMainAxisPosition] to determine the position of
    /// child in question.
    ///
    /// Calling this for a child that is not visible is not valid.
    bool hitTestBoxChild(
        BoxHitTestResult& result, RenderBox& child, double mainAxisPosition, double crossAxisPosition)
    {
        auto sliverConstraints = std::static_pointer_cast<const SliverConstraints>(this->constraints());
        const bool rightWayUp = _getRightWayUp(*sliverConstraints);
        double delta = this->childMainAxisPosition(std::make_shared<RenderObject>(child));  // RenderSliver
        const double crossAxisDelta = this->childCrossAxisPosition(child); // RenderSliver
        double absolutePosition = mainAxisPosition - delta;
        const double absoluteCrossAxisPosition = crossAxisPosition - crossAxisDelta;
        Offset paintOffset, transformedPosition;
    
        switch (sliverConstraints->getAxis()) {
            case Axis::HORIZONTAL:
                if (!rightWayUp) {
                    absolutePosition = child.getSize().width() - absolutePosition;
                    delta = this->getGeometry()->paintExtent() - child.getSize().width() - delta;
                }
                paintOffset = Offset(delta, crossAxisDelta);
                transformedPosition = Offset(absolutePosition, absoluteCrossAxisPosition);
                break;
            case Axis::VERTICAL:
                if (!rightWayUp) {
                    absolutePosition = child.getSize().height() - absolutePosition;
                    delta = this->getGeometry()->paintExtent() - child.getSize().height() - delta;
                }
                paintOffset = Offset(crossAxisDelta, delta);
                transformedPosition = Offset(absoluteCrossAxisPosition, absolutePosition);
                break;
            default:
                break;
        }
        
        return result.addWithOutOfBandPosition(
            std::make_shared<Offset>(paintOffset), nullptr, nullptr,
            [&](BoxHitTestResult& res) {
                return child.hitTest(res, transformedPosition);
            }
        );
    }

    /// Utility function for [applyPaintTransform] for use when the children are
    /// [RenderBox] widgets.
    ///
    /// This function turns the value returned by [childMainAxisPosition] and
    /// [childCrossAxisPosition] for the child in question into a translation that
    /// it then applies to the given matrix.
    ///
    /// Calling this for a child that is not visible is not valid.
    void applyPaintTransformForBoxChild(const RenderBox& child, Matrix4& transform) {
        auto sliverConstraints = std::static_pointer_cast<const SliverConstraints>(this->constraints());
        const bool rightWayUp = _getRightWayUp(*sliverConstraints);
        double delta = this->childMainAxisPosition(std::make_shared<RenderObject>(child));
        const double crossAxisDelta = this->childCrossAxisPosition(child);

        switch (sliverConstraints->getAxis()) {
            case Axis::HORIZONTAL:
                if (!rightWayUp) {
                    delta = this->getGeometry()->paintExtent() - child.getSize().width() - delta;
                }
                transform.translate(delta, crossAxisDelta);
                break;
            case Axis::VERTICAL:
                if (!rightWayUp) {
                    delta = this->getGeometry()->paintExtent() - child.getSize().height() - delta;
                }
                transform.translate(crossAxisDelta, delta);
                break;
            default:
                break;
        }
    }

protected:
    /// Determines if the current layout is "right way up" (not reversed).
    bool _getRightWayUp(const SliverConstraints& constraints) {
        const bool reversed = axisDirectionIsReversed(constraints.axisDirection);
        switch (constraints.growthDirection) {
            case GrowthDirection::FORWARD:
                return !reversed;
            case GrowthDirection::REVERSE:
                return reversed;
            default:
                break;
        }
    }
};

/// Parent data structure used by parents of slivers that position their
/// children using absolute coordinates.
///
/// For example, used by [RenderViewport].
///
/// This data structure is optimized for fast painting, at the cost of requiring
/// additional work during layout when the children change their offsets. It is
/// best used by parents that expect to have few children, especially if those
/// children will themselves be very tall relative to the parent.
class SliverPhysicalParentData : public ParentData {
public:
    SliverPhysicalParentData () = default;
    virtual ~SliverPhysicalParentData () = default;
    ParentDataKind getParentDataKind() override { return ParentDataKind::SLIVER_PHYSICAL; }
    /// The position of the child relative to the parent.
    ///
    /// This is the distance from the top left visible corner of the parent to the
    /// top left visible corner of the sliver.
    Offset paintOffset = Offset::zero;
  
    /// Apply the [paintOffset] to the given [transform].
    ///
    /// Used to implement [RenderObject.applyPaintTransform] by slivers that use
    /// [SliverPhysicalParentData].
    void applyPaintTransform(Matrix4& transform) {
      // Hit test logic relies on this always providing an invertible matrix.
      transform.translate(paintOffset.dx(), paintOffset.dy());
    }
  
    std::string toString() const override;
};

/// Parent data for slivers that have multiple children and that position their
/// children using absolute coordinates.
class SliverPhysicalContainerParentData : public ContainerParentDataMixin<SliverPhysicalParentData, RenderSliver> {
public:
    SliverPhysicalContainerParentData() = default;
    ~SliverPhysicalContainerParentData() = default;

    ParentDataKind getParentDataKind() override { return ParentDataKind::SLIVER_PHYSICAL_CONTAINER; }
};

// ADAPTER FOR RENDER BOXES INSIDE SLIVERS
// Transitions from the RenderSliver world to the RenderBox world.

/// An abstract class for [RenderSliver]s that contains a single [RenderBox].
///
/// See also:
///
///  * [RenderSliver], which explains more about the Sliver protocol.
///  * [RenderBox], which explains more about the Box protocol.
///  * [RenderSliverToBoxAdapter], which extends this class to size the child
///    according to its preferred size.
///  * [RenderSliverFillRemaining], which extends this class to size the child
///    to fill the remaining space in the viewport.
class RenderSliverSingleBoxAdapter : public RenderSliverHelpers<RenderObjectWithChildMixin<RenderSliver, RenderBox>> {
public:
    explicit RenderSliverSingleBoxAdapter(std::shared_ptr<RenderBox>& child);
    virtual ~RenderSliverSingleBoxAdapter() = default;
    
    void setupParentData(RenderObject& child) override;
    
    // Sets the [SliverPhysicalParentData.paintOffset] for the given child
    // according to the [SliverConstraints.axisDirection] and
    // [SliverConstraints.growthDirection] and the given geometry.
    void setChildParentData(RenderObject& child, 
                            const SliverConstraints& constraints,
                            const SliverGeometry& geometry);
    
    bool hitTestChildren(SliverHitTestResult& result, double mainAxisPosition, double crossAxisPosition) override;
    
    double childMainAxisPosition(const std::shared_ptr<RenderObject>& child) override;
    
    void applyPaintTransform(const RenderObject& child, Matrix4& transform) override;
    
    void paint(PaintingContext& context, const Offset& offset) override;
};

/// A [RenderSliver] that contains a single [RenderBox].
///
/// The child will not be laid out if it is not visible. It is sized according
/// to the child's preferences in the main axis, and with a tight constraint
/// forcing it to the dimensions of the viewport in the cross axis.
///
/// See also:
///
///  * [RenderSliver], which explains more about the Sliver protocol.
///  * [RenderBox], which explains more about the Box protocol.
///  * [RenderViewport], which allows [RenderSliver] objects to be placed inside
///    a [RenderBox] (the opposite of this class).
class RenderSliverToBoxAdapter : public RenderSliverSingleBoxAdapter {
public:
    explicit RenderSliverToBoxAdapter(std::shared_ptr<RenderBox>& child);
    virtual ~RenderSliverToBoxAdapter() = default;
    
    void performLayout() override;

    RenderObjectKind getRenderObjectKind() const override {
        return RenderObjectKind::SLIVER_TO_BOXADAPTER;
    }
};

} // namespace keels
#endif // FLUTTER_LIB_RENDERING_SLIVER_H