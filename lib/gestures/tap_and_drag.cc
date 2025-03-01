#include "tap_and_drag.h"
#include <cmath>
#include <cassert>

#include "../base/geometry.h"

namespace keels {

void BaseTapAndDragGestureRecognizer::_trackTap(const PointerDownEvent& event) {
    // TODO: 非常重要！需要记录当前event，但引用传递有问题
    _down = std::optional<PointerDownEvent>(event);
    _previousButtons = event.getButtons();
    _lastTapOffset = event.getPosition();
    _originPosition = OffsetPair{event.getLocalPosition(), event.getPosition()};
    if (onTapTrackStart) {
        onTapTrackStart();
    }
}

bool BaseTapAndDragGestureRecognizer::_hasSameButton(int64_t buttons) const {
    assert(_previousButtons.has_value());
    return buttons == _previousButtons.value();
}

bool BaseTapAndDragGestureRecognizer::_isWithinConsecutiveTapTolerance(const Offset& secondTapOffset) const {
    if (!_lastTapOffset.has_value()) {
        return false;
    }
    const Offset difference = secondTapOffset - _lastTapOffset.value();
    return difference.distance() <= kDoubleTapSlop;
}

bool BaseTapAndDragGestureRecognizer::_representsSameSeries(const PointerDownEvent& event) const {
    // return _consecutiveTapTimer && 
    return _isWithinConsecutiveTapTolerance(event.getPosition()) &&
           _hasSameButton(event.getButtons());
}

void BaseTapAndDragGestureRecognizer::_consecutiveTapTimerStart() {
    // if (!_consecutiveTapTimer) {
    //     _consecutiveTapTimer = std::make_unique<Timer>(
    //         kDoubleTapTimeout, 
    //         [this] { _consecutiveTapTimerTimeout(); }
    //     );
    // }
}

void BaseTapAndDragGestureRecognizer::_consecutiveTapTimerStop() {
    // if (_consecutiveTapTimer) {
        // _consecutiveTapTimer->cancel();
        // _consecutiveTapTimer.reset();
    // }
}

void BaseTapAndDragGestureRecognizer::_consecutiveTapTimerTimeout() {
    // Timer timeout logic
}

void BaseTapAndDragGestureRecognizer::_tapTrackerReset() {
    _consecutiveTapTimerStop();
    _previousButtons.reset();
    _originPosition.reset();
    _lastTapOffset.reset();
    _consecutiveTapCount = 0;
    _down.reset();
    _up.reset();
    if (onTapTrackReset) {
        onTapTrackReset();
    }
}

// bool TapStatusTrackerMixin::isPointerAllowed(const PointerDownEvent& event) {
//     return OneSequenceGestureRecognizer::isPointerAllowed(static_cast<const PointerDownEvent&>(event));
// }

// void TapStatusTrackerMixin::handleNonAllowedPointer(const PointerDownEvent& event) {
//     OneSequenceGestureRecognizer::handleNonAllowedPointer(event);
// }

BaseTapAndDragGestureRecognizer::BaseTapAndDragGestureRecognizer(
    std::optional<std::string> debugOwner,
    std::optional<std::set<PointerDeviceKind>> supportedDevices,
    std::function<bool(int64_t)> allowedButtonsFilter
) : OneSequenceGestureRecognizer(debugOwner, supportedDevices, allowedButtonsFilter),
    _deadline(kPressTimeout) {
        _initialPosition = OffsetPair::zero;
    }

BaseTapAndDragGestureRecognizer::~BaseTapAndDragGestureRecognizer() {
    dispose();
}

bool BaseTapAndDragGestureRecognizer::isPointerAllowed(const PointerDownEvent& event) {
    if (!_primaryPointer.has_value()) {
        switch (event.getButtons()) {
            case kPrimaryButton:
                if (!onTapDown && !onDragStart && !onDragUpdate && !onDragEnd && !onTapUp && !onCancel) {
                    return false;
                }
            default:
                return false;
        }
    } else {
        if (event.getPointer() != _primaryPointer.value()) {
            return false;
        }
    }

    return OneSequenceGestureRecognizer::isPointerAllowed(event);
    // return (!supportedDevices.has_value() || supportedDevices.value().count(event.getKind()) > 0) && 
        // _allowedButtonsFilter(event.getButtons());
}

void BaseTapAndDragGestureRecognizer::addAllowedPointer(const PointerDownEvent& event) {
    if (_dragState == DragState::ready) {
        // mixin 
        if (maxConsecutiveTap().has_value() && 
            _consecutiveTapCount >= maxConsecutiveTap().value()) 
        {
            _tapTrackerReset();
        }
        
        _up.reset();
        if (_down.has_value() && !_representsSameSeries(event)) {
            _consecutiveTapCount = 1;
        } else {
            _consecutiveTapCount += 1;
        }
        _consecutiveTapTimerStop();
        _trackTap(event);
        // mixin end

        _primaryPointer = event.getPointer();
        _globalDistanceMoved = 0.0;
        _globalDistanceMovedAllAxes = 0.0;
        _dragState = DragState::possible;
        _initialPosition = OffsetPair{event.getPosition(), event.getLocalPosition()};
        // _deadlineTimer = std::make_unique<Timer>(_deadline, [this, event] { _didExceedDeadlineWithEvent(event); });
    }
}

void BaseTapAndDragGestureRecognizer::handleNonAllowedPointer(const PointerDownEvent& event) {
    if (event.getButtons() != kPrimaryButton) {
        if (!_wonArenaForPrimaryPointer) {
            OneSequenceGestureRecognizer::handleNonAllowedPointer(event);
        }
    }
}

void BaseTapAndDragGestureRecognizer::resolve(const GestureDisposition& disposition) {
    OneSequenceGestureRecognizer::resolve(disposition);
}

void BaseTapAndDragGestureRecognizer::resolvePointer(int pointer, GestureDisposition disposition) {
    OneSequenceGestureRecognizer::resolvePointer(pointer, disposition);
}

void BaseTapAndDragGestureRecognizer::acceptGesture(int pointer) {
    if (pointer != _primaryPointer) {
        return;
    }

    _stopDeadlineTimer();

    assert(_acceptedActivePointers.find(pointer)!=_acceptedActivePointers.end());
    _acceptedActivePointers.insert(pointer);

    if (currentDown().has_value()) {
        _checkTapDown(currentDown().value());
    }

    _wonArenaForPrimaryPointer = true;

    if (_start.has_value()) {
        assert(_dragState == DragState::accepted);
        assert(!currentUp().has_value());
        _acceptDrag(_start.value());
    }

    if (currentUp().has_value()) {
        _checkTapUp(currentUp().value());
    }
}

void BaseTapAndDragGestureRecognizer::didStopTrackingLastPointer(int pointer) {
    switch (_dragState) {
        case DragState::ready:
            _checkCancel();
            resolve(GestureDisposition::rejected);
            break;

        case DragState::possible:
            if (_pastSlopTolerance) {
                if (_wonArenaForPrimaryPointer) {
                    if (currentDown().has_value()) {
                        if (!_acceptedActivePointers.erase(pointer)) {
                            resolvePointer(pointer, GestureDisposition::rejected);
                        }
                        _dragState = DragState::accepted;
                        _acceptDrag(currentDown().value());
                        _checkDragEnd();
                    }
                } else {
                    _checkCancel();
                    resolve(GestureDisposition::rejected);
                }
            } else {
                if (currentUp().has_value()) {
                    _checkTapUp(currentUp().value());
                }
            }
            break;

        case DragState::accepted:
            _checkDragEnd();
            break;
    }

    _stopDeadlineTimer();
    _dragState = DragState::ready;
    _pastSlopTolerance = false;
}

void BaseTapAndDragGestureRecognizer::handleEvent(std::shared_ptr<PointerEvent> event) {
    if (event->getPointer() != _primaryPointer.value_or(-1)) {
        return;
    }
    // mixin
    switch (event->getType())
    {
    case PointerEventType::kPointerMove: {
        const double computedSlop = computeHitSlop(event->getKind(), gestureSettings);
        const bool isSlopPastTolerance = _getGlobalDistance(*event, _originPosition) > computedSlop;

        if (isSlopPastTolerance) {
            _consecutiveTapTimerStop();
            _previousButtons.reset();
            _lastTapOffset.reset();
        }
        break;
    }
    case PointerEventType::kPointerUp: {
        // TODO
        // if(auto up = std::dynamic_pointer_cast<PointerUpEvent>(event)) {
        //     _up = *up;
        // }
        // else {
            _up = std::nullopt;
        // }
        if (_down.has_value()) {
            _consecutiveTapTimerStop();
            _consecutiveTapTimerStart();
        }
        break;
    }
    case PointerEventType::kPointerCancel: {
        _tapTrackerReset();
        break;
    }
    default:
        break;
    }
    // mixin end
    
    // if (const auto* moveEvent = dynamic_cast<const PointerMoveEvent*>(&event)) {
    switch (event->getType())
    {
    case PointerEventType::kPointerMove: {
        const double computedSlop = computeHitSlop(event->getKind(), DeviceGestureSettings(kPanSlop));
        _pastSlopTolerance = _pastSlopTolerance || 
            _getGlobalDistance(*event, _initialPosition) > computedSlop;

        if (_dragState == DragState::accepted) {
            _checkDragUpdate(*event);
        } else if (_dragState == DragState::possible) {
            if (!_start.has_value()) {
                _checkDrag(*static_cast<PointerMoveEvent*>(event.get()));
            }

            if (_start.has_value()) {
                _acceptDrag(_start.value());
            }
        }
        break;
    }
    case PointerEventType::kPointerUp: {
        if (_dragState == DragState::possible) {
            OneSequenceGestureRecognizer::stopTrackingIfPointerNoLongerDown(event);
        } else if (_dragState == DragState::accepted) {
            _giveUpPointer(event->getPointer());
        }
        break;
    }
    case PointerEventType::kPointerCancel: {
        _dragState = DragState::ready;
        _giveUpPointer(event->getPointer());
        break;
    }
    default:
        break;
    }
}

void BaseTapAndDragGestureRecognizer::rejectGesture(int pointer) {
    if (pointer != _primaryPointer) {
        return;
    }
    _tapTrackerReset();

    _stopDeadlineTimer();
    _giveUpPointer(pointer);
    _resetTaps();
    _resetDragUpdateThrottle();
}

void BaseTapAndDragGestureRecognizer::dispose() {
    _stopDeadlineTimer();
    _resetDragUpdateThrottle();
    _tapTrackerReset();
    OneSequenceGestureRecognizer::dispose();
}

void BaseTapAndDragGestureRecognizer::_acceptDrag(const PointerEvent& event) {
    if (!_wonArenaForPrimaryPointer) {
        return;
    }
    if (dragStartBehavior == DragStartBehavior::start) {
        _initialPosition = _initialPosition + OffsetPair{event.getDelta(), event.getLocalDelta()};
    }
    _checkDragStart(event);
    if (event.getLocalDelta() != Offset::zero) {
        // const auto localToGlobal = event.getTransform() ? event.getTransform()->invert() : std::nullopt;
        const Offset correctedLocalPosition = _initialPosition.local + event.getLocalDelta();
        const Offset globalUpdateDelta = PointerEvent::transformDeltaViaPositions(
            event.getTransform().get(),
            Offset::zero,
            correctedLocalPosition,
            event.getLocalDelta()
        );
        const OffsetPair updateDelta{event.getLocalDelta(), globalUpdateDelta};
        _correctedPosition = _initialPosition + updateDelta;
        _checkDragUpdate(event);
        _correctedPosition.reset();
    }
}

void BaseTapAndDragGestureRecognizer::_checkDragUpdate(const PointerEvent& event) {
    const Offset globalPosition = _correctedPosition.has_value() 
        ? _correctedPosition->global 
        : event.getPosition();
    
    const TapDragUpdateDetails details{
        event.getTimeStamp(),
        event.getLocalDelta(),
        getPrimaryValue(event.getLocalDelta()),
        OneSequenceGestureRecognizer::getKindForPointer(event.getPointer()),
        globalPosition,
        _correctedPosition.has_value() 
            ? _correctedPosition->local 
            : event.getLocalPosition(),
        globalPosition - _initialPosition.global,
        _correctedPosition.has_value() 
            ? _correctedPosition->local 
            : event.getLocalPosition() - _initialPosition.local,
        consecutiveTapCount()
    };
    
    if (dragUpdateThrottleFrequency.has_value()) {
        _lastDragUpdateDetails = std::make_unique<TapDragUpdateDetails>(details);
        // if (!_dragUpdateThrottleTimer) {
        //     _dragUpdateThrottleTimer = std::make_unique<Timer>(
        //         dragUpdateThrottleFrequency.value(),
        //         [this] { _handleDragUpdateThrottled(); }
        //     );
        // }
    } else {
        if (onDragUpdate) {
            onDragUpdate(details);
        }
    }
}

void BaseTapAndDragGestureRecognizer::_checkDrag(const PointerMoveEvent& event) {
    // const auto localToGlobalTransform = event.getTransform() ? event.getTransform()->invert() : std::nullopt;
    const Offset movedLocally = computeDelta(event.getLocalDelta());
    
    // FIXME: 高频计算可能影响性能，考虑优化矩阵运算
    const Offset globalDelta = PointerEvent::transformDeltaViaPositions(
        event.getTransform().get(),
        Offset::zero,
        event.getLocalPosition(),
        movedLocally
    );
    
    _globalDistanceMoved += globalDelta.distance() * getPrimaryValue(movedLocally) * 1;
    _globalDistanceMovedAllAxes += PointerEvent::transformDeltaViaPositions(
        event.getTransform().get(),
        Offset::zero,
        event.getLocalPosition(),
        event.getLocalDelta()
    ).distance() * 1;

    const bool sufficientDistance = hasSufficientDrag(event) ||
        (_wonArenaForPrimaryPointer && 
         std::abs(_globalDistanceMovedAllAxes) > computePanSlop(event.getKind(), DeviceGestureSettings(kPanSlop)));

    if (sufficientDistance) {
        // _start = event;      // TODO
        _dragState = DragState::accepted;
        if (!_wonArenaForPrimaryPointer) {
            resolve(GestureDisposition::accepted);
        }
    }
}

void BaseTapAndDragGestureRecognizer::_checkTapDown(const PointerDownEvent& event) {
    if (_sentTapDown) {
        return;
    }

    const TapDragDownDetails details{
        event.getPosition(),
        event.getLocalPosition(),
        OneSequenceGestureRecognizer::getKindForPointer(event.getPointer()),
        consecutiveTapCount()
    };

    if (onTapDown) {
        invokeCallback("onTapDown", 
            [this, details] { onTapDown(details); },
            []() -> std::string {
                return "onTapDown";
            });
    }

    _sentTapDown = true;
}

void BaseTapAndDragGestureRecognizer::_checkTapUp(const PointerUpEvent& event) {
    if (!_wonArenaForPrimaryPointer) {
        return;
    }

    const TapDragUpDetails details{
        event.getKind(),
        event.getPosition(),
        event.getLocalPosition(),
        consecutiveTapCount()
    };

    if (onTapUp) {
        invokeCallback("onTapUp", 
            [this, details] { onTapUp(details); },
            []() -> std::string {
                return "onTapUp";
            });
    }

    _resetTaps();
    if (!_acceptedActivePointers.erase(event.getPointer())) {
        resolvePointer(event.getPointer(), GestureDisposition::rejected);
    }
}

void BaseTapAndDragGestureRecognizer::_checkDragStart(const PointerEvent& event) {
    if (onDragStart) {
        const TapDragStartDetails details{
            event.getTimeStamp(),
            _initialPosition.global,
            _initialPosition.local,
            OneSequenceGestureRecognizer::getKindForPointer(event.getPointer()),
            consecutiveTapCount()
        };
        invokeCallback("onDragStart", 
            [this, details] { onDragStart(details); }, 
            []() -> std::string {
                return "onDragStart";
            });
    }
    _start.reset();
}

void BaseTapAndDragGestureRecognizer::_checkDragEnd() {
    // FIXME: 高频取消操作可能影响性能，考虑批量处理
    // if (_dragUpdateThrottleTimer) {
    //     _dragUpdateThrottleTimer->cancel();
    //     _handleDragUpdateThrottled();
    // }

    const TapDragEndDetails endDetails{
        Velocity::zero,
        0.0,
        consecutiveTapCount()
    };

    if (onDragEnd) {
        invokeCallback("onDragEnd", 
            [this, endDetails] { 
                onDragEnd(endDetails); 
            }, 
            []() -> std::string {
                return "onDragEnd";
            });
    }

    _resetTaps();
    _resetDragUpdateThrottle();
}

void BaseTapAndDragGestureRecognizer::_checkCancel() {
    if (!_sentTapDown) {
        return;
    }

    if (onCancel) {
        invokeCallback("onCancel", 
            [this] { 
                onCancel(); 
            }, 
            []() -> std::string {
                return "onCancel";
            });
    }

    _resetDragUpdateThrottle();
    _resetTaps();
}

void BaseTapAndDragGestureRecognizer::_didExceedDeadlineWithEvent(const PointerDownEvent& event) {
    // 保持与Dart版本一致的参数传递方式
    _didExceedDeadline();
}

void BaseTapAndDragGestureRecognizer::_didExceedDeadline() {
    if (currentDown().has_value()) {
        _checkTapDown(currentDown().value());

        // FIXME: 连续点击判断可能成为性能瓶颈
        if (consecutiveTapCount() > 1) {
            resolve(GestureDisposition::accepted);
        }
    }
}

void BaseTapAndDragGestureRecognizer::_giveUpPointer(int64_t pointer) {
    // 安全停止指针跟踪
    OneSequenceGestureRecognizer::stopTrackingPointer(pointer);
    
    // 从接受集合中移除指针
    const bool wasAccepted = _acceptedActivePointers.erase(pointer) > 0;
    
    // 如果从未接受过该指针，显式拒绝
    if (!wasAccepted) {
        resolvePointer(pointer, GestureDisposition::rejected);
    }
}

void BaseTapAndDragGestureRecognizer::_stopDeadlineTimer() {
    // if (_deadlineTimer) {
    //     _deadlineTimer->cancel();
    //     _deadlineTimer.reset();
    // }
}

void BaseTapAndDragGestureRecognizer::_resetTaps() {
    _sentTapDown = false;
    _wonArenaForPrimaryPointer = false;
    _primaryPointer.reset();
}

void BaseTapAndDragGestureRecognizer::_resetDragUpdateThrottle() {
    _lastDragUpdateDetails.reset();
    // if (_dragUpdateThrottleTimer) {
    //     _dragUpdateThrottleTimer->cancel();
    //     _dragUpdateThrottleTimer.reset();
    // }
}

//====================== TapAndHorizontalDragRecognizer ======================//
bool TapAndHorizontalDragRecognizer::hasSufficientDrag(const PointerEvent& event) const {
    const double move_x = std::abs(event.getDelta().dx());
    return move_x > computeHitSlop(event.getKind(), DeviceGestureSettings(kTouchSlop)); // TODO: check: Threshold = kTouchSlop?
}

Offset TapAndHorizontalDragRecognizer::computeDelta(const Offset& delta) const {
    return {delta.dx(), 0.0};
}

double TapAndHorizontalDragRecognizer::getPrimaryValue(const Offset& value) const {
    return value.dx();
}

//====================== TapAndPanGestureRecognizer ======================//
bool TapAndPanGestureRecognizer::hasSufficientDrag(const PointerEvent& event) const {
    return event.getDelta().distance() > computePanSlop(event.getKind(), DeviceGestureSettings(kPanSlop)); // TODO: check: Threshold = kPanSlop?
    return true;
}

Offset TapAndPanGestureRecognizer::computeDelta(const Offset& delta) const {
    return delta;
}

double TapAndPanGestureRecognizer::getPrimaryValue(const Offset&) const {
    return 0.0; // no main direction
}

}   // namespace keels