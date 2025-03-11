#include <functional>
#include "flutter/lib/rendering/proxy_box.h"
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/foundation/diagnostics.h"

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

void RenderDecoratedBox::debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) {
    RenderProxyBox::debugFillProperties(properties);
    // [TODO] toDiagnosticsNode decoration in painting
    // properties.add(_decoration->toDiagnosticsNode("decoration"));
    properties->add(std::make_shared<DiagnosticsProperty<ImageConfiguration>>(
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
            context.getCanvas().drawRect(Rect::fromLTWH(offset.dx(), offset.dy(), getSize().width(), getSize().height()), paint);
        }
        return true;
}

void RenderConstrainedBox::debugPaintSize(PaintingContext& context, const Offset& offset) {
    // [TODO] RenderProxyBox::debugPaintSize
    // RenderProxyBox::debugPaintSize(context, offset);
    assert(debugPaintSizeHelper(context, offset));
}

void RenderConstrainedBox::debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) {
    RenderProxyBox::debugFillProperties(properties);
    properties->add(std::make_shared<DiagnosticsProperty<BoxConstraints>>(
        "additionalConstraints", 
        _additionalConstraints
    ));
}

bool RenderProxyBoxWithHitTestBehavior::hitTest(BoxHitTestResult& result, const Offset& position) {
    bool hitTarget = false;
    if (RenderBox::getSize().contains(position)) {
        hitTarget = hitTestChildren(result, position) || hitTestSelf(position);
        if (hitTarget || behavior == HitTestBehavior::Translucent) {
            // result.add(BoxHitTestEntry(std::make_shared<RenderProxyBoxWithHitTestBehavior>(this), std::make_shared<Offset>(position)));
        }
    }
    return hitTarget;
}

bool RenderProxyBoxWithHitTestBehavior::hitTestSelf(const Offset& position) {
    return behavior == HitTestBehavior::Opaque;
}

void RenderProxyBoxWithHitTestBehavior::debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) {
    RenderProxyBox::debugFillProperties(properties);
    properties->add(std::make_shared<EnumProperty<HitTestBehavior>>("behavior", behavior, std::nullopt));
}

const std::unordered_set<std::shared_ptr<SemanticsAction>>& RenderSemanticsGestureHandler::getValidActions() const {
    return validActions;
}

void RenderSemanticsGestureHandler::setValidActions(const std::unordered_set<std::shared_ptr<SemanticsAction>>& value) {
    if (value == validActions) {
        return;
    }
    validActions = value;
    markNeedsSemanticsUpdate();
}

GestureTapCallback* RenderSemanticsGestureHandler::getOnTap() const {
    return onTap;
}

void RenderSemanticsGestureHandler::setOnTap(GestureTapCallback* value) {
    if (onTap == value) {
        return;
    }
    bool hadHandler = static_cast<bool>(onTap);
    onTap = value;
    if (static_cast<bool>(value) != hadHandler) {
        markNeedsSemanticsUpdate();
    }
}

GestureLongPressCallback* RenderSemanticsGestureHandler::getOnLongPress() const {
    return onLongPress;
}

void RenderSemanticsGestureHandler::setOnLongPress(GestureLongPressCallback* value) {
    if (onLongPress == value) {
        return;
    }
    bool hadHandler = static_cast<bool>(onLongPress);
    onLongPress = value;
    if (static_cast<bool>(value) != hadHandler) {
        markNeedsSemanticsUpdate();
    }
}

GestureDragUpdateCallback* RenderSemanticsGestureHandler::getOnHorizontalDragUpdate() const {
    return onHorizontalDragUpdate;
}

void RenderSemanticsGestureHandler::setOnHorizontalDragUpdate(GestureDragUpdateCallback* value) {
    if (onHorizontalDragUpdate == value) {
        return;
    }
    bool hadHandler = static_cast<bool>(onHorizontalDragUpdate);
    onHorizontalDragUpdate = value;
    if (static_cast<bool>(value) != hadHandler) {
        markNeedsSemanticsUpdate();
    }
}

GestureDragUpdateCallback* RenderSemanticsGestureHandler::getOnVerticalDragUpdate() const {
    return onVerticalDragUpdate;
}

