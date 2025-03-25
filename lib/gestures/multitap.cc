#include "multitap.h"
#include "flutter/lib/base/duration.h"
#include <iostream>

namespace keels {

// Implementation of _CountdownZoned class
_CountdownZoned::_CountdownZoned(Duration duration) {
    // TODO: Timer need to be implemented
}

bool _CountdownZoned::timeout() const { return _timeout; }

void _CountdownZoned::_onTimeout() { _timeout = true; }

// Implementation of _TapTracker class
_TapTracker::_TapTracker(
    const std::shared_ptr<PointerDownEvent> &event,
    std::shared_ptr<GestureArenaEntry> entry, Duration doubleTapMinTime,
    const std::optional<DeviceGestureSettings> &gestureSettings)
    : gestureSettings(gestureSettings), pointer(event->getPointer()),
      entry(entry), _initialGlobalPosition(event->getPosition()),
      initialButtons(event->getButtons()),
      _doubleTapMinTimeCountdown(
          std::make_unique<_CountdownZoned>(doubleTapMinTime)) {}

void _TapTracker::startTrackingPointer(const PointerRoute &route,
                                       std::shared_ptr<Matrix4> transform) {
    if (!_isTrackingPointer) {
        _isTrackingPointer = true;
        GestureBinding::getInstance().pointerRouter.addRoute(pointer, route,
                                                             transform);
    }
}

void _TapTracker::stopTrackingPointer(const PointerRoute &route) {
    if (_isTrackingPointer) {
        _isTrackingPointer = false;
        GestureBinding::getInstance().pointerRouter.removeRoute(pointer, route);
    }
}

bool _TapTracker::isWithinGlobalTolerance(
    const std::shared_ptr<PointerEvent> &event, double tolerance) const {
    const Offset offset = event->getPosition() - _initialGlobalPosition;
    return offset.distance() <= tolerance;
}

bool _TapTracker::hasElapsedMinTime() const {
    return _doubleTapMinTimeCountdown->timeout();
}

bool _TapTracker::hasSameButton(std::shared_ptr<PointerDownEvent> event) const {
    return event->getButtons() == initialButtons;
}

// Implementation of DoubleTapGestureRecognizer class
DoubleTapGestureRecognizer::DoubleTapGestureRecognizer(
    std::optional<std::string> debugOwner,
    std::optional<std::set<PointerDeviceKind>> supportedDevices,
    std::optional<AllowedButtonsFilter> allowedButtonsFilter)
    : GestureRecognizer(
          debugOwner, supportedDevices,
          allowedButtonsFilter.value_or(_defaultButtonAcceptBehavior)),
      _route([this](const std::shared_ptr<PointerEvent> event) {
          this->_handleEvent(event);
      }) {}

bool DoubleTapGestureRecognizer::isPointerAllowed(
    std::shared_ptr<PointerDownEvent> &event) {
    if (!_firstTap) {
        if (onDoubleTapDown == nullptr && onDoubleTap == nullptr &&
            onDoubleTapCancel == nullptr) {
            return false;
        }
    }

    const bool isPointerAllowed = GestureRecognizer::isPointerAllowed(event);
    if (!isPointerAllowed) {
        _reset();
    }
    return isPointerAllowed;
}

void DoubleTapGestureRecognizer::addAllowedPointer(
    std::shared_ptr<PointerDownEvent> &event) {
    if (_firstTap) {
        if (!_firstTap->isWithinGlobalTolerance(event, kDoubleTapTouchSlop)) {
            return;
        } else if (!_firstTap->hasElapsedMinTime() ||
                   !_firstTap->hasSameButton(event)) {
            _reset();
            return _trackTap(event);
        } else if (onDoubleTapDown) {
            const TapDownDetails details =
                TapDownDetails(event->getPosition(), event->getLocalPosition(),
                               getKindForPointer(event->getPointer()));
            invokeCallback("onDoubleTapDown",
                           std::function<void()>([this, details]() {
                               onDoubleTapDown(details);
                           }));
        }
    }
    _trackTap(event);
}

void DoubleTapGestureRecognizer::acceptGesture(int pointer) {}

void DoubleTapGestureRecognizer::rejectGesture(int pointer) {
    auto it = _trackers.find(pointer);
    // If tracker isn't in the list, check if this is the first tap tracker
    std::shared_ptr<_TapTracker> tracker = nullptr;
    if (it != _trackers.end()) {
        tracker = it->second;
    } else if (_firstTap && _firstTap->pointer == pointer) {
        tracker = _firstTap;
    }
    // If tracker is still null, we rejected ourselves already
    if (tracker != nullptr) {
        _reject(tracker);
    }
}

void DoubleTapGestureRecognizer::dispose() {
    _reset();
    GestureRecognizer::dispose();
}

std::string DoubleTapGestureRecognizer::debugDescription() const {
    return "double tap";
}

bool DoubleTapGestureRecognizer::_defaultButtonAcceptBehavior(int buttons) {
    return buttons == kPrimaryButton;
}

void DoubleTapGestureRecognizer::_trackTap(
    const std::shared_ptr<PointerDownEvent> &event) {
    _stopDoubleTapTimer();
    std::optional<DeviceGestureSettings> setting;
    if (gestureSettings.has_value()) {
        setting = gestureSettings.value();
    }
    auto tracker = std::make_shared<_TapTracker>(
        event,
        GestureBinding::getInstance().gestureArena.add(event->getPointer(),
                                                       this),
        kDoubleTapMinTime, setting);
    _trackers[event->getPointer()] = tracker;
    tracker->startTrackingPointer(_route, event->getTransform());
}

void DoubleTapGestureRecognizer::_handleEvent(
    const std::shared_ptr<PointerEvent> &event) {
    assert(_trackers.find(event->getPointer()) != _trackers.end());
    auto tracker = _trackers[event->getPointer()];
    if (event->getType() == PointerEventType::kPointerUp ||
        event->getType() == PointerEventType::kTransPointerUp) {
        if (!_firstTap) {
            _registerFirstTap(tracker);
        } else {
            _registerSecondTap(tracker);
        }
    } else if (event->getType() == PointerEventType::kPointerMove ||
               event->getType() == PointerEventType::kTransPointerMove) {
        if (!tracker->isWithinGlobalTolerance(event, kDoubleTapTouchSlop)) {
            _reject(tracker);
        }
    } else if (event->getType() == PointerEventType::kPointerCancel ||
               event->getType() == PointerEventType::kTransPointerCancel) {
        _reject(tracker);
    }
}

void DoubleTapGestureRecognizer::_reject(
    const std::shared_ptr<_TapTracker> &tracker) {
    _trackers.erase(tracker->pointer);
    tracker->entry->resolve(GestureDisposition::rejected);
    _freezeTracker(tracker);
    if (_firstTap) {
        if (tracker == _firstTap) {
            _reset();
        } else {
            _checkCancel();
            if (_trackers.empty()) {
                _reset();
            }
        }
    }
}

void DoubleTapGestureRecognizer::_reset() {
    _stopDoubleTapTimer();
    if (_firstTap) {
        if (!_trackers.empty()) {
            _checkCancel();
        }
        // Note, order is important below in order for the resolve -> reject
        // logic to work properly.
        auto tracker = _firstTap;
        _firstTap = nullptr;
        _reject(tracker);
        GestureBinding::getInstance().gestureArena.release(tracker->pointer);
    }
    _clearTrackers();
}

void DoubleTapGestureRecognizer::_registerFirstTap(
    const std::shared_ptr<_TapTracker> &tracker) {
    _startDoubleTapTimer();
    GestureBinding::getInstance().gestureArena.hold(tracker->pointer);
    // Note, order is important below in order for the clear -> reject logic to
    // work properly.
    _freezeTracker(tracker);
    _trackers.erase(tracker->pointer);
    _clearTrackers();
    _firstTap = tracker;
}

void DoubleTapGestureRecognizer::_registerSecondTap(
    const std::shared_ptr<_TapTracker> &tracker) {
    assert(_firstTap);
    _firstTap->entry->resolve(GestureDisposition::accepted);
    tracker->entry->resolve(GestureDisposition::accepted);
    _freezeTracker(tracker);
    _trackers.erase(tracker->pointer);
    _checkUp(tracker->initialButtons);
    _reset();
}

void DoubleTapGestureRecognizer::_clearTrackers() {
    for (auto it = _trackers.begin(); it != _trackers.end();) {
        _reject(it->second);
    }
    assert(_trackers.empty());
}

void DoubleTapGestureRecognizer::_freezeTracker(
    const std::shared_ptr<_TapTracker> &tracker) {
    tracker->stopTrackingPointer(_route);
}

void DoubleTapGestureRecognizer::_startDoubleTapTimer() {
    if (!_doubleTapTimer) {
        _doubleTapTimer = FakeAsync::getInstance().scheduleTimer(
            kDoubleTapTimeout, [this]() { this->_reset(); });
    }
}

void DoubleTapGestureRecognizer::_stopDoubleTapTimer() {
    if (_doubleTapTimer) {
        _doubleTapTimer->cancel();
        _doubleTapTimer = nullptr;
    }
}

void DoubleTapGestureRecognizer::_checkUp(int64_t buttons) {
    if (onDoubleTap) {
        invokeCallback("onDoubleTap",
                       std::function<void()>([this]() { onDoubleTap(); }));
    }
}

void DoubleTapGestureRecognizer::_checkCancel() {
    if (onDoubleTapCancel) {
        invokeCallback("onDoubleTapCancel", std::function<void()>([this]() {
                           onDoubleTapCancel();
                       }));
    }
}

// Implementation of _TapGesture class
_TapGesture::_TapGesture(
    std::shared_ptr<MultiTapGestureRecognizer> gestureRecognizer,
    const std::shared_ptr<PointerEvent> &event, Duration longTapDelay,
    const std::optional<DeviceGestureSettings> gestureSettings)
    : _TapTracker(
          std::static_pointer_cast<PointerDownEvent>(event),
          GestureBinding::getInstance().gestureArena.add(
              event->getPointer(),
              std::static_pointer_cast<GestureArenaMember>(gestureRecognizer)
                  .get()),
          kDoubleTapMinTime, gestureSettings),
      gestureRecognizer(gestureRecognizer),
      _lastPosition(OffsetPair::fromEventPosition(event)),
      _route([this](const std::shared_ptr<PointerEvent> event) {
          this->handleEvent(event);
      }) {
    assert(event->getType() == PointerEventType::kPointerDown ||
           event->getType() == PointerEventType::kTransPointerDown);
    startTrackingPointer(_route, event->getTransform());
    if (longTapDelay > Duration::Zero()) {
        auto pointer = event->getPointer();
        _timer = FakeAsync::getInstance().scheduleTimer(
            longTapDelay, [this, &gestureRecognizer, pointer]() {
                gestureRecognizer->_dispatchLongTap(pointer, _lastPosition);
            });
    }
}

void _TapGesture::handleEvent(const std::shared_ptr<PointerEvent> &event) {
    assert(event->getPointer() == pointer);
    if (event->getType() == PointerEventType::kPointerMove ||
        event->getType() == PointerEventType::kTransPointerMove) {
        if (!isWithinGlobalTolerance(
                event, computeHitSlop(event->getKind(), gestureSettings))) {
            cancel();
        } else {
            _lastPosition = OffsetPair::fromEventPosition(event);
        }
    } else if (event->getType() == PointerEventType::kPointerCancel ||
               event->getType() == PointerEventType::kTransPointerCancel) {
        cancel();
    } else if (event->getType() == PointerEventType::kPointerUp ||
               event->getType() == PointerEventType::kTransPointerUp) {
        stopTrackingPointer(_route);
        _finalPosition =
            std::make_unique<OffsetPair>(OffsetPair::fromEventPosition(event));
        _check();
    }
}

void _TapGesture::stopTrackingPointer(const PointerRoute &route) {
    _timer->cancel();
    _TapTracker::stopTrackingPointer(route);
}

void _TapGesture::accept() {
    _wonArena = true;
    _check();
}

void _TapGesture::reject() {
    stopTrackingPointer(_route);
    gestureRecognizer->_dispatchCancel(pointer);
}

void _TapGesture::cancel() {
    if (_wonArena) {
        reject();
    } else {
        entry->resolve(GestureDisposition::rejected);
    }
}

void _TapGesture::_check() {
    if (_wonArena && _finalPosition) {
        gestureRecognizer->_dispatchTap(pointer, *_finalPosition);
    }
}

// Implementation of MultiTapGestureRecognizer class
MultiTapGestureRecognizer::MultiTapGestureRecognizer(
    Duration longTapDelay, std::optional<std::string> debugOwner,
    std::optional<std::set<PointerDeviceKind>> supportedDevices,
    std::optional<AllowedButtonsFilter> allowedButtonsFilter)
    : GestureRecognizer(debugOwner, supportedDevices, allowedButtonsFilter),
      longTapDelay(longTapDelay) {}

void MultiTapGestureRecognizer::addAllowedPointer(
    std::shared_ptr<PointerDownEvent> &event) {
    assert(_gestureMap.count(event->getPointer()) == 0);
    _gestureMap[event->getPointer()] = std::make_shared<_TapGesture>(
        shared_from_this(), event, longTapDelay, gestureSettings);
    if (onTapDown != nullptr) {
        invokeCallback("onTapDown", std::function<void()>([this, event]() {
                           auto tapDownDetails = TapDownDetails(
                               event->getPosition(), event->getLocalPosition(),
                               event->getKind());
                           onTapDown(event->getPointer(), tapDownDetails);
                       }));
    }
}

void MultiTapGestureRecognizer::acceptGesture(int pointer) {
    assert(_gestureMap.count(pointer) != 0);
    _gestureMap[pointer]->accept();
}

void MultiTapGestureRecognizer::rejectGesture(int pointer) {
    assert(_gestureMap.count(pointer) != 0);
    _gestureMap[pointer]->reject();
    assert(_gestureMap.count(pointer) == 0);
}

void MultiTapGestureRecognizer::_dispatchCancel(int64_t pointer) {
    assert(_gestureMap.count(pointer) != 0);
    _gestureMap.erase(pointer);
    if (onTapCancel != nullptr) {
        invokeCallback("onTapCancel", std::function<void()>([this, pointer]() {
                           onTapCancel(pointer);
                       }));
    }
}

void MultiTapGestureRecognizer::_dispatchTap(int64_t pointer,
                                             const OffsetPair &position) {
    assert(_gestureMap.count(pointer) != 0);
    _gestureMap.erase(pointer);
    if (onTapUp != nullptr) {
        invokeCallback("onTapUp",
                       std::function<void()>([this, pointer, position]() {
                           auto tapUpDetails =
                               TapUpDetails(position.global, position.local,
                                            getKindForPointer(pointer));
                           onTapUp(pointer, tapUpDetails);
                       }));
    }
    if (onTap != nullptr) {
        invokeCallback("onTap", std::function<void()>(
                                    [this, pointer]() { onTap(pointer); }));
    }
}

void MultiTapGestureRecognizer::_dispatchLongTap(
    int64_t pointer, const OffsetPair &lastPosition) {
    assert(_gestureMap.count(pointer) != 0);
    if (onLongTapDown != nullptr) {
        invokeCallback("onLongTapDown",
                       std::function<void()>([this, pointer, lastPosition]() {
                           auto longTapDownDetails = TapDownDetails(
                               lastPosition.global, lastPosition.local,
                               getKindForPointer(pointer));
                           onLongTapDown(pointer, longTapDownDetails);
                       }));
    }
}

void MultiTapGestureRecognizer::dispose() {
    auto localGestures = std::vector<std::shared_ptr<_TapGesture>>();
    for (const auto &pair : _gestureMap) {
        localGestures.push_back(pair.second);
    }
    for (const auto &gesture : localGestures) {
        gesture->cancel();
    }
    assert(_gestureMap.empty());
    GestureRecognizer::dispose();
}

std::string MultiTapGestureRecognizer::debugDescription() const {
    return "multi tap";
}

// Implementation of SerialTapGestureRecognizer class
SerialTapGestureRecognizer::SerialTapGestureRecognizer(
    std::optional<std::string> debugOwner,
    std::optional<std::set<PointerDeviceKind>> supportedDevices,
    std::optional<AllowedButtonsFilter> allowedButtonsFilter)
    : GestureRecognizer(debugOwner, supportedDevices, allowedButtonsFilter),
      _route([this](const std::shared_ptr<PointerEvent> event) {
          this->_handleEvent(event);
      }) {}

bool SerialTapGestureRecognizer::isTrackingPointer() const {
    return _pendingTap != nullptr;
}

bool SerialTapGestureRecognizer::isPointerAllowed(
    std::shared_ptr<PointerDownEvent> &event) {
    if (onSerialTapDown == nullptr && onSerialTapCancel == nullptr &&
        onSerialTapUp == nullptr) {
        return false;
    }
    return GestureRecognizer::isPointerAllowed(event);
}

void SerialTapGestureRecognizer::addAllowedPointer(
    std::shared_ptr<PointerDownEvent> &event) {
    auto sharedEvent = event;
    if ((!_completedTaps.empty() &&
         !_representsSameSeries(_completedTaps.back(), sharedEvent)) ||
        _pendingTap != nullptr) {
        _reset();
    }
    _trackTap(sharedEvent);
}

void SerialTapGestureRecognizer::acceptGesture(int pointer) {
    assert(_pendingTap);
    assert(_pendingTap->pointer == pointer);
    _gestureResolutions[pointer] = GestureDisposition::accepted;
}

void SerialTapGestureRecognizer::rejectGesture(int pointer) {
    _gestureResolutions[pointer] = GestureDisposition::rejected;
    _reset();
}

void SerialTapGestureRecognizer::dispose() {
    _reset();
    GestureRecognizer::dispose();
}

std::string SerialTapGestureRecognizer::debugDescription() const {
    return "serial tap";
}

bool SerialTapGestureRecognizer::_representsSameSeries(
    const std::shared_ptr<_TapTracker> &tap,
    std::shared_ptr<PointerDownEvent> &event) {
    return tap->hasElapsedMinTime() && tap->hasSameButton(event) &&
           tap->isWithinGlobalTolerance(event, kDoubleTapSlop);
}

void SerialTapGestureRecognizer::_trackTap(
    const std::shared_ptr<PointerDownEvent> &event) {
    _stopSerialTapTimer();
    if (onSerialTapDown) {
        const SerialTapDownDetails details = SerialTapDownDetails(
            getKindForPointer(event->getPointer()), event->getPosition(),
            event->getLocalPosition(), event->getButtons(),
            _completedTaps.size() + 1);
        invokeCallback("onSerialTapDown",
                       std::function<void()>(
                           [this, details]() { onSerialTapDown(details); }));
    }
    std::optional<DeviceGestureSettings> setting;
    if (gestureSettings.has_value()) {
        setting = gestureSettings.value();
    }
    auto tracker = std::make_shared<_TapTracker>(
        event,
        GestureBinding::getInstance().gestureArena.add(event->getPointer(),
                                                       this),
        kDoubleTapMinTime, setting);
    assert(_pendingTap == nullptr);
    _pendingTap = tracker;
    tracker->startTrackingPointer(_route, event->getTransform());
}

void SerialTapGestureRecognizer::_handleEvent(
    const std::shared_ptr<PointerEvent> &event) {
    assert(_pendingTap != nullptr);
    assert(_pendingTap->pointer == event->getPointer());
    auto tracker = _pendingTap;
    if (event->getType() == PointerEventType::kPointerUp ||
        event->getType() == PointerEventType::kTransPointerUp) {
        _registerTap(std::static_pointer_cast<PointerUpEvent>(event), tracker);
    } else if (event->getType() == PointerEventType::kPointerMove ||
               event->getType() == PointerEventType::kTransPointerMove) {
        if (!tracker->isWithinGlobalTolerance(event, kDoubleTapTouchSlop)) {
            _reset();
        }
    } else if (event->getType() == PointerEventType::kPointerCancel ||
               event->getType() == PointerEventType::kTransPointerCancel) {
        _reset();
    }
}

void SerialTapGestureRecognizer::_rejectPendingTap() {
    assert(_pendingTap);
    auto tracker = _pendingTap;
    _pendingTap = nullptr;
    // Order is important here; the `resolve` call can yield a re-entrant
    // `reset()`, so we need to check cancel here while we can trust the
    // length of our _completedTaps list.
    _checkCancel(_completedTaps.size() + 1);
    auto it = _gestureResolutions.find(tracker->pointer);
    if (it == _gestureResolutions.end()) {
        tracker->entry->resolve(GestureDisposition::rejected);
    }
    _stopTrackingPointer(tracker);
}

void SerialTapGestureRecognizer::_reset() {
    if (_pendingTap) {
        _rejectPendingTap();
    }
    _pendingTap = nullptr;
    _completedTaps.clear();
    _gestureResolutions.clear();
    _stopSerialTapTimer();
}

void SerialTapGestureRecognizer::_registerTap(
    const std::shared_ptr<PointerUpEvent> &event,
    const std::shared_ptr<_TapTracker> &tracker) {
    assert(tracker == _pendingTap);
    assert(tracker->pointer == event->getPointer());
    _startSerialTapTimer();
    if (_gestureResolutions.find(event->getPointer()) ==
        _gestureResolutions.end()) {
        tracker->entry->resolve(GestureDisposition::accepted);
    }
    assert(_gestureResolutions[event->getPointer()] ==
           GestureDisposition::accepted);
    tracker->stopTrackingPointer(_route);
    // Note, order is important below in order for the clear -> reject logic to
    // work properly.
    _pendingTap = nullptr;
    _checkUp(event, tracker);
    _completedTaps.push_back(tracker);
}

void SerialTapGestureRecognizer::_stopTrackingPointer(
    const std::shared_ptr<_TapTracker> &tracker) {
    tracker->stopTrackingPointer(_route);
}

void SerialTapGestureRecognizer::_startSerialTapTimer() {
    if (!_serialTapTimer) {
        _serialTapTimer = FakeAsync::getInstance().scheduleTimer(
            kDoubleTapTimeout, [this]() { this->_reset(); });
    }
}

void SerialTapGestureRecognizer::_stopSerialTapTimer() {
    if (_serialTapTimer) {
        // TODO cancel timer
        _serialTapTimer->cancel();
        _serialTapTimer = nullptr;
    }
}

void SerialTapGestureRecognizer::_checkUp(
    const std::shared_ptr<PointerUpEvent> &event,
    const std::shared_ptr<_TapTracker> &tracker) {
    if (onSerialTapUp) {
        SerialTapUpDetails details(
            getKindForPointer(tracker->pointer), event->getPosition(),
            event->getLocalPosition(), _completedTaps.size() + 1);
        invokeCallback("onSerialTapUp",
                       std::function<void()>(
                           [this, details]() { onSerialTapUp(details); }));
    }
}

void SerialTapGestureRecognizer::_checkCancel(int64_t count) {
    if (onSerialTapCancel) {
        SerialTapCancelDetails details(count);
        invokeCallback("onSerialTapCancel",
                       std::function<void()>(
                           [this, details]() { onSerialTapCancel(details); }));
    }
}

} // namespace keels