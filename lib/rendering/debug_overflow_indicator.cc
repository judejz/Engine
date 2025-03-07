#include "debug_overflow_indicator.h"
#include <sstream>

namespace keels {

const TextStyle DebugOverflowIndicatorMixin::_indicatorTextStyle = []{
    TextStyle style;
    style.setColor(0xFF900000);
    style.setFontSize(_indicatorFontSizePixels);
    style.setFontWeight(FontWeight::w800);
    return style;
}();

// const Paint& DebugOverflowIndicatorMixin::_indicatorPaint() {
//     // FIXME: 静态变量初始化顺序可能影响跨编译单元使用
//     static const auto paint = []{
//         Paint p;
//         // [TODO] : depend on UIGradient::linear
//         p.setShader(UIGradient::linear(
//             Offset::zero,
//             Offset(10.0, 10.0),
//             {_black, _yellow, _yellow, _black},
//             {0.25, 0.25, 0.75, 0.75},
//             TileMode::Repeated
//         ));
//         return p;
//     }();
//     return paint;
// }

const Paint& DebugOverflowIndicatorMixin::_labelBackgroundPaint() {
    static const Paint p = []{
        Paint paint;
        paint.setColor(std::make_shared<Color>(0xFFFFFFFF));
        return paint;
    }();
    return p;
}

void DebugOverflowIndicatorMixin::dispose() {
    for (auto& painter : _indicatorLabel) {
        painter.dispose();
    }
    RenderObject::dispose();
}

std::string DebugOverflowIndicatorMixin::_formatPixels(double value) const {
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

void DebugOverflowIndicatorMixin::paintOverflowIndicator(
    PaintingContext& context,
    const Offset& offset,
    const Rect& containerRect,
    const Rect& childRect,
    const std::vector<DiagnosticsNode>* overflowHints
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

void DebugOverflowIndicatorMixin::reassemble() {
    RenderObject::reassemble();
    assert([](auto& self) {
        self._overflowReportNeeded = true;
        return true;
    }(*this));
}
} // namespace keels