#include "recognizer.h"
#include <iostream>

namespace flutter {

GestureRecognizer::GestureRecognizer(
    std::optional<std::string> debugOwner,
    std::optional<std::set<PointerDeviceKind>> supportedDevices,
    std::optional<AllowedButtonsFilter> allowedButtonsFilter
) : debugOwner(debugOwner), supportedDevices(supportedDevices) {
    if (allowedButtonsFilter.has_value()) {
        this->allowedButtonsFilter = allowedButtonsFilter.value();
    } else {
        this->allowedButtonsFilter = nullptr; // Or set a default filter
    }
}

GestureRecognizer::~GestureRecognizer() {}

void GestureRecognizer::addPointerPanZoom(const PointerPanZoomStartEvent& event) {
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
    // Release resources
}

std::string GestureRecognizer::debugDescription() const {
    return "GestureRecognizer";
}

void GestureRecognizer::addAllowedPointerPanZoom(const PointerPanZoomStartEvent& event) {
    // Handle allowed pointer event
}

void GestureRecognizer::addAllowedPointer(const PointerDownEvent& event) {
    // Handle allowed pointer event
}

void GestureRecognizer::handleNonAllowedPointer(const PointerDownEvent& event) {
    // Handle non-allowed pointer event
}

void GestureRecognizer::handleNonAllowedPointerPanZoom(const PointerPanZoomStartEvent& event) {
    // Handle non-allowed pointer event
}

bool GestureRecognizer::isPointerAllowed(const PointerDownEvent& event) {
    if (allowedButtonsFilter) {
        return allowedButtonsFilter(event.buttons);
    }
    return true;
}

bool GestureRecognizer::isPointerPanZoomAllowed(const PointerPanZoomStartEvent& event) {
    if (allowedButtonsFilter) {
        return allowedButtonsFilter(event.buttons);
    }
    return true;
}

PointerDeviceKind GestureRecognizer::getKindForPointer(int pointer) const {
    auto it = pointerToKind.find(pointer);
    if (it != pointerToKind.end()) {
        return it->second;
    }
    return PointerDeviceKind::Unknown;
}

template <typename T>
std::optional<T> GestureRecognizer::invokeCallback(const std::string& name, std::function<T()> callback, std::function<std::string()> debugReport) {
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

void OneSequenceGestureRecognizer::acceptGesture(int pointer) {
    auto it = entries.find(pointer);
    if (it != entries.end()) {
        it->second.accept();
    }
}

void OneSequenceGestureRecognizer::rejectGesture(int pointer) {
    auto it = entries.find(pointer);
    if (it != entries.end()) {
        it->second.reject();
    }
}

void OneSequenceGestureRecognizer::didStopTrackingLastPointer(int pointer) {
    trackedPointers.erase(pointer);
}

void OneSequenceGestureRecognizer::resolve(GestureDisposition disposition) {
    for (auto& entry : entries) {
        if (disposition == GestureDisposition::accepted) {
            entry.second.accept();
        } else {
            entry.second.reject();
        }
    }
}

void OneSequenceGestureRecognizer::resolvePointer(int pointer, GestureDisposition disposition) {
    auto it = entries.find(pointer);
    if (it != entries.end()) {
        if (disposition == GestureDisposition::accepted) {
            it->second.accept();
        } else {
            it->second.reject();
        }
    }
}

void OneSequenceGestureRecognizer::startTrackingPointer(int pointer, Matrix4 transform) {
}

void OneSequenceGestureRecognizer::stopTrackingPointer(int pointer) {
    trackedPointers.erase(pointer);
    entries.erase(pointer);
}

void OneSequenceGestureRecognizer::stopTrackingIfPointerNoLongerDown(const PointerEvent& event) {
    if (event.getType() == PointerEventType::kPointerUp || event.getType() == PointerEventType::kPointerCancel ||
        event.getType() == PointerEventType::kPointerPanZoomEnd) {
        stopTrackingPointer(event.pointer);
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

void PrimaryPointerGestureRecognizer::handlePrimaryPointer(const PointerEvent& event) {
    // Handle primary pointer event
}

void PrimaryPointerGestureRecognizer::didExceedDeadline() {
    // Handle timeout
}

void PrimaryPointerGestureRecognizer::didExceedDeadlineWithEvent(const PointerEvent& event) {
    // Handle timeout with event
}

void PrimaryPointerGestureRecognizer::handleEvent(const PointerEvent& event) {
    if (event.getType() == PointerEventType::kPointerDown) {
        if (!primaryPointer.has_value()) {
            primaryPointer = event.pointer;
            initialPosition = OffsetPair::fromEventPosition(event);
            if (deadline.has_value()) {
                timer = std::make_unique<Timer>();
                timer->start(std::chrono::milliseconds(deadline.value().inMilliseconds()), [&]() {
                    didExceedDeadlineWithEvent(event);
                });
            }
        }
    } else if (event.getType() == PointerEventType::kPointerMove) {
        if (primaryPointer == event.pointer) {
            handlePrimaryPointer(event);
        }
    } else if (event.getType() == PointerEventType::kPointerUp || event.getType() == PointerEventType::kPointerCancel) {
        if (primaryPointer == event.pointer) {
            stopTimer();
            primaryPointer = std::nullopt;
            initialPosition = std::nullopt;
        }
    }
}

void PrimaryPointerGestureRecognizer::stopTimer() {
    if (timer) {
        timer->stop();
        timer = nullptr;
    }
}

OffsetPair OffsetPair::fromEventPosition(const PointerEvent& event) {
    return OffsetPair(event.localPosition, event.position);
}

OffsetPair OffsetPair::fromEventDelta(const PointerEvent& event) {
    return OffsetPair(event.localDelta, event.delta);
}

OffsetPair OffsetPair::operator+(const OffsetPair& other) const {
    return OffsetPair(local + other.local, global + other.global);
}

OffsetPair OffsetPair::operator-(const OffsetPair& other) const {
    return OffsetPair(local - other.local, global - other.global);
}

} // namespace flutter