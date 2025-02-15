#include "events.h"

namespace keels {
int nthMouseButton(int number) {
    return (kPrimaryMouseButton << (number - 1)) & kMaxUnsignedSMI;
}

int nthStylusButton(int number) {
    return (kPrimaryStylusButton << (number - 1)) & kMaxUnsignedSMI;
}

int smallestButton(int buttons) {
    return buttons & (-buttons);
}

bool isSingleButton(int buttons) {
    return buttons != 0 && (smallestButton(buttons) == buttons);
}

double computeHitSlop(PointerDeviceKind kind,
                      std::optional<DeviceGestureSettings> settings) {
    switch (kind) {
        case PointerDeviceKind::Mouse: {
            return kPrecisePointerHitSlop;
        }
        case PointerDeviceKind::Stylus:
        case PointerDeviceKind::InvertedStylus:
        case PointerDeviceKind::Unknown:
        case PointerDeviceKind::Touch:
        case PointerDeviceKind::Trackpad: {
            if (settings.has_value() && settings->GetTouchSlop().has_value()) {
                return settings->GetTouchSlop().value();
            } else {
                return kTouchSlop;
            }
        }
    }
  return 0.0;
}

double computePanSlop(PointerDeviceKind kind,
                      std::optional<DeviceGestureSettings> settings) {
    switch (kind) {
        case PointerDeviceKind::Mouse: {
            return kPrecisePointerPanSlop;
        }
        case PointerDeviceKind::Stylus:
        case PointerDeviceKind::InvertedStylus:
        case PointerDeviceKind::Unknown:
        case PointerDeviceKind::Touch:
        case PointerDeviceKind::Trackpad: {
            if (settings.has_value() && settings->GetPanSlop().has_value()) {
                return settings->GetPanSlop().value();
            } else {
                return kPanSlop;
            }
        }
    }
    return 0.0;
}

double computeScaleSlop(PointerDeviceKind kind) {
    switch (kind) {
        case PointerDeviceKind::Mouse: {
            return kPrecisePointerScaleSlop;
        }
        case PointerDeviceKind::Stylus:
        case PointerDeviceKind::InvertedStylus:
        case PointerDeviceKind::Unknown:
        case PointerDeviceKind::Touch:
        case PointerDeviceKind::Trackpad: {
            return kScaleSlop;
        }
    }
    return 0.0;
}

Offset PointerEvent::getLocalPosition() const {
    if(!isTransformed || transform == nullptr) {
        return position;
    }
    assert(transform != nullptr);
    return transformPosition(transform.get(), position);
}

Offset PointerEvent::getLocalDelta() const {
    if (!isTransformed || transform == nullptr) {
        return delta;
    }
    assert(transform != nullptr);
    return transformDeltaViaPositions(transform.get(), getLocalPosition(),
                                      position, delta);
}

Offset PointerEvent::transformPosition(const Matrix4* transform, const Offset& position) {
    if (!transform) {
        return position;
    }
    Vector3 position3 = {position.dx(), position.dy(), 0.0};
    Vector3 transformed3 = transform->perspectiveTransform(position3);
    return {transformed3.x, transformed3.y};
}

Offset PointerEvent::transformDeltaViaPositions(
    const Matrix4* transform,
    const Offset& transformedEndPosition,
    const Offset& untransformedEndPosition,
    const Offset& untransformedDelta) {
    if (!transform) {
        return untransformedDelta;
    }
    Offset tramsformedEP = Offset::zero;
    if (transformedEndPosition == Offset::zero){
        tramsformedEP = transformPosition(transform, untransformedEndPosition);
    }else{
        tramsformedEP = transformedEndPosition;
    }
    Offset transformedStartPosition = transformPosition(
        transform, untransformedEndPosition - untransformedDelta);
    return tramsformedEP - transformedStartPosition;
}

Matrix4 PointerEvent::removePerspectiveTransform(const Matrix4* transform) {
    std::array<double, 4> vec = {0, 0, 1, 0};
    Matrix4 result = transform->clone();
    result.setColumn(2, vec);
    result.setRow(2, vec);
    return result;
}

PointerEventType PointerEvent::getType() const {
    return PointerEventType::kPointerEvent;
}

double PointerEvent::getDistanceMin() const {
    return 0.0;
}

int PointerEvent::getViewId() const {
    if (isTransformed) {
        assert(original != nullptr);
        return original->viewId;
    }
    return viewId;
}

int PointerEvent::getEmbedderId() const {
    if (isTransformed) {
        assert(original != nullptr);
        return original->embedderId;
    }
    return embedderId;
}

Duration PointerEvent::getTimeStamp() const {
    if (isTransformed) {
        assert(original != nullptr);
        return original->timeStamp;
    }
    return timeStamp;
}

int PointerEvent::getPointer() const {
    if (isTransformed) {
        assert(original != nullptr);
        return original->pointer;
    }
    return pointer;
}

PointerDeviceKind PointerEvent::getKind() const {
    if (isTransformed) {
        assert(original != nullptr);
        return original->kind;
    }
    return kind;
}

int PointerEvent::getDevice() const {
    if (isTransformed) {
        assert(original != nullptr);
        return original->device;
    }
    return device;
}

Offset PointerEvent::getPosition() const {
    if (isTransformed) {
        assert(original != nullptr);
        return original->position;
    }
    return position;
}

Offset PointerEvent::getDelta() const {
    if (isTransformed) {
        assert(original != nullptr);
        return original->delta;
    }
    return delta;
}

int PointerEvent::getButtons() const {
    if (isTransformed) {
        assert(original != nullptr);
        return original->buttons;
    }
    return buttons;
}

bool PointerEvent::isDown() const {
    if (isTransformed) {
        assert(original != nullptr);
        return original->down;
    }
    return down;
}

bool PointerEvent::isObscured() const {
    if (isTransformed) {
        assert(original != nullptr);
        return original->obscured;
    }
    return obscured;
}

double PointerEvent::getPressure() const {
    if (isTransformed) {
        assert(original != nullptr);
        return original->pressure;
    }
    return pressure;
}

double PointerEvent::getPressureMin() const {
    if (isTransformed) {
        assert(original != nullptr);
        return original->pressureMin;
    }
    return pressureMin;
}

double PointerEvent::getPressureMax() const {
    if (isTransformed) {
        assert(original != nullptr);
        return original->pressureMax;
    }
    return pressureMax;
}

double PointerEvent::getDistance() const {
    if (isTransformed) {
        assert(original != nullptr);
        return original->distance;
    }
    return distance;
}

double PointerEvent::getDistanceMax() const {
    if (isTransformed) {
        assert(original != nullptr);
        return original->distanceMax;
    }
    return distanceMax;
}

double PointerEvent::getSize() const {
    if (isTransformed) {
        assert(original != nullptr);
        return original->size;
    }
    return size;
}

double PointerEvent::getRadiusMajor() const {
    if (isTransformed) {
        assert(original != nullptr);
        return original->radiusMajor;
    }
    return radiusMajor;
}

double PointerEvent::getRadiusMinor() const {
    if (isTransformed) {
        assert(original != nullptr);
        return original->radiusMinor;
    }
    return radiusMinor;
}

double PointerEvent::getRadiusMin() const {
    if (isTransformed) {
        assert(original != nullptr);
        return original->radiusMin;
    }
    return radiusMin;
}

double PointerEvent::getRadiusMax() const {
    if (isTransformed) {
        assert(original != nullptr);
        return original->radiusMax;
    }
    return radiusMax;
}

double PointerEvent::getOrientation() const {
    if (isTransformed) {
        assert(original != nullptr);
        return original->orientation;
    }
    return orientation;
}

double PointerEvent::getTilt() const {
    if (isTransformed) {
        assert(original != nullptr);
        return original->tilt;
    }
    return tilt;
}

int PointerEvent::getPlatformData() const {
    if (isTransformed) {
        assert(original != nullptr);
        return original->platformData;
    }
    return platformData;
}

bool PointerEvent::isSynthesized() const {
    if (isTransformed) {
        assert(original != nullptr);
        return original->synthesized;
    }
    return synthesized;
}

std::shared_ptr<Matrix4> PointerEvent::getTransform() const {
    return transform;
}

std::shared_ptr<PointerEvent> PointerEvent::getOriginal() const {
    return original;
}

class TransformedPointerAddedEvent : public PointerAddedEvent {
public:
    TransformedPointerAddedEvent(int viewId,
                                Duration timeStamp,
                                int pointer,
                                PointerDeviceKind kind,
                                int device,
                                Offset position,
                                bool obscured,
                                double pressureMin,
                                double pressureMax,
                                double distance,
                                double distanceMax,
                                double radiusMin,
                                double radiusMax,
                                double orientation,
                                double tilt,
                                int embedderId,
                                std::shared_ptr<PointerEvent> original,
                                std::shared_ptr<Matrix4> transform,
                                bool isTransformed)
        : PointerAddedEvent(viewId,
                            timeStamp,
                            pointer,
                            kind,
                            device,
                            position,
                            obscured,
                            pressureMin,
                            pressureMax,
                            distance,
                            distanceMax,
                            radiusMin,
                            radiusMax,
                            orientation,
                            tilt,
                            embedderId) {
        this->transform = transform;
        assert(original->getType() == PointerEventType::kPointerAdded ||
                original->getType() == PointerEventType::kTransPointerAdded);
        this->original = original;
        this->isTransformed = isTransformed;
    }

    virtual ~TransformedPointerAddedEvent() =default;
    
    PointerEventType getType() const override {
        return PointerEventType::kTransPointerAdded;
    }

