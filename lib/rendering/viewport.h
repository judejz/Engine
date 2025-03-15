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
#include "flutter/lib/painting/matrix_utils.h"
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
    RevealedOffset(double offset, Rect rect);
    RevealedOffset() = default;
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
class RenderAbstractViewport {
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
    static RenderAbstractViewport* maybeOf(RenderObject* object);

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
    static RenderAbstractViewport* of(RenderObject* object);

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

    static bool isAbstractViewport(RenderObject* object);

    virtual ~RenderAbstractViewport() = default;

    explicit RenderAbstractViewport(RenderObject& obj) : m_renderObj(obj) {}

    RenderObject* getParent() const { 
        return m_renderObj.getParent();
    }

    RenderObjectKind getRenderObjectKind() const { 
        return m_renderObj.getRenderObjectKind();
    }

private:
    RenderObject& m_renderObj;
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
    void describeSemanticsConfiguration(SemanticsConfiguration& config) override {
        RenderObject::describeSemanticsConfiguration(config);
        config.addTagForChildren(SemanticsTag("RenderViewport.twoPane"));
    }

    void visitChildrenForSemantics(RenderObjectVisitor visitor) override {
        std::vector<std::shared_ptr<RenderSliver>> childrenInPaintOrder = getChildrenInPaintOrder();
        for (std::shared_ptr<RenderSliver> sliver : childrenInPaintOrder) {
            if (sliver->getGeometry()->visible() || sliver->getGeometry()->cacheExtent() > 0.0) {
                visitor(sliver);
            }
        }
    }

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
    AxisDirection getCrossAxisDirection() const { return _crossAxisDirection; }
    void setCrossAxisDirection(AxisDirection value);

    /// The axis along which the viewport scrolls.
    ///
    /// For example, if the [axisDirection] is [AxisDirection.down], then the
    /// [axis] is [Axis.vertical] and the viewport scrolls vertically.
    Axis getAxis() const {
        return axisDirectionToAxis(getAxisDirection());
    }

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

    double getCacheExtent() const {
        return _cacheExtent;
    }

    void setCacheExtent(std::optional<double> value) {
        value = value.value_or(RenderAbstractViewport::defaultCacheExtent);
        assert(value.has_value());

        if (value.value() == _cacheExtent) {
            return;
        }
        _cacheExtent = value.value();
        this->markNeedsLayout();
    }

    /// {@template flutter.rendering.RenderViewportBase.cacheExtentStyle}
    /// Controls how the [cacheExtent] is interpreted.
    ///
    /// If set to [CacheExtentStyle.pixel], the [cacheExtent] will be
    /// treated as a logical pixels, and the default [cacheExtent] is
    /// [RenderAbstractViewport.defaultCacheExtent].
    ///
    /// If set to [CacheExtentStyle.viewport], the [cacheExtent] will be
    /// treated as a multiplier for the main axis extent of the
    /// viewport. In this case there is no default [cacheExtent]; it
    /// must be explicitly specified.
    /// {@endtemplate}
    ///
    /// Changing the [cacheExtentStyle] without also changing the [cacheExtent]
    /// is rarely the correct choice.
    CacheExtentStyle getCacheExtentStyle() const {
        return _cacheExtentStyle;
    }

    void setCacheExtentStyle(CacheExtentStyle value) {
        assert(value != CacheExtentStyle{});

        if (value == _cacheExtentStyle) {
            return;
        }
        _cacheExtentStyle = value;
        this->markNeedsLayout();
    }

    /// {@macro flutter.material.Material.clipBehavior}
    ///
    /// Defaults to [Clip.hardEdge].
    Clip getClipBehavior() const {
        return _clipBehavior;
    }

    void setClipBehavior(Clip value) {
        assert(value != Clip{});
        if (value == _clipBehavior) {
            return;
        }
        _clipBehavior = value;
        this->markNeedsPaint();
        this->markNeedsSemanticsUpdate();
    }

    void attach(PipelineOwner* owner) override {
        // [TODO]
    }
    void detach() override {
        // [TODO]
    }

    double computeMinIntrinsicWidth(double height) override {
        // [TODO]
        return 0.0;
    }

    double computeMaxIntrinsicWidth(double height) override {
        // [TODO]
        return 0.0;
    }

    double computeMinIntrinsicHeight(double width) override {
        // [TODO]
        return 0.0;
    }

    double computeMaxIntrinsicHeight(double width) override {
        // [TODO]
        return 0.0;
    }

    bool isRepaintBoundary() const override {
        return true;
    }

    std::optional<Rect> describeApproximatePaintClip(RenderObject* child) const override {
        switch (_clipBehavior) {
            case Clip::NONE:
                return std::nullopt;
            case Clip::HARD_EDGE:
            case Clip::ANTI_ALIAS:
            case Clip::ANTI_ALIAS_WITH_SAVE_LAYER:
                break;
        }

        Rect viewportClip = Rect::fromLTRB(0, 0, RenderBox::getSize().width(), RenderBox::getSize().height());
        auto no_const = std::const_pointer_cast<Constraints>(child->constraints());
        std::shared_ptr<SliverConstraints> constraint = std::static_pointer_cast<SliverConstraints>(no_const);
        if (constraint->overlap == 0 || !std::isfinite(constraint->viewportMainAxisExtent)) {
            return viewportClip;
        }

        double left = viewportClip.left;
        double right = viewportClip.right;
        double top = viewportClip.top;
        double bottom = viewportClip.bottom;
        double startOfOverlap = constraint->viewportMainAxisExtent - constraint->remainingPaintExtent;
        double overlapCorrection = startOfOverlap + constraint->overlap;

        AxisDirection adjustedDirection = applyGrowthDirectionToAxisDirection(AxisDirection::DOWN, constraint->growthDirection);
        switch (adjustedDirection) {
            case AxisDirection::DOWN:
                top += overlapCorrection;
                break;
            case AxisDirection::UP:
                bottom -= overlapCorrection;
                break;
            case AxisDirection::RIGHT:
                left += overlapCorrection;
                break;
            case AxisDirection::LEFT:
                right -= overlapCorrection;
                break;
        }
        return Rect::fromLTRB(left, top, right, bottom);
    };

    std::optional<Rect> describeSemanticsClip(RenderObject* child) override {
        Axis axis = getAxis();
        assert(axis != Axis{});

        Rect semanticBounds = this->getSemanticBounds();
        if (!_calculatedCacheExtent.has_value()) {
            return semanticBounds;
        }

        double cacheExtent = _calculatedCacheExtent.value();
        switch (axis) {
            case Axis::VERTICAL:
                return Rect::fromLTRB(
                    semanticBounds.left,
                    semanticBounds.top - cacheExtent,
                    semanticBounds.right,
                    semanticBounds.bottom + cacheExtent
                );
            case Axis::HORIZONTAL:
                return Rect::fromLTRB(
                    semanticBounds.left - cacheExtent,
                    semanticBounds.top,
                    semanticBounds.right + cacheExtent,
                    semanticBounds.bottom
                );
            default:
                return semanticBounds;
        }
    }

    void paint(PaintingContext& context, const Offset& offset) override {
        if (ContainerRenderObjectMixin<RenderBox, RenderSliver, ParentDataClass>::getFirstChild() == nullptr) {
            return;
        }
    
        if (getHasVisualOverflow() && getClipBehavior() != Clip::NONE) {
            _clipRectLayer.setLayer(context.pushClipRect(this->needsCompositing(),
                                                        offset,
                                                        Offset::zero & RenderBox::getSize(),
                                                        [this](PaintingContext &ctx, const Offset& off) { _paintContents(ctx, off); },
                                                        getClipBehavior(),
                                                        _clipRectLayer.getLayer()));
        } else {
            _clipRectLayer.setLayer(nullptr);
            _paintContents(context, offset);
        }
    }

    void dispose() override {
        // [TODO]
    }

    // [TODO]: debug do not support now
    // void debugFillProperties(DiagnosticPropertiesBuilder properties);

    // [TODO]: debug do not support now
    // List<DiagnosticsNode> debugDescribeChildren();

    void showOnScreen(
        std::shared_ptr<RenderObject> descendant,
        std::optional<Rect> rect,
        Duration duration = Duration::Zero(),
        Curve curve = Curves::ease
    ) override {
        std::shared_ptr<ViewportOffset> offset = getOffset();
        if (!offset->getAllowImplicitScrolling()) {
            RenderObject::showOnScreen(descendant, rect, duration, curve);
            return;
        }

        std::optional<RenderObject> descendantOptional = std::make_optional<RenderObject>(*descendant);
        std::optional<Rect> newRect = RenderViewportBase::showInViewport(
            descendantOptional, rect, *this, *offset, duration, curve);
        RenderObject::showOnScreen(nullptr, newRect, duration, curve);
    }

    /// Make (a portion of) the given `descendant` of the given `viewport` fully
    /// visible in the `viewport` by manipulating the provided [ViewportOffset]
    /// `offset`.
    ///
    /// The optional `rect` parameter describes which area of the `descendant`
    /// should be shown in the viewport. If `rect` is null, the entire
    /// `descendant` will be revealed. The `rect` parameter is interpreted
    /// relative to the coordinate system of `descendant`.
    ///
    /// The returned [Rect] describes the new location of `descendant` or `rect`
    /// in the viewport after it has been revealed. See [RevealedOffset.rect]
    /// for a full definition of this [Rect].
    ///
    /// If `descendant` is null, this is a no-op and `rect` is returned.
    ///
    /// If both `descendant` and `rect` are null, null is returned because there is
    /// nothing to be shown in the viewport.
    ///
    /// The `duration` parameter can be set to a non-zero value to animate the
    /// target object into the viewport with an animation defined by `curve`.
    ///
    /// See also:
    ///
    /// * [RenderObject.showOnScreen], overridden by [RenderViewportBase] and the
    ///   renderer for [SingleChildScrollView] to delegate to this method.
    static std::optional<Rect> showInViewport(
        std::optional<RenderObject> &descendant,
        std::optional<Rect> &rect,
        RenderAbstractViewport &viewport,
        ViewportOffset &offset,
        Duration duration = Duration::Zero(),
        Curve curve = Curves::ease) {
        if (!descendant.has_value()) {
            return rect;
        }

        RevealedOffset leadingEdgeOffset = viewport.getOffsetToReveal(descendant.value(), 0.0, rect);
        RevealedOffset trailingEdgeOffset = viewport.getOffsetToReveal(descendant.value(), 1.0, rect);
        double currentOffset = offset.getPixels();
        RevealedOffset targetOffset;
        if (leadingEdgeOffset.offset < trailingEdgeOffset.offset) {
            // `descendant` is too big to be visible on screen in its entirety.
            //  Let's align it with the edge that requires the least amount of scrolling.
            double leadingEdgeDiff = std::abs(currentOffset - leadingEdgeOffset.offset);
            double trailingEdgeDiff = std::abs(currentOffset - trailingEdgeOffset.offset);
            targetOffset = leadingEdgeDiff < trailingEdgeDiff ? leadingEdgeOffset : trailingEdgeOffset;
        } else if (currentOffset > leadingEdgeOffset.offset) {
            // `descendant` currently starts above the leading edge and can be shown
            // fully on screen by scrolling down (which means: moving viewport up).
            targetOffset = leadingEdgeOffset;
        } else if (currentOffset < trailingEdgeOffset.offset) {
            // `descendant currently ends below the trailing edge and can be shown
            // fully on screen by scrolling up (which means: moving viewport down)
            targetOffset = trailingEdgeOffset;
        } else {
            // `descendant` is between leading and trailing edge and hence already
            //  fully shown on screen. No action necessary.
            Matrix4 transform = descendant.value().getTransformTo(viewport.getParent()); //std::static_cast<RenderObject*>(viewport.getParent())
            return MatrixUtils::transformRect(transform, rect.value_or(descendant.value().getPaintBounds()));
        }

        assert(targetOffset.offset != 0); // Ensure targetOffset is valid

        offset.moveTo(targetOffset.offset, duration, curve, false);
        return targetOffset.rect;
    }

    virtual ~RenderViewportBase() = default;

protected:
    /// Throws an exception saying that the object does not support returning
    /// intrinsic dimensions if, in debug mode, we are not in the
    /// [RenderObject.debugCheckingIntrinsics] mode.
    ///
    /// This is used by [computeMinIntrinsicWidth] et al because viewports do not
    /// generally support returning intrinsic dimensions. See the discussion at
    /// [computeMinIntrinsicWidth].
    bool debugThrowIfNotCheckingIntrinsics() {
        // [TODO]
        return true;
    }

    /// Determines the size and position of some of the children of the viewport.
    ///
    /// This function is the workhorse of `performLayout` implementations in
    /// subclasses.
    ///
    /// Layout starts with `child`, proceeds according to the `advance` callback,
    /// and stops once `advance` returns null.
    ///
    ///  * `scrollOffset` is the [SliverConstraints.scrollOffset] to pass the
    ///    first child. The scroll offset is adjusted by
    ///    [SliverGeometry.scrollExtent] for subsequent children.
    ///  * `overlap` is the [SliverConstraints.overlap] to pass the first child.
    ///    The overlay is adjusted by the [SliverGeometry.paintOrigin] and
    ///    [SliverGeometry.paintExtent] for subsequent children.
    ///  * `layoutOffset` is the layout offset at which to place the first child.
    ///    The layout offset is updated by the [SliverGeometry.layoutExtent] for
    ///    subsequent children.
    ///  * `remainingPaintExtent` is [SliverConstraints.remainingPaintExtent] to
    ///    pass the first child. The remaining paint extent is updated by the
    ///    [SliverGeometry.layoutExtent] for subsequent children.
    ///  * `mainAxisExtent` is the [SliverConstraints.viewportMainAxisExtent] to
    ///    pass to each child.
    ///  * `crossAxisExtent` is the [SliverConstraints.crossAxisExtent] to pass to
    ///    each child.
    ///  * `growthDirection` is the [SliverConstraints.growthDirection] to pass to
    ///    each child.
    ///
    /// Returns the first non-zero [SliverGeometry.scrollOffsetCorrection]
    /// encountered, if any. Otherwise returns 0.0. Typical callers will call this
    /// function repeatedly until it returns 0.0.
    double layoutChildSequence(std::optional<RenderSliver> &child,
                               double scrollOffset,
                               double overlap,
                               double layoutOffset,
                               double remainingPaintExtent,
                               double mainAxisExtent,
                               double crossAxisExtent,
                               GrowthDirection growthDirection,
                               std::function<std::optional<RenderSliver>(RenderSliver child)> advance,
                               double remainingCacheExtent,
                               double cacheOrigin) {
                                        // [TODO]
                                        return 0.0;
                               }

    // [TODO]: debug do not support now
    // void debugPaintSize(PaintingContext& context, const Offset& offset);

    bool hitTestChildren(BoxHitTestResult& result, const Offset& position) override {
        // [TODO]
        return true;
    }

    // [TODO]
    // @override
    // RevealedOffset getOffsetToReveal(
    //     RenderObject target,
    //     double alignment, {
    //     Rect? rect,
    //     Axis? axis,
    // })

    /// The offset at which the given `child` should be painted.
    ///
    /// The returned offset is from the top left corner of the inside of the
    /// viewport to the top left corner of the paint coordinate system of the
    /// `child`.
    ///
    /// See also:
    ///
    ///  * [paintOffsetOf], which uses the layout offset and growth direction
    ///    computed for the child during layout.
    // [TODO]
    Offset computeAbsolutePaintOffset(const RenderSliver &child, double layoutOffset, GrowthDirection growthDirection) {
        // [TODO]
        return Offset::zero;
    }

    // API TO BE IMPLEMENTED BY SUBCLASSES

    // setupParentData

    // performLayout (and optionally sizedByParent and performResize)

    /// Whether the contents of this viewport would paint outside the bounds of
    /// the viewport if [paint] did not clip.
    ///
    /// This property enables an optimization whereby [paint] can skip apply a
    /// clip of the contents of the viewport are known to paint entirely within
    /// the bounds of the viewport.
    virtual bool getHasVisualOverflow() = 0;

    /// Called during [layoutChildSequence] for each child.
    ///
    /// Typically used by subclasses to update any out-of-band data, such as the
    /// max scroll extent, for each child.
    virtual void updateOutOfBandData(GrowthDirection growthDirection, const SliverGeometry& childLayoutGeometry) = 0;

    /// Called during [layoutChildSequence] to store the layout offset for the
    /// given child.
    ///
    /// Different subclasses using different representations for their children's
    /// layout offset (e.g., logical or physical coordinates). This function lets
    /// subclasses transform the child's layout offset before storing it in the
    /// child's parent data.
    virtual void updateChildLayoutOffset(const RenderSliver& child, double layoutOffset, GrowthDirection growthDirection) = 0;

    /// The offset at which the given `child` should be painted.
    ///
    /// The returned offset is from the top left corner of the inside of the
    /// viewport to the top left corner of the paint coordinate system of the
    /// `child`.
    ///
    /// See also:
    ///
    ///  * [computeAbsolutePaintOffset], which computes the paint offset from an
    ///    explicit layout offset and growth direction instead of using the values
    ///    computed for the child during layout.
    virtual Offset paintOffsetOf(const RenderSliver &child) = 0;

    /// Returns the scroll offset within the viewport for the given
    /// `scrollOffsetWithinChild` within the given `child`.
    ///
    /// The returned value is an estimate that assumes the slivers within the
    /// viewport do not change the layout extent in response to changes in their
    /// scroll offset.
    virtual double scrollOffsetOf(const RenderSliver &child, double scrollOffsetWithinChild) = 0;

    /// Returns the total scroll obstruction extent of all slivers in the viewport
    /// before [child].
    ///
    /// This is the extent by which the actual area in which content can scroll
    /// is reduced. For example, an app bar that is pinned at the top will reduce
    /// the area in which content can actually scroll by the height of the app bar.
    virtual double maxScrollObstructionExtentBefore(const RenderSliver &child) = 0;

    /// Converts the `parentMainAxisPosition` into the child's coordinate system.
    ///
    /// The `parentMainAxisPosition` is a distance from the top edge (for vertical
    /// viewports) or left edge (for horizontal viewports) of the viewport bounds.
    /// This describes a line, perpendicular to the viewport's main axis, heretofore
    /// known as the target line.
    ///
    /// The child's coordinate system's origin in the main axis is at the leading
    /// edge of the given child, as given by the child's
    /// [SliverConstraints.axisDirection] and [SliverConstraints.growthDirection].
    ///
    /// This method returns the distance from the leading edge of the given child to
    /// the target line described above.
    ///
    /// (The `parentMainAxisPosition` is not from the leading edge of the
    /// viewport, it's always the top or left edge.)
    virtual double computeChildMainAxisPosition(const RenderSliver& child, double parentMainAxisPosition) = 0;

    /// The index of the first child of the viewport relative to the center child.
    ///
    /// For example, the center child has index zero and the first child in the
    /// reverse growth direction has index -1.
    virtual int getIndexOfFirstChild() = 0;

    /// A short string to identify the child with the given index.
    ///
    /// Used by [debugDescribeChildren] to label the children.
    virtual std::string labelForChild(int index) = 0;

    /// Provides an iterable that walks the children of the viewport, in the order
    /// that they should be painted.
    ///
    /// This should be the reverse order of [childrenInHitTestOrder].
    virtual std::vector<std::shared_ptr<RenderSliver>> getChildrenInPaintOrder() = 0;

    /// Provides an iterable that walks the children of the viewport, in the order
    /// that hit-testing should use.
    ///
    /// This should be the reverse order of [childrenInPaintOrder].
    virtual std::vector<std::shared_ptr<RenderSliver>> getChildrenInHitTestOrder() = 0;

    /// This value is set during layout based on the [CacheExtentStyle].
    ///
    /// When the style is [CacheExtentStyle.viewport], it is the main axis extent
    /// of the viewport multiplied by the requested cache extent, which is still
    /// expressed in pixels.
    std::optional<double> _calculatedCacheExtent;

private:
    void _paintContents(PaintingContext& context, const Offset& offset) {
        for (auto &child : getChildrenInPaintOrder()) {
            if (child->getGeometry() && child->getGeometry()->visible()) {
                context.paintChild(*child, offset + paintOffsetOf(*child));
            }
        }
    }

    AxisDirection _axisDirection;
    AxisDirection _crossAxisDirection;
    std::shared_ptr<ViewportOffset> _offset;
    double _cacheExtent;
    CacheExtentStyle _cacheExtentStyle;
    Clip _clipBehavior;
    LayerHandle<ClipRectLayer> _clipRectLayer;

    // [TODO]
    // void markNeedsLayout();
    // bool attached() const;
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

    void performLayout() override;

    bool getHasVisualOverflow() override { return _hasVisualOverflow; }

    void updateOutOfBandData(GrowthDirection growthDirection, const SliverGeometry& childLayoutGeometry) override;

    void updateChildLayoutOffset(const RenderSliver& child, double layoutOffset, GrowthDirection growthDirection) override;

    Offset paintOffsetOf(const RenderSliver& child) override;

    double scrollOffsetOf(const RenderSliver& child, double scrollOffsetWithinChild) override;

    double maxScrollObstructionExtentBefore(const RenderSliver& child) override;

    void applyPaintTransform(const RenderObject& child, Matrix4& transform) override;
    
    double computeChildMainAxisPosition(const RenderSliver& child, double parentMainAxisPosition) override;

    int getIndexOfFirstChild() override;

    std::string labelForChild(int index) override;

    std::vector<std::shared_ptr<RenderSliver>> getChildrenInPaintOrder() override;

    std::vector<std::shared_ptr<RenderSliver>> getChildrenInHitTestOrder() override;

    void debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) override;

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

    std::optional<RenderSliver> adaptChildBefore(std::shared_ptr<RenderSliver> child);
    std::optional<RenderSliver> adaptChildAfter(std::shared_ptr<RenderSliver> child);
};

} // namespace keels
#endif // FLUTTER_LIB_RENDERING_VIEWPORT_H