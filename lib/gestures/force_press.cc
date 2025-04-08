#include "force_press.h"
#include <cmath>
#include <cassert>

namespace keels {

ForcePressGestureRecognizer::ForcePressGestureRecognizer(
    double startPressure,
    double peakPressure,
    const GestureForceInterpolation& interpolation,
    const std::optional<std::string>& debugOwner
) : OneSequenceGestureRecognizer(debugOwner),
    startPressure(startPressure),
    peakPressure(peakPressure),
    interpolation(interpolation) {
    assert(peakPressure > startPressure);
}

void ForcePressGestureRecognizer::addAllowedPointer(
    std::shared_ptr<PointerDownEvent> &event) {
    if (event->getPressureMax() <= 1.0) {
        resolve(GestureDisposition::rejected);
    } else {
        OneSequenceGestureRecognizer::addAllowedPointer(event);
        if (state == ForceState::Ready) {
            state = ForceState::Possible;
            lastPosition = event->getPosition();
        }
    }
}

// TODO: change parameter const std::shared_ptr<PointerEvent>&, for now 
// OneSequenceGestureRecognizer::handleEvent is not changed yet.
void ForcePressGestureRecognizer::handleEvent(std::shared_ptr<PointerEvent> event) {
    assert(state != ForceState::Ready);

    if (event->getType() == PointerEventType::kPointerMove || event->getType() == PointerEventType::kPointerDown) {
        const double pressure = interpolation(event->getPressureMin(), event->getPressureMax(), event->getPressure());
        assert((pressure >= 0.0 && pressure <= 1.0) || std::isnan(pressure));

        lastPosition = event->getPosition();
        lastPressure = pressure;

        if (state == ForceState::Possible) {
            if (pressure > startPressure) {
                state = ForceState::Started;
                resolve(GestureDisposition::accepted);
            } else if (event->getDelta().distanceSquared() > computeHitSlop(event->getKind(), DeviceGestureSettings(kTouchSlop))) {   // use kTouchSlop to initialize gesture_settings
                resolve(GestureDisposition::rejected);
            }
        }

        if (pressure > startPressure && state == ForceState::Accepted) {
            state = ForceState::Started;
            if (onStart) {
                onStart(ForcePressDetails(lastPosition, lastPosition, pressure));
            }
        }

        if (onPeak && pressure > peakPressure && state == ForceState::Started) {
            state = ForceState::Peaked;
            onPeak(ForcePressDetails(event->getPosition(), event->getLocalPosition(), pressure));
        }

        if (onUpdate && !std::isnan(pressure)) {
            if (state == ForceState::Started || state == ForceState::Peaked) {
                onUpdate(ForcePressDetails(event->getPosition(), event->getLocalPosition(), pressure));
            }
        }
    }

    stopTrackingIfPointerNoLongerDown(event);
}

void ForcePressGestureRecognizer::acceptGesture(int pointer) {
    if (state == ForceState::Possible) {
        state = ForceState::Accepted;
    }

    if (onStart && state == ForceState::Started) {
        onStart(ForcePressDetails(lastPosition, lastPosition, lastPressure));
    }
}

void ForcePressGestureRecognizer::rejectGesture(int pointer) {
    stopTrackingPointer(pointer);
    didStopTrackingLastPointer(pointer);
}

void ForcePressGestureRecognizer::didStopTrackingLastPointer(int pointer) {
    const bool wasAccepted = (state == ForceState::Started || state == ForceState::Peaked);
    if (state == ForceState::Possible) {
        resolve(GestureDisposition::rejected);
        return;
    }

    if (wasAccepted && onEnd) {
        onEnd(ForcePressDetails(lastPosition, lastPosition, 0.0));
    }
    state = ForceState::Ready;
}

double ForcePressGestureRecognizer::inverseLerp(double min, double max, double t) {
    assert(min <= max);
    double value = (t - min) / (max - min);
    if (!std::isnan(value)) {
        value = std::clamp(value, 0.0, 1.0);
    }
    return value;
}

}   // namespace keels