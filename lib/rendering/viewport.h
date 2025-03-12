#ifndef FLUTTER_LIB_RENDERING_VIEWPORT_H
#define FLUTTER_LIB_RENDERING_VIEWPORT_H

#include <string>
#include <functional>
#include <cassert>
#include <cmath>
#include <type_traits>
#include <memory>
#include <stack>
#include <stdexcept>
#include <vector>
#include <optional>
#include <vector>
#include <set>
#include "flutter/lib/rendering/sliver.h"
#include "flutter/lib/rendering/box.h"
#include "flutter/lib/rendering/object.h"
#include "flutter/lib/rendering/layer.h"
#include "flutter/lib/rendering/viewport_offset.h"

namespace keels {

/// The unit of measurement for a [Viewport.cacheExtent].
enum class CacheExtentStyle {
  /// Treat the [Viewport.cacheExtent] as logical pixels.
  PIXEL,
  /// Treat the [Viewport.cacheExtent] as a multiplier of the main axis extent.
  VIEWPORT,
};

/// Return value for [RenderAbstractViewport.getOffsetToReveal].
///
/// It indicates the [offset] required to reveal an element in a viewport and
/// the [rect] position said element would have in the viewport at that
/// [offset].
class RevealedOffset {
public:
    /// Instantiates a return value for [RenderAbstractViewport.getOffsetToReveal].
    RevealedOffset(double offset, Rect rect);;
    virtual ~RevealedOffset() = default;

    /// Offset for the viewport to reveal a specific element in the viewport.
    ///
    /// See also:
    ///
    ///  * [RenderAbstractViewport.getOffsetToReveal], which calculates this
    ///    value for a specific element.
    double offset;

    /// The [Rect] in the outer coordinate system of the viewport at which the
    /// to-be-revealed element would be located if the viewport's offset is set
    /// to [offset].
    ///
    /// A viewport usually has two coordinate systems and works as an adapter
    /// between the two:
    ///
    /// The inner coordinate system has its origin at the top left corner of the
    /// content that moves inside the viewport. The origin of this coordinate
    /// system usually moves around relative to the leading edge of the viewport
    /// when the viewport offset changes.
    ///
    /// The outer coordinate system has its origin at the top left corner of the
    /// visible part of the viewport. This origin stays at the same position
    /// regardless of the current viewport offset.
    ///
    /// In other words: [rect] describes where the revealed element would be
    /// located relative to the top left corner of the visible part of the
    /// viewport if the viewport's offset is set to [offset].
    ///
    /// See also:
    ///
    ///  * [RenderAbstractViewport.getOffsetToReveal], which calculates this
    ///    value for a specific element.
    Rect rect;


    /// Determines which provided leading or trailing edge of the viewport, as
    /// [RevealedOffset]s, will be used for [RenderViewportBase.showInViewport]
    /// accounting for the size and already visible portion of the [RenderObject]
    /// that is being revealed.
    ///
    /// Also used by [RenderTwoDimensionalViewport.showInViewport] for each
    /// horizontal and vertical [Axis].
    ///
    /// If the target [RenderObject] is already fully visible, this will return
    /// null.
    static std::optional<RevealedOffset> clampOffset(
        const RevealedOffset& leadingEdgeOffset,
        const RevealedOffset& trailingEdgeOffset,
        double currentOffset
    );

    std::string toString() const;
};

/// An interface for render objects that are bigger on the inside.
///
/// Some render objects, such as [RenderViewport], present a portion of their
/// content, which can be controlled by a [ViewportOffset]. This interface lets
/// the framework recognize such render objects and interact with them without
/// having specific knowledge of all the various types of viewports.
class RenderAbstractViewport : public RenderObject {
public:
    /// Returns the [RenderAbstractViewport] that most tightly encloses the given
    /// render object.
    ///
    /// If the object does not have a [RenderAbstractViewport] as an ancestor,
    /// this function returns null.
    ///
    /// See also:
    ///
    /// * [RenderAbstractViewport.of], which is similar to this method, but
    ///   asserts if no [RenderAbstractViewport] ancestor is found.
    static std::optional<RenderAbstractViewport> maybeOf(std::optional<RenderObject> object);

