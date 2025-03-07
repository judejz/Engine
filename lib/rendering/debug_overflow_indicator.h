#ifndef RENDERING_DEBUG_OVERFLOW_INDICATOR_H
#define RENDERING_DEBUG_OVERFLOW_INDICATOR_H

#include <array>
#include <memory>
#include <vector>
#include <cmath>
#include "object.h"
#include "stack.h"
// [TODO] delete below
#include "../painting/text_painter.h"
#include "../painting/text_style.h"
#include "../painting/text_span.h"

namespace keels {

// Describes which side the region data overflows on.
enum class OverflowSide {
    LEFT,
    RIGHT,
    TOP,
    BOTTOM
};

// Data used by the DebugOverflowIndicator to manage the regions and labels for
// the indicators.
struct OverflowRegionData {
    OverflowRegionData(
        Rect rect_,
        OverflowSide side_,
        std::string label_ = "",
        Offset labelOffset_ = Offset::zero,
        double rotation_ = 0.0
    ) : rect(rect_),
        label(std::move(label_)),
        labelOffset(labelOffset_),
        rotation(rotation_),
        side(side_) {}

    const Rect rect;
    const std::string label;
    const Offset labelOffset;
    const double rotation;
    const OverflowSide side;

    // FIXME: 结构体包含string可能导致小内存分配性能问题，考虑预分配字符串池
};

/// An mixin indicator that is drawn when a [RenderObject] overflows its
/// container.
///
/// This is used by some RenderObjects that are containers to show where, and by
/// how much, their children overflow their containers. These indicators are
/// typically only shown in a debug build (where the call to
/// [paintOverflowIndicator] is surrounded by an assert).
///
/// This class will also print a debug message to the console when the container
/// overflows. It will print on the first occurrence, and once after each time that
/// [reassemble] is called.
///
/// {@tool snippet}
///
/// ```dart
/// class MyRenderObject extends RenderAligningShiftedBox with DebugOverflowIndicatorMixin {
///   MyRenderObject({
///     super.alignment = Alignment.center,
///     required super.textDirection,
///     super.child,
///   });
///
///   late Rect _containerRect;
///   late Rect _childRect;
///
///   @override
///   void performLayout() {
///     // ...
///     final BoxParentData childParentData = child!.parentData! as BoxParentData;
///     _containerRect = Offset.zero & size;
///     _childRect = childParentData.offset & child!.size;
///   }
///
///   @override
///   void paint(PaintingContext context, Offset offset) {
///     // Do normal painting here...
///     // ...
///
///     assert(() {
///       paintOverflowIndicator(context, offset, _containerRect, _childRect);
///       return true;
///     }());
///   }
/// }
/// ```
/// {@end-tool}
///
/// See also:
///
///  * [RenderConstraintsTransformBox] and [RenderFlex] for examples of classes
///    that use this indicator mixin.
class DebugOverflowIndicatorMixin : public virtual RenderObject {
public:
    /// To be called when the overflow indicators should be painted.
    ///
    /// Typically only called if there is an overflow, and only from within a
    /// debug build.
    ///
    /// See example code in [DebugOverflowIndicatorMixin] documentation.
    void paintOverflowIndicator(
        PaintingContext& context,
        const Offset& offset,
        const Rect& containerRect,
        const Rect& childRect,
        const std::vector<DiagnosticsNode>* overflowHints = nullptr
    );

    void dispose() override;
    void reassemble() override;

protected:
    std::vector<OverflowRegionData> _calculateOverflowRegions(
        const RelativeRect& overflow,
        const Rect& containerRect
    ) const;

private:
    /// Format pixel value with appropriate precision
    std::string _formatPixels(double value) const;

    /// Report overflow to debugging tools
    void _reportOverflow(
        const RelativeRect& overflow,
        const std::vector<DiagnosticsNode>* overflowHints
    ) const;

    // Static constants
    static constexpr Color _black = 0xBF000000;
    static constexpr Color _yellow = 0xBFFFFF00;
    // The fraction of the container that the indicator covers.
    static constexpr double _indicatorFraction = 0.1;
    static constexpr double _indicatorFontSizePixels = 7.5;
    static constexpr double _indicatorLabelPaddingPixels = 1.0;

    // FIXME: 静态Paint对象可能影响多线程性能，考虑线程本地存储
    static const Paint& _indicatorPaint();
    static const Paint& _labelBackgroundPaint();

    // Text painters for each overflow side
    std::array<TextPainter, static_cast<int>(OverflowSide::BOTTOM) + 1> _indicatorLabel;

    // Set to true to trigger a debug message in the console upon
    // the next paint call. Will be reset after each paint.
    bool _overflowReportNeeded = true;

    /// The text style used for the overflow indicator labels.
    static const TextStyle _indicatorTextStyle;
};
} // namespace keels
#endif // RENDERING_DEBUG_OVERFLOW_INDICATOR_H