    std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override {
        assert(original != nullptr);
        assert(original->getType() == PointerEventType::kPointerAdded ||
               original->getType() == PointerEventType::kTransPointerAdded);
        return original->transformed(transform);
    }
};

PointerEventType PointerAddedEvent::getType() const {
    return PointerEventType::kPointerAdded;
}

std::shared_ptr<PointerEvent> PointerAddedEvent::copyWith(
    std::optional<int> viewId,
    std::optional<int> embedderId,
    std::optional<Duration> timeStamp,
    std::optional<int> pointer,
    std::optional<PointerDeviceKind> kind,
    std::optional<int> device,
    std::optional<Offset> position,
    std::optional<Offset> delta,
    std::optional<int> buttons,
    std::optional<bool> obscured,
    std::optional<double> pressure,
    std::optional<double> pressureMin,
    std::optional<double> pressureMax,
    std::optional<double> distance,
    std::optional<double> distanceMax,
    std::optional<double> size,
    std::optional<double> radiusMajor,
    std::optional<double> radiusMinor,
    std::optional<double> radiusMin,
    std::optional<double> radiusMax,
    std::optional<double> orientation,
    std::optional<double> tilt,
    std::optional<bool> synthesized) const {
    return PointerAddedEvent(
            viewId.has_value() ? viewId.value() : this->getViewId(),
            timeStamp.has_value() ? timeStamp.value() : this->getTimeStamp(),
            pointer.has_value() ? pointer.value() : this->getPointer(),
            kind.has_value() ? kind.value() : this->getKind(),
            device.has_value() ? device.value() : this->getDevice(),
            position.has_value() ? position.value() : this->getPosition(),
            obscured.has_value() ? obscured.value() : this->isObscured(),
            pressureMin.has_value() ? pressureMin.value()
                                    : this->getPressureMin(),
            pressureMax.has_value() ? pressureMax.value()
                                    : this->getPressureMax(),
            distance.has_value() ? distance.value() : this->getDistance(),
            distanceMax.has_value() ? distanceMax.value()
                                    : this->getDistanceMax(),
            radiusMin.has_value() ? radiusMin.value() : this->getRadiusMin(),
            radiusMax.has_value() ? radiusMax.value() : this->getRadiusMax(),
            orientation.has_value() ? orientation.value()
                                    : this->getOrientation(),
            tilt.has_value() ? tilt.value() : this->getTilt(),
            embedderId.has_value() ? embedderId.value() : this->getEmbedderId())
        .transformed(transform);
}

std::shared_ptr<PointerEvent> PointerAddedEvent::transformed(
    std::shared_ptr<Matrix4> transform) const {
    if(transform == nullptr || transform == this->transform){
        return std::make_shared<PointerAddedEvent>(*this);
    }
    return std::make_shared<TransformedPointerAddedEvent>(
        viewId, timeStamp, pointer, kind, device, position, obscured,
        pressureMin, pressureMax, distance, distanceMax, radiusMin, radiusMax,
        orientation, tilt, embedderId,
        (original == nullptr ||
         (original->getType() != PointerEventType::kPointerAdded &&
          original->getType() != PointerEventType::kTransPointerAdded))
            ? std::make_shared<PointerAddedEvent>(*this)
            : original,
        transform, true);
}

class TransformedPointerRemovedEvent : public PointerRemovedEvent {
public:
    TransformedPointerRemovedEvent(int viewId,
                                Duration timeStamp,
                                int pointer,
                                PointerDeviceKind kind,
                                int device,
                                Offset position,
                                bool obscured,
                                double pressureMin,
                                double pressureMax,
                                double distanceMax,
                                double radiusMin,
                                double radiusMax,
                                int embedderId,
                                std::shared_ptr<PointerEvent> original,
                                std::shared_ptr<Matrix4> transform,
                                bool isTransformed)
        : PointerRemovedEvent(viewId,
                            timeStamp,
                            pointer,
                            kind,
                            device,
                            position,
                            obscured,
                            pressureMin,
                            pressureMax,
                            distanceMax,
                            radiusMin,
                            radiusMax,
                            embedderId) {
            this->transform = transform;
            assert(original->getType() == PointerEventType::kPointerRemoved ||
                    original->getType() == PointerEventType::kTransPointerRemoved);
            this->original = original;
            this->isTransformed = isTransformed;
        }

    virtual ~TransformedPointerRemovedEvent() = default;
    
    PointerEventType getType() const override {
        return PointerEventType::kTransPointerRemoved;
    }

    std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override {
        assert(original != nullptr);
        assert(original->getType() == PointerEventType::kPointerRemoved ||
               original->getType() == PointerEventType::kTransPointerRemoved);
        return original->transformed(transform);
    }
};

PointerEventType PointerRemovedEvent::getType() const {
    return PointerEventType::kPointerRemoved;
}

std::shared_ptr<PointerEvent> PointerRemovedEvent::transformed(
    std::shared_ptr<Matrix4> transform) const {
    if (transform == nullptr || transform == this->transform) {
        return std::make_shared<PointerRemovedEvent>(*this);
    }
    return std::make_shared<TransformedPointerRemovedEvent>(
        viewId, timeStamp, pointer, kind, device, position, obscured,
        pressureMin, pressureMax, distanceMax, radiusMin, radiusMax, embedderId,
        (original == nullptr ||
         (original->getType()!= PointerEventType::kPointerRemoved &&
          original->getType()!= PointerEventType::kTransPointerRemoved)) ?
            std::make_shared<PointerRemovedEvent>(*this) : original,
        transform, true);
}

std::shared_ptr<PointerEvent> PointerRemovedEvent::copyWith(
    std::optional<int> viewId,
    std::optional<int> embedderId,
    std::optional<Duration> timeStamp,
    std::optional<int> pointer,
    std::optional<PointerDeviceKind> kind,
    std::optional<int> device,
    std::optional<Offset> position,
    std::optional<Offset> delta,
    std::optional<int> buttons,
    std::optional<bool> obscured,
    std::optional<double> pressure,
    std::optional<double> pressureMin,
    std::optional<double> pressureMax,
    std::optional<double> distance,
    std::optional<double> distanceMax,
    std::optional<double> size,
    std::optional<double> radiusMajor,
    std::optional<double> radiusMinor,
    std::optional<double> radiusMin,
    std::optional<double> radiusMax,
    std::optional<double> orientation,
    std::optional<double> tilt,
    std::optional<bool> synthesized) const {
    return PointerRemovedEvent(
            viewId.has_value()? viewId.value() : this->getViewId(),
            timeStamp.has_value()? timeStamp.value() : this->getTimeStamp(),
            pointer.has_value()? pointer.value() : this->getPointer(),
            kind.has_value()? kind.value() : this->getKind(),
            device.has_value()? device.value() : this->getDevice(),
            position.has_value()? position.value() : this->getPosition(),
            obscured.has_value()? obscured.value() : this->isObscured(),
            pressureMin.has_value()? pressureMin.value()
                                    : this->getPressureMin(),
            pressureMax.has_value()? pressureMax.value()
                                    : this->getPressureMax(),
            distanceMax.has_value()? distanceMax.value()
                                    : this->getDistanceMax(),
            radiusMin.has_value()? radiusMin.value() : this->getRadiusMin(),
            radiusMax.has_value()? radiusMax.value() : this->getRadiusMax(),
            embedderId.has_value()? embedderId.value() : this->getEmbedderId(),
            nullptr).transformed(transform);
}

class TransformedPointerHoverEvent : public PointerHoverEvent {
public:
    TransformedPointerHoverEvent(int viewId,
                                int embedderId,
                                Duration timeStamp,
                                int pointer,
                                PointerDeviceKind kind,
                                int device,
                                Offset position,
                                Offset delta,
                                int buttons,
                                bool obscured,
                                double pressureMin,
                                double pressureMax,
                                double distance,
                                double distanceMax,
                                double size,
                                double radiusMajor,
                                double radiusMinor,
                                double radiusMin,
                                double radiusMax,
                                double orientation,
                                double tilt,
                                bool synthesized,
                                std::shared_ptr<PointerEvent> original,
                                std::shared_ptr<Matrix4> transform,
                                bool isTransformed)
        : PointerHoverEvent(viewId,
                            embedderId,
                            timeStamp,
                            pointer,
                            kind,
                            device,
                            position,
                            delta,
                            buttons,
                            obscured,
                            pressureMin,
                            pressureMax,
                            distance,
                            distanceMax,
                            size,
                            radiusMajor,
                            radiusMinor,
                            radiusMin,
                            radiusMax,
                            orientation,
                            tilt,
                            synthesized) {
        this->transform = transform;
        assert(original->getType() == PointerEventType::kPointerHover ||
                original->getType() == PointerEventType::kTransPointerHover);
        this->original = original;
        this->isTransformed = isTransformed;
    }

    PointerEventType getType() const override {
        return PointerEventType::kTransPointerHover;
    }

    virtual ~TransformedPointerHoverEvent() = default;
    
