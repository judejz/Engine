#include "flutter/lib/widgets/scroll_manager.h"

namespace keels {
ScrollManager::ScrollManager(
    AxisDirection oriAxisDirection,
    std::shared_ptr<ScrollController> controller,
    std::shared_ptr<ScrollPhysics> physics,
    ScrollIncrementCalculator incrementCalculator,
    bool excludeFromSemantics,
    int64_t semanticChildCount,
    DragStartBehavior dragStartBehavior,
    std::string restorationId,
    std::shared_ptr<ScrollBehavior> scrollBehavior,
    Clip clipBehavior
) : oriAxisDirection(oriAxisDirection),
    controller(controller),
    physics(physics),
    incrementCalculator(incrementCalculator),
    excludeFromSemantics(excludeFromSemantics),
    semanticChildCount(semanticChildCount),
    dragStartBehavior(dragStartBehavior),
    restorationId(restorationId),
    scrollBehavior(scrollBehavior),
    clipBehavior(clipBehavior) {
        assert(semanticChildCount == -1 || semanticChildCount >= 0);
        // [TODO] : depend on ClampingScrollPhysics
        // if (physics == nullptr) {
        //     physics = std::make_shared<ClampingScrollPhysics>();
        // }
}

Axis ScrollManager::getAxis() const {
    return axisDirectionToAxis(oriAxisDirection);
}

std::shared_ptr<ScrollPosition> ScrollManager::getPosition() const {
    return _position;
}

std::shared_ptr<ScrollPhysics> ScrollManager::getResolvedPhysics() const {
    return _physics;
}

Offset ScrollManager::getDeltaToScrollOrigin() const {
    switch (axisDirection()) {
        case AxisDirection::UP:
            return Offset(0, -getPosition()->getPixels());
        case AxisDirection::DOWN:
            return Offset(0, getPosition()->getPixels());
        case AxisDirection::LEFT:
            return Offset(-getPosition()->getPixels(), 0);
        case AxisDirection::RIGHT:
            return Offset(getPosition()->getPixels(), 0);
    }
}

std::shared_ptr<ScrollController> ScrollManager::_getEffectiveScrollController() const {
    if (controller) {
        return controller;
    }
    return std::make_shared<ScrollController>();
}

AxisDirection ScrollManager::axisDirection() const {
    return oriAxisDirection;
}

std::shared_ptr<TickerProvider> ScrollManager::vsync() const {
    auto non_const = std::const_pointer_cast<ScrollManager>(shared_from_this());
    return std::static_pointer_cast<TickerProvider>(non_const);
}

double ScrollManager::devicePixelRatio() const {
    return _devicePixelRatio;
}

void ScrollManager::init() {
    _updatePosition();
    setCanDrag(true);
    _devicePixelRatio = 1.0;
}

// [TODO] : depend on class ClampingScrollPhysics and class RangeMaintainingScrollPhysics
void ScrollManager::_updatePosition() {
    // _configuration = scrollBehavior ? scrollBehavior : ScrollBehavior();
    // _physics = ClampingScrollPhysics(parent: RangeMaintainingScrollPhysics());
    // if (physics) {
    //     _physics = physics->applyTo(_physics);
    // } else if (scrollBehavior) {
    //     _physics = _physics->applyTo(_physics);
    // }
    // if (_position) {
    //     _effectiveScrollController->detach(_position);
    // }
    // _position = _effectiveScrollController->createScrollPosition(_physics, this, _position);
    // _effectiveScrollController->attach(_position);
}

// [TODO] : depend on _RestorableScrollOffset
void ScrollManager::saveOffset(double offset) {
    // _persistedScrollOffset.value = offset;
    // ServicesBinding::getInstance().restorationManager.flushData();
}

// [TODO] : depend on _gestureDetectorKey
void ScrollManager::setSemanticsActions(const std::set<SemanticsAction>& actions) {
    // if (_gestureDetectorKey.currentState) {
    //     _gestureDetectorKey.currentState.replaceSemanticsActions(actions);
    // }
}

void ScrollManager::setCanDrag(bool value) {
    if (value == _lastCanDrag && (!value || getAxis() == _lastAxisDirection)) {
        return;
    }
    // [TODO]
}

// [TODO] : depend on _ignorePointerKey
void ScrollManager::setIgnorePointer(bool value) {
    if (_shouldIgnorePointer == value) {
        return;
    }
    _shouldIgnorePointer = value;
    // if (_ignorePointerKey.currentContext != null) {
    //     RenderIgnorePointer renderBox = _ignorePointerKey.currentContext!
    //         .findRenderObject()! as RenderIgnorePointer;
    //     renderBox.ignoring = _shouldIgnorePointer;
    // }
}

// [TODO] : depend on ScrollPosition.hold()
void ScrollManager::_handleDragDown(DragDownDetails details) {
    // assert(_drag == nullptr);
    // assert(_hold == nullptr);
    // _hold = getPosition()->hold(_disposeHold);
}

void ScrollManager::_handleDragStart(DragStartDetails details) {
    // It's possible for _hold to become null between _handleDragDown and
    // _handleDragStart, for example if some user code calls jumpTo or otherwise
    // triggers a new activity to begin.
    assert(_drag == nullptr);
    _drag = getPosition()->drag(details, [this](){ _disposeDrag(); });
    assert(_drag != nullptr);
    assert(_hold == nullptr);
}

void ScrollManager::_handleDragUpdate(DragUpdateDetails details) {
    // _drag might be null if the drag activity ended and called _disposeDrag.
    assert(_hold == nullptr || _drag == nullptr);
    if (_drag) {
        _drag->update(details);
    }
}

void ScrollManager::_handleDragEnd(DragEndDetails details) {
    // _drag might be null if the drag activity ended and called _disposeDrag.
    assert(_hold == nullptr || _drag == nullptr);
    if (_drag) {
        _drag->end(details);
    }
    assert(_drag == nullptr);
}

// [TODO] : depend on _gestureDetectorKey
void ScrollManager::_handleDragCancel() {
    // if (_gestureDetectorKey.currentContext == null) {
    //     // The cancel was caused by the GestureDetector getting disposed, which
    //     // means we will get disposed momentarily as well and shouldn't do
    //     // any work.
    //     return;
    // }
    // // _hold might be null if the drag started.
    // // _drag might be null if the drag activity ended and called _disposeDrag.
    // assert(_hold == nullptr || _drag == nullptr);
    // if (_hlod) {
    //     _hold->cancel();
    // }
    // if (_drag) {
    //     _drag->cancel();
    // }
    // assert(_hold == nullptr);
    // assert(_drag == nullptr);
}

void ScrollManager::_disposeHold() {
    _hold = nullptr;
}

void ScrollManager::_disposeDrag() {
    _drag = nullptr;
}

double ScrollManager::_targetScrollOffsetForPointerScroll(double delta) const {
    return std::min(std::max(getPosition()->getPixels() + delta, getPosition()->getMinScrollExtent()), getPosition()->getMaxScrollExtent());
}

// [TODO] : depend on HardwareKeyboard.logicalKeysPressed
double ScrollManager::_pointerSignalEventDelta(PointerScrollEvent event) const {
    // std::set<LogicalKeyboardKey> pressed =
    //     HardwareKeyboard::getInstance().logicalKeysPressed;
    // bool flipAxes = false; // FIXME: Implement logic for flipAxes
    // Axis tempAxis = flipAxes ? flipAxis(axis) : axis;
    // double delta = (tempAxis == Axis::horizontal) ? event.scrollDelta.dx : event.scrollDelta.dy;
    // return axisDirectionIsReversed(oriAxisDirection) ? -delta : delta;
    return 0.0;
}

// [TODO] : GestureBinding::getInstance().pointerSignalResolver is private
void ScrollManager::_receivedPointerSignal(std::shared_ptr<PointerSignalEvent> event) {
    // if (event.getType() == PointerEventType::kPointerScroll && _position) {
    //     if (_physics != nullptr && !_physics->shouldAcceptUserOffset(*getPosition())) {
    //         return;
    //     }
    //     double delta = _pointerSignalEventDelta(event);
    //     double targetScrollOffset = _targetScrollOffsetForPointerScroll(delta);
    //     if (delta != 0.0 && targetScrollOffset != getPosition()->getPixels()) {
    //         GestureBinding::getInstance().pointerSignalResolver.register(event, _handlePointerScroll);
    //     }
    // }
}

void ScrollManager::_handlePointerScroll(std::shared_ptr<PointerEvent> event) {
    assert(event->getType() == PointerEventType::kPointerScroll);
    double delta = _pointerSignalEventDelta(*(std::static_pointer_cast<PointerScrollEvent>(event)));
    double targetScrollOffset = _targetScrollOffsetForPointerScroll(delta);
    if (delta != 0.0 && targetScrollOffset != getPosition()->getPixels()) {
        getPosition()->pointerScroll(delta);
    }
}
} // namespace keels