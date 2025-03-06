#include "proxy_box.h"

namespace keels {

// Constructor
RenderDecoratedBox::RenderDecoratedBox(
    std::shared_ptr<Decoration> decoration,
    DecorationPosition position,
    ImageConfiguration configuration,
    std::shared_ptr<RenderBox> child
) : RenderProxyBox(child),
    _decoration(std::move(decoration)),
    _position(position),
    _configuration(configuration) {}

// Destructor
RenderDecoratedBox::~RenderDecoratedBox() {
    if (_painter) {
        _painter->dispose();
    }
}

// Getters and setters
Decoration* RenderDecoratedBox::getDecoration() const {
    return _decoration.get();
}

void RenderDecoratedBox::setDecoration(std::shared_ptr<Decoration> decoration) {
    if (decoration.get() == _decoration.get()) {
        return;
    }
    if (_painter) {
        _painter->dispose();
        _painter = nullptr;
    }
    _decoration = std::move(decoration);
    markNeedsPaint();
}

DecorationPosition RenderDecoratedBox::getPosition() const {
    return _position;
}

void RenderDecoratedBox::setPosition(DecorationPosition position) {
    if (position == _position) {
        return;
    }
    _position = position;
    markNeedsPaint();
}

ImageConfiguration RenderDecoratedBox::getConfiguration() const {
    return _configuration;
}

void RenderDecoratedBox::setConfiguration(ImageConfiguration configuration) {
    if (configuration == _configuration) {
        return;
    }
    _configuration = configuration;
    markNeedsPaint();
}

// Override methods from RenderBox
void RenderDecoratedBox::detach() {
    if (_painter) {
        _painter->dispose();
        _painter = nullptr;
    }
    RenderObjectWithChildMixin::detach();
    markNeedsPaint();
}

void RenderDecoratedBox::dispose() {
    if (_painter) {
        _painter->dispose();
    }
    RenderObject::dispose();
}

bool RenderDecoratedBox::hitTestSelf(const Offset& position) {
    // [TODO] textDirection
    // return _decoration->hitTest(getSize(), position, _configuration.textDirection);
    return true;
}

void RenderDecoratedBox::paint(PaintingContext& context, const Offset& offset) {
    if (!_painter) {
        _painter = _decoration->createBoxPainter([this]() { markNeedsPaint(); });
    }

    // [TODO] ImageConfiguration copywith in painting
    // ImageConfiguration filledConfiguration = _configuration.copyWith(getSize());
    ImageConfiguration filledConfiguration = _configuration;

    if (_position == DecorationPosition::background) {
        int debugSaveCount = context.getCanvas().getSaveCount();
        _painter->paint(context.getCanvas(), offset, filledConfiguration);
        if (_decoration->isComplex()) {
            context.setIsComplexHint();
        }
    }

    RenderProxyBox::paint(context, offset);

    if (_position == DecorationPosition::foreground) {
        _painter->paint(context.getCanvas(), offset, filledConfiguration);
        if (_decoration->isComplex()) {
            context.setIsComplexHint();
        }
    }
}

void RenderDecoratedBox::debugFillProperties(DiagnosticPropertiesBuilder& properties) {
    RenderProxyBox::debugFillProperties(properties);
    // [TODO] toDiagnosticsNode decoration in painting
    // properties.add(_decoration->toDiagnosticsNode("decoration"));
    properties.add(std::make_shared<DiagnosticsProperty<ImageConfiguration>>(
        "configuration", 
        _configuration
    ));
    
}

void RenderDecoratedBox::markNeedsPaint() {
    // [TODO]
    // Implementation of markNeedsPaint
}

RenderConstrainedBox::RenderConstrainedBox(
    std::shared_ptr<RenderBox> child,
    BoxConstraints additionalConstraints
) : RenderProxyBox(child),
    _additionalConstraints(additionalConstraints) {
    assert(additionalConstraints.debugAssertIsValid());
}

BoxConstraints RenderConstrainedBox::getAdditionalConstraints() const {
    return _additionalConstraints;
}

void RenderConstrainedBox::setAdditionalConstraints(BoxConstraints value) {
    assert(value.debugAssertIsValid());
    if (_additionalConstraints == value) {
        return;
    }
    _additionalConstraints = value;
    markNeedsLayout();
}

double RenderConstrainedBox::computeMinIntrinsicWidth(double height) {
    if (_additionalConstraints.hasBoundedWidth() && _additionalConstraints.hasTightWidth()) {
        return _additionalConstraints.minWidth;
    }
    double width = RenderProxyBox::computeMinIntrinsicWidth(height);
    assert(std::isfinite(width));
    if (!_additionalConstraints.hasInfiniteWidth()) {
        return _additionalConstraints.constrainWidth(width);
    }
    return width;
}

double RenderConstrainedBox::computeMaxIntrinsicWidth(double height) {
    if (_additionalConstraints.hasBoundedWidth() && _additionalConstraints.hasTightWidth()) {
        return _additionalConstraints.minWidth;
    }
    double width = RenderProxyBox::computeMaxIntrinsicWidth(height);
    assert(std::isfinite(width));
    if (!_additionalConstraints.hasInfiniteWidth()) {
        return _additionalConstraints.constrainWidth(width);
    }
    return width;
}

double RenderConstrainedBox::computeMinIntrinsicHeight(double width) {
    if (_additionalConstraints.hasBoundedHeight() && _additionalConstraints.hasTightHeight()) {
        return _additionalConstraints.minHeight;
    }
    double height = RenderProxyBox::computeMinIntrinsicHeight(width);
    assert(std::isfinite(height));
    if (!_additionalConstraints.hasInfiniteHeight()) {
        return _additionalConstraints.constrainHeight(height);
    }
    return height;
}

double RenderConstrainedBox::computeMaxIntrinsicHeight(double width) {
    if (_additionalConstraints.hasBoundedHeight() && _additionalConstraints.hasTightHeight()) {
        return _additionalConstraints.minHeight;
    }
    double height = RenderProxyBox::computeMaxIntrinsicHeight(width);
    assert(std::isfinite(height));
    if (!_additionalConstraints.hasInfiniteHeight()) {
        return _additionalConstraints.constrainHeight(height);
    }
    return height;
}

void RenderConstrainedBox::performLayout() {
    auto constraints = this->constraints().get();
    const BoxConstraints& boxRef = static_cast<const BoxConstraints&>(*constraints);
    if (_child != nullptr) {
        auto conPtr = std::make_shared<const Constraints>(_additionalConstraints.enforce(boxRef));
        _child->layout(conPtr, true);
        setSize(_child->getSize());
    } else {
        setSize(_additionalConstraints.enforce(boxRef).constrain(Size::zero));
    }
}

Size RenderConstrainedBox::computeDryLayout(const Constraints& constraints) {
    const BoxConstraints& boxRef = static_cast<const BoxConstraints&>(constraints);
    if (_child != nullptr) {
        return _child->getDryLayout(_additionalConstraints.enforce(boxRef));
    } else {
        return _additionalConstraints.enforce(boxRef).constrain(Size::zero);
    }
}

Size RenderConstrainedBox::_computeDryLayout(const BoxConstraints& constraints) {
    return computeDryLayout(constraints);
}

bool RenderConstrainedBox::debugPaintSizeHelper(PaintingContext& context, const Offset& offset) {
    if (_child == nullptr || _child->getSize().isEmpty()) {
            Paint paint;
            paint.setColor(std::make_shared<Color>(0x90909090));
            context.getCanvas().drawRect2(Rect::fromLTWH(offset.dx(), offset.dy(), getSize().width(), getSize().height()), paint);
        }
        return true;
}

void RenderConstrainedBox::debugPaintSize(PaintingContext& context, const Offset& offset) {
    // [TODO] RenderProxyBox::debugPaintSize
    // RenderProxyBox::debugPaintSize(context, offset);
    assert(debugPaintSizeHelper(context, offset));
}

void RenderConstrainedBox::debugFillProperties(DiagnosticPropertiesBuilder& properties) {
    RenderProxyBox::debugFillProperties(properties);
    properties.add(std::make_shared<DiagnosticsProperty<BoxConstraints>>(
        "additionalConstraints", 
        _additionalConstraints
    ));
}
}