#ifndef FLUTTER_LIB_RENDERING_DEBUG_OVERFLOW_INDICATOR_H
#define FLUTTER_LIB_RENDERING_DEBUG_OVERFLOW_INDICATOR_H

#include <array>
#include <memory>
#include <vector>
#include <cmath>
#include "flutter/lib/rendering/object.h"
#include "flutter/lib/rendering/stack.h"
// [TODO] delete below
#include "flutter/lib/painting/text_painter.h"
#include "flutter/lib/painting/text_style.h"
#include "flutter/lib/painting/text_span.h"

namespace keels {

// Describes which side the region data overflows on.
enum class OverflowSide : uint8_t {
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

    // FIXME: Structs containing string may introduce small memory allocation overhead, consider a pre-allocated string pool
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
template<typename SuperClass>
class DebugOverflowIndicatorMixin : public SuperClass {
static_assert(std::is_base_of_v<RenderObject, SuperClass>);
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
        const std::vector<DiagnosticsNode>& overflowHints = {}
    ) {
        const auto overflow = RelativeRect::fromRect(containerRect, childRect);

        if (overflow.left <= 0.0 && overflow.right <= 0.0 &&
            overflow.top <= 0.0 && overflow.bottom <= 0.0) {
            return;
        }

        const auto overflowRegions = _calculateOverflowRegions(overflow, containerRect);
        auto& canvas = context.getCanvas();

        for (const auto& region : overflowRegions) {
            // [TODO] uncomment below
            // canvas.drawRect(region.rect.shifted(offset), _indicatorPaint());

            auto& labelPainter = _indicatorLabel[static_cast<int>(region.side)];
            auto currentSpan = std::static_pointer_cast<TextSpan>(labelPainter.getText());
            
            if (!currentSpan || currentSpan->text().value_or("") != region.label) {
                auto newSpan = std::make_shared<TextSpan>();
                newSpan->setText(region.label);
                newSpan->setStyle(std::make_shared<TextStyle>(_indicatorTextStyle));
                
                labelPainter.setText(newSpan);
                labelPainter.layout();
            }

            Offset labelOffset = region.labelOffset + offset;
            Offset centerOffset(-labelPainter.width() / 2.0, 0.0);
            Rect textBackgroundRect(
                centerOffset.dx(), 
                centerOffset.dy(),
                centerOffset.dx() + _indicatorLabel[static_cast<int>(region.side)].size().width(),
                centerOffset.dy() + _indicatorLabel[static_cast<int>(region.side)].size().height()
            );

            canvas.save();
            canvas.translate(labelOffset.dx(), labelOffset.dy());
            canvas.rotate(region.rotation);
            // [TODO] uncomment below
            // canvas.drawRect(textBackgroundRect, _labelBackgroundPaint.get());
            labelPainter.paint(canvas, centerOffset);
            canvas.restore();
        }

        if (_overflowReportNeeded) {
            _overflowReportNeeded = false;
            _reportOverflow(overflow, overflowHints);
        }
    }

    void dispose() override {
        for (auto& painter : _indicatorLabel) {
            painter.dispose();
        }
        RenderObject::dispose();
    }

    void reassemble() override {
        RenderObject::reassemble();
        assert([](auto& self) {
            self._overflowReportNeeded = true;
            return true;
        }(*this));
    }

private:
    // Static constants
    static constexpr Color _black = 0xBF000000;
    static constexpr Color _yellow = 0xBFFFFF00;
    // The fraction of the container that the indicator covers.
    static constexpr double _indicatorFraction = 0.1;
    static constexpr double _indicatorFontSizePixels = 7.5;
    static constexpr double _indicatorLabelPaddingPixels = 1.0;
    // Text painters for each overflow side
    std::array<TextPainter, static_cast<int>(OverflowSide::BOTTOM) + 1> _indicatorLabel;

    // Set to true to trigger a debug message in the console upon
    // the next paint call. Will be reset after each paint.
    bool _overflowReportNeeded = true;

    /// Format pixel value with appropriate precision
    std::string _formatPixels(double value) const {
        assert(value > 0.0 && "Invalid pixel value");
        std::ostringstream oss;
        if (value > 10.0) {
            oss << static_cast<int>(std::round(value));
        } else if (value > 1.0) {
            oss.precision(1);
            oss << std::fixed << value;
        } else {
            oss.precision(3);
            oss << value;
        }
        return oss.str();
    }

    /// Report overflow to debugging tools
    void _reportOverflow(
        const RelativeRect& overflow,
        const std::vector<DiagnosticsNode>& overflowHints
    ) const {
        // [TODO] FlutterError will be supported later
    }

    // FIXME: Static Paint object may impact multi-threaded performance; consider using thread-local storage
    static const Paint& _indicatorPaint();

    static const Paint& _labelBackgroundPaint() {
        static const Paint p = []{
            Paint paint;
            paint.setColor(std::make_shared<Color>(0xFFFFFFFF));
            return paint;
        }();
        return p;
    }

    std::vector<OverflowRegionData> _calculateOverflowRegions(
        const RelativeRect& overflow,
        const Rect& containerRect
    ) const {
        std::vector<OverflowRegionData> regions;
        regions.reserve(4);

        const double containerWidth = containerRect.width();
        const double containerHeight = containerRect.height();

        if (overflow.left > 0.0) {
            const double markerWidth = containerWidth * _indicatorFraction;
            const Rect markerRect = Rect::fromLTWH(0.0, 0.0, markerWidth, containerHeight);

            regions.emplace_back(
                markerRect,
                OverflowSide::LEFT,
                "LEFT OVERFLOWED BY " + _formatPixels(overflow.left) + " PIXELS",
                markerRect.centerLeft() + Offset(
                    _indicatorFontSizePixels + _indicatorLabelPaddingPixels,
                    0.0
                ),
                M_PI_2
            );
        }

        if (overflow.right > 0.0) {
            const double markerX = containerWidth * (1.0 - _indicatorFraction);
            const Rect markerRect = Rect::fromLTWH(
                markerX,
                0.0,
                containerWidth * _indicatorFraction,
                containerHeight
            );

            regions.emplace_back(
                markerRect,
                OverflowSide::RIGHT,
                "RIGHT OVERFLOWED BY " + _formatPixels(overflow.right) + " PIXELS",
                markerRect.centerRight() - Offset(
                    _indicatorFontSizePixels + _indicatorLabelPaddingPixels,
                    0.0
                ),
                -M_PI_2
            );
        }

        if (overflow.top > 0.0) {
            const double markerHeight = containerHeight * _indicatorFraction;
            const Rect markerRect = Rect::fromLTWH(
                0.0,
                0.0,
                containerWidth,
                markerHeight
            );

            regions.emplace_back(
                markerRect,
                OverflowSide::TOP,
                "TOP OVERFLOWED BY " + _formatPixels(overflow.top) + " PIXELS",
                markerRect.topCenter() + Offset(0.0, _indicatorLabelPaddingPixels),
                0.0
            );
        }

        if (overflow.bottom > 0.0) {
            const double markerY = containerHeight * (1.0 - _indicatorFraction);
            const Rect markerRect = Rect::fromLTWH(
                0.0,
                markerY,
                containerWidth,
                containerHeight * _indicatorFraction
            );

            regions.emplace_back(
                markerRect,
                OverflowSide::BOTTOM,
                "BOTTOM OVERFLOWED BY " + _formatPixels(overflow.bottom) + " PIXELS",
                markerRect.bottomCenter() - Offset(
                    0.0,
                    _indicatorFontSizePixels + _indicatorLabelPaddingPixels
                ),
                0.0
            );
        }

        // FIXME: Returning a vector may prevent NRVO optimization, consider using an output parameter
        return regions;
    }

    /// The text style used for the overflow indicator labels.
    static const TextStyle _indicatorTextStyle() {
        TextStyle style;
        style.setColor(0xFF900000);
        style.setFontSize(_indicatorFontSizePixels);
        style.setFontWeight(FontWeight::w800);
        return style;
    }
};
} // namespace keels
#endif // FLUTTER_LIB_RENDERING_DEBUG_OVERFLOW_INDICATOR_H