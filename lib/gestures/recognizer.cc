#include "flutter/lib/gestures/recognizer.h"
#include "flutter/lib/gestures/gesture_binding.h"
#include <iostream>

namespace keels {

const OffsetPair OffsetPair::zero = OffsetPair(Offset::zero, Offset::zero);

GestureRecognizer::GestureRecognizer(
    std::optional<std::string> debugOwner,
    std::optional<std::set<PointerDeviceKind>> supportedDevices,
    std::optional<AllowedButtonsFilter> allowedButtonsFilter)
    : debugOwner(debugOwner), supportedDevices(supportedDevices),
      _allowedButtonsFilter(allowedButtonsFilter.has_value()
                                ? allowedButtonsFilter.value()
                                : _defaultButtonAcceptBehavior) {
    if (kFlutterMemoryAllocationsEnabled) {
        // TODO
    }
}

GestureRecognizer::~GestureRecognizer() {}

bool GestureRecognizer::_defaultButtonAcceptBehavior(int buttons) {
    return true;
}

void GestureRecognizer::addPointerPanZoom(
    std::shared_ptr<PointerPanZoomStartEvent> &event) {
    _pointerToKind[event->getPointer()] = event->getKind();
    if (isPointerPanZoomAllowed(event)) {
        addAllowedPointerPanZoom(event);
    } else {
        handleNonAllowedPointerPanZoom(event);
    }
}

void GestureRecognizer::addPointer(std::shared_ptr<PointerDownEvent> &event) {
    _pointerToKind[event->getPointer()] = event->getKind();
    if (isPointerAllowed(event)) {
        addAllowedPointer(event);
    } else {
        handleNonAllowedPointer(event);
    }
}

void GestureRecognizer::dispose() {
    // TODO depends on FlutterMemoryAllocations
}

std::string GestureRecognizer::debugDescription() const {
    return "GestureRecognizer";
}

void GestureRecognizer::addAllowedPointerPanZoom(
    std::shared_ptr<PointerPanZoomStartEvent> &event) {}

void GestureRecognizer::addAllowedPointer(
    std::shared_ptr<PointerDownEvent> &event) {}

void GestureRecognizer::handleNonAllowedPointer(
    std::shared_ptr<PointerDownEvent> &event) {}

void GestureRecognizer::handleNonAllowedPointerPanZoom(
    std::shared_ptr<PointerPanZoomStartEvent> &event) {}

bool GestureRecognizer::isPointerAllowed(
    std::shared_ptr<PointerDownEvent> &event) {
    return (!supportedDevices.has_value() ||
            supportedDevices.value().count(event->getKind()) > 0) &&
           _allowedButtonsFilter(event->getButtons());
}

bool GestureRecognizer::isPointerPanZoomAllowed(
    std::shared_ptr<PointerPanZoomStartEvent> &event) {
    return (!supportedDevices.has_value() ||
            supportedDevices.value().count(event->getKind()) > 0);
}

PointerDeviceKind GestureRecognizer::getKindForPointer(int pointer) const {
    auto it = _pointerToKind.find(pointer);
    assert(it != _pointerToKind.end());
    return it->second;
}

void GestureRecognizer::invokeCallback(
    const std::string &name, std::function<void()> callback,
    std::function<std::string()> debugReport) {
    // TODO
    if (callback) {
        callback();
    }
}

OneSequenceGestureRecognizer::OneSequenceGestureRecognizer(
    std::optional<std::string> debugOwner,
    std::optional<std::set<PointerDeviceKind>> supportedDevices,
    std::optional<AllowedButtonsFilter> allowedButtonsFilter)
    : GestureRecognizer(debugOwner, supportedDevices, allowedButtonsFilter),
      _route([this](std::shared_ptr<PointerEvent> event) {
          this->handleEvent(event);
      }) {}

OneSequenceGestureRecognizer::~OneSequenceGestureRecognizer() {}

void OneSequenceGestureRecognizer::addAllowedPointer(
    std::shared_ptr<PointerDownEvent> &event) {
    startTrackingPointer(event->getPointer(), event->getTransform());
}

std::shared_ptr<GestureArenaTeam>
OneSequenceGestureRecognizer::getTeam() const {
    return _team;
}

void OneSequenceGestureRecognizer::setTeam(
    const std::shared_ptr<GestureArenaTeam> &team) {
    _team = team;
}

void OneSequenceGestureRecognizer::handleNonAllowedPointer(
    std::shared_ptr<PointerDownEvent> &event) {
    resolve(GestureDisposition::rejected);
}

void OneSequenceGestureRecognizer::acceptGesture(int pointer) {}

void OneSequenceGestureRecognizer::rejectGesture(int pointer) {}

void OneSequenceGestureRecognizer::dispose() {
    resolve(GestureDisposition::rejected);
    for (int pointer : _trackedPointers) {
        GestureBinding::getInstance().pointerRouter.removeRoute(pointer,
                                                                _route);
    }
    _trackedPointers.clear();
    assert(_entries.empty());
    GestureRecognizer::dispose();
}

void OneSequenceGestureRecognizer::resolve(
    const GestureDisposition &disposition) {
    std::vector<std::shared_ptr<GestureArenaEntry>> localEntries;
    for (const auto &entry : _entries) {
        localEntries.push_back(entry.second);
    }
    _entries.clear();
    for (auto &entry : localEntries) {
        entry->resolve(disposition);
    }
}

std::shared_ptr<GestureArenaEntry>
OneSequenceGestureRecognizer::_addPointerToArena(int pointer) {
    if (_team) {
        return _team->add(pointer, shared_from_this());
    } else {
        return GestureBinding::getInstance().gestureArena.add(pointer, this);
    }
}

void OneSequenceGestureRecognizer::resolvePointer(
    int pointer, GestureDisposition disposition) {
    auto it = _entries.find(pointer);
    if (it != _entries.end()) {
        GestureArenaEntry *entry = it->second.get();
        _entries.erase(it);
        if (entry != nullptr) {
            entry->resolve(disposition);
        }
    }
}

void OneSequenceGestureRecognizer::startTrackingPointer(
    int pointer, std::shared_ptr<Matrix4> transform) {
    // PointerRoute route([this](std::shared_ptr<PointerEvent> event) {
    // handleEvent(event); });
    GestureBinding::getInstance().pointerRouter.addRoute(pointer, _route,
                                                         transform);
    _trackedPointers.insert(pointer);
    _entries[pointer] = _addPointerToArena(pointer);
}

void OneSequenceGestureRecognizer::stopTrackingPointer(int pointer) {
    if (_trackedPointers.count(pointer) == 0) {
        return;
    }
    // PointerRoute route([this](std::shared_ptr<PointerEvent> event) {
    // handleEvent(event); });
    GestureBinding::getInstance().pointerRouter.removeRoute(pointer, _route);
    _trackedPointers.erase(pointer);
    if (_trackedPointers.empty()) {
        didStopTrackingLastPointer(pointer);
    }
}

void OneSequenceGestureRecognizer::stopTrackingIfPointerNoLongerDown(
    std::shared_ptr<PointerEvent> event) {
    if (!event) {
        return;
    }
    if (event->getType() == PointerEventType::kPointerUp ||
        event->getType() == PointerEventType::kTransPointerUp ||
        event->getType() == PointerEventType::kPointerCancel ||
        event->getType() == PointerEventType::kTransPointerCancel ||
        event->getType() == PointerEventType::kPointerPanZoomEnd ||
        event->getType() == PointerEventType::kTransPointerPanZoomEnd) {
        stopTrackingPointer(event->getPointer());
    }
}

PrimaryPointerGestureRecognizer::PrimaryPointerGestureRecognizer(
    std::optional<Duration> deadline,
    std::optional<double> preAcceptSlopTolerance,
    std::optional<double> postAcceptSlopTolerance,
    std::optional<std::string> debugOwner,
    std::optional<std::set<PointerDeviceKind>> supportedDevices,
    std::optional<AllowedButtonsFilter> allowedButtonsFilter)
    : OneSequenceGestureRecognizer(debugOwner, supportedDevices,
                                   allowedButtonsFilter),
      deadline(deadline), preAcceptSlopTolerance(preAcceptSlopTolerance),
      postAcceptSlopTolerance(postAcceptSlopTolerance) {}

PrimaryPointerGestureRecognizer::~PrimaryPointerGestureRecognizer() {}

void PrimaryPointerGestureRecognizer::acceptGesture(int pointer) {
    if (_primaryPointer.has_value() && pointer == _primaryPointer.value()) {
        _stopTimer();
        _gestureAccepted = true;
    } else {
        std::cerr << "Warning: _primaryPointer is not set." << std::endl;
    }
}

void PrimaryPointerGestureRecognizer::rejectGesture(int pointer) {
    if (_primaryPointer.has_value() && pointer == _primaryPointer.value() &&
        _state == GestureRecognizerState::possible) {
        _stopTimer();
        _state = GestureRecognizerState::defunct;
    } else {
        std::cerr << "Warning: _primaryPointer is not set." << std::endl;
    }
}

void PrimaryPointerGestureRecognizer::addAllowedPointer(
    std::shared_ptr<PointerDownEvent> &event) {
    OneSequenceGestureRecognizer::addAllowedPointer(event);
    if (_state == GestureRecognizerState::ready) {
        _state = GestureRecognizerState::possible;
        _primaryPointer = event->getPointer();
        _initialPosition =
            OffsetPair(event->getLocalPosition(), event->getPosition());
        if (deadline.has_value()) {
            _timer = std::make_shared<Timer>();
            // MicrotaskQueue::instance().scheduleTimerMicrotask(
            //     [this, event]() { this->didExceedDeadlineWithEvent(event);
            //     });
            // std::thread([this, event] {
            //     std::this_thread::sleep_for(std::chrono::milliseconds(
            //         deadline.value().inMilliseconds()));
            //     this->didExceedDeadlineWithEvent(event);
            // }).detach();
        }
    }
}

void PrimaryPointerGestureRecognizer::handleEvent(
    std::shared_ptr<PointerEvent> event) {
    if (!event) {
        return;
    }
    assert(_state != GestureRecognizerState::ready);
    assert(_primaryPointer.has_value());
    if (_state == GestureRecognizerState::possible &&
        event->getPointer() == _primaryPointer.value()) {
        bool isPreAcceptSlopPastTolerance =
            !_gestureAccepted && preAcceptSlopTolerance.has_value() &&
            _getGlobalDistance(event) > preAcceptSlopTolerance.value();
        bool isPostAcceptSlopPastTolerance =
            _gestureAccepted && postAcceptSlopTolerance.has_value() &&
            _getGlobalDistance(event) > postAcceptSlopTolerance.value();
        if ((event->getType() == PointerEventType::kPointerMove ||
             event->getType() == PointerEventType::kTransPointerMove) &&
            (isPreAcceptSlopPastTolerance || isPostAcceptSlopPastTolerance)) {
            resolve(GestureDisposition::rejected);
            stopTrackingPointer(_primaryPointer.value());
        } else {
            handlePrimaryPointer(event);
        }
    }
    stopTrackingIfPointerNoLongerDown(event);
}

void PrimaryPointerGestureRecognizer::handleNonAllowedPointer(
    std::shared_ptr<PointerDownEvent> &event) {
    if (!_gestureAccepted) {
        OneSequenceGestureRecognizer::handleNonAllowedPointer(event);
    }
}

void PrimaryPointerGestureRecognizer::didExceedDeadline() {
    assert(!deadline.has_value());
}

void PrimaryPointerGestureRecognizer::didExceedDeadlineWithEvent(
    std::shared_ptr<PointerEvent> event) {
    didExceedDeadline();
}

void PrimaryPointerGestureRecognizer::didStopTrackingLastPointer(int pointer) {
    assert(_state != GestureRecognizerState::ready);
    _stopTimer();
    _state = GestureRecognizerState::ready;
    _initialPosition = std::nullopt;
    _gestureAccepted = false;
}

void PrimaryPointerGestureRecognizer::dispose() {
    _stopTimer();
    OneSequenceGestureRecognizer::dispose();
}

double PrimaryPointerGestureRecognizer::_getGlobalDistance(
    std::shared_ptr<PointerEvent> &event) {
    if (!_initialPosition.has_value()) {
        std::cerr << "Warning: _initialPosition is not set." << std::endl;
        return 0.0;
    }
    Offset offset = event->getPosition() - _initialPosition.value().global;
    return offset.distance();
}

void PrimaryPointerGestureRecognizer::_stopTimer() {
    if (_timer) {
        _timer->stop();
        _timer = nullptr;
    }
}

OffsetPair
OffsetPair::fromEventPosition(const std::shared_ptr<PointerEvent> &event) {
    return OffsetPair(event->getLocalPosition(), event->getPosition());
}

OffsetPair
OffsetPair::fromEventDelta(const std::shared_ptr<PointerEvent> &event) {
    return OffsetPair(event->getLocalDelta(), event->getDelta());
}

OffsetPair OffsetPair::operator+(const OffsetPair &other) const {
    return OffsetPair(local + other.local, global + other.global);
}

OffsetPair OffsetPair::operator-(const OffsetPair &other) const {
    return OffsetPair(local - other.local, global - other.global);
}

} // namespace keels