void RenderSemanticsGestureHandler::setOnVerticalDragUpdate(GestureDragUpdateCallback* value) {
    if (onVerticalDragUpdate == value) {
        return;
    }
    bool hadHandler = static_cast<bool>(onVerticalDragUpdate);
    onVerticalDragUpdate = value;
    if (static_cast<bool>(value) != hadHandler) {
        markNeedsSemanticsUpdate();
    }
}

void RenderSemanticsGestureHandler::describeSemanticsConfiguration(SemanticsConfiguration& config) {
    RenderProxyBoxWithHitTestBehavior::describeSemanticsConfiguration(config);

    if (onTap && isValidAction(SemanticsAction::tap)) {
        config.setOnTap(onTap ? std::optional<VoidCallback>(*onTap) : std::nullopt);
    }
    if (onLongPress && isValidAction(SemanticsAction::longPress)) {
        config.setOnLongPress(onLongPress ? std::optional<VoidCallback>(*onLongPress) : std::nullopt);
    }
    if (onHorizontalDragUpdate) {
        if (isValidAction(SemanticsAction::scrollRight)) {
            RenderSemanticsGestureHandler handler;
            auto onScrollRight = [&handler]() { handler.performSemanticScrollRight(); };
            config.setOnScrollRight(onScrollRight);
        }
        if (isValidAction(SemanticsAction::scrollLeft)) {
            RenderSemanticsGestureHandler handler;
            auto onScrollLeft = [&handler]() { handler.performSemanticScrollLeft(); };
            config.setOnScrollLeft(onScrollLeft);
        }
    }
    if (onVerticalDragUpdate) {
        if (isValidAction(SemanticsAction::scrollUp)) {
            RenderSemanticsGestureHandler handler;
            auto onScrollUp = [&handler]() { handler.performSemanticScrollUp(); };
            config.setOnScrollUp(onScrollUp);
        }
        if (isValidAction(SemanticsAction::scrollDown)) {
            RenderSemanticsGestureHandler handler;
            auto onScrollDown = [&handler]() { handler.performSemanticScrollDown(); };
            config.setOnScrollDown(onScrollDown);
        }
    }
}

bool RenderSemanticsGestureHandler::isValidAction(SemanticsAction action) const {
    auto it = std::find(validActions.begin(), validActions.end(), std::make_shared<SemanticsAction>(action));
    return validActions.empty() || (it != validActions.end());
}

void RenderSemanticsGestureHandler::performSemanticScrollLeft() {
    if (onHorizontalDragUpdate != nullptr) {
        RenderBox renderBox;
        double width = renderBox.getSize().width();
        double height = renderBox.getSize().height();
        const double primaryDelta = width * (-scrollFactor);
        (*onHorizontalDragUpdate)(
            DragUpdateDetails(
                std::nullopt,
                Offset(primaryDelta, 0.0),
                primaryDelta,
                localToGlobal(Offset(width / 2.0, height / 2.0))
            )
        );
    }
}

void RenderSemanticsGestureHandler::performSemanticScrollRight() {
    if (onHorizontalDragUpdate) {
        RenderBox renderBox;
        double width = renderBox.getSize().width();
        double height = renderBox.getSize().height();
        const double primaryDelta = width * scrollFactor;
        (*onHorizontalDragUpdate)(
            DragUpdateDetails(
                std::nullopt,
                Offset(primaryDelta, 0.0),
                primaryDelta,
                localToGlobal(Offset(width / 2.0, height / 2.0))
            )
        );
    }
}

void RenderSemanticsGestureHandler::performSemanticScrollUp() {
    if (onVerticalDragUpdate) {
        RenderBox renderBox;
        double width = renderBox.getSize().width();
        double height = renderBox.getSize().height();
        const double primaryDelta = height * (-scrollFactor);
        (*onVerticalDragUpdate)(
            DragUpdateDetails(
                std::nullopt,
                Offset(0.0, primaryDelta),
                primaryDelta,
                localToGlobal(Offset(width / 2.0, height / 2.0))
            )
        );
    }
}