    std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override {
        assert(original != nullptr);
        assert(original->getType() == PointerEventType::kPointerHover ||
               original->getType() == PointerEventType::kTransPointerHover);
        return original->transformed(transform);
    }
};

PointerEventType PointerHoverEvent::getType() const {
    return PointerEventType::kPointerHover;
}

std::shared_ptr<PointerEvent> PointerHoverEvent::transformed(
    std::shared_ptr<Matrix4> transform) const {
    if (transform == nullptr || transform == this->transform) {
        return std::make_shared<PointerHoverEvent>(*this);
    }
    return std::make_shared<TransformedPointerHoverEvent>(
        viewId, embedderId, timeStamp, pointer, kind, device, position, delta,
        buttons, obscured, pressureMin, pressureMax, distance, distanceMax,
        size, radiusMajor, radiusMinor, radiusMin, radiusMax, orientation, tilt,
        synthesized,
        (original == nullptr ||
         (original->getType()!= PointerEventType::kPointerHover &&
          original->getType()!= PointerEventType::kTransPointerHover))?
            std::make_shared<PointerHoverEvent>(*this) : original,
        transform, true);
}

std::shared_ptr<PointerEvent> PointerHoverEvent::copyWith(
    std::optional<int> viewId,
    std::optional<int> embedderId,
    std::optional<Duration> timeStamp,
    std::optional<int> pointer,
    std::optional<PointerDeviceKind> kind,
    std::optional<int> device,
    std::optional<Offset> position,
    std::optional<Offset> delta,
    std::optional<int> buttons,
    std::optional<bool> obscured,
    std::optional<double> pressure,
    std::optional<double> pressureMin,
    std::optional<double> pressureMax,
    std::optional<double> distance,
    std::optional<double> distanceMax,
    std::optional<double> size,
    std::optional<double> radiusMajor,
    std::optional<double> radiusMinor,
    std::optional<double> radiusMin,
    std::optional<double> radiusMax,
    std::optional<double> orientation,
    std::optional<double> tilt,
    std::optional<bool> synthesized) const {
    return PointerHoverEvent(
            viewId.has_value()? viewId.value() : this->getViewId(),
            embedderId.has_value()? embedderId.value() : this->getEmbedderId(),
            timeStamp.has_value()? timeStamp.value() : this->getTimeStamp(),
            pointer.has_value()? pointer.value() : this->getPointer(),
            kind.has_value()? kind.value() : this->getKind(),
            device.has_value()? device.value() : this->getDevice(),
            position.has_value()? position.value() : this->getPosition(),
            delta.has_value()? delta.value() : this->getDelta(),
            buttons.has_value()? buttons.value() : this->getButtons(),
            obscured.has_value()? obscured.value() : this->isObscured(),
            pressureMin.has_value()? pressureMin.value()
                                    : this->getPressureMin(),
            pressureMax.has_value()? pressureMax.value()
                                    : this->getPressureMax(),
            distance.has_value()? distance.value() : this->getDistance(),
            distanceMax.has_value()? distanceMax.value()
                                    : this->getDistanceMax(),
            size.has_value()? size.value() : this->getSize(),
            radiusMajor.has_value()? radiusMajor.value()
                                    : this->getRadiusMajor(),
            radiusMinor.has_value()? radiusMinor.value()
                                    : this->getRadiusMinor(),
            radiusMin.has_value()? radiusMin.value() : this->getRadiusMin(),
            radiusMax.has_value()? radiusMax.value() : this->getRadiusMax(),
            orientation.has_value()? orientation.value()
                                    : this->getOrientation(),
            tilt.has_value()? tilt.value() : this->getTilt(),
            synthesized.has_value()? synthesized.value() : this->isSynthesized()
        ).transformed(transform);
}

class TransformedPointerDownEvent : public PointerDownEvent {
public:
    TransformedPointerDownEvent(int viewId,
                                int embedderId,
                                Duration timeStamp,
                                int pointer,
                                PointerDeviceKind kind,
                                int device,
                                Offset position,
                                int buttons,
                                bool obscured,
                                double pressure,
                                double pressureMin,
                                double pressureMax,
                                double distanceMax,
                                double size,
                                double radiusMajor,
                                double radiusMinor,
                                double radiusMin,
                                double radiusMax,
                                double orientation,
                                double tilt,
                                std::shared_ptr<PointerEvent> original,
                                std::shared_ptr<Matrix4> transform,
                                bool isTransformed)
        : PointerDownEvent(viewId,
                            embedderId,
                            timeStamp,
                            pointer,
                            kind,
                            device,
                            position,
                            buttons,
                            obscured,
                            pressure,
                            pressureMin,
                            pressureMax,
                            distanceMax,
                            size,
                            radiusMajor,
                            radiusMinor,
                            radiusMin,
                            radiusMax,
                            orientation,
                            tilt) {
        this->transform = transform;
        assert(original->getType() == PointerEventType::kPointerDown ||
                original->getType() == PointerEventType::kTransPointerDown);
        this->original = original;
        this->isTransformed = isTransformed;
    }

    virtual ~TransformedPointerDownEvent() = default;
    
    PointerEventType getType() const override {
        return PointerEventType::kTransPointerDown;
    }

    std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override {
        assert(original != nullptr);
        assert(original->getType() == PointerEventType::kPointerDown ||
               original->getType() == PointerEventType::kTransPointerDown);
        return original->transformed(transform);
    }
};

PointerEventType PointerDownEvent::getType() const {
    return PointerEventType::kPointerDown;
}

std::shared_ptr<PointerEvent> PointerDownEvent::transformed(
    std::shared_ptr<Matrix4> transform) const {
    if (transform == nullptr || transform == this->transform) {
        return std::make_shared<PointerDownEvent>(*this);
    }
    return std::make_shared<TransformedPointerDownEvent>(
        viewId, embedderId, timeStamp, pointer, kind, device, position, buttons,
        obscured, pressure, pressureMin, pressureMax, distanceMax, size,
        radiusMajor, radiusMinor, radiusMin, radiusMax, orientation, tilt,
        (original == nullptr ||
         (original->getType()!= PointerEventType::kPointerDown &&
          original->getType()!= PointerEventType::kTransPointerDown))?
            std::make_shared<PointerDownEvent>(*this) : original,
        transform, true);
}

std::shared_ptr<PointerEvent> PointerDownEvent::copyWith(
    std::optional<int> viewId,
    std::optional<int> embedderId,
    std::optional<Duration> timeStamp,
    std::optional<int> pointer,
    std::optional<PointerDeviceKind> kind,
    std::optional<int> device,
    std::optional<Offset> position,
    std::optional<Offset> delta,
    std::optional<int> buttons,
    std::optional<bool> obscured,
    std::optional<double> pressure,
    std::optional<double> pressureMin,
    std::optional<double> pressureMax,
    std::optional<double> distance,
    std::optional<double> distanceMax,
    std::optional<double> size,
    std::optional<double> radiusMajor,
    std::optional<double> radiusMinor,
    std::optional<double> radiusMin,
    std::optional<double> radiusMax,
    std::optional<double> orientation,
    std::optional<double> tilt,
    std::optional<bool> synthesized) const {
    return PointerDownEvent(
            viewId.has_value()? viewId.value() : this->getViewId(),
            embedderId.has_value()? embedderId.value() : this->getEmbedderId(),
            timeStamp.has_value()? timeStamp.value() : this->getTimeStamp(),
            pointer.has_value()? pointer.value() : this->getPointer(),
            kind.has_value()? kind.value() : this->getKind(),
            device.has_value()? device.value() : this->getDevice(),
            position.has_value()? position.value() : this->getPosition(),
            buttons.has_value()? buttons.value() : this->getButtons(),
            obscured.has_value()? obscured.value() : this->isObscured(),
            pressure.has_value()? pressure.value() : this->getPressure(),
            pressureMin.has_value()? pressureMin.value()
                                    : this->getPressureMin(),
            pressureMax.has_value()? pressureMax.value()
                                    : this->getPressureMax(),
            distanceMax.has_value()? distanceMax.value()
                                    : this->getDistanceMax(),
            size.has_value()? size.value() : this->getSize(),
            radiusMajor.has_value()? radiusMajor.value() : this->getRadiusMajor(),
            radiusMinor.has_value()? radiusMinor.value() : this->getRadiusMinor(),
            radiusMin.has_value()? radiusMin.value() : this->getRadiusMin(),
            radiusMax.has_value()? radiusMax.value() : this->getRadiusMax(),
            orientation.has_value()? orientation.value()
                                    : this->getOrientation(),
            tilt.has_value()? tilt.value() : this->getTilt()
        ).transformed(transform);
}

class TransformedPointerMoveEvent : public PointerMoveEvent {
public:
    TransformedPointerMoveEvent(int viewId,
                                int embedderId,
                                Duration timeStamp,
                                int pointer,
                                PointerDeviceKind kind,
                                int device,
                                Offset position,
                                Offset delta,
                                int buttons,
                                bool obscured,
                                double pressure,
                                double pressureMin,
                                double pressureMax,
                                double distanceMax,
                                double size,
                                double radiusMajor,
                                double radiusMinor,
                                double radiusMin,
                                double radiusMax,
                                double orientation,
                                double tilt,
                                int platformData,
                                bool synthesized,
                                std::shared_ptr<PointerEvent> original,
                                std::shared_ptr<Matrix4> transform,
                                bool isTransformed)
        : PointerMoveEvent(viewId,
                            embedderId,
                            timeStamp,
                            pointer,
                            kind,
                            device,
                            position,
                            delta,
                            buttons,
                            obscured,
                            pressure,
                            pressureMin,
                            pressureMax,
                            distanceMax,
                            size,
                            radiusMajor,
                            radiusMinor,
                            radiusMin,
                            radiusMax,
                            orientation,
                            tilt,
                            platformData,
                            synthesized) {
        this->transform = transform;
        assert(original->getType() == PointerEventType::kPointerMove ||
                original->getType() == PointerEventType::kTransPointerMove);
        this->original = original;
        this->isTransformed = isTransformed;
    }

    virtual ~TransformedPointerMoveEvent() = default;
    
    virtual PointerEventType getType() const override {
        return PointerEventType::kTransPointerMove;
    }

