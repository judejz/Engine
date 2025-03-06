#pragma once
#include <string>
#include <functional>
#include <cassert>
#include <cmath>
#include <type_traits>
#include <memory>
#include <stack>
#include <stdexcept>
#include "box.h"
#include "object.h"
#include "viewport_offset.h"
#include "flutter/lib/painting/basic_types.h"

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

class SliverConstraints : Constraints {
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
    SliverConstraints copyWith(std::optional<AxisDirection> axisDirection = std::nullopt,
                               std::optional<GrowthDirection> growthDirection = std::nullopt,
                               std::optional<ScrollDirection> userScrollDirection = std::nullopt,
                               std::optional<double> scrollOffset = std::nullopt,
                               std::optional<double> precedingScrollExtent = std::nullopt,
                               std::optional<double> overlap = std::nullopt,
                               std::optional<double> remainingPaintExtent = std::nullopt,
                               std::optional<double> crossAxisExtent = std::nullopt,
                               std::optional<AxisDirection> crossAxisDirection = std::nullopt,
                               std::optional<double> viewportMainAxisExtent = std::nullopt,
                               std::optional<double> remainingCacheExtent = std::nullopt,
                               std::optional<double> cacheOrigin = std::nullopt) const;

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

    // 字符串表示
    std::string toString() const;

    // [TODO]: debug do not support now
    // bool debugAssertIsValid()
};

} // namespace keels