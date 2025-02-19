#include "recognizer.h"
#include <iostream>

namespace keels {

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

template <typename T>
std::optional<T> GestureRecognizer::invokeCallback(const std::string& name, std::function<T()> callback, std::function<std::string()> debugReport) {
    // TODO
    if (callback) {
        return callback();
    }
    return std::nullopt;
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

void OneSequenceGestureRecognizer::acceptGesture(int pointer) {}

void OneSequenceGestureRecognizer::rejectGesture(int pointer) {}

void OneSequenceGestureRecognizer::didStopTrackingLastPointer(int pointer) {}

void OneSequenceGestureRecognizer::dispose() {
    // resolve(GestureDisposition::rejected);
    // for (int pointer : _trackedPointers) {
    //     GestureBinding::instance().pointerRouter.removeRoute(pointer, handleEvent);
    // }
    // _trackedPointers.clear();
    // assert(_entries.empty());
    // BaseClass::dispose();
}

void OneSequenceGestureRecognizer::resolve(GestureDisposition disposition) {
    for (auto& entry : _entries) {
        if (disposition == GestureDisposition::accepted) {
            entry.second.accept();
        } else {
            entry.second.reject();
        }
    }
}

void OneSequenceGestureRecognizer::resolvePointer(int pointer, GestureDisposition disposition) {
    auto it = _entries.find(pointer);
    if (it != _entries.end()) {
        if (disposition == GestureDisposition::accepted) {
            it->second.accept();
        } else {
            it->second.reject();
        }
    }
}

void OneSequenceGestureRecognizer::startTrackingPointer(int pointer, std::shared_ptr<Matrix4> transform) {
}

void OneSequenceGestureRecognizer::stopTrackingPointer(int pointer) {
    _trackedPointers.erase(pointer);
    _entries.erase(pointer);
}

void OneSequenceGestureRecognizer::stopTrackingIfPointerNoLongerDown(std::shared_ptr<PointerEvent> event) {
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
        OneSequenceGestureRecognizer::acceptGesture(pointer);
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
            // [TODO]
        }
    }
}

void PrimaryPointerGestureRecognizer::handleEvent(std::shared_ptr<PointerEvent> event) {
    if (event->getType() == PointerEventType::kPointerDown) {
        if (!primaryPointer.has_value()) {
            primaryPointer = event->getPointer();
            initialPosition = OffsetPair::fromEventPosition(event);
            if (deadline.has_value()) {
            }
        }
    } else if (event->getType() == PointerEventType::kPointerMove) {
        if (primaryPointer.has_value() && primaryPointer.value() == event->getPointer()) {
            handlePrimaryPointer(event);
        }
    } else if (event->getType() == PointerEventType::kPointerUp || event->getType() == PointerEventType::kPointerCancel) {
        if (primaryPointer.has_value() && primaryPointer.value() == event->getPointer()) {
            _stopTimer();
            primaryPointer = std::nullopt;
            initialPosition = std::nullopt;
        }
    }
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
    OneSequenceGestureRecognizer::didStopTrackingLastPointer(pointer);
    state = GestureRecognizerState::ready;
    initialPosition = std::nullopt;
    _gestureAccepted = false;
}

void PrimaryPointerGestureRecognizer::dispose() {
    OneSequenceGestureRecognizer::dispose();
    _stopTimer();
}

double PrimaryPointerGestureRecognizer::_getGlobalDistance(std::shared_ptr<PointerEvent> event) {
    if (!initialPosition.has_value()) {
        std::cerr << "Warning: initialPosition is not set." << std::endl;
        return 0.0;
    }
    Offset offset = event->getPosition() - initialPosition.value().global;
    return offset.distance();
}

void PrimaryPointerGestureRecognizer::_stopTimer() {
    if (_timer) {
        _timer->stop();
        _timer = nullptr;
    }
}

OffsetPair OffsetPair::fromEventPosition(std::shared_ptr<PointerEvent> event) {
    return OffsetPair(event->getLocalPosition(), event->getPosition());
}

OffsetPair OffsetPair::fromEventDelta(std::shared_ptr<PointerEvent> event) {
    return OffsetPair(event->getLocalDelta(), event->getDelta());
}

OffsetPair OffsetPair::operator+(const OffsetPair& other) const {
    return OffsetPair(local + other.local, global + other.global);
}

OffsetPair OffsetPair::operator-(const OffsetPair& other) const {
    return OffsetPair(local - other.local, global - other.global);
}

} // namespace keels