    virtual std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override {
        assert(original != nullptr);
        assert(original->getType() == PointerEventType::kPointerMove ||
               original->getType() == PointerEventType::kTransPointerMove);
        return original->transformed(transform);
    }
};

PointerEventType PointerMoveEvent::getType() const {
    return PointerEventType::kPointerMove;
}

std::shared_ptr<PointerEvent> PointerMoveEvent::transformed(
    std::shared_ptr<Matrix4> transform) const {
    if (transform == nullptr || transform == this->transform) {
        return std::make_shared<PointerMoveEvent>(*this);
    }
    return std::make_shared<TransformedPointerMoveEvent>(
        viewId, embedderId, timeStamp, pointer, kind, device, position, delta,
        buttons, obscured, pressure, pressureMin, pressureMax, distanceMax,
        size, radiusMajor, radiusMinor, radiusMin, radiusMax, orientation, tilt,
        platformData, synthesized,
        (original == nullptr ||
         (original->getType() != PointerEventType::kPointerMove &&
          original->getType() != PointerEventType::kTransPointerMove))
            ? std::make_shared<PointerMoveEvent>(*this)
            : original,
        transform, true);
}

std::shared_ptr<PointerEvent> PointerMoveEvent::copyWith(
    std::optional<int> viewId,
    std::optional<int> embedderId,
    std::optional<Duration> timeStamp,
    std::optional<int> pointer,
    std::optional<PointerDeviceKind> kind,
    std::optional<int> device,
    std::optional<Offset> position,
    std::optional<Offset> delta,
    std::optional<int> buttons,
    std::optional<bool> obscured,
    std::optional<double> pressure,
    std::optional<double> pressureMin,
    std::optional<double> pressureMax,
    std::optional<double> distance,
    std::optional<double> distanceMax,
    std::optional<double> size,
    std::optional<double> radiusMajor,
    std::optional<double> radiusMinor,
    std::optional<double> radiusMin,
    std::optional<double> radiusMax,
    std::optional<double> orientation,
    std::optional<double> tilt,
    std::optional<bool> synthesized) const {
    return PointerMoveEvent(
                viewId.has_value() ? viewId.value() : this->getViewId(),
                embedderId.has_value() ? embedderId.value()
                                        : this->getEmbedderId(),
                timeStamp.has_value() ? timeStamp.value() : this->getTimeStamp(),
                pointer.has_value() ? pointer.value() : this->getPointer(),
                kind.has_value() ? kind.value() : this->getKind(),
                device.has_value() ? device.value() : this->getDevice(),
                position.has_value() ? position.value() : this->getPosition(),
                delta.has_value() ? delta.value() : this->getDelta(),
                buttons.has_value() ? buttons.value() : this->getButtons(),
                obscured.has_value() ? obscured.value() : this->isObscured(),
                pressure.has_value() ? pressure.value() : this->getPressure(),
                pressureMin.has_value() ? pressureMin.value()
                                        : this->getPressureMin(),
                pressureMax.has_value() ? pressureMax.value()
                                        : this->getPressureMax(),
                distanceMax.has_value() ? distanceMax.value()
                                        : this->getDistanceMax(),
                size.has_value() ? size.value() : this->getSize(),
                radiusMajor.has_value() ? radiusMajor.value()
                                        : this->getRadiusMajor(),
                radiusMinor.has_value() ? radiusMinor.value()
                                        : this->getRadiusMinor(),
                radiusMin.has_value() ? radiusMin.value() : this->getRadiusMin(),
                radiusMax.has_value() ? radiusMax.value() : this->getRadiusMax(),
                orientation.has_value() ? orientation.value()
                                        : this->getOrientation(),
                tilt.has_value() ? tilt.value() : this->getTilt(),
                0,
                synthesized.has_value() ? synthesized.value()
                                        : this->isSynthesized())
        .transformed(transform);
}

class TransformedPointerUpEvent : public PointerUpEvent {
public:
    TransformedPointerUpEvent(int viewId,
                            int embedderId,
                            Duration timeStamp,
                            int pointer,
                            PointerDeviceKind kind,
                            int device,
                            Offset position,
                            int buttons,
                            bool obscured,
                            double pressure,
                            double pressureMin,
                            double pressureMax,
                            double distance,
                            double distanceMax,
                            double size,
                            double radiusMajor,
                            double radiusMinor,
                            double radiusMin,
                            double radiusMax,
                            double orientation,
                            double tilt,
                            std::shared_ptr<PointerEvent> original,
                            std::shared_ptr<Matrix4> transform,
                            bool isTransformed)
        : PointerUpEvent(viewId,
                        embedderId,
                        timeStamp,
                        pointer,
                        kind,
                        device,
                        position,
                        buttons,
                        obscured,
                        pressure,
                        pressureMin,
                        pressureMax,
                        distance,
                        distanceMax,
                        size,
                        radiusMajor,
                        radiusMinor,
                        radiusMin,
                        radiusMax,
                        orientation,
                        tilt) {
        this->transform = transform;
        assert(original->getType() == PointerEventType::kPointerUp ||
                original->getType() == PointerEventType::kTransPointerUp);
        this->original = original;
        this->isTransformed = isTransformed;
    }

    virtual ~TransformedPointerUpEvent() = default;
    
    virtual PointerEventType getType() const override {
        return PointerEventType::kTransPointerUp;
    }

    std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override {
        assert(original != nullptr);
        assert(original->getType() == PointerEventType::kPointerUp ||
                original->getType() == PointerEventType::kTransPointerUp);
        return original->transformed(transform);
    }
};

PointerEventType PointerUpEvent::getType() const {
    return PointerEventType::kPointerUp;
}

std::shared_ptr<PointerEvent> PointerUpEvent::transformed(
    std::shared_ptr<Matrix4> transform) const {
    if (transform == nullptr || transform == this->transform) {
        return std::make_shared<PointerUpEvent>(*this);
    }
    return std::make_shared<TransformedPointerUpEvent>(
        viewId, embedderId, timeStamp, pointer, kind, device, position, buttons,
        obscured, pressure, pressureMin, pressureMax, distance, distanceMax,
        size, radiusMajor, radiusMinor, radiusMin, radiusMax, orientation, tilt,
        (original == nullptr ||
         (original->getType()!= PointerEventType::kPointerUp &&
          original->getType()!= PointerEventType::kTransPointerUp))?
            std::make_shared<PointerUpEvent>(*this) : original,
        transform, true);
}

std::shared_ptr<PointerEvent> PointerUpEvent::copyWith(
    std::optional<int> viewId,
    std::optional<int> embedderId,
    std::optional<Duration> timeStamp,
    std::optional<int> pointer,
    std::optional<PointerDeviceKind> kind,
    std::optional<int> device,
    std::optional<Offset> position,
    std::optional<Offset> delta,
    std::optional<int> buttons,
    std::optional<bool> obscured,
    std::optional<double> pressure,
    std::optional<double> pressureMin,
    std::optional<double> pressureMax,
    std::optional<double> distance,
    std::optional<double> distanceMax,
    std::optional<double> size,
    std::optional<double> radiusMajor,
    std::optional<double> radiusMinor,
    std::optional<double> radiusMin,
    std::optional<double> radiusMax,
    std::optional<double> orientation,
    std::optional<double> tilt,
    std::optional<bool> synthesized) const {
    return PointerUpEvent(
            viewId.has_value() ? viewId.value() : this->getViewId(),
            embedderId.has_value() ? embedderId.value()
                                    : this->getEmbedderId(),
            timeStamp.has_value() ? timeStamp.value() : this->getTimeStamp(),
            pointer.has_value() ? pointer.value() : this->getPointer(),
            kind.has_value() ? kind.value() : this->getKind(),
            device.has_value() ? device.value() : this->getDevice(),
            position.has_value() ? position.value() : this->getPosition(),
            buttons.has_value() ? buttons.value() : this->getButtons(),
            obscured.has_value() ? obscured.value() : this->isObscured(),
            pressure.has_value() ? pressure.value() : this->getPressure(),
            pressureMin.has_value() ? pressureMin.value()
                                    : this->getPressureMin(),
            pressureMax.has_value() ? pressureMax.value()
                                    : this->getPressureMax(),
            distance.has_value() ? distance.value() : this->getDistance(),
            distanceMax.has_value() ? distanceMax.value()
                                    : this->getDistanceMax(),
            size.has_value() ? size.value() : this->getSize(),
            radiusMajor.has_value() ? radiusMajor.value()
                                    : this->getRadiusMajor(),
            radiusMinor.has_value() ? radiusMinor.value()
                                    : this->getRadiusMinor(),
            radiusMin.has_value() ? radiusMin.value() : this->getRadiusMin(),
            radiusMax.has_value() ? radiusMax.value() : this->getRadiusMax(),
            orientation.has_value() ? orientation.value()
                                    : this->getOrientation(),
            tilt.has_value() ? tilt.value() : this->getTilt())
        .transformed(transform);
}

class TransformedPointerPanZoomStartEvent : public PointerPanZoomStartEvent {
public:
    TransformedPointerPanZoomStartEvent(
        int viewId = 0,
        int embedderId = 0,
        Duration timeStamp = Duration::Zero(),
        int pointer = 0,
        int device = 0,
        Offset position = Offset::zero,
        bool synthesized = false,
        std::shared_ptr<PointerEvent> original = nullptr,
        std::shared_ptr<Matrix4> transform = nullptr,
        bool isTransformed = false)
        : PointerPanZoomStartEvent(viewId,
                                    embedderId,
                                    timeStamp,
                                    pointer,
                                    device,
                                    position,
                                    synthesized) {
        this->transform = transform;
        assert(original->getType() == PointerEventType::kPointerPanZoomStart ||
                original->getType() == PointerEventType::kTransPointerPanZoomStart);
        this->original = original;
        this->isTransformed = isTransformed;
    }

    virtual ~TransformedPointerPanZoomStartEvent() = default;
    
    virtual PointerEventType getType() const override {
        return PointerEventType::kTransPointerPanZoomStart;
    }

