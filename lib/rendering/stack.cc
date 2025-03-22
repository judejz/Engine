#include "flutter/lib/foundation/debug.h"
#include "flutter/lib/rendering/stack.h"

namespace keels {
// Get or set the current values in terms of a RelativeRect object.
RelativeRect StackParentData::getRect() const {
    assert(left.has_value() && "Left value is not set.");
    assert(top.has_value() && "Top value is not set.");
    assert(right.has_value() && "Right value is not set.");
    assert(bottom.has_value() && "Bottom value is not set.");
    
    return {left.value(), top.value(), right.value(), bottom.value()};
}

void StackParentData::setRect(const RelativeRect& value) {
    top = value.top;
    right = value.right;
    bottom = value.bottom;
    left = value.left;
}

bool StackParentData::isPositioned() const {
    return top.has_value() || right.has_value() || bottom.has_value() || left.has_value() || width.has_value() || height.has_value();
}

std::string StackParentData::toString() const {
    std::vector<std::string> values;

    if (top.has_value()) {
        values.push_back("top=" + debugFormatDouble(top.value()));
    }
    if (right.has_value()) {
        values.push_back("right=" + debugFormatDouble(right.value()));
    }
    if (bottom.has_value()) {
        values.push_back("bottom=" + debugFormatDouble(bottom.value()));
    }
    if (left.has_value()) {
        values.push_back("left=" + debugFormatDouble(left.value()));
    }
    if (width.has_value()) {
        values.push_back("width=" + debugFormatDouble(width.value()));
    }
    if (height.has_value()) {
        values.push_back("height=" + debugFormatDouble(height.value()));
    }

    if (values.empty()) {
        values.push_back("not positioned");
    }
    values.push_back(BoxParentData::toString());
    std::string result = "";
    for (size_t i = 0; i < values.size(); ++i) {
        result += values[i];
        if (i != values.size() - 1) {
            result += "; ";
        }
    }
    return result;
}

void RenderStack::setupParentData(RenderObject& child) {
    std::shared_ptr<StackParentData> childParentData = std::static_pointer_cast<StackParentData>(child.parentData);
    if(childParentData != nullptr) {
        child.parentData = std::make_shared<StackParentData>();
    }
}

const std::shared_ptr<AlignmentGeometry>& RenderStack::getAlignment() const {
    return _alignment;
}

void RenderStack::setAlignment(const std::shared_ptr<AlignmentGeometry>& value) {
    assert(value != nullptr);
    if (_alignment == value) {
        return;
    }
    _alignment = value;
    _markNeedResolution();
}

TextDirection RenderStack::getTextDirection() const {
    return _textDirection;
}

void RenderStack::setTextDirection(TextDirection value) {
    if (_textDirection == value) {
        return;
    }
    _textDirection = value;
    _markNeedResolution();
}

StackFit RenderStack::getFit() const {
    return _fit;
}

void RenderStack::setFit(StackFit value) {
    if (_fit != value) {
        _fit = value;
        markNeedsLayout(); 
    }
}

Clip RenderStack::getClipBehavior() const {
    return _clipBehavior;
}

void RenderStack::setClipBehavior(Clip value) {
    if (value != _clipBehavior) {
        _clipBehavior = value;
        markNeedsPaint();
        markNeedsSemanticsUpdate();
    }
}

double RenderStack::getIntrinsicDimension(const std::shared_ptr<RenderBox>& firstChild,
                                          std::function<double(std::shared_ptr<RenderBox>&)> mainChildSizeGetter) {
    double extent = 0.0;
    std::shared_ptr<RenderBox> child = firstChild;
    while (child) {
        std::shared_ptr<StackParentData> childParentData = std::static_pointer_cast<StackParentData>(child->parentData);
        assert(childParentData != nullptr);
        if (!childParentData->isPositioned()) {
            extent = std::max(extent, mainChildSizeGetter(child));
        }
        assert(child->parentData == childParentData);
        child = childParentData->nextSibling;
    }
    return extent;
}

double RenderStack::computeMinIntrinsicWidth(double height) {
    return getIntrinsicDimension(getFirstChild(), [height](std::shared_ptr<RenderBox>& child) -> double {
        return child->getMinIntrinsicWidth(height);
    });
}

double RenderStack::computeMaxIntrinsicWidth(double height) {
    return getIntrinsicDimension(getFirstChild(), [height](std::shared_ptr<RenderBox>& child) -> double {
        return child->getMaxIntrinsicWidth(height);
    });
}

double RenderStack::computeMinIntrinsicHeight(double width) {
    return getIntrinsicDimension(getFirstChild(), [width](std::shared_ptr<RenderBox>& child) -> double {
        return child->getMinIntrinsicHeight(width);
    });
}

double RenderStack::computeMaxIntrinsicHeight(double width) {
    return getIntrinsicDimension(getFirstChild(), [width](std::shared_ptr<RenderBox>& child) -> double {
        return child->getMaxIntrinsicHeight(width);
    });
}

std::optional<double> RenderStack::computeDistanceToActualBaseline(TextBaseline baseline) {
  return defaultComputeDistanceToHighestActualBaseline(baseline);
}

/// Lays out the positioned `child` according to `alignment` within a Stack of `size`.
bool RenderStack::layoutPositionedChild(RenderBox& child, StackParentData& childParentData, Size size, Alignment alignment) {
    assert(childParentData.isPositioned());
    assert(child.parentData.get() == &childParentData);

    bool hasVisualOverflow = false;
    BoxConstraints childConstraints = BoxConstraints();

    if (childParentData.left.has_value() && childParentData.right.has_value()) {
        double width = size.width() - childParentData.right.value() - childParentData.left.value();
        childConstraints = childConstraints.tighten(std::make_optional(width), std::nullopt);
    } else if (childParentData.width.has_value()) {
        childConstraints = childConstraints.tighten(childParentData.width, std::nullopt);
    }

    if (childParentData.top.has_value() && childParentData.bottom.has_value()) {
        double height = size.height() - childParentData.bottom.value() - childParentData.top.value();
        childConstraints = childConstraints.tighten(std::nullopt, std::make_optional(height));
    } else if (childParentData.height.has_value()) {
        childConstraints = childConstraints.tighten(std::nullopt, childParentData.height);
    }

    child.layout(std::make_shared<const Constraints>(childConstraints), true);

    double x;
    if (childParentData.left.has_value()) {
        x = childParentData.left.value();
    } else if (childParentData.right.has_value()) {
        x = size.width() - childParentData.right.value() - child.getSize().width();
    } else {
        x = alignment.alongOffset(size - child.getSize()).dx();
    }

    if (x < 0.0 || x + child.getSize().width() > size.width()) {
        hasVisualOverflow = true;
    }

    double y;
    if (childParentData.top.has_value()) {
        y = childParentData.top.value();
    } else if (childParentData.bottom.has_value()) {
        y = size.height() - childParentData.bottom.value() - child.getSize().height();
    } else {
        y = alignment.alongOffset(size - child.getSize()).dy();
    }

    if (y < 0.0 || y + child.getSize().height() > size.height()) {
        hasVisualOverflow = true;
    }

    childParentData.offset = Offset(x, y);
    return hasVisualOverflow;
}

Size RenderStack::computeDryLayout(const Constraints& constraints) {
    const BoxConstraints& boxRef = static_cast<const BoxConstraints&>(constraints);
    return _computeSize(boxRef, ChildLayoutHelper::dryLayoutChild);
}

void RenderStack::performLayout() {
    _hasVisualOverflow = false;
    BoxConstraints constraints = BoxConstraints();
    Size size = _computeSize(constraints, ChildLayoutHelper::layoutChild);

    assert(_resolvedAlignment != std::nullopt);
    std::shared_ptr<RenderBox> child = getFirstChild();
    while (child) {
        std::shared_ptr<StackParentData> childParentData = std::static_pointer_cast<StackParentData>(child->parentData);
        assert(childParentData != nullptr);
        if (!childParentData->isPositioned()) {
            childParentData->offset = _resolvedAlignment.value().alongOffset(size - child->getSize());
        } else {
            _hasVisualOverflow = layoutPositionedChild(*child, *childParentData, size, _resolvedAlignment.value()) || _hasVisualOverflow;
        }

        assert(child->parentData == childParentData);
        child = childParentData->nextSibling;
    }
}

bool RenderStack::hitTestChildren(BoxHitTestResult& result, const Offset& position) {
    return defaultHitTestChildren(result, position);
}

void RenderStack::paintStack(PaintingContext& context, const Offset& offset) {
    defaultPaint(context, offset);
}

void RenderStack::paint(PaintingContext& context, const Offset& offset) {
    if (getClipBehavior() != Clip::NONE && _hasVisualOverflow) {
        std::shared_ptr<ClipRectLayer> newLayer = context.pushClipRect(
            needsCompositing(),
            offset,
            Offset::zero & getSize(),
            [this](PaintingContext& context, const Offset& offset) {
                this->paintStack(context, offset);
            },
            getClipBehavior(),
            _clipRectLayer.getLayer()
        );
        _clipRectLayer.setLayer(newLayer);
    } else {
        _clipRectLayer.setLayer(nullptr);
        paintStack(context, offset);
    }
}

void RenderStack::dispose() {
    _clipRectLayer.setLayer(nullptr);
    RenderBoxContainerDefaultsMixin<RenderBox, RenderBox, StackParentData>::dispose();
}

std::optional<Rect> RenderStack::describeApproximatePaintClip(RenderObject* child) const {
    switch (getClipBehavior()) {
        case Clip::NONE:
            return std::nullopt;
        case Clip::HARD_EDGE:
        case Clip::ANTI_ALIAS:
        case Clip::ANTI_ALIAS_WITH_SAVE_LAYER:
            return _hasVisualOverflow ? std::make_optional(Offset::zero & getSize()) : std::nullopt;
    }
}

void RenderStack::debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) {
    RenderBoxContainerDefaultsMixin<RenderBox, RenderBox, StackParentData>::debugFillProperties(properties);
    properties->add(std::make_shared<DiagnosticsProperty<std::shared_ptr<AlignmentGeometry>>>("alignment", _alignment));
    properties->add(std::make_shared<EnumProperty<TextDirection>>("textDirection", _textDirection));
    properties->add(std::make_shared<EnumProperty<StackFit>>("fit", _fit));
    properties->add(std::make_shared<EnumProperty<Clip>>("clipBehavior", getClipBehavior(), Clip::HARD_EDGE));
}

void RenderStack::_resolve() {
    if (_resolvedAlignment.has_value()) {
      return;
    }
    _resolvedAlignment = _alignment->resolve(_textDirection);
}

void RenderStack::_markNeedResolution() {
    _resolvedAlignment = std::nullopt;
    markNeedsLayout();
}

Size RenderStack::_computeSize(const BoxConstraints& constraints, ChildLayouter layoutChild) {
    _resolve();
    // [TODO]
    // assert(_resolvedAlignment != null);
    // bool hasNonPositionedChildren = false;
    // if (childCount == 0) {
    //   return (constraints.biggest.isFinite) ? constraints.biggest : constraints.smallest;
    // }

    // double width = constraints.minWidth;
    // double height = constraints.minHeight;

    // final BoxConstraints nonPositionedConstraints;
    // assert(fit != null);
    // switch (fit) {
    //   case StackFit.loose:
    //     nonPositionedConstraints = constraints.loosen();
    //     break;
    //   case StackFit.expand:
    //     nonPositionedConstraints = BoxConstraints.tight(constraints.biggest);
    //     break;
    //   case StackFit.passthrough:
    //     nonPositionedConstraints = constraints;
    //     break;
    // }
    // assert(nonPositionedConstraints != null);

    // RenderBox? child = firstChild;
    // while (child != null) {
    //   final StackParentData childParentData = child.parentData! as StackParentData;

    //   if (!childParentData.isPositioned) {
    //     hasNonPositionedChildren = true;

    //     final Size childSize = layoutChild(child, nonPositionedConstraints);

    //     width = math.max(width, childSize.width);
    //     height = math.max(height, childSize.height);
    //   }

    //   child = childParentData.nextSibling;
    // }

    Size size;
    // if (hasNonPositionedChildren) {
    //   size = Size(width, height);
    //   assert(size.width == constraints.constrainWidth(width));
    //   assert(size.height == constraints.constrainHeight(height));
    // } else {
    //   size = constraints.biggest;
    // }

    // assert(size.isFinite);
    return size;
}

} // namespace keels