    /// Returns the [RenderAbstractViewport] that most tightly encloses the given
    /// render object.
    ///
    /// If the object does not have a [RenderAbstractViewport] as an ancestor,
    /// this function will assert in debug mode, and throw an exception in release
    /// mode.
    ///
    /// See also:
    ///
    /// * [RenderAbstractViewport.maybeOf], which is similar to this method, but
    ///   returns null if no [RenderAbstractViewport] ancestor is found.
    static std::optional<RenderAbstractViewport> of(std::optional<RenderObject> object);

    /// The default value for the cache extent of the viewport.
    ///
    /// This default assumes [CacheExtentStyle.pixel].
    ///
    /// See also:
    ///
    ///  * [RenderViewportBase.cacheExtent] for a definition of the cache extent.
    static constexpr double defaultCacheExtent = 250.0;

    /// Returns the offset that would be needed to reveal the `target`
    /// [RenderObject].
    ///
    /// This is used by [RenderViewportBase.showInViewport], which is
    /// itself used by [RenderObject.showOnScreen] for
    /// [RenderViewportBase], which is in turn used by the semantics
    /// system to implement scrolling for accessibility tools.
    ///
    /// The optional `rect` parameter describes which area of that `target` object
    /// should be revealed in the viewport. If `rect` is null, the entire
    /// `target` [RenderObject] (as defined by its [RenderObject.paintBounds])
    /// will be revealed. If `rect` is provided it has to be given in the
    /// coordinate system of the `target` object.
    ///
    /// The `alignment` argument describes where the target should be positioned
    /// after applying the returned offset. If `alignment` is 0.0, the child must
    /// be positioned as close to the leading edge of the viewport as possible. If
    /// `alignment` is 1.0, the child must be positioned as close to the trailing
    /// edge of the viewport as possible. If `alignment` is 0.5, the child must be
    /// positioned as close to the center of the viewport as possible.
    ///
    /// The `target` might not be a direct child of this viewport but it must be a
    /// descendant of the viewport. Other viewports in between this viewport and
    /// the `target` will not be adjusted.
    ///
    /// This method assumes that the content of the viewport moves linearly, i.e.
    /// when the offset of the viewport is changed by x then `target` also moves
    /// by x within the viewport.
    ///
    /// The optional [Axis] is used by
    /// [RenderTwoDimensionalViewport.getOffsetToReveal] to
    /// determine which of the two axes to compute an offset for. One dimensional
    /// subclasses like [RenderViewportBase] and [RenderListWheelViewport]
    /// will ignore the `axis` value if provided, since there is only one [Axis].
    ///
    /// If the `axis` is omitted when called on [RenderTwoDimensionalViewport],
    /// the [RenderTwoDimensionalViewport.mainAxis] is used. To reveal an object
    /// properly in both axes, this method should be called for each [Axis] as the
    /// returned [RevealedOffset.offset] only represents the offset of one of the
    /// the two [ScrollPosition]s.
    ///
    /// See also:
    ///
    ///  * [RevealedOffset], which describes the return value of this method.
    virtual RevealedOffset getOffsetToReveal(
        RenderObject &target,
        double alignment,
        std::optional<Rect> rect = std::nullopt,
        std::optional<Axis> axis = std::nullopt
    ) = 0;