    std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override {
        assert(original != nullptr);
        assert(original->getType() == PointerEventType::kPointerPanZoomStart ||
                original->getType() == PointerEventType::kTransPointerPanZoomStart);
        return original->transformed(transform);
    }
};

PointerEventType PointerPanZoomStartEvent::getType() const {
    return PointerEventType::kPointerPanZoomStart;
}

std::shared_ptr<PointerEvent> PointerPanZoomStartEvent::transformed(
    std::shared_ptr<Matrix4> transform) const {
    if (transform == nullptr || transform == this->transform) {
        return std::make_shared<PointerPanZoomStartEvent>(*this);
    }
    return std::make_shared<TransformedPointerPanZoomStartEvent>(
        viewId, embedderId, timeStamp, pointer, device, position, synthesized,
        (original == nullptr ||
         (original->getType()!= PointerEventType::kPointerPanZoomStart &&
          original->getType()!= PointerEventType::kTransPointerPanZoomStart))?
            std::make_shared<PointerPanZoomStartEvent>(*this) : original,
        transform, true); 
}

std::shared_ptr<PointerEvent> PointerPanZoomStartEvent::copyWith(
    std::optional<int> viewId,
    std::optional<int> embedderId,
    std::optional<Duration> timeStamp,
    std::optional<int> pointer,
    std::optional<PointerDeviceKind> kind,
    std::optional<int> device,
    std::optional<Offset> position,
    std::optional<Offset> delta,
    std::optional<int> buttons,
    std::optional<bool> obscured,
    std::optional<double> pressure,
    std::optional<double> pressureMin,
    std::optional<double> pressureMax,
    std::optional<double> distance,
    std::optional<double> distanceMax,
    std::optional<double> size,
    std::optional<double> radiusMajor,
    std::optional<double> radiusMinor,
    std::optional<double> radiusMin,
    std::optional<double> radiusMax,
    std::optional<double> orientation,
    std::optional<double> tilt,
    std::optional<bool> synthesized) const {
    assert(kind == PointerDeviceKind::Unknown ||
            kind == PointerDeviceKind::Trackpad);
    return PointerPanZoomStartEvent(
            viewId.has_value() ? viewId.value() : this->getViewId(),
            embedderId.has_value() ? embedderId.value()
                                    : this->getEmbedderId(),
            timeStamp.has_value() ? timeStamp.value() : this->getTimeStamp(),
            pointer.has_value() ? pointer.value() : this->getPointer(),
            device.has_value() ? device.value() : this->getDevice(),
            position.has_value()? position.value() : this->getPosition(),
            synthesized.has_value() ? synthesized.value()
                                    : this->isSynthesized())
        .transformed(transform);
}

class TransformedPointerPanZoomUpdateEvent : public PointerPanZoomUpdateEvent {
public:
    TransformedPointerPanZoomUpdateEvent(
        int viewId = 0,
        int embedderId = 0,
        Duration timeStamp = Duration::Zero(),
        int pointer = 0,
        int device = 0,
        Offset position = Offset::zero,
        Offset pan = Offset::zero,
        Offset panDelta = Offset::zero,
        double scale = 1.0,
        double rotation = 0.0,
        bool synthesized = false,
        std::shared_ptr<PointerEvent> original = nullptr,
        std::shared_ptr<Matrix4> transform = nullptr,
        bool isTransformed = false)
        : PointerPanZoomUpdateEvent(viewId,
                                    embedderId,
                                    timeStamp,
                                    pointer,
                                    device,
                                    position,
                                    pan,
                                    panDelta,
                                    scale,
                                    rotation,
                                    synthesized) {
        this->transform = transform;
        assert(original->getType() == PointerEventType::kPointerPanZoomUpdate ||
                original->getType() == PointerEventType::kTransPointerPanZoomUpdate);
        this->original = original;
        this->isTransformed = isTransformed;
    }

    virtual ~TransformedPointerPanZoomUpdateEvent() = default;
    
    virtual PointerEventType getType() const override {
        return PointerEventType::kTransPointerPanZoomUpdate;
    }

    std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override {
        assert(original != nullptr);
        assert(original->getType() == PointerEventType::kPointerPanZoomUpdate ||
                original->getType() == PointerEventType::kTransPointerPanZoomUpdate);
        return original->transformed(transform);
    }
};

PointerEventType PointerPanZoomUpdateEvent::getType() const {
    return PointerEventType::kPointerPanZoomUpdate;
}

std::shared_ptr<PointerEvent> PointerPanZoomUpdateEvent::transformed(
    std::shared_ptr<Matrix4> transform) const {
    if (transform == nullptr || transform == this->transform) {
        return std::make_shared<PointerPanZoomUpdateEvent>(*this);
    }
    return std::make_shared<TransformedPointerPanZoomUpdateEvent>(
        viewId, embedderId, timeStamp, pointer, device, position, pan_,
        panDelta_, scale_, rotation_, synthesized,
        (original == nullptr ||
         (original->getType()!= PointerEventType::kPointerPanZoomUpdate &&
          original->getType()!= PointerEventType::kTransPointerPanZoomUpdate))?
            std::make_shared<PointerPanZoomUpdateEvent>(*this) : original,
        transform, true);
}

std::shared_ptr<PointerEvent> PointerPanZoomUpdateEvent::copyWith(
    std::optional<int> viewId,
    std::optional<int> embedderId,
    std::optional<Duration> timeStamp,
    std::optional<int> pointer,
    std::optional<PointerDeviceKind> kind,
    std::optional<int> device,
    std::optional<Offset> position,
    std::optional<Offset> delta,
    std::optional<int> buttons,
    std::optional<bool> obscured,
    std::optional<double> pressure,
    std::optional<double> pressureMin,
    std::optional<double> pressureMax,
    std::optional<double> distance,
    std::optional<double> distanceMax,
    std::optional<double> size,
    std::optional<double> radiusMajor,
    std::optional<double> radiusMinor,
    std::optional<double> radiusMin,
    std::optional<double> radiusMax,
    std::optional<double> orientation,
    std::optional<double> tilt,
    std::optional<bool> synthesized) const {
    return PointerPanZoomUpdateEvent(
                viewId.has_value() ? viewId.value() : this->getViewId(),
                embedderId.has_value() ? embedderId.value()
                                        : this->getEmbedderId(),
                timeStamp.has_value() ? timeStamp.value() : this->getTimeStamp(),
                pointer.has_value() ? pointer.value() : this->getPointer(),
                device.has_value() ? device.value() : this->getDevice(),
                position.has_value() ? position.value() : this->getPosition(),
                pan_, panDelta_, scale_, rotation_,
                synthesized.has_value() ? synthesized.value()
                                        : this->isSynthesized())
        .transformed(transform);
}

Offset PointerPanZoomUpdateEvent::getPan() const {
    if (isTransformed) {
        assert(original != nullptr);
        assert(original->getType() == PointerEventType::kTransPointerPanZoomUpdate);
        return dynamic_cast<PointerPanZoomUpdateEvent*>(original.get())->pan_;
    }
    return pan_;
}

Offset PointerPanZoomUpdateEvent::getLocalPan() const {
    if (isTransformed) {
        assert(original != nullptr);
        assert(original->getType() == PointerEventType::kTransPointerPanZoomUpdate);
        assert(transform != nullptr);
        return PointerEvent::transformPosition(transform.get(), getPan());
    }
    return pan_;
}

Offset PointerPanZoomUpdateEvent::getPanDelta() const {
    if (isTransformed) {
        assert(original != nullptr);
        assert(original->getType() == PointerEventType::kTransPointerPanZoomUpdate);
        assert(transform != nullptr);
        return dynamic_cast<PointerPanZoomUpdateEvent*>(original.get())->panDelta_;
    }
    return panDelta_;
}

Offset PointerPanZoomUpdateEvent::getLocalPanDelta() const {
    if (isTransformed) {
        assert(original != nullptr);
        assert(original->getType() == PointerEventType::kTransPointerPanZoomUpdate);
        return PointerEvent::transformDeltaViaPositions(transform.get(), getLocalPan(),
                                                        getPan(), getPanDelta());
    }
    return panDelta_;
}

double PointerPanZoomUpdateEvent::getscale() const {
    if (isTransformed) {
        assert(original != nullptr);
        assert(original->getType() == PointerEventType::kTransPointerPanZoomUpdate);
        return dynamic_cast<PointerPanZoomUpdateEvent*>(original.get())->scale_;
    }
    return scale_;
}

double PointerPanZoomUpdateEvent::getRotation() const {
    if (isTransformed) {
        assert(original != nullptr);
        assert(original->getType() == PointerEventType::kTransPointerPanZoomUpdate);
        return dynamic_cast<PointerPanZoomUpdateEvent*>(original.get())->rotation_;
    }
    return rotation_;
}

class TransformedPointerPanZoomEndEvent : public PointerPanZoomEndEvent {
public:
    TransformedPointerPanZoomEndEvent(
        int viewId = 0,
        int embedderId = 0,
        Duration timeStamp = Duration::Zero(),
        int pointer = 0,
        int device = 0,
        Offset position = Offset::zero,
        bool synthesized = false,
        std::shared_ptr<PointerEvent> original = nullptr,
        std::shared_ptr<Matrix4> transform = nullptr,
        bool isTransformed = false)
        : PointerPanZoomEndEvent(viewId,
                                embedderId,
                                timeStamp,
                                pointer,
                                device,
                                position,
                                synthesized) {
        this->transform = transform;
        assert(original->getType() == PointerEventType::kPointerPanZoomEnd ||
            original->getType() == PointerEventType::kTransPointerPanZoomEnd);
        this->original = original;
        this->isTransformed = isTransformed;
    }

    virtual ~TransformedPointerPanZoomEndEvent() = default;

    virtual PointerEventType getType() const override {
        return PointerEventType::kTransPointerPanZoomEnd;
    }