void RenderSemanticsGestureHandler::performSemanticScrollDown() {
    if (onVerticalDragUpdate) {
        RenderBox renderBox;
        double width = renderBox.getSize().width();
        double height = renderBox.getSize().height();
        const double primaryDelta = height * scrollFactor;
        (*onVerticalDragUpdate)(
            DragUpdateDetails(
                std::nullopt,
                Offset(0.0, primaryDelta),
                primaryDelta,
                localToGlobal(Offset(width / 2.0, height / 2.0))
            )
        );
    }
}

void RenderSemanticsGestureHandler::debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) {
    RenderProxyBoxWithHitTestBehavior::debugFillProperties(properties);
    std::vector<std::string> gestures;
    if (onTap) gestures.push_back("tap");
    if (onLongPress) gestures.push_back("long press");
    if (onHorizontalDragUpdate) gestures.push_back("horizontal scroll");
    if (onVerticalDragUpdate) gestures.push_back("vertical scroll");

    if (gestures.empty()) {
        gestures.push_back("<none>");
    }

    // [TODO] IterableProperty中使用std::any的地方会报错
    // properties->add(std::make_shared<IterableProperty<std::string>>("gestures", gestures));
}

void RenderPointerListener::handleEvent(std::shared_ptr<PointerEvent> event, const HitTestEntry<HitTestTarget>& entry) {
    assert(debugHandleEvent(*event, entry));
    switch (event->getType())
    {
    case PointerEventType::kPointerDown:
        if (onPointerDown) onPointerDown(static_cast<PointerDownEvent&>(*event));
        break;
    case PointerEventType::kPointerMove:
        if (onPointerMove) onPointerMove(static_cast<PointerMoveEvent&>(*event));
        break;
    case PointerEventType::kPointerUp:
        if (onPointerUp) onPointerUp(static_cast<PointerUpEvent&>(*event));
        break;
    case PointerEventType::kPointerHover:
        if (onPointerHover) onPointerHover(static_cast<PointerHoverEvent&>(*event));
        break;
    case PointerEventType::kPointerCancel:
        if (onPointerCancel) onPointerCancel(static_cast<PointerCancelEvent&>(*event));
        break;
    case PointerEventType::kPointerPanZoomStart:
        if (onPointerPanZoomStart) onPointerPanZoomStart(static_cast<PointerPanZoomStartEvent&>(*event));
        break;
    case PointerEventType::kPointerPanZoomUpdate:
        if (onPointerPanZoomUpdate) onPointerPanZoomUpdate(static_cast<PointerPanZoomUpdateEvent&>(*event));
        break;
    case PointerEventType::kPointerPanZoomEnd:
        if (onPointerPanZoomEnd) onPointerPanZoomEnd(static_cast<PointerPanZoomEndEvent&>(*event));
        break;
    case PointerEventType::kPointerSignal:
        if (onPointerSignal) onPointerSignal(static_cast<PointerSignalEvent&>(*event));
        break;
    default:
        break;
    }
}

using eventCallback = std::shared_ptr<std::function<void(const PointerEvent&)>>;
void RenderPointerListener::debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) {
    RenderProxyBoxWithHitTestBehavior::debugFillProperties(properties);
    properties->add(std::make_shared<FlagsSummary<eventCallback>>(
        "listeners",
        std::unordered_map<std::string, std::optional<eventCallback>>{
            {"down", std::nullopt}, // [TODO] onPointerDown
            {"move", std::nullopt}, // [TODO] onPointerMove
            {"up", std::nullopt}, // [TODO] onPointerUp
            {"hover", std::nullopt}, // [TODO] onPointerHover
            {"cancel", std::nullopt}, // [TODO] onPointerCancel
            {"panZoomStart", std::nullopt}, //[TODO] onPointerPanZoomStart
            {"panZoomUpdate", std::nullopt}, // [TODO] onPointerPanZoomUpdate
            {"panZoomEnd", std::nullopt}, // [TODO] onPointerPanZoomEnd
            {"signal", std::nullopt}, // [TODO] onPointerSignal
        },
        std::nullopt
    ));
}

} // namespace keels