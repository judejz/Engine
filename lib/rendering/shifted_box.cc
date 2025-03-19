#include "flutter/lib/rendering/shifted_box.h"

namespace keels {
double RenderShiftedBox::computeMinIntrinsicWidth(double height) {
    return _child ? _child->getMinIntrinsicWidth(height) : 0.0;
}

double RenderShiftedBox::computeMaxIntrinsicWidth(double height) {
    return _child ? _child->getMaxIntrinsicWidth(height) : 0.0;
}

double RenderShiftedBox::computeMinIntrinsicHeight(double width) {
    return _child ? _child->getMinIntrinsicHeight(width) : 0.0;
}

double RenderShiftedBox::computeMaxIntrinsicHeight(double width) {
    return _child ? _child->getMaxIntrinsicHeight(width) : 0.0;
}

std::optional<double>  RenderShiftedBox::computeDistanceToActualBaseline(TextBaseline baseline) {
    std::optional<double> result;
    if (_child) {
        assert(!debugNeedsLayout());
        result = _child->getDistanceToActualBaseline(baseline);
        auto childParentData = std::static_pointer_cast<BoxParentData>(_child->parentData);
        if (result.has_value()) {
            *result += childParentData->offset.dy();
        }
    } else {
        result = RenderBox::computeDistanceToActualBaseline(baseline);
    }
    return result;
}

void RenderShiftedBox::paint(PaintingContext& context, const Offset& offset) {
    if (_child) {
        auto childParentData = std::static_pointer_cast<BoxParentData>(_child->parentData);
        context.paintChild(*_child.get(), childParentData->offset + offset);
    }
}

bool RenderShiftedBox::hitTestChildren(BoxHitTestResult& result, const Offset& position) {
    if (_child) {
        auto childParentData = std::static_pointer_cast<BoxParentData>(_child->parentData);
        auto offsetPtr = std::make_shared<Offset>(childParentData->offset);
        return result.addWithPaintOffset(
            offsetPtr,
            position,
            [this, &position, childParentData](BoxHitTestResult& hitTestResult, const Offset& transformed) {
                bool isTrue = (transformed == position - childParentData->offset);
                assert(isTrue);
                return _child->hitTest(hitTestResult, transformed);
            }
        );
    }
    return false;
}

RenderPadding::RenderPadding(
    EdgeInsets padding,
    std::shared_ptr<RenderBox> child,
    TextDirection textDirection
) : RenderShiftedBox(child),
    _padding(padding),
    _textDirection(textDirection),
    _resolvedPadding(nullptr) {
    assert(padding.isNonNegative());
}

RenderPadding::~RenderPadding() noexcept = default;

EdgeInsets RenderPadding::getPadding() const {
    return _padding;
}

void RenderPadding::setPadding(EdgeInsets value) {
    assert(value.isNonNegative());
    if (_padding == value) {
        return;
    }
    _padding = value;
    _markNeedResolution();
}

TextDirection RenderPadding::getTextDirection() const {
    return _textDirection;
}

void RenderPadding::setTextDirection(TextDirection value) {
    if (_textDirection == value) {
        return;
    }
    _textDirection = value;
    _markNeedResolution();
}

void RenderPadding::_resolve() {
    if (_resolvedPadding != nullptr) {
        return;
    }
    _resolvedPadding = std::make_unique<EdgeInsets>(_padding.resolve(_textDirection));
    assert(_resolvedPadding->isNonNegative());
}

void RenderPadding::_markNeedResolution() {
    _resolvedPadding = nullptr;
    markNeedsLayout();
}

double RenderPadding::computeMinIntrinsicWidth(double height) {
    _resolve();
    double totalHorizontalPadding = _resolvedPadding->left() + _resolvedPadding->right();
    double totalVerticalPadding = _resolvedPadding->top() + _resolvedPadding->bottom();
    if (_child != nullptr) {
        return _child->getMinIntrinsicWidth(std::max(0.0, height - totalVerticalPadding)) + totalHorizontalPadding;
    }
    return totalHorizontalPadding;
}

double RenderPadding::computeMaxIntrinsicWidth(double height) {
    _resolve();
    double totalHorizontalPadding = _resolvedPadding->left() + _resolvedPadding->right();
    double totalVerticalPadding = _resolvedPadding->top() + _resolvedPadding->bottom();
    if (_child != nullptr) {
        return _child->getMaxIntrinsicWidth(std::max(0.0, height - totalVerticalPadding)) + totalHorizontalPadding;
    }
    return totalHorizontalPadding;
}

double RenderPadding::computeMinIntrinsicHeight(double width) {
    _resolve();
    double totalHorizontalPadding = _resolvedPadding->left() + _resolvedPadding->right();
    double totalVerticalPadding = _resolvedPadding->top() + _resolvedPadding->bottom();
    if (_child != nullptr) {
        return _child->getMinIntrinsicHeight(std::max(0.0, width - totalHorizontalPadding)) + totalVerticalPadding;
    }
    return totalVerticalPadding;
}

double RenderPadding::computeMaxIntrinsicHeight(double width) {
    _resolve();
    double totalHorizontalPadding = _resolvedPadding->left() + _resolvedPadding->right();
    double totalVerticalPadding = _resolvedPadding->top() + _resolvedPadding->bottom();
    if (_child != nullptr) {
        return _child->getMaxIntrinsicHeight(std::max(0.0, width - totalHorizontalPadding)) + totalVerticalPadding;
    }
    return totalVerticalPadding;
}

Size RenderPadding::computeDryLayout(const Constraints& constraints) {
    _resolve();
    assert(_resolvedPadding != nullptr);
    const BoxConstraints& boxRef = static_cast<const BoxConstraints&>(constraints);
    if (_child == nullptr) {
        return boxRef.constrain(Size(
            _resolvedPadding->left() + _resolvedPadding->right(),
            _resolvedPadding->top() + _resolvedPadding->bottom()
        ));
    }
    BoxConstraints innerConstraints = boxRef.deflate(*_resolvedPadding);
    Size childSize = _child->getDryLayout(innerConstraints);
    return boxRef.constrain(Size(
        _resolvedPadding->left() + childSize.width() + _resolvedPadding->right(),
        _resolvedPadding->top() + childSize.height() + _resolvedPadding->bottom()
    ));
}

Size RenderPadding::_computeDryLayout(const BoxConstraints& constraints) {
    return computeDryLayout(constraints);
}

void RenderPadding::performLayout() {
    auto non_cast = std::const_pointer_cast<Constraints>(this->constraints());	
    auto constraints = std::static_pointer_cast<BoxConstraints>(non_cast);
    _resolve();
    assert(_resolvedPadding != nullptr);
    if (_child == nullptr) {
        _size = constraints->constrain(Size(
            _resolvedPadding->left() + _resolvedPadding->right(),
            _resolvedPadding->top() + _resolvedPadding->bottom()
        ));
        return;
    }
    auto innerConstraints = std::make_shared<BoxConstraints>(constraints->deflate(*_resolvedPadding));
    _child->layout(innerConstraints, true);
    auto childParentData = std::static_pointer_cast<BoxParentData>(_child->parentData);
    childParentData->offset = Offset(_resolvedPadding->left(), _resolvedPadding->top());
    _size = constraints->constrain(Size(
        _resolvedPadding->left() + _child->getSize().width() + _resolvedPadding->right(),
        _resolvedPadding->top() + _child->getSize().height() + _resolvedPadding->bottom()
    ));
}

// [TODO] debugPaintSize in object.h
// void RenderPadding::debugPaintSize(PaintingContext& context, const Offset& offset) {
//     // RenderShiftedBox::debugPaintSize(context, offset);
//     assert([this, &context, &offset]() {
//         Rect outerRect = Rect::fromLTWH(offset.dx(), offset.dy(), size.width(), size.height());
//         debugPaintPadding(context.canvas(), outerRect, child != nullptr ? _resolvedPadding->deflateRect(outerRect) : nullptr);
//         return true;
//     }());
// }

void RenderPadding::debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) {
    RenderShiftedBox::debugFillProperties(properties);
    properties->add(std::make_shared<DiagnosticsProperty<EdgeInsets>>(
        "padding", 
        _padding
    ));
    properties->add(std::make_shared<EnumProperty<TextDirection>>(
        "textDirection", 
        _textDirection,
        std::nullopt
    ));
}

RenderAligningShiftedBox::RenderAligningShiftedBox(
    Alignment alignment,
    TextDirection textDirection,
    std::shared_ptr<RenderBox> child
) : RenderShiftedBox(child),
    _alignment(alignment),
    _textDirection(textDirection),
    _resolvedAlignment(nullptr) {}

Alignment RenderAligningShiftedBox::getAlignment() const {
    return _alignment;
}

void RenderAligningShiftedBox::setAlignment(Alignment value) {
    if (_alignment == value) {
        return;
    }
    _alignment = value;
    _markNeedResolution();
}

TextDirection RenderAligningShiftedBox::getTextDirection() const {
    return _textDirection; // 返回普通变量
}

void RenderAligningShiftedBox::setTextDirection(TextDirection value) {
    if (_textDirection == value) {
        return;
    }
    _textDirection = value;
    _markNeedResolution();
}

void RenderAligningShiftedBox::_resolve() {
    if (_resolvedAlignment != nullptr) {
        return;
    }
    _resolvedAlignment = std::make_unique<Alignment>(_alignment.resolve(_textDirection));
}

void RenderAligningShiftedBox::_markNeedResolution() {
    _resolvedAlignment = nullptr;
    markNeedsLayout();
}

void RenderAligningShiftedBox::alignChild() {
    _resolve();
    assert(_child != nullptr);
    assert(!_child->debugNeedsLayout());
    assert(_child->hasSize());
    assert(hasSize());
    assert(_resolvedAlignment != nullptr);

    auto childParentData = std::static_pointer_cast<BoxParentData>(_child->parentData);
    childParentData->offset = _resolvedAlignment->alongOffset(getSize() - _child->getSize());
}