    std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override {
        assert(original != nullptr);
        assert(original->getType() == PointerEventType::kPointerPanZoomEnd ||
                original->getType() == PointerEventType::kTransPointerPanZoomEnd);
        return original->transformed(transform);
    }
};

PointerEventType PointerPanZoomEndEvent::getType() const {
    return PointerEventType::kPointerPanZoomEnd;
}

std::shared_ptr<PointerEvent> PointerPanZoomEndEvent::transformed(
    std::shared_ptr<Matrix4> transform) const {
    if (transform == nullptr || transform == this->transform){
        return std::make_shared<PointerPanZoomEndEvent>(*this);
    }
    return std::make_shared<TransformedPointerPanZoomEndEvent>(
        viewId, embedderId, timeStamp, pointer, device, position, synthesized,
        (original == nullptr ||
         (original->getType()!= PointerEventType::kPointerPanZoomEnd &&
          original->getType()!= PointerEventType::kTransPointerPanZoomEnd))?
            std::make_shared<PointerPanZoomEndEvent>(*this) : original,
        transform, true);
}

std::shared_ptr<PointerEvent> PointerPanZoomEndEvent::copyWith(
    std::optional<int> viewId,
    std::optional<int> embedderId,
    std::optional<Duration> timeStamp,
    std::optional<int> pointer,
    std::optional<PointerDeviceKind> kind,
    std::optional<int> device,
    std::optional<Offset> position,
    std::optional<Offset> delta,
    std::optional<int> buttons,
    std::optional<bool> obscured,
    std::optional<double> pressure,
    std::optional<double> pressureMin,
    std::optional<double> pressureMax,
    std::optional<double> distance,
    std::optional<double> distanceMax,
    std::optional<double> size,
    std::optional<double> radiusMajor,
    std::optional<double> radiusMinor,
    std::optional<double> radiusMin,
    std::optional<double> radiusMax,
    std::optional<double> orientation,
    std::optional<double> tilt,
    std::optional<bool> synthesized) const {
    assert(kind == PointerDeviceKind::Unknown ||
            kind == PointerDeviceKind::Trackpad);
    return PointerPanZoomEndEvent(
            viewId.has_value() ? viewId.value() : this->getViewId(),
            embedderId.has_value() ? embedderId.value()
                                    : this->getEmbedderId(),
            timeStamp.has_value() ? timeStamp.value() : this->getTimeStamp(),
            pointer.has_value() ? pointer.value() : this->getPointer(),
            device.has_value() ? device.value() : this->getDevice(),
            position.has_value()? position.value() : this->getPosition(),
            synthesized.has_value() ? synthesized.value()
                                    : this->isSynthesized())
        .transformed(transform);
}

class TransformedPointerCancelEvent : public PointerCancelEvent {
public:
    TransformedPointerCancelEvent(
        int viewId = 0,
        int embedderId = 0,
        Duration timeStamp = Duration::Zero(),
        int pointer = 0,
        PointerDeviceKind kind = PointerDeviceKind::Trackpad,
        int device = 0,
        Offset position = Offset::zero,
        int buttons = 0,
        bool obscured = false,
        double pressureMin = 1.0,
        double pressureMax = 1.0,
        double distance = 0.0,
        double distanceMax = 0.0,
        double size = 0.0,
        double radiusMajor = 0.0,
        double radiusMinor = 0.0,
        double radiusMin = 0.0,
        double radiusMax = 0.0,
        double orientation = 0.0,
        double tilt = 0.0,
        std::shared_ptr<PointerEvent> original = nullptr,
        std::shared_ptr<Matrix4> transform = nullptr,
        bool isTransformed = false)
        : PointerCancelEvent(viewId,
                            embedderId,
                            timeStamp,
                            pointer,
                            kind,
                            device,
                            position,
                            buttons,
                            obscured,
                            pressureMin,
                            pressureMax,
                            distance,
                            distanceMax,
                            size,
                            radiusMajor,
                            radiusMinor,
                            radiusMin,
                            radiusMax,
                            orientation,
                            tilt) {
        this->transform = transform;
        assert(original->getType() == PointerEventType::kPointerCancel ||
                original->getType() == PointerEventType::kTransPointerCancel);
        this->original = original;
        this->isTransformed = isTransformed;
    }

    virtual ~TransformedPointerCancelEvent() = default;
    
    virtual PointerEventType getType() const override {
        return PointerEventType::kTransPointerCancel;
    }

    std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override {
        assert(original != nullptr);
        assert(original->getType() == PointerEventType::kPointerCancel ||
                original->getType() == PointerEventType::kTransPointerCancel);
        return original->transformed(transform);
    }
};

PointerEventType PointerCancelEvent::getType() const {
    return PointerEventType::kPointerCancel;
}

std::shared_ptr<PointerEvent> PointerCancelEvent::transformed(
    std::shared_ptr<Matrix4> transform) const {
    if (transform == nullptr || transform == this->transform){
        return std::make_shared<PointerCancelEvent>(*this);
    }
    return std::make_shared<TransformedPointerCancelEvent>(
        viewId, embedderId, timeStamp, pointer, kind, device, position, buttons,
        obscured, pressureMin, pressureMax, distance, distanceMax, size,
        radiusMajor, radiusMinor, radiusMin, radiusMax, orientation, tilt,
        (original == nullptr ||
         (original->getType()!= PointerEventType::kPointerCancel &&
          original->getType()!= PointerEventType::kTransPointerCancel))?
            std::make_shared<PointerCancelEvent>(*this) : original,
        transform, true);
}

std::shared_ptr<PointerEvent> PointerCancelEvent::copyWith(
    std::optional<int> viewId,
    std::optional<int> embedderId,
    std::optional<Duration> timeStamp,
    std::optional<int> pointer,
    std::optional<PointerDeviceKind> kind,
    std::optional<int> device,
    std::optional<Offset> position,
    std::optional<Offset> delta,
    std::optional<int> buttons,
    std::optional<bool> obscured,
    std::optional<double> pressure,
    std::optional<double> pressureMin,
    std::optional<double> pressureMax,
    std::optional<double> distance,
    std::optional<double> distanceMax,
    std::optional<double> size,
    std::optional<double> radiusMajor,
    std::optional<double> radiusMinor,
    std::optional<double> radiusMin,
    std::optional<double> radiusMax,
    std::optional<double> orientation,
    std::optional<double> tilt,
    std::optional<bool> synthesized) const {
    return PointerCancelEvent(
                viewId.has_value() ? viewId.value() : this->getViewId(),
                embedderId.has_value() ? embedderId.value()
                                        : this->getEmbedderId(),
                timeStamp.has_value() ? timeStamp.value() : this->getTimeStamp(),
                pointer.has_value() ? pointer.value() : this->getPointer(),
                kind.has_value() ? kind.value() : this->getKind(),
                device.has_value() ? device.value() : this->getDevice(),
                position.has_value() ? position.value() : this->getPosition(),
                buttons.has_value() ? buttons.value() : this->getButtons(),
                obscured.has_value() ? obscured.value() : this->isObscured(),
                pressureMin.has_value() ? pressureMin.value()
                                        : this->getPressureMin(),
                pressureMax.has_value() ? pressureMax.value()
                                        : this->getPressureMax(),
                distance.has_value() ? distance.value() : this->getDistance(),
                distanceMax.has_value() ? distanceMax.value()
                                        : this->getDistanceMax(),
                size.has_value() ? size.value() : this->getSize(),
                radiusMajor.has_value() ? radiusMajor.value()
                                        : this->getRadiusMajor(),
                radiusMinor.has_value() ? radiusMinor.value()
                                        : this->getRadiusMinor(),
                radiusMin.has_value() ? radiusMin.value() : this->getRadiusMin(),
                radiusMax.has_value() ? radiusMax.value() : this->getRadiusMax(),
                orientation.has_value() ? orientation.value()
                                        : this->getOrientation(),
                tilt.has_value() ? tilt.value() : this->getTilt())
        .transformed(transform);
}

class TransformedPointerScrollEvent : public PointerScrollEvent {
public:
    TransformedPointerScrollEvent(
        int viewId = 0,
        int embedderId = 0,
        Duration timeStamp = Duration::Zero(),
        int pointer = 0,
        PointerDeviceKind kind = PointerDeviceKind::Mouse,
        int device = 0,
        Offset position = Offset::zero,
        Offset scrollDelta = Offset::zero,
        std::shared_ptr<PointerEvent> original = nullptr,
        std::shared_ptr<Matrix4> transform = nullptr,
        bool isTransformed = false)
        : PointerScrollEvent(viewId,
                            embedderId,
                            timeStamp,
                            pointer,
                            kind,
                            device,
                            position,
                            scrollDelta) {
        this->transform = transform;
        assert(original->getType() == PointerEventType::kPointerScroll ||
                original->getType() == PointerEventType::kTransPointerScroll);
        this->original = original;
        this->isTransformed = isTransformed;
    }

    virtual ~TransformedPointerScrollEvent() = default;

    virtual PointerEventType getType() const override {
        return PointerEventType::kTransPointerScroll;
    }

    std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override {
        assert(original != nullptr);
        assert(original->getType() == PointerEventType::kPointerScroll ||
                original->getType() == PointerEventType::kTransPointerScroll);
        return original->transformed(transform);
    }
};

PointerEventType PointerScrollEvent::getType() const {
    return PointerEventType::kPointerScroll;
}

std::shared_ptr<PointerEvent> PointerScrollEvent::transformed(
    std::shared_ptr<Matrix4> transform) const {
    if (transform == nullptr || transform == this->transform){
        return std::make_shared<PointerScrollEvent>(*this);
    }
    return std::make_shared<TransformedPointerScrollEvent>(
        viewId, embedderId, timeStamp, pointer, kind, device, position,
        scrollDelta_,
        (original == nullptr ||
         (original->getType()!= PointerEventType::kPointerScroll &&
          original->getType()!= PointerEventType::kTransPointerScroll))?
            std::make_shared<PointerScrollEvent>(*this) : original,
        transform, true);
}

std::shared_ptr<PointerEvent> PointerScrollEvent::copyWith(
    std::optional<int> viewId,
    std::optional<int> embedderId,
    std::optional<Duration> timeStamp,
    std::optional<int> pointer,
    std::optional<PointerDeviceKind> kind,
    std::optional<int> device,
    std::optional<Offset> position,
    std::optional<Offset> delta,
    std::optional<int> buttons,
    std::optional<bool> obscured,
    std::optional<double> pressure,
    std::optional<double> pressureMin,
    std::optional<double> pressureMax,
    std::optional<double> distance,
    std::optional<double> distanceMax,
    std::optional<double> size,
    std::optional<double> radiusMajor,
    std::optional<double> radiusMinor,
    std::optional<double> radiusMin,
    std::optional<double> radiusMax,
    std::optional<double> orientation,
    std::optional<double> tilt,
    std::optional<bool> synthesized) const {
    return PointerScrollEvent(
        viewId.has_value()? viewId.value() : this->getViewId(),
        embedderId.has_value()? embedderId.value()
                                : this->getEmbedderId(),
        timeStamp.has_value()? timeStamp.value() : this->getTimeStamp(),
        pointer.has_value()? pointer.value() : this->getPointer(),
        kind.has_value()? kind.value() : this->getKind(),
        device.has_value()? device.value() : this->getDevice(),
        position.has_value()? position.value() : this->getPosition(),
        scrollDelta_).transformed(transform);
}

Offset PointerScrollEvent::getScrollDelta() {
    if (isTransformed) {
        assert(original != nullptr);
        assert(original->getType() == PointerEventType::kPointerScroll  ||
                original->getType() == PointerEventType::kTransPointerScroll);
        return dynamic_cast<PointerScrollEvent*>(original.get())->scrollDelta_;
    }
    return scrollDelta_;
}

class TransformedPointerScrollInertiaCancelEvent : public PointerScrollInertiaCancelEvent {
public:
    TransformedPointerScrollInertiaCancelEvent(
        int viewId = 0,
        int embedderId = 0,
        Duration timeStamp = Duration::Zero(),
        PointerDeviceKind kind = PointerDeviceKind::Mouse,
        int device = 0,
        Offset position = Offset::zero,
        std::shared_ptr<PointerEvent> original = nullptr,
        std::shared_ptr<Matrix4> transform = nullptr,
        bool isTransformed = false)
        : PointerScrollInertiaCancelEvent(viewId,
                                        embedderId,
                                        timeStamp,
                                        kind,
                                        device,
                                        position) {
        this->transform = transform;
        assert(original->getType() ==
                    PointerEventType::kPointerScrollInertiaCancel ||
                original->getType() ==
                    PointerEventType::kTransPointerScrollInertiaCancel);
        this->original = original;
        this->isTransformed = isTransformed;
    }

