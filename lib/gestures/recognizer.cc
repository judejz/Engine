#include "recognizer.h"
#include "gesture_binding.h"
#include <iostream>

namespace keels {

const OffsetPair OffsetPair::zero = OffsetPair(Offset::zero, Offset::zero);

GestureRecognizer::GestureRecognizer(
    std::optional<std::string> debugOwner,
    std::optional<std::set<PointerDeviceKind>> supportedDevices,
    std::optional<AllowedButtonsFilter> allowedButtonsFilter
) : debugOwner(debugOwner), supportedDevices(supportedDevices), _allowedButtonsFilter(allowedButtonsFilter.value_or(nullptr)) {
    if (kFlutterMemoryAllocationsEnabled) {
        // TODO
    }
}

GestureRecognizer::~GestureRecognizer() {}

bool GestureRecognizer::_defaultButtonAcceptBehavior(int buttons) { 
    return true; 
}

void GestureRecognizer::addPointerPanZoom(const PointerPanZoomStartEvent& event) {
    _pointerToKind[event.getPointer()] = event.getKind();
    if (isPointerPanZoomAllowed(event)) {
        addAllowedPointerPanZoom(event);
    } else {
        handleNonAllowedPointerPanZoom(event);
    }
}

void GestureRecognizer::addPointer(const PointerDownEvent& event) {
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

void GestureRecognizer::addAllowedPointerPanZoom(const PointerPanZoomStartEvent& event) {}

void GestureRecognizer::addAllowedPointer(const PointerDownEvent& event) {}

void GestureRecognizer::handleNonAllowedPointer(const PointerDownEvent& event) {}

void GestureRecognizer::handleNonAllowedPointerPanZoom(const PointerPanZoomStartEvent& event) {}

bool GestureRecognizer::isPointerAllowed(const PointerDownEvent& event) {
    return (!supportedDevices.has_value() || supportedDevices.value().count(event.getKind()) > 0) && 
        _allowedButtonsFilter(event.getButtons());
}

bool GestureRecognizer::isPointerPanZoomAllowed(const PointerPanZoomStartEvent& event) {
    return (!supportedDevices.has_value() || supportedDevices.value().count(event.getKind()) > 0);
}

PointerDeviceKind GestureRecognizer::getKindForPointer(int pointer) const {
    auto it = _pointerToKind.find(pointer);
    assert(it != _pointerToKind.end());
    return it->second;
}

void GestureRecognizer::invokeCallback(
    const std::string& name,
    std::function<void()> callback,
    std::function<std::string()> debugReport) {
  // TODO
  if (callback) {
    callback();
  }
}

OneSequenceGestureRecognizer::OneSequenceGestureRecognizer(
    std::optional<std::string> debugOwner,
    std::optional<std::set<PointerDeviceKind>> supportedDevices,
    std::optional<AllowedButtonsFilter> allowedButtonsFilter
) : GestureRecognizer(debugOwner, supportedDevices, allowedButtonsFilter) {}

OneSequenceGestureRecognizer::~OneSequenceGestureRecognizer() {}

void OneSequenceGestureRecognizer::addAllowedPointer(const PointerDownEvent& event) {
    startTrackingPointer(event.getPointer(), event.getTransform());
}

void OneSequenceGestureRecognizer::handleNonAllowedPointer(const PointerDownEvent& event) {
    resolve(GestureDisposition::rejected);
}

void OneSequenceGestureRecognizer::handleEvent(std::shared_ptr<PointerEvent> event) {} 

void OneSequenceGestureRecognizer::acceptGesture(int pointer) {}

void OneSequenceGestureRecognizer::rejectGesture(int pointer) {}

void OneSequenceGestureRecognizer::didStopTrackingLastPointer(int pointer) {}

void OneSequenceGestureRecognizer::dispose() {
    resolve(GestureDisposition::rejected);
    PointerRoute route = {0, [this](std::shared_ptr<PointerEvent> event) {
        handleEvent(event);
    }};
    for (int pointer : _trackedPointers) {
        GestureBinding::getInstance()->pointerRouter.removeRoute(pointer, route);
    }
    _trackedPointers.clear();
    assert(_entries.empty());
    GestureRecognizer::dispose();
}

void OneSequenceGestureRecognizer::resolve(const GestureDisposition& disposition) {
    for (auto& entry : _entries) {
        entry.second.resolve(disposition);
    }
    _entries.clear();
}

std::shared_ptr<GestureArenaEntry> OneSequenceGestureRecognizer::_addPointerToArena(int pointer) {
    if (_team.has_value()) {
        return _team.value().add(pointer, std::make_shared<OneSequenceGestureRecognizer>(*this));
    } else {
        return GestureBinding::getInstance()->gestureArena.add(pointer, this);
    }
}

void OneSequenceGestureRecognizer::resolvePointer(int pointer, GestureDisposition disposition) {
    auto it = _entries.find(pointer);
    std::cout << "_entries.size(): " << _entries.size() << std::endl;
    if (it != _entries.end()) {
        auto entry = it->second;
        _entries.erase(it->first);
        entry.resolve(disposition);
    }
}

void OneSequenceGestureRecognizer::startTrackingPointer(int pointer, std::shared_ptr<Matrix4> transform) {
    PointerRoute route = {0, [this](std::shared_ptr<PointerEvent> event) {
        handleEvent(event);
    }};
    GestureBinding::getInstance()->pointerRouter.addRoute(pointer, route, transform);
    _trackedPointers.insert(pointer);
    _entries[pointer] = *_addPointerToArena(pointer);
}

void OneSequenceGestureRecognizer::stopTrackingPointer(int pointer) {
    if (_trackedPointers.count(pointer) == 0) {
        return;
    }
    PointerRoute route = {0, [this](std::shared_ptr<PointerEvent> event) {
        handleEvent(event);
    }};
    GestureBinding::getInstance()->pointerRouter.removeRoute(pointer, route);
    _trackedPointers.erase(pointer);
    if ( _trackedPointers.empty()) {
        didStopTrackingLastPointer(pointer);
    }
}

void OneSequenceGestureRecognizer::stopTrackingIfPointerNoLongerDown(std::shared_ptr<PointerEvent> event) {
    if (!event) {
        return;
    }
    if (event->getType() == PointerEventType::kPointerUp || event->getType() == PointerEventType::kPointerCancel ||
        event->getType() == PointerEventType::kPointerPanZoomEnd) {
        stopTrackingPointer(event->getPointer());
    }
}

PrimaryPointerGestureRecognizer::PrimaryPointerGestureRecognizer(
    std::optional<Duration> deadline,
    std::optional<double> preAcceptSlopTolerance,
    std::optional<double> postAcceptSlopTolerance,
    std::optional<std::string> debugOwner,
    std::optional<std::set<PointerDeviceKind>> supportedDevices,
    std::optional<AllowedButtonsFilter> allowedButtonsFilter
) : OneSequenceGestureRecognizer(debugOwner, supportedDevices, allowedButtonsFilter),
    deadline(deadline),
    preAcceptSlopTolerance(preAcceptSlopTolerance),
    postAcceptSlopTolerance(postAcceptSlopTolerance) {}

PrimaryPointerGestureRecognizer::~PrimaryPointerGestureRecognizer() {}

void PrimaryPointerGestureRecognizer::acceptGesture(int pointer) {
    if (primaryPointer.has_value() && pointer == primaryPointer.value()) {
        _stopTimer();
        _gestureAccepted = true;
    } else {
        std::cerr << "Warning: primaryPointer is not set." << std::endl;
    }
}

void PrimaryPointerGestureRecognizer::rejectGesture(int pointer) {
    if (primaryPointer.has_value() && pointer == primaryPointer.value() && state == GestureRecognizerState::possible) {
        _stopTimer();
        state = GestureRecognizerState::defunct;
    } else {
        std::cerr << "Warning: primaryPointer is not set." << std::endl;
    }
}

void PrimaryPointerGestureRecognizer::addAllowedPointer(const PointerDownEvent& event) {
    OneSequenceGestureRecognizer::addAllowedPointer(event);
    if (state == GestureRecognizerState::ready) {
        state = GestureRecognizerState::possible;
        primaryPointer  = event.getPointer();
        initialPosition = OffsetPair(event.getLocalPosition(), event.getPosition());
        if (deadline.has_value()) {
            // TODO
            _timer = std::make_unique<Timer>();
        }
    }
}

void PrimaryPointerGestureRecognizer::handleEvent(std::shared_ptr<PointerEvent> event) {
    if (!event) {
        return;
    }
    assert(state != GestureRecognizerState::ready);
    assert(primaryPointer.has_value());
    if (state == GestureRecognizerState::possible && event->getPointer() == primaryPointer.value()) {
        bool isPreAcceptSlopPastTolerance = !_gestureAccepted && 
                                            preAcceptSlopTolerance.has_value() && 
                                            _getGlobalDistance(*event) > preAcceptSlopTolerance.value();
        bool isPostAcceptSlopPastTolerance = _gestureAccepted &&
                                             postAcceptSlopTolerance.has_value() &&
                                             _getGlobalDistance(*event) > postAcceptSlopTolerance.value();
        if (event->getType() == PointerEventType::kPointerMove && (isPreAcceptSlopPastTolerance || isPostAcceptSlopPastTolerance)) {
            resolve(GestureDisposition::rejected);
            stopTrackingPointer(primaryPointer.value());
        } else {
            handlePrimaryPointer(event);
        }
    }
    stopTrackingIfPointerNoLongerDown(event);
}

void PrimaryPointerGestureRecognizer::handleNonAllowedPointer(const PointerDownEvent& event) {
    if (!_gestureAccepted) {
        OneSequenceGestureRecognizer::handleNonAllowedPointer(event);
    }
}

void PrimaryPointerGestureRecognizer::didExceedDeadline() {
    assert(!deadline.has_value());
}

void PrimaryPointerGestureRecognizer::didExceedDeadlineWithEvent(std::shared_ptr<PointerEvent> event) {
    didExceedDeadline();
}

void PrimaryPointerGestureRecognizer::didStopTrackingLastPointer(int pointer) {
    assert(state == GestureRecognizerState::ready);
    _stopTimer();
    state = GestureRecognizerState::ready;
    initialPosition = std::nullopt;
    _gestureAccepted = false;
}

void PrimaryPointerGestureRecognizer::dispose() {
    _stopTimer();
    OneSequenceGestureRecognizer::dispose();
}

double PrimaryPointerGestureRecognizer::_getGlobalDistance(const PointerEvent& event) {
    if (!initialPosition.has_value()) {
        std::cerr << "Warning: initialPosition is not set." << std::endl;
        return 0.0;
    }
    Offset offset = event.getPosition() - initialPosition.value().global;
    return offset.distance();
}

void PrimaryPointerGestureRecognizer::_stopTimer() {
    if (_timer) {
        _timer->stop();
        _timer = nullptr;
    }
}

OffsetPair OffsetPair::fromEventPosition(const std::shared_ptr<PointerEvent>& event) {
    return OffsetPair(event->getLocalPosition(), event->getPosition());
}

OffsetPair OffsetPair::fromEventDelta(const std::shared_ptr<PointerEvent>& event) {
    return OffsetPair(event->getLocalDelta(), event->getDelta());
}

OffsetPair OffsetPair::operator+(const OffsetPair& other) const {
    return OffsetPair(local + other.local, global + other.global);
}

OffsetPair OffsetPair::operator-(const OffsetPair& other) const {
    return OffsetPair(local - other.local, global - other.global);
}

} // namespace keels