    virtual ~RenderAbstractViewport() = default;
};

// [TODO]
class ViewportOffset {
public:
    ViewportOffset() = default;
    virtual ~ViewportOffset() = default;
};

template<typename ParentDataClass>
class RenderViewportBase : public ContainerRenderObjectMixin<RenderBox, RenderSliver, ParentDataClass>,
                           public RenderAbstractViewport {
    // [TODO]
    // static_assert(std::is_base_of_v<ContainerParentDataMixin<ParentData, RenderSliver>, ParentDataClass>,
    //     "ParentDataClass must be derived from ContainerParentDataMixin<RenderSliver>>");
public:
    /// Initializes fields for subclasses.
    ///
    /// The [cacheExtent], if null, defaults to [RenderAbstractViewport.defaultCacheExtent].
    ///
    /// The [cacheExtent] must be specified if [cacheExtentStyle] is not [CacheExtentStyle.pixel].
    RenderViewportBase(
        AxisDirection axisDirection,
        AxisDirection crossAxisDirection,
        ViewportOffset &offset,
        std::optional<double> cacheExtent = std::nullopt,
        CacheExtentStyle cacheExtentStyle = CacheExtentStyle::PIXEL,
        Clip clipBehavior = Clip::HARD_EDGE
    );

    /// Report the semantics of this node, for example for accessibility purposes.
    ///
    /// [RenderViewportBase] adds [RenderViewport.useTwoPaneSemantics] to the
    /// provided [SemanticsConfiguration] to support children using
    /// [RenderViewport.excludeFromScrolling].
    ///
    /// This method should be overridden by subclasses that have interesting
    /// semantic information. Overriding subclasses should call
    /// `super.describeSemanticsConfiguration(config)` to ensure
    /// [RenderViewport.useTwoPaneSemantics] is still added to `config`.
    ///
    /// See also:
    ///
    /// * [RenderObject.describeSemanticsConfiguration], for important
    ///   details about not mutating a [SemanticsConfiguration] out of context.
    // [TODO]
    // void describeSemanticsConfiguration(SemanticsConfiguration& config) override;
    // void visitChildrenForSemantics(std::function<void(RenderObject*)> visitor) override;

    /// The direction in which the [SliverConstraints.scrollOffset] increases.
    ///
    /// For example, if the [axisDirection] is [AxisDirection.down], a scroll
    /// offset of zero is at the top of the viewport and increases towards the
    /// bottom of the viewport.
    AxisDirection getAxisDirection() const { return _axisDirection; }
    void setAxisDirection(AxisDirection value);

    /// The direction in which child should be laid out in the cross axis.
    ///
    /// For example, if the [axisDirection] is [AxisDirection.down], this property
    /// is typically [AxisDirection.left] if the ambient [TextDirection] is
    /// [TextDirection.rtl] and [AxisDirection.right] if the ambient
    /// [TextDirection] is [TextDirection.ltr].
    AxisDirection crossAxisDirection() const { return _crossAxisDirection; }
    void setCrossAxisDirection(AxisDirection value);

    /// The axis along which the viewport scrolls.
    ///
    /// For example, if the [axisDirection] is [AxisDirection.down], then the
    /// [axis] is [Axis.vertical] and the viewport scrolls vertically.

    // [TODO]
    // Axis getAxis() const {
    //     return getAxisDirection()
    // }

    /// Which part of the content inside the viewport should be visible.
    ///
    /// The [ViewportOffset.pixels] value determines the scroll offset that the
    /// viewport uses to select which part of its content to display. As the user
    /// scrolls the viewport, this value changes, which changes the content that
    /// is displayed.
    std::shared_ptr<ViewportOffset> getOffset() const { return _offset; }
    void setOffset(std::unique_ptr<ViewportOffset> value);

    // TODO(ianh): cacheExtent/cacheExtentStyle should be a single
    // object that specifies both the scalar value and the unit, not a
    // pair of independent setters. Changing that would allow a more
    // rational API and would let us make the getter non-nullable.

    /// {@template flutter.rendering.RenderViewportBase.cacheExtent}
    /// The viewport has an area before and after the visible area to cache items
    /// that are about to become visible when the user scrolls.
    ///
    /// Items that fall in this cache area are laid out even though they are not
    /// (yet) visible on screen. The [cacheExtent] describes how many pixels
    /// the cache area extends before the leading edge and after the trailing edge
    /// of the viewport.
    ///
    /// The total extent, which the viewport will try to cover with children, is
    /// [cacheExtent] before the leading edge + extent of the main axis +
    /// [cacheExtent] after the trailing edge.
    ///
    /// The cache area is also used to implement implicit accessibility scrolling
    /// on iOS: When the accessibility focus moves from an item in the visible
    /// viewport to an invisible item in the cache area, the framework will bring
    /// that item into view with an (implicit) scroll action.
    /// {@endtemplate}
    ///
    /// The getter can never return null, but the field is nullable
    /// because the setter can be set to null to reset the value to
    /// [RenderAbstractViewport.defaultCacheExtent] (in which case
    /// [cacheExtentStyle] must be [CacheExtentStyle.pixel]).
    ///
    /// See also:
    ///
    ///  * [cacheExtentStyle], which controls the units of the [cacheExtent].

    double getCacheExtent() {
        return _cacheExtent;
    }
    void setCacheExtent(double value);

    ~RenderViewportBase() override;

private:
    AxisDirection _axisDirection;
    AxisDirection _crossAxisDirection;
    std::shared_ptr<ViewportOffset> _offset;
    double _cacheExtent;
    CacheExtentStyle _cacheExtentStyle;
    Clip _clipBehavior;

    /// This value is set during layout based on the [CacheExtentStyle].
    ///
    /// When the style is [CacheExtentStyle.viewport], it is the main axis extent
    /// of the viewport multiplied by the requested cache extent, which is still
    /// expressed in pixels.
    std::optional<double> _calculatedCacheExtent;

    // [TODO]
    // void markNeedsLayout();
    // bool attached() const;
};

// [TODO]
class SliverPhysicalParentData : public ParentData {
    public:
    SliverPhysicalParentData () = default;
    virtual ~SliverPhysicalParentData () = default;
};

// [TODO]
class SliverPhysicalContainerParentData : public SliverPhysicalParentData {
public:
    SliverPhysicalContainerParentData () = default;
    virtual ~SliverPhysicalContainerParentData () = default;
};

// [TODO]
class RenderViewport : public RenderViewportBase<SliverPhysicalContainerParentData> {
public:
    /// Creates a viewport for [RenderSliver] objects.
    ///
    /// If the [center] is not specified, then the first child in the `children`
    /// list, if any, is used.
    ///
    /// The [offset] must be specified. For testing purposes, consider passing a
    /// [ViewportOffset.zero] or [ViewportOffset.fixed].
    RenderViewport(
        AxisDirection axisDirection,
        AxisDirection crossAxisDirection,
        std::shared_ptr<ViewportOffset> offset,
        double anchor = 0.0,
        const std::vector<std::shared_ptr<RenderSliver>>& children = {},
        std::shared_ptr<RenderSliver> center = nullptr,
        std::optional<double> cacheExtent = std::nullopt,
        CacheExtentStyle cacheExtentStyle = CacheExtentStyle::PIXEL,
        Clip clipBehavior = Clip::HARD_EDGE
    );