void RenderAligningShiftedBox::debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) {
    RenderShiftedBox::debugFillProperties(properties);
    properties->add(std::make_shared<DiagnosticsProperty<Alignment>>(
        "alignment", 
        _alignment
    ));
    properties->add(std::make_shared<EnumProperty<TextDirection>>(
        "textDirection", 
        _textDirection,
        std::nullopt
    ));
}

RenderPositionedBox::RenderPositionedBox(
    std::shared_ptr<RenderBox> child,
    Alignment alignment,
    TextDirection textDirection,
    double widthFactor,
    double heightFactor
) : RenderAligningShiftedBox(alignment, textDirection, child),
    _widthFactor(widthFactor),
    _heightFactor(heightFactor) {
    assert(std::isnan(_widthFactor) || _widthFactor >= 0.0);
    assert(std::isnan(_heightFactor) || _heightFactor >= 0.0);
}

double RenderPositionedBox::getWidthFactor() const {
    return _widthFactor;
}

void RenderPositionedBox::setWidthFactor(double value) {
    assert(std::isnan(value) || value >= 0.0);
    if (_widthFactor == value) {
        return;
    }
    _widthFactor = value;
    markNeedsLayout();
}

double RenderPositionedBox::getHeightFactor() const {
    return _heightFactor;
}

void RenderPositionedBox::setHeightFactor(double value) {
    assert(std::isnan(value) || value >= 0.0);
    if (_heightFactor == value) {
        return;
    }
    _heightFactor = value;
    markNeedsLayout();
}

double RenderPositionedBox::computeMinIntrinsicWidth(double height) {
    return RenderAligningShiftedBox::computeMinIntrinsicWidth(height) * (std::isnan(_widthFactor) ? 1.0 : _widthFactor);
}

double RenderPositionedBox::computeMaxIntrinsicWidth(double height) {
    return RenderAligningShiftedBox::computeMaxIntrinsicWidth(height) * (std::isnan(_widthFactor) ? 1.0 : _widthFactor);
}

double RenderPositionedBox::computeMinIntrinsicHeight(double width) {
    return RenderAligningShiftedBox::computeMinIntrinsicHeight(width) * (std::isnan(_heightFactor) ? 1.0 : _heightFactor);
}

double RenderPositionedBox::computeMaxIntrinsicHeight(double width) {
    return RenderAligningShiftedBox::computeMaxIntrinsicHeight(width) * (std::isnan(_heightFactor) ? 1.0 : _heightFactor);
}

Size RenderPositionedBox::computeDryLayout(const Constraints& constraints) {
    const BoxConstraints& boxRef = static_cast<const BoxConstraints&>(constraints);

    bool shrinkWrapWidth = !std::isnan(_widthFactor) || boxRef.maxWidth == std::numeric_limits<double>::infinity();
    bool shrinkWrapHeight = !std::isnan(_heightFactor) || boxRef.maxHeight == std::numeric_limits<double>::infinity();

    if (_child) {
        Size childSize = _child->getDryLayout(boxRef.loosen());
        return boxRef.constrain(Size(
            shrinkWrapWidth ? childSize.width() * (std::isnan(_widthFactor) ? 1.0 : _widthFactor) : std::numeric_limits<double>::infinity(),
            shrinkWrapHeight ? childSize.height() * (std::isnan(_heightFactor) ? 1.0 : _heightFactor) : std::numeric_limits<double>::infinity()
        ));
    }
    return boxRef.constrain(Size(
        shrinkWrapWidth ? 0.0 : std::numeric_limits<double>::infinity(),
        shrinkWrapHeight ? 0.0 : std::numeric_limits<double>::infinity()
    ));
}

Size RenderPositionedBox::_computeDryLayout(const BoxConstraints& constraints) {
    return computeDryLayout(constraints);
}

void RenderPositionedBox::performLayout() {
    auto non_cast = std::const_pointer_cast<Constraints>(this->constraints());	
    auto constraints = std::static_pointer_cast<BoxConstraints>(non_cast);
    bool shrinkWrapWidth = !std::isnan(_widthFactor) || constraints->maxWidth == std::numeric_limits<double>::infinity();
    bool shrinkWrapHeight = !std::isnan(_heightFactor) || constraints->maxHeight == std::numeric_limits<double>::infinity();

    if (_child) {
        auto boxPtr = std::make_shared<const BoxConstraints>(constraints->loosen());
        _child->layout(boxPtr, true);
        setSize(constraints->constrain(Size(
            shrinkWrapWidth ? _child->getSize().width() * (std::isnan(_widthFactor) ? 1.0 : _widthFactor) : std::numeric_limits<double>::infinity(),
            shrinkWrapHeight ? _child->getSize().height() * (std::isnan(_heightFactor) ? 1.0 : _heightFactor) : std::numeric_limits<double>::infinity()
        )));
        alignChild();
    } else {
        setSize(constraints->constrain(Size(
            shrinkWrapWidth ? 0.0 : std::numeric_limits<double>::infinity(),
            shrinkWrapHeight ? 0.0 : std::numeric_limits<double>::infinity()
        )));
    }
}

bool RenderPositionedBox::debugPaintSizeHelper(PaintingContext& context, const Offset& offset) {
    if (_child && !_child->getSize().isEmpty()) {
        Paint paint;
        paint.setStyle(PaintingStyle::STROKE);
        paint.setStrokeWidth(1.0);
        paint.setColor(std::make_shared<Color>(0xFFFFFF00));

        fml::RefPtr<Path> path = Path::Create();
        auto childParentData = std::static_pointer_cast<BoxParentData>(_child->parentData);
        if (childParentData->offset.dy() > 0.0) {
            double headSize = std::min(childParentData->offset.dy() * 0.2, 10.0);
            path->moveTo(offset.dx() + getSize().width() / 2.0, offset.dy());
            path->lineTo(offset.dx() + getSize().width() / 2.0, offset.dy() + childParentData->offset.dy() - headSize);
            path->lineTo(offset.dx() + getSize().width() / 2.0 + headSize, offset.dy() + childParentData->offset.dy() - headSize);
            path->lineTo(offset.dx() + getSize().width() / 2.0, offset.dy() + childParentData->offset.dy());
            path->lineTo(offset.dx() + getSize().width() / 2.0 - headSize, offset.dy() + childParentData->offset.dy() - headSize);
            path->lineTo(offset.dx() + getSize().width() / 2.0, offset.dy() + childParentData->offset.dy() - headSize);
            path->moveTo(offset.dx() + getSize().width() / 2.0, offset.dy() + getSize().height());
            path->lineTo(offset.dx() + getSize().width() / 2.0, offset.dy() + getSize().height() - childParentData->offset.dy() + headSize);
            path->lineTo(offset.dx() + getSize().width() / 2.0 + headSize, offset.dy() + getSize().height() - childParentData->offset.dy() + headSize);
            path->lineTo(offset.dx() + getSize().width() / 2.0, offset.dy() + getSize().height() - childParentData->offset.dy());
            path->lineTo(offset.dx() + getSize().width() / 2.0 - headSize, offset.dy() + getSize().height() - childParentData->offset.dy() + headSize);
            path->lineTo(offset.dx() + getSize().width() / 2.0, offset.dy() + getSize().height() - childParentData->offset.dy() + headSize);
        }
        if (childParentData->offset.dx() > 0.0) {
            double headSize = std::min(childParentData->offset.dx() * 0.2, 10.0);
            path->moveTo(offset.dx(), offset.dy() + getSize().height() / 2.0);
            path->lineTo(offset.dx() + childParentData->offset.dx() - headSize, offset.dy() + getSize().height() / 2.0);
            path->lineTo(offset.dx() + childParentData->offset.dx() - headSize, offset.dy() + getSize().height() / 2.0 + headSize);
            path->lineTo(offset.dx() + childParentData->offset.dx(), offset.dy() + getSize().height() / 2.0);
            path->lineTo(offset.dx() + childParentData->offset.dx() - headSize, offset.dy() + getSize().height() / 2.0 - headSize);
            path->lineTo(offset.dx() + childParentData->offset.dx() - headSize, offset.dy() + getSize().height() / 2.0);
            path->moveTo(offset.dx() + getSize().width(), offset.dy() + getSize().height() / 2.0);
            path->lineTo(offset.dx() + getSize().width() - childParentData->offset.dx() + headSize, offset.dy() + getSize().height() / 2.0);
            path->lineTo(offset.dx() + getSize().width() - childParentData->offset.dx() + headSize, offset.dy() + getSize().height() / 2.0 + headSize);
            path->lineTo(offset.dx() + getSize().width() - childParentData->offset.dx(), offset.dy() + getSize().height() / 2.0);
            path->lineTo(offset.dx() + getSize().width() - childParentData->offset.dx() + headSize, offset.dy() + getSize().height() / 2.0 - headSize);
            path->lineTo(offset.dx() + getSize().width() - childParentData->offset.dx() + headSize, offset.dy() + getSize().height() / 2.0);
        }
        context.getCanvas().drawPath(path.get(), paint);
    } else {
        Paint paint;
        paint.setColor(std::make_shared<Color>(0x90909090));
        context.getCanvas().drawRect(Rect::fromLTWH(offset.dx(), offset.dy(), getSize().width(), getSize().height()), paint);
    }
    return true;
}

void RenderPositionedBox::debugPaintSize(PaintingContext& context, const Offset& offset) {
    // [TODO] super 
    assert(debugPaintSizeHelper(context, offset));
}

void RenderPositionedBox::debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) {
    RenderAligningShiftedBox::debugFillProperties(properties);
    properties->add(std::make_shared<DoubleProperty>(
        "widthFactor", 
        _widthFactor,
        std::isnan(_heightFactor) ? "expand" : nullptr
    ));
    properties->add(std::make_shared<DoubleProperty>(
        "heightFactor", 
        _heightFactor,
        std::isnan(_heightFactor) ? "expand" : nullptr
    ));
}

RenderConstraintsTransformBox::RenderConstraintsTransformBox(
    Alignment alignment,
    TextDirection textDirection,
    BoxConstraintsTransform constraintsTransform,
    std::shared_ptr<RenderBox> child,
    Clip clipBehavior
) : 
// DebugOverflowIndicatorMixin<RenderAligningShiftedBox>(alignment, textDirection, child),
    _constraintsTransform(std::move(constraintsTransform)),
    _clipBehavior(clipBehavior),
    _overflowContainerRect(Rect::zero),
    _overflowChildRect(Rect::zero),
    _isOverflowing(false),
    _clipRectLayer() {
        // [TODO] to use RenderAligningShiftedBox
        _alignment = alignment;
        _textDirection = textDirection;
        _resolvedAlignment = nullptr;
    }

void RenderConstraintsTransformBox::performLayout() {
    auto constraints = std::static_pointer_cast<const BoxConstraints>(this->constraints());
    auto child = this->getChild();
    if (child) {
        BoxConstraints childConstraints = _constraintsTransform(*constraints);
        assert(childConstraints.isNormalized());
        _childConstraints = childConstraints;
        child->layout(std::make_shared<BoxConstraints>(childConstraints), true);
        _size = constraints->constrain(child->getSize());
        alignChild();
        auto childParentData = std::static_pointer_cast<const BoxParentData>(child->parentData);
        _overflowContainerRect = Offset::zero & _size.value();
        _overflowChildRect = childParentData->offset & child->getSize();
    } else {
        _size = constraints->smallest();
        _overflowContainerRect = Rect::zero;
        _overflowChildRect = Rect::zero;
    }
    _isOverflowing = RelativeRect::fromRect(_overflowContainerRect, _overflowChildRect).hasInsets();
}

void RenderConstraintsTransformBox::paint(PaintingContext& context, const Offset& offset) {
    if (!_child || _size->isEmpty()) {
        return;
    }

    if (!_isOverflowing) {
        RenderAligningShiftedBox::paint(context, offset);
        return;
    }

    _clipRectLayer.setLayer(context.pushClipRect(
        needsCompositing(),
        offset,
        Offset::zero & _size.value(),
        [this](PaintingContext& ctx, const Offset& off) {
            RenderAligningShiftedBox::paint(ctx, off);
        },
        _clipBehavior,
        _clipRectLayer.getLayer()
    ));

    if (_clipBehavior == Clip::NONE) {
        DebugOverflowIndicatorMixin::paintOverflowIndicator(
            context, offset, _overflowContainerRect, _overflowChildRect
        );
    }
}

void RenderConstraintsTransformBox::dispose() {
    _clipRectLayer.getLayer()->setClipRect(std::nullopt);
    RenderAligningShiftedBox::dispose();
}

std::optional<Rect> RenderConstraintsTransformBox::describeApproximatePaintClip(RenderObject* child) const {
    switch (_clipBehavior) {
        case Clip::NONE:
            return std::nullopt;
        case Clip::HARD_EDGE:
        case Clip::ANTI_ALIAS:
        case Clip::ANTI_ALIAS_WITH_SAVE_LAYER:
            return _isOverflowing ? std::make_optional(Offset::zero & getSize()) : std::nullopt;
    }
}

std::string RenderConstraintsTransformBox::toStringShort() const {
    std::string header = RenderAligningShiftedBox::toStringShort();
    if (!kReleaseMode && _isOverflowing) {
        header += " OVERFLOWING";
    }
    return header;
}

void RenderConstraintsTransformBox::debugFillProperties(
    const std::shared_ptr<DiagnosticPropertiesBuilder>& builder
) {
    RenderAligningShiftedBox::debugFillProperties(builder);
    // builder->add(DiagnosticsProperty<BoxConstraintsTransform>(
    //     "constraintsTransform", _constraintsTransform
    // ));
    // builder->add(DiagnosticsProperty<Clip>("clipBehavior", _clipBehavior));
}

}