    virtual ~TransformedPointerScrollInertiaCancelEvent() = default;
    
    virtual PointerEventType getType() const override {
        return PointerEventType::kTransPointerScrollInertiaCancel;
    }

    std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override {
        assert(original != nullptr);
        assert(original->getType() == PointerEventType::kPointerScrollInertiaCancel ||
                original->getType() == PointerEventType::kTransPointerScrollInertiaCancel);
        return original->transformed(transform);
    }
};


PointerEventType PointerScrollInertiaCancelEvent::getType() const {
    return PointerEventType::kPointerScrollInertiaCancel;
}

std::shared_ptr<PointerEvent> PointerScrollInertiaCancelEvent::transformed(
    std::shared_ptr<Matrix4> transform) const {
    if (transform == nullptr || transform == this->transform){
        return std::make_shared<PointerScrollInertiaCancelEvent>(*this);
    }
    return std::make_shared<TransformedPointerScrollInertiaCancelEvent>(
        viewId, embedderId, timeStamp, kind, device, position,
        (original == nullptr ||
         (original->getType()!= PointerEventType::kPointerScrollInertiaCancel &&
          original->getType()!= PointerEventType::kTransPointerScrollInertiaCancel))?
            std::make_shared<PointerScrollInertiaCancelEvent>(*this) : original,
        transform, true);
}

std::shared_ptr<PointerEvent> PointerScrollInertiaCancelEvent::copyWith(
    std::optional<int> viewId,
    std::optional<int> embedderId,
    std::optional<Duration> timeStamp,
    std::optional<int> pointer,
    std::optional<PointerDeviceKind> kind,
    std::optional<int> device,
    std::optional<Offset> position,
    std::optional<Offset> delta,
    std::optional<int> buttons,
    std::optional<bool> obscured,
    std::optional<double> pressure,
    std::optional<double> pressureMin,
    std::optional<double> pressureMax,
    std::optional<double> distance,
    std::optional<double> distanceMax,
    std::optional<double> size,
    std::optional<double> radiusMajor,
    std::optional<double> radiusMinor,
    std::optional<double> radiusMin,
    std::optional<double> radiusMax,
    std::optional<double> orientation,
    std::optional<double> tilt,
    std::optional<bool> synthesized) const {
    return PointerScrollInertiaCancelEvent(
                viewId.has_value() ? viewId.value() : this->getViewId(),
                embedderId.has_value() ? embedderId.value()
                                        : this->getEmbedderId(),
                timeStamp.has_value() ? timeStamp.value()
                                        : this->getTimeStamp(),
                kind.has_value() ? kind.value() : this->getKind(),
                device.has_value() ? device.value() : this->getDevice(),
                position.has_value() ? position.value() : this->getPosition())
        .transformed(transform);
}

class TransformedPointerScaleEvent : public PointerScaleEvent {
public:
    TransformedPointerScaleEvent(int viewId = 0,
                                int embedderId = 0,
                                Duration timeStamp = Duration::Zero(),
                                PointerDeviceKind kind = PointerDeviceKind::Mouse,
                                int device = 0,
                                Offset position = Offset::zero,
                                double scale = 1.0,
                                std::shared_ptr<PointerEvent> original = nullptr,
                                std::shared_ptr<Matrix4> transform = nullptr,
                                bool isTransformed = false)
        : PointerScaleEvent(viewId,
                            embedderId,
                            timeStamp,
                            kind,
                            device,
                            position,
                            scale) {
        this->transform = transform;
        assert(original->getType() == PointerEventType::kPointerScale ||
                original->getType() == PointerEventType::kTransPointerScale);
        this->original = original;
        this->isTransformed = isTransformed;
    }

    virtual ~TransformedPointerScaleEvent() = default;

    virtual PointerEventType getType() const override {
        return PointerEventType::kTransPointerScale;
    }

    std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override {
        assert(original != nullptr);
        assert(original->getType() == PointerEventType::kPointerScale ||
                original->getType() == PointerEventType::kTransPointerScale);
        return original->transformed(transform);
    }
};

double PointerScaleEvent::getScale() {
    if (isTransformed) {
        assert(original != nullptr);
        assert(original->getType() == PointerEventType::kTransPointerScale);
        return dynamic_cast<PointerScaleEvent*>(original.get())->scale_;
    }
    return scale_;
}

PointerEventType PointerScaleEvent::getType() const {
    return PointerEventType::kPointerScale;
}

std::shared_ptr<PointerEvent> PointerScaleEvent::transformed(
    std::shared_ptr<Matrix4> transform) const {
    if (transform == nullptr || transform == this->transform){
        return std::make_shared<PointerScaleEvent>(*this);
    }
    return std::make_shared<TransformedPointerScaleEvent>(
        viewId, embedderId, timeStamp, kind, device, position, scale_,
        (original == nullptr ||
         (original->getType()!= PointerEventType::kPointerScale &&
          original->getType()!= PointerEventType::kTransPointerScale))?
            std::make_shared<PointerScaleEvent>(*this) : original,
        transform, true);
}

std::shared_ptr<PointerEvent> PointerScaleEvent::copyWith(
    std::optional<int> viewId,
    std::optional<int> embedderId,
    std::optional<Duration> timeStamp,
    std::optional<int> pointer,
    std::optional<PointerDeviceKind> kind,
    std::optional<int> device,
    std::optional<Offset> position,
    std::optional<Offset> delta,
    std::optional<int> buttons,
    std::optional<bool> obscured,
    std::optional<double> pressure,
    std::optional<double> pressureMin,
    std::optional<double> pressureMax,
    std::optional<double> distance,
    std::optional<double> distanceMax,
    std::optional<double> size,
    std::optional<double> radiusMajor,
    std::optional<double> radiusMinor,
    std::optional<double> radiusMin,
    std::optional<double> radiusMax,
    std::optional<double> orientation,
    std::optional<double> tilt,
    std::optional<bool> synthesized) const {
    return PointerScaleEvent(
                viewId.has_value() ? viewId.value() : this->getViewId(),
                embedderId.has_value() ? embedderId.value()
                                        : this->getEmbedderId(),
                timeStamp.has_value() ? timeStamp.value() : this->getTimeStamp(),
                kind.has_value() ? kind.value() : this->getKind(),
                device.has_value() ? device.value() : this->getDevice(),
                position.has_value() ? position.value() : this->getPosition(),
                scale_)
        .transformed(transform);
}

class TransformedPointerEnterEvent : public PointerEnterEvent {
public:
 TransformedPointerEnterEvent(
        int viewId = 0,
        int embedderId = 0,
        Duration timeStamp = Duration::Zero(),
        int pointer = 0,
        PointerDeviceKind kind = PointerDeviceKind::Trackpad,
        int device = 0,
        Offset position = Offset::zero,
        Offset delta = Offset::zero,
        int buttons = 0,
        bool down = false,
        bool obscured = false,
        double pressureMin = 1.0,
        double pressureMax = 1.0,
        double distance = 0.0,
        double distanceMax = 0.0,
        double size = 0.0,
        double radiusMajor = 0.0,
        double radiusMinor = 0.0,
        double radiusMin = 0.0,
        double radiusMax = 0.0,
        double orientation = 0.0,
        double tilt = 0.0,
        bool synthesized = false,
        std::shared_ptr<PointerEvent> original = nullptr,
        std::shared_ptr<Matrix4> transform = nullptr,
        bool isTransformed = false)
        : PointerEnterEvent(viewId,
                            embedderId,
                            timeStamp,
                            pointer,
                            kind,
                            device,
                            position,
                            delta,
                            buttons,
                            down,
                            obscured,
                            pressureMin,
                            pressureMax,
                            distance,
                            distanceMax,
                            size,
                            radiusMajor,
                            radiusMinor,
                            radiusMin,
                            radiusMax,
                            orientation,
                            tilt,
                            synthesized) {
        this->transform = transform;
        assert(original->getType() == PointerEventType::kPointerEnter ||
                original->getType() == PointerEventType::kTransPointerEnter);
        this->original = original;
        this->isTransformed = isTransformed;
    }

    virtual ~TransformedPointerEnterEvent() = default;
    
    PointerEventType getType() const override {
        return PointerEventType::kTransPointerEnter;
    }

    std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override {
        assert(original != nullptr);
        assert(original->getType() == PointerEventType::kPointerEnter ||
                original->getType() == PointerEventType::kTransPointerEnter);
        return original->transformed(transform);
    }
};

PointerEventType PointerEnterEvent::getType() const {
    return PointerEventType::kPointerEnter;
}

std::shared_ptr<PointerEvent> PointerEnterEvent::transformed(
    std::shared_ptr<Matrix4> transform) const {
    if (transform == nullptr || transform == this->transform){
        return std::make_shared<PointerEnterEvent>(*this);
    }
    return std::make_shared<TransformedPointerEnterEvent>(
        viewId, embedderId, timeStamp, pointer, kind, device, position, delta,
        buttons, down, obscured, pressureMin, pressureMax, distance,
        distanceMax, size, radiusMajor, radiusMinor, radiusMin, radiusMax,
        orientation, tilt, synthesized,
        (original == nullptr ||
         (original->getType()!= PointerEventType::kPointerEnter &&
          original->getType()!= PointerEventType::kTransPointerEnter))?
            std::make_shared<PointerEnterEvent>(*this) : original,
        transform, true);
}

std::shared_ptr<PointerEvent> PointerEnterEvent::copyWith(
    std::optional<int> viewId,
    std::optional<int> embedderId,
    std::optional<Duration> timeStamp,
    std::optional<int> pointer,
    std::optional<PointerDeviceKind> kind,
    std::optional<int> device,
    std::optional<Offset> position,
    std::optional<Offset> delta,
    std::optional<int> buttons,
    std::optional<bool> obscured,
    std::optional<double> pressure,
    std::optional<double> pressureMin,
    std::optional<double> pressureMax,
    std::optional<double> distance,
    std::optional<double> distanceMax,
    std::optional<double> size,
    std::optional<double> radiusMajor,
    std::optional<double> radiusMinor,
    std::optional<double> radiusMin,
    std::optional<double> radiusMax,
    std::optional<double> orientation,
    std::optional<double> tilt,
    std::optional<bool> synthesized) const {
    return PointerEnterEvent(
                viewId.has_value() ? viewId.value() : this->getViewId(),
                embedderId.has_value() ? embedderId.value()
                                        : this->getEmbedderId(),
                timeStamp.has_value() ? timeStamp.value() : this->getTimeStamp(),
                pointer.has_value() ? pointer.value() : this->getPointer(),
                kind.has_value() ? kind.value() : this->getKind(),
                device.has_value() ? device.value() : this->getDevice(),
                position.has_value() ? position.value() : this->getPosition(),
                delta.has_value()? delta.value() : this->getDelta(),
                buttons.has_value() ? buttons.value() : this->getButtons(),
                this->isDown(),
                obscured.has_value() ? obscured.value() : this->isObscured(),
                pressureMin.has_value() ? pressureMin.value()
                                        : this->getPressureMin(),
                pressureMax.has_value() ? pressureMax.value()
                                        : this->getPressureMax(),
                distance.has_value() ? distance.value() : this->getDistance(),
                distanceMax.has_value() ? distanceMax.value()
                                        : this->getDistanceMax(),
                size.has_value() ? size.value() : this->getSize(),
                radiusMajor.has_value() ? radiusMajor.value()
                                        : this->getRadiusMajor(),
                radiusMinor.has_value() ? radiusMinor.value()
                                        : this->getRadiusMinor(),
                radiusMin.has_value() ? radiusMin.value() : this->getRadiusMin(),
                radiusMax.has_value() ? radiusMax.value() : this->getRadiusMax(),
                orientation.has_value() ? orientation.value()
                                        : this->getOrientation(),
                tilt.has_value() ? tilt.value() : this->getTilt(),
                synthesized.has_value() ? synthesized.value()
                                        : this->isSynthesized())
        .transformed(transform);
}

std::shared_ptr<PointerEvent> PointerEnterEvent::fromMouseEvent(
    const PointerEvent& event) {
  return PointerEnterEvent(
             event.getViewId(), event.getEmbedderId(), event.getTimeStamp(),
             event.getPointer(), event.getKind(), event.getDevice(),
             event.getPosition(), event.getDelta(), event.getButtons(),
             event.isDown(), event.isObscured(), event.getPressureMin(),
             event.getPressureMax(), event.getDistance(),
             event.getDistanceMax(), event.getSize(), event.getRadiusMajor(),
             event.getRadiusMinor(), event.getRadiusMin(), event.getRadiusMax(),
             event.getOrientation(), event.getTilt(), event.isSynthesized())
      .transformed(event.getTransform());
}

class TransformedPointerExitEvent : public PointerExitEvent {
public:
    TransformedPointerExitEvent(
        int viewId = 0,
        int embedderId = 0,
        Duration timeStamp = Duration::Zero(),
        int pointer = 0,
        PointerDeviceKind kind = PointerDeviceKind::Trackpad,
        int device = 0,
        Offset position = Offset::zero,
        Offset delta = Offset::zero,
        int buttons = 0,
        bool down = false,
        bool obscured = false,
        double pressureMin = 1.0,
        double pressureMax = 1.0,
        double distance = 0.0,
        double distanceMax = 0.0,
        double size = 0.0,
        double radiusMajor = 0.0,
        double radiusMinor = 0.0,
        double radiusMin = 0.0,
        double radiusMax = 0.0,
        double orientation = 0.0,
        double tilt = 0.0,
        bool synthesized = false,
        std::shared_ptr<PointerEvent> original = nullptr,
        std::shared_ptr<Matrix4> transform = nullptr,
        bool isTransformed = false)
        : PointerExitEvent(viewId,
                            embedderId,
                            timeStamp,
                            pointer,
                            kind,
                            device,
                            position,
                            delta,
                            buttons,
                            down,
                            obscured,
                            pressureMin,
                            pressureMax,
                            distance,
                            distanceMax,
                            size,
                            radiusMajor,
                            radiusMinor,
                            radiusMin,
                            radiusMax,
                            orientation,
                            tilt,
                            synthesized) {
        this->transform = transform;
        assert(original->getType() == PointerEventType::kPointerEnter ||
                original->getType() == PointerEventType::kTransPointerEnter);
        this->original = original;
        this->isTransformed = isTransformed;
    }

    virtual ~TransformedPointerExitEvent() = default;
    
    PointerEventType getType() const override {
        return PointerEventType::kTransPointerExit;
    }

    std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override {
        assert(original != nullptr);
        assert(original->getType() == PointerEventType::kPointerExit ||
                original->getType() == PointerEventType::kTransPointerExit);
        return original->transformed(transform);
    }
};

PointerEventType PointerExitEvent::getType() const {
    return PointerEventType::kPointerExit;
}

std::shared_ptr<PointerEvent> PointerExitEvent::transformed(
    std::shared_ptr<Matrix4> transform) const {
    if (transform == nullptr || transform == this->transform){
        return std::make_shared<PointerExitEvent>(*this);
    }
    return std::make_shared<TransformedPointerExitEvent>(
        viewId, embedderId, timeStamp, pointer, kind, device, position, delta,
        buttons, down, obscured, pressureMin, pressureMax, distance,
        distanceMax, size, radiusMajor, radiusMinor, radiusMin, radiusMax,
        orientation, tilt, synthesized,
        (original == nullptr ||
         (original->getType()!= PointerEventType::kPointerEnter &&
          original->getType()!= PointerEventType::kTransPointerEnter))?
            std::make_shared<PointerExitEvent>(*this) : original,
        transform, true);
}

std::shared_ptr<PointerEvent> PointerExitEvent::copyWith(
    std::optional<int> viewId,
    std::optional<int> embedderId,
    std::optional<Duration> timeStamp,
    std::optional<int> pointer,
    std::optional<PointerDeviceKind> kind,
    std::optional<int> device,
    std::optional<Offset> position,
    std::optional<Offset> delta,
    std::optional<int> buttons,
    std::optional<bool> obscured,
    std::optional<double> pressure,
    std::optional<double> pressureMin,
    std::optional<double> pressureMax,
    std::optional<double> distance,
    std::optional<double> distanceMax,
    std::optional<double> size,
    std::optional<double> radiusMajor,
    std::optional<double> radiusMinor,
    std::optional<double> radiusMin,
    std::optional<double> radiusMax,
    std::optional<double> orientation,
    std::optional<double> tilt,
    std::optional<bool> synthesized) const {
    return PointerExitEvent(
                viewId.has_value() ? viewId.value() : this->getViewId(),
                embedderId.has_value() ? embedderId.value()
                                        : this->getEmbedderId(),
                timeStamp.has_value() ? timeStamp.value() : this->getTimeStamp(),
                pointer.has_value() ? pointer.value() : this->getPointer(),
                kind.has_value() ? kind.value() : this->getKind(),
                device.has_value() ? device.value() : this->getDevice(),
                position.has_value() ? position.value() : this->getPosition(),
                delta.has_value()? delta.value() : this->getDelta(),
                buttons.has_value() ? buttons.value() : this->getButtons(),
                this->isDown(),
                obscured.has_value() ? obscured.value() : this->isObscured(),
                pressureMin.has_value() ? pressureMin.value()
                                        : this->getPressureMin(),
                pressureMax.has_value() ? pressureMax.value()
                                        : this->getPressureMax(),
                distance.has_value() ? distance.value() : this->getDistance(),
                distanceMax.has_value() ? distanceMax.value()
                                        : this->getDistanceMax(),
                size.has_value() ? size.value() : this->getSize(),
                radiusMajor.has_value() ? radiusMajor.value()
                                        : this->getRadiusMajor(),
                radiusMinor.has_value() ? radiusMinor.value()
                                        : this->getRadiusMinor(),
                radiusMin.has_value() ? radiusMin.value() : this->getRadiusMin(),
                radiusMax.has_value() ? radiusMax.value() : this->getRadiusMax(),
                orientation.has_value() ? orientation.value()
                                        : this->getOrientation(),
                tilt.has_value() ? tilt.value() : this->getTilt(),
                synthesized.has_value() ? synthesized.value()
                                        : this->isSynthesized())
        .transformed(transform);
}

std::shared_ptr<PointerEvent> PointerExitEvent::fromMouseEvent(const PointerEvent& event) {
  return PointerExitEvent(
             event.getViewId(), event.getEmbedderId(), event.getTimeStamp(),
             event.getPointer(), event.getKind(), event.getDevice(),
             event.getPosition(), event.getDelta(), event.getButtons(),
             event.isDown(), event.isObscured(), event.getPressureMin(),
             event.getPressureMax(), event.getDistance(),
             event.getDistanceMax(), event.getSize(), event.getRadiusMajor(),
             event.getRadiusMinor(), event.getRadiusMin(), event.getRadiusMax(),
             event.getOrientation(), event.getTilt(), event.isSynthesized())
      .transformed(event.getTransform());
}
}  // namespace keels