    /// If a [RenderAbstractViewport] overrides
    /// [RenderObject.describeSemanticsConfiguration] to add the [SemanticsTag]
    /// [useTwoPaneSemantics] to its [SemanticsConfiguration], two semantics nodes
    /// will be used to represent the viewport with its associated scrolling
    /// actions in the semantics tree.
    ///
    /// Two semantics nodes (an inner and an outer node) are necessary to exclude
    /// certain child nodes (via the [excludeFromScrolling] tag) from the
    /// scrollable area for semantic purposes: The [SemanticsNode]s of children
    /// that should be excluded from scrolling will be attached to the outer node.
    /// The semantic scrolling actions and the [SemanticsNode]s of scrollable
    /// children will be attached to the inner node, which itself is a child of
    /// the outer node.
    ///
    /// See also:
    ///
    /// * [RenderViewportBase.describeSemanticsConfiguration], which adds this
    ///   tag to its [SemanticsConfiguration].
    static const SemanticsTag useTwoPaneSemantics;

    /// When a top-level [SemanticsNode] below a [RenderAbstractViewport] is
    /// tagged with [excludeFromScrolling] it will not be part of the scrolling
    /// area for semantic purposes.
    ///
    /// This behavior is only active if the [RenderAbstractViewport]
    /// tagged its [SemanticsConfiguration] with [useTwoPaneSemantics].
    /// Otherwise, the [excludeFromScrolling] tag is ignored.
    ///
    /// As an example, a [RenderSliver] that stays on the screen within a
    /// [Scrollable] even though the user has scrolled past it (e.g. a pinned app
    /// bar) can tag its [SemanticsNode] with [excludeFromScrolling] to indicate
    /// that it should no longer be considered for semantic actions related to
    /// scrolling.
    static const SemanticsTag excludeFromScrolling;

    void setupParentData(const std::shared_ptr<RenderObject>& child) override;

    /// The relative position of the zero scroll offset.
    ///
    /// For example, if [anchor] is 0.5 and the [axisDirection] is
    /// [AxisDirection.down] or [AxisDirection.up], then the zero scroll offset is
    /// vertically centered within the viewport. If the [anchor] is 1.0, and the
    /// [axisDirection] is [AxisDirection.right], then the zero scroll offset is
    /// on the left edge of the viewport.
    ///
    /// {@macro flutter.rendering.GrowthDirection.sample}
    double getAnchor() const { return _anchor; }

    void setAnchor(double value);

    /// The first child in the [GrowthDirection.forward] growth direction.
    ///
    /// This child that will be at the position defined by [anchor] when the
    /// [ViewportOffset.pixels] of [offset] is `0`.
    ///
    /// Children after [center] will be placed in the [axisDirection] relative to
    /// the [center].
    ///
    /// Children before [center] will be placed in the opposite of
    /// the [axisDirection] relative to the [center]. These children above
    /// [center] will have a growth direction of [GrowthDirection.reverse].
    ///
    /// The [center] must be a direct child of the viewport.
    ///
    /// {@macro flutter.rendering.GrowthDirection.sample}
    std::shared_ptr<RenderSliver> getCenter() const { return _center; }

    void setCenter(const std::shared_ptr<RenderSliver> &value);

    bool sizedByParent() const override { return true; }

    // [TODO] below all override RenderViewportBase
    // void performLayout() override;

    // bool getHasVisualOverflow() { return _hasVisualOverflow; }

    // void updateOutOfBandData(GrowthDirection growthDirection, const SliverGeometry& childLayoutGeometry);

    // void updateChildLayoutOffset(std::shared_ptr<RenderSliver> child, double layoutOffset, GrowthDirection growthDirection);

    // Offset paintOffsetOf(std::shared_ptr<RenderSliver> child);

    // double scrollOffsetOf(std::shared_ptr<RenderSliver> child, double scrollOffsetWithinChild);

    // double maxScrollObstructionExtentBefore(std::shared_ptr<RenderSliver> child);

    // void applyPaintTransform(const RenderObject& child, Matrix4& transform) override;
    
    // double computeChildMainAxisPosition(std::shared_ptr<RenderSliver> child, double parentMainAxisPosition);

    // int getIndexOfFirstChild();

    // std::string labelForChild(int index);

    // std::vector<std::shared_ptr<RenderSliver>> getChildrenInPaintOrder();

    // std::vector<std::shared_ptr<RenderSliver>> getChildrenInHitTestOrder();

    // void debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) override;

protected:
    Size computeDryLayout(const Constraints& constraints) override;

private:
    Size _computeDryLayout(const BoxConstraints& constraints);
    double _anchor;
    std::shared_ptr<RenderSliver> _center;
    static constexpr int _maxLayoutCyclesPerChild = 10;

    // [TODO] FIXME: Late initialized variables may cause indeterminate state if accessed before layout
    // Out-of-band data computed during layout.
    double _minScrollExtent = 0;
    double _maxScrollExtent = 0;

    bool _hasVisualOverflow = false;

    double _attemptLayout(double mainAxisExtent, double crossAxisExtent, double correctedOffset);
};

} // namespace keels
#endif // FLUTTER_LIB_RENDERING_VIEWPORT_H