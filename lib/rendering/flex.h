#ifndef FLUTTER_LIB_RENDERING_FLEX_H
#define FLUTTER_LIB_RENDERING_FLEX_H

#include <vector>
#include <string>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <memory>
#include "flutter/lib/rendering/box.h"
#include "flutter/lib/rendering/debug_overflow_indicator.h"
#include "flutter/lib/rendering/layer.h"
#include "flutter/lib/rendering/layout_helper.h"
#include "flutter/lib/rendering/object.h"

namespace keels {

using ChildSizingFunction = double(*)(class RenderBox* child, double extent);

/// How the child is inscribed into the available space.
///
/// See also:
///
///  * [RenderFlex], the flex render object.
///  * [Column], [Row], and [Flex], the flex widgets.
///  * [Expanded], the widget equivalent of [tight].
///  * [Flexible], the widget equivalent of [loose].
enum class FlexFit : uint8_t {
    /// The child is forced to fill the available space.
    ///
    /// The [Expanded] widget assigns this kind of [FlexFit] to its child.
    TIGHT,

    /// The child can be at most as large as the available space (but is
    /// allowed to be smaller).
    ///
    /// The [Flexible] widget assigns this kind of [FlexFit] to its child.
    LOOSE
};

/// How much space should be occupied in the main axis.
///
/// During a flex layout, available space along the main axis is allocated to
/// children. After allocating space, there might be some remaining free space.
/// This value controls whether to maximize or minimize the amount of free
/// space, subject to the incoming layout constraints.
///
/// See also:
///
///  * [Column], [Row], and [Flex], the flex widgets.
///  * [Expanded] and [Flexible], the widgets that controls a flex widgets'
///    children's flex.
///  * [RenderFlex], the flex render object.
///  * [MainAxisAlignment], which controls how the free space is distributed.
enum class MainAxisSize : uint8_t {
    /// Minimize the amount of free space along the main axis, subject to the
    /// incoming layout constraints.
    ///
    /// If the incoming layout constraints have a large enough
    /// [BoxConstraints.minWidth] or [BoxConstraints.minHeight], there might still
    /// be a non-zero amount of free space.
    ///
    /// If the incoming layout constraints are unbounded, and any children have a
    /// non-zero [FlexParentData.flex] and a [FlexFit.tight] fit (as applied by
    /// [Expanded]), the [RenderFlex] will assert, because there would be infinite
    /// remaining free space and boxes cannot be given infinite size.
    MIN,

    /// Maximize the amount of free space along the main axis, subject to the
    /// incoming layout constraints.
    ///
    /// If the incoming layout constraints have a small enough
    /// [BoxConstraints.maxWidth] or [BoxConstraints.maxHeight], there might still
    /// be no free space.
    ///
    /// If the incoming layout constraints are unbounded, the [RenderFlex] will
    /// assert, because there would be infinite remaining free space and boxes
    /// cannot be given infinite size.
    MAX
};

/// How the children should be placed along the main axis in a flex layout.
///
/// See also:
///
///  * [Column], [Row], and [Flex], the flex widgets.
///  * [RenderFlex], the flex render object.
enum class MainAxisAlignment : uint8_t {
    /// Place the children as close to the start of the main axis as possible.
    ///
    /// If this value is used in a horizontal direction, a [TextDirection] must be
    /// available to determine if the start is the left or the right.
    ///
    /// If this value is used in a vertical direction, a [VerticalDirection] must be
    /// available to determine if the start is the top or the bottom.
    START,

    /// Place the children as close to the end of the main axis as possible.
    ///
    /// If this value is used in a horizontal direction, a [TextDirection] must be
    /// available to determine if the end is the left or the right.
    ///
    /// If this value is used in a vertical direction, a [VerticalDirection] must be
    /// available to determine if the end is the top or the bottom.
    END,

    /// Place the children as close to the middle of the main axis as possible.
    CENTER,

    /// Place the free space evenly between the children.
    SPACEBETWEEN,

    /// Place the free space evenly between the children as well as half of that
    /// space before and after the first and last child.
    SPACEAROUND,

    /// Place the free space evenly between the children as well as before and
    /// after the first and last child.
    SPACEEVENLY
};

/// How the children should be placed along the cross axis in a flex layout.
///
/// See also:
///
///  * [Column], [Row], and [Flex], the flex widgets.
///  * [Flex.crossAxisAlignment], the property on flex widgets that
///    has this type.
///  * [RenderFlex], the flex render object.
enum class CrossAxisAlignment : uint8_t {
    /// Place the children with their start edge aligned with the start side of
    /// the cross axis.
    ///
    /// For example, in a column (a flex with a vertical axis) whose
    /// [TextDirection] is [TextDirection.ltr], this aligns the left edge of the
    /// children along the left edge of the column.
    ///
    /// If this value is used in a horizontal direction, a [TextDirection] must be
    /// available to determine if the start is the left or the right.
    ///
    /// If this value is used in a vertical direction, a [VerticalDirection] must be
    /// available to determine if the start is the top or the bottom.
    START,

    /// Place the children as close to the end of the cross axis as possible.
    ///
    /// For example, in a column (a flex with a vertical axis) whose
    /// [TextDirection] is [TextDirection.ltr], this aligns the right edge of the
    /// children along the right edge of the column.
    ///
    /// If this value is used in a horizontal direction, a [TextDirection] must be
    /// available to determine if the end is the left or the right.
    ///
    /// If this value is used in a vertical direction, a [VerticalDirection] must be
    /// available to determine if the end is the top or the bottom.
    END,

    /// Place the children so that their centers align with the middle of the
    /// cross axis.
    ///
    /// This is the default cross-axis alignment.
    CENTER,

    /// Require the children to fill the cross axis.
    ///
    /// This causes the constraints passed to the children to be tight in the
    /// cross axis.
    STRETCH,

    /// Place the children along the cross axis such that their baselines match.
    ///
    /// Consider using this value for any horizontal main axis (as with [Row])
    /// where the children primarily contain text.  If the different children
    /// have text with different font metrics (for example because they differ
    /// in [TextStyle.fontSize] or other [TextStyle] properties, or because
    /// they use different fonts due to being written in different scripts),
    /// then this typically produces better visual alignment than the other
    /// [CrossAxisAlignment] values, which use no information about
    /// where the text sits vertically within its bounding box.
    ///
    /// The baseline of a widget is typically the typographic baseline of the
    /// first text in the first [Text] or [RichText] widget it encloses, if any.
    /// The typographic baseline is a horizontal line used for aligning text,
    /// which is specified by each font; for alphabetic scripts, it ordinarily
    /// runs along the bottom of letters excluding any descenders.
    ///
    /// Because baselines are always horizontal, this alignment is intended for
    /// horizontal main axes (as with [Row]). If the main axis is vertical
    /// (as with [Column]), then this value is treated like [start].
    ///
    /// For horizontal main axes, if the minimum height constraint passed to the
    /// flex layout exceeds the intrinsic height of the cross axis, children will
    /// be aligned as close to the top as they can be while honoring the baseline
    /// alignment. In other words, the extra space will be below all the children.
    ///
    /// Children who report no baseline will be top-aligned.
    ///
    /// See also:
    ///
    ///  * [RenderBox.getDistanceToBaseline], which defines the baseline of a box.
    BASELINE
};

// Parent data for use with [RenderFlex].
class FlexParentData : public ContainerBoxParentData<RenderBox> {
public:
    /// The flex factor to use for this child.
    ///
    /// If null or zero, the child is inflexible and determines its own size. If
    /// non-zero, the amount of space the child's can occupy in the main axis is
    /// determined by dividing the free space (after placing the inflexible
    /// children) according to the flex factors of the flexible children.
    std::optional<int64_t> flex;

    /// How a flexible child is inscribed into the available space.
    ///
    /// If [flex] is non-zero, the [fit] determines whether the child fills the
    /// space the parent makes available during layout. If the fit is
    /// [FlexFit.tight], the child is required to fill the available space. If the
    /// fit is [FlexFit.loose], the child can be at most as large as the available
    /// space (but is allowed to be smaller).
    std::optional<FlexFit> fit;

    /// Returns a string representation of this object.
    std::string toString() const override {
        return ContainerBoxParentData<RenderBox>::toString() + "; flex=" + (flex ? std::to_string(*flex) : "null") + "; fit=" + (fit ? fitToString(*fit) : "null");
    }

    ParentDataKind getParentDataKind() override { return ParentDataKind::FLEX; }

    std::string getType() override {
        return "FlexParentData";
    }

private:
    // Helper function to convert FlexFit to string
    std::string fitToString(FlexFit fit) const {
        switch (fit) {
            case FlexFit::TIGHT: return "TIGHT";
            case FlexFit::LOOSE: return "LOOSE";
            default: return "Unknown";
        }
    }
};

std::optional<bool> startIsTopLeft(Axis direction, TextDirection textDirection, std::optional<VerticalDirection> verticalDirection);

/// Displays its children in a one-dimensional array.
///
/// ## Layout algorithm
///
/// _This section describes how the framework causes [RenderFlex] to position
/// its children._
/// _See [BoxConstraints] for an introduction to box layout models._
///
/// Layout for a [RenderFlex] proceeds in six steps:
///
/// 1. Layout each child with a null or zero flex factor with unbounded main
///    axis constraints and the incoming cross axis constraints. If the
///    [crossAxisAlignment] is [CrossAxisAlignment.stretch], instead use tight
///    cross axis constraints that match the incoming max extent in the cross
///    axis.
/// 2. Divide the remaining main axis space among the children with non-zero
///    flex factors according to their flex factor. For example, a child with a
///    flex factor of 2.0 will receive twice the amount of main axis space as a
///    child with a flex factor of 1.0.
/// 3. Layout each of the remaining children with the same cross axis
///    constraints as in step 1, but instead of using unbounded main axis
///    constraints, use max axis constraints based on the amount of space
///    allocated in step 2. Children with [Flexible.fit] properties that are
///    [FlexFit.tight] are given tight constraints (i.e., forced to fill the
///    allocated space), and children with [Flexible.fit] properties that are
///    [FlexFit.loose] are given loose constraints (i.e., not forced to fill the
///    allocated space).
/// 4. The cross axis extent of the [RenderFlex] is the maximum cross axis
///    extent of the children (which will always satisfy the incoming
///    constraints).
/// 5. The main axis extent of the [RenderFlex] is determined by the
///    [mainAxisSize] property. If the [mainAxisSize] property is
///    [MainAxisSize.max], then the main axis extent of the [RenderFlex] is the
///    max extent of the incoming main axis constraints. If the [mainAxisSize]
///    property is [MainAxisSize.min], then the main axis extent of the [Flex]
///    is the sum of the main axis extents of the children (subject to the
///    incoming constraints).
/// 6. Determine the position for each child according to the
///    [mainAxisAlignment] and the [crossAxisAlignment]. For example, if the
///    [mainAxisAlignment] is [MainAxisAlignment.spaceBetween], any main axis
///    space that has not been allocated to children is divided evenly and
///    placed between the children.
///
/// See also:
///
///  * [Flex], the widget equivalent.
///  * [Row] and [Column], direction-specific variants of [Flex].
class RenderFlex : public DebugOverflowIndicatorMixin< 
                   RenderBoxContainerDefaultsMixin<RenderBox, RenderBox, FlexParentData>> {
public:
    /// Creates a flex render object.
    ///
    /// By default, the flex layout is horizontal and children are aligned to the
    /// start of the main axis and the center of the cross axis.
    RenderFlex(
        const std::vector<std::shared_ptr<RenderBox>>& children = {},
        Axis direction = Axis::HORIZONTAL,
        MainAxisSize mainAxisSize = MainAxisSize::MAX,
        MainAxisAlignment mainAxisAlignment = MainAxisAlignment::START,
        CrossAxisAlignment crossAxisAlignment = CrossAxisAlignment::CENTER,
        TextDirection textDirection = TextDirection::UNSET,
        VerticalDirection verticalDirection = VerticalDirection::DOWN,
        std::optional<TextBaseline> textBaseline = std::nullopt,
        Clip clipBehavior = Clip::NONE
    );
    virtual ~RenderFlex() = default;

    /// The direction to use as the main axis.
    Axis direction() const { return _direction; }

    void setDirection(Axis value);

    /// How the children should be placed along the main axis.
    ///
    /// If the [direction] is [Axis.horizontal], and the [mainAxisAlignment] is
    /// either [MainAxisAlignment.start] or [MainAxisAlignment.end], then the
    /// [textDirection] must not be null.
    ///
    /// If the [direction] is [Axis.vertical], and the [mainAxisAlignment] is
    /// either [MainAxisAlignment.start] or [MainAxisAlignment.end], then the
    /// [verticalDirection] must not be null.
    MainAxisAlignment mainAxisAlignment() const { return _mainAxisAlignment; }

    void setMainAxisAlignment(MainAxisAlignment value);

    /// How much space should be occupied in the main axis.
    ///
    /// After allocating space to children, there might be some remaining free
    /// space. This value controls whether to maximize or minimize the amount of
    /// free space, subject to the incoming layout constraints.
    ///
    /// If some children have a non-zero flex factors (and none have a fit of
    /// [FlexFit.loose]), they will expand to consume all the available space and
    /// there will be no remaining free space to maximize or minimize, making this
    /// value irrelevant to the final layout.
    MainAxisSize mainAxisSize() const { return _mainAxisSize; }

    void setMainAxisSize(MainAxisSize value);

    /// How the children should be placed along the cross axis.
    ///
    /// If the [direction] is [Axis.horizontal], and the [crossAxisAlignment] is
    /// either [CrossAxisAlignment.start] or [CrossAxisAlignment.end], then the
    /// [verticalDirection] must not be null.
    ///
    /// If the [direction] is [Axis.vertical], and the [crossAxisAlignment] is
    /// either [CrossAxisAlignment.start] or [CrossAxisAlignment.end], then the
    /// [textDirection] must not be null.
    CrossAxisAlignment crossAxisAlignment() const { return _crossAxisAlignment; }

    void setCrossAxisAlignment(CrossAxisAlignment value);

    /// Determines the order to lay children out horizontally and how to interpret
    /// `start` and `end` in the horizontal direction.
    ///
    /// If the [direction] is [Axis.horizontal], this controls the order in which
    /// children are positioned (left-to-right or right-to-left), and the meaning
    /// of the [mainAxisAlignment] property's [MainAxisAlignment.start] and
    /// [MainAxisAlignment.end] values.
    ///
    /// If the [direction] is [Axis.horizontal], and either the
    /// [mainAxisAlignment] is either [MainAxisAlignment.start] or
    /// [MainAxisAlignment.end], or there's more than one child, then the
    /// [textDirection] must not be null.
    ///
    /// If the [direction] is [Axis.vertical], this controls the meaning of the
    /// [crossAxisAlignment] property's [CrossAxisAlignment.start] and
    /// [CrossAxisAlignment.end] values.
    ///
    /// If the [direction] is [Axis.vertical], and the [crossAxisAlignment] is
    /// either [CrossAxisAlignment.start] or [CrossAxisAlignment.end], then the
    /// [textDirection] must not be null.
    TextDirection textDirection() const { return _textDirection; }

    void setTextDirection(TextDirection value);

    /// Determines the order to lay children out vertically and how to interpret
    /// `start` and `end` in the vertical direction.
    ///
    /// If the [direction] is [Axis.vertical], this controls which order children
    /// are painted in (down or up), the meaning of the [mainAxisAlignment]
    /// property's [MainAxisAlignment.start] and [MainAxisAlignment.end] values.
    ///
    /// If the [direction] is [Axis.vertical], and either the [mainAxisAlignment]
    /// is either [MainAxisAlignment.start] or [MainAxisAlignment.end], or there's
    /// more than one child, then the [verticalDirection] must not be null.
    ///
    /// If the [direction] is [Axis.horizontal], this controls the meaning of the
    /// [crossAxisAlignment] property's [CrossAxisAlignment.start] and
    /// [CrossAxisAlignment.end] values.
    ///
    /// If the [direction] is [Axis.horizontal], and the [crossAxisAlignment] is
    /// either [CrossAxisAlignment.start] or [CrossAxisAlignment.end], then the
    /// [verticalDirection] must not be null.
    VerticalDirection verticalDirection() const { return _verticalDirection; }

    void setVerticalDirection(VerticalDirection value);

    /// If aligning items according to their baseline, which baseline to use.
    ///
    /// Must not be null if [crossAxisAlignment] is [CrossAxisAlignment.baseline].
    std::optional<TextBaseline> textBaseline() const { return _textBaseline; }

    void setTextBaseline(std::optional<TextBaseline> value);

    /// Checks whether the necessary directions are set for layout.
    bool debugHasNecessaryDirections() const;

    // Check whether any meaningful overflow is present. Values below an epsilon
    // are treated as not overflowing.
    bool hasOverflow() const { return _overflow > precisionErrorTolerance; }

    /// {@macro flutter.material.Material.clipBehavior}
    ///
    /// Defaults to [Clip.none].
    Clip clipBehavior() const { return _clipBehavior; }

    void setClipBehavior(Clip value);

    /// Sets up the parent data for the given child.
    void setupParentData(const std::shared_ptr<RenderObject>& child) override;

    bool _canComputeIntrinsics() const;

    double _getIntrinsicSize(Axis sizingDirection, double extent, double (*childSize)(std::shared_ptr<RenderBox>, double));

    // Intrinsic size computation methods
    double computeMinIntrinsicWidth(double height) override;

    double computeMaxIntrinsicWidth(double height) override;

    double computeMinIntrinsicHeight(double width) override;

    double computeMaxIntrinsicHeight(double width) override;

    // Baseline computation methods
    std::optional<double> computeDistanceToActualBaseline(TextBaseline baseline) override;

    // [TODO] need to be override
    Size _computeDryLayout(const BoxConstraints& constraints);

    void performLayout() override;

    bool hitTestChildren(BoxHitTestResult& result, const Offset& position) override;

    void paint(PaintingContext& context, const Offset& offset) override;

    void dispose() override;

    std::optional<Rect> describeApproximatePaintClip(RenderObject* child) const override;

    std::string toStringShort() override;

    // [TODO] uncomment below
    // void debugFillProperties(DiagnosticPropertiesBuilder& properties) const override;

protected:
    // [TODO] uncomment below
    // FlutterError* _debugCheckConstraints(const BoxConstraints& constraints, bool reportParentConstraints);

private:
    struct _LayoutSizes {
        double mainSize;
        double crossSize;
        double allocatedSize;
    };
    Axis _direction;
    MainAxisSize _mainAxisSize;
    MainAxisAlignment _mainAxisAlignment;
    CrossAxisAlignment _crossAxisAlignment;
    TextDirection _textDirection;
    VerticalDirection _verticalDirection;
    std::optional<TextBaseline> _textBaseline;
    Clip _clipBehavior;
    // Set during layout if overflow occurred on the main axis.
    double _overflow = 0.0;
    LayerHandle<ClipRectLayer> _clipRectLayer;
    // Precision error tolerance for overflow checks
    static constexpr double precisionErrorTolerance = 1e-10;

    int _getFlex(std::shared_ptr<RenderBox> child) const;

    FlexFit _getFit(std::shared_ptr<RenderBox> child) const;

    double _getCrossSize(const Size& size) const;

    double _getMainSize(const Size& size) const;

    Axis _flipAxis(Axis direction) const;

    _LayoutSizes _computeSizes(const BoxConstraints& constraints, const ChildLayouter& layoutChild);

    // The first composited layer in this layer's child list.
    std::shared_ptr<RenderBox> _firstChild;

    // The last composited layer in this layer's child list.
    std::shared_ptr<RenderBox> _lastChild;

    /// Marks this render box as needing layout.
    void markNeedsLayout() override;
};
    
} // namespace keels
#endif // FLUTTER_LIB_RENDERING_FLEX_H_
