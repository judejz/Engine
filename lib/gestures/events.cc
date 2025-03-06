#include "events.h"

namespace keels {
int64_t nthMouseButton(int64_t number) {
    return (kPrimaryMouseButton << (number - 1)) & kMaxUnsignedSMI;
}

int64_t nthStylusButton(int64_t number) {
    return (kPrimaryStylusButton << (number - 1)) & kMaxUnsignedSMI;
}

int64_t smallestButton(int64_t buttons) {
    return buttons & (-buttons);
}

bool isSingleButton(int64_t buttons) {
    return buttons != 0 && (smallestButton(buttons) == buttons);
}

double computeHitSlop(PointerDeviceKind kind,
                      std::optional<DeviceGestureSettings> settings) {
    switch (kind) {
        case PointerDeviceKind::MOUSE: {
            return kPrecisePointerHitSlop;
        }
        case PointerDeviceKind::STYLUS:
        case PointerDeviceKind::INVERTEDSTYLUS:
        case PointerDeviceKind::UNKNOWN:
        case PointerDeviceKind::TOUCH:
        case PointerDeviceKind::TRACKPAD: {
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
        case PointerDeviceKind::MOUSE: {
            return kPrecisePointerPanSlop;
        }
        case PointerDeviceKind::STYLUS:
        case PointerDeviceKind::INVERTEDSTYLUS:
        case PointerDeviceKind::UNKNOWN:
        case PointerDeviceKind::TOUCH:
        case PointerDeviceKind::TRACKPAD: {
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
        case PointerDeviceKind::MOUSE: {
            return kPrecisePointerScaleSlop;
        }
        case PointerDeviceKind::STYLUS:
        case PointerDeviceKind::INVERTEDSTYLUS:
        case PointerDeviceKind::UNKNOWN:
        case PointerDeviceKind::TOUCH:
        case PointerDeviceKind::TRACKPAD: {
            return kScaleSlop;
        }
    }
    return 0.0;
}

Offset PointerEvent::getLocalPosition() const {
    if(!isTransformed_ || transform_ == nullptr) {
        return position_;
    }
    return transformPosition(transform_.get(), position_);
}

Offset PointerEvent::getLocalDelta() const {
    if (!isTransformed_ || transform_ == nullptr) {
        return delta_;
    }
    return transformDeltaViaPositions(transform_.get(), getLocalPosition(),
                                      position_, delta_);
}

Offset PointerEvent::transformPosition(const Matrix4* transform, const Offset& position) {
    if (transform == nullptr) {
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

int64_t PointerEvent::getViewId() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        return original_->viewId_;
    }
    return viewId_;
}

int64_t PointerEvent::getEmbedderId() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        return original_->embedderId_;
    }
    return embedderId_;
}

Duration PointerEvent::getTimeStamp() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        return original_->timeStamp_;
    }
    return timeStamp_;
}

int64_t PointerEvent::getPointer() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        return original_->pointer_;
    }
    return pointer_;
}

PointerDeviceKind PointerEvent::getKind() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        return original_->kind_;
    }
    return kind_;
}

int64_t PointerEvent::getDevice() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        return original_->device_;
    }
    return device_;
}

Offset PointerEvent::getPosition() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        return original_->position_;
    }
    return position_;
}

Offset PointerEvent::getDelta() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        return original_->delta_;
    }
    return delta_;
}

int64_t PointerEvent::getButtons() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        return original_->buttons_;
    }
    return buttons_;
}

bool PointerEvent::isDown() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        return original_->down_;
    }
    return down_;
}

bool PointerEvent::isObscured() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        return original_->obscured_;
    }
    return obscured_;
}

double PointerEvent::getPressure() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        return original_->pressure_;
    }
    return pressure_;
}

double PointerEvent::getPressureMin() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        return original_->pressureMin_;
    }
    return pressureMin_;
}

double PointerEvent::getPressureMax() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        return original_->pressureMax_;
    }
    return pressureMax_;
}

double PointerEvent::getDistance() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        return original_->distance_;
    }
    return distance_;
}

double PointerEvent::getDistanceMax() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        return original_->distanceMax_;
    }
    return distanceMax_;
}

double PointerEvent::getSize() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        return original_->size_;
    }
    return size_;
}

double PointerEvent::getRadiusMajor() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        return original_->radiusMajor_;
    }
    return radiusMajor_;
}

double PointerEvent::getRadiusMinor() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        return original_->radiusMinor_;
    }
    return radiusMinor_;
}

double PointerEvent::getRadiusMin() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        return original_->radiusMin_;
    }
    return radiusMin_;
}

double PointerEvent::getRadiusMax() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        return original_->radiusMax_;
    }
    return radiusMax_;
}

double PointerEvent::getOrientation() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        return original_->orientation_;
    }
    return orientation_;
}

double PointerEvent::getTilt() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        return original_->tilt_;
    }
    return tilt_;
}

int64_t PointerEvent::getPlatformData() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        return original_->platformData_;
    }
    return platformData_;
}

bool PointerEvent::isSynthesized() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        return original_->synthesized_;
    }
    return synthesized_;
}

std::shared_ptr<Matrix4> PointerEvent::getTransform() const {
    return transform_;
}

std::shared_ptr<PointerEvent> PointerEvent::getOriginal() const {
    return original_;
}

class TransformedPointerAddedEvent : public PointerAddedEvent {
public:
    TransformedPointerAddedEvent(int64_t viewId,
                                Duration timeStamp,
                                int64_t pointer,
                                PointerDeviceKind kind,
                                int64_t device,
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
                                int64_t embedderId,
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
        this->transform_ = transform;
        assert(original->getType() == PointerEventType::kPointerAdded ||
                original->getType() == PointerEventType::kTransPointerAdded);
        this->original_ = original;
        this->isTransformed_ = isTransformed;
    }

    virtual ~TransformedPointerAddedEvent() = default;
    
    PointerEventType getType() const override {
        return PointerEventType::kTransPointerAdded;
    }

    std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override {
        assert(original_ != nullptr);
        assert(original_->getType() == PointerEventType::kPointerAdded ||
               original_->getType() == PointerEventType::kTransPointerAdded);
        return original_->transformed(transform);
    }
};

PointerEventType PointerAddedEvent::getType() const {
    return PointerEventType::kPointerAdded;
}

std::shared_ptr<PointerEvent> PointerAddedEvent::copyWith(
    std::optional<int64_t> viewId,
    std::optional<int64_t> embedderId,
    std::optional<Duration> timeStamp,
    std::optional<int64_t> pointer,
    std::optional<PointerDeviceKind> kind,
    std::optional<int64_t> device,
    std::optional<Offset> position,
    std::optional<Offset> delta,
    std::optional<int64_t> buttons,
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
        .transformed(transform_);
}

std::shared_ptr<PointerEvent> PointerAddedEvent::transformed(
    std::shared_ptr<Matrix4> transform) const {
    if(transform == nullptr || transform == this->transform_){
        return std::make_shared<PointerAddedEvent>(*this);
    }
    return std::make_shared<TransformedPointerAddedEvent>(
        viewId_, timeStamp_, pointer_, kind_, device_, position_, obscured_,
        pressureMin_, pressureMax_, distance_, distanceMax_, radiusMin_, radiusMax_,
        orientation_, tilt_, embedderId_,
        (original_ == nullptr ||
         (original_->getType() != PointerEventType::kPointerAdded &&
          original_->getType() != PointerEventType::kTransPointerAdded))
            ? std::make_shared<PointerAddedEvent>(*this)
            : original_,
        transform, true);
}

class TransformedPointerRemovedEvent : public PointerRemovedEvent {
public:
    TransformedPointerRemovedEvent(int64_t viewId,
                                Duration timeStamp,
                                int64_t pointer,
                                PointerDeviceKind kind,
                                int64_t device,
                                Offset position,
                                bool obscured,
                                double pressureMin,
                                double pressureMax,
                                double distanceMax,
                                double radiusMin,
                                double radiusMax,
                                int64_t embedderId,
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
            this->transform_ = transform;
            assert(original->getType() == PointerEventType::kPointerRemoved ||
                    original->getType() == PointerEventType::kTransPointerRemoved);
            this->original_ = original;
            this->isTransformed_ = isTransformed;
        }

    virtual ~TransformedPointerRemovedEvent() = default;
    
    PointerEventType getType() const override {
        return PointerEventType::kTransPointerRemoved;
    }

    std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override {
        assert(original_ != nullptr);
        assert(original_->getType() == PointerEventType::kPointerRemoved ||
               original_->getType() == PointerEventType::kTransPointerRemoved);
        return original_->transformed(transform);
    }
};

PointerEventType PointerRemovedEvent::getType() const {
    return PointerEventType::kPointerRemoved;
}

std::shared_ptr<PointerEvent> PointerRemovedEvent::transformed(
    std::shared_ptr<Matrix4> transform) const {
    if (transform == nullptr || transform == this->transform_) {
        return std::make_shared<PointerRemovedEvent>(*this);
    }
    return std::make_shared<TransformedPointerRemovedEvent>(
        viewId_, timeStamp_, pointer_, kind_, device_, position_, obscured_,
        pressureMin_, pressureMax_, distanceMax_, radiusMin_, radiusMax_, embedderId_,
        (original_ == nullptr ||
         (original_->getType()!= PointerEventType::kPointerRemoved &&
          original_->getType()!= PointerEventType::kTransPointerRemoved)) ?
            std::make_shared<PointerRemovedEvent>(*this) : original_,
        transform, true);
}

std::shared_ptr<PointerEvent> PointerRemovedEvent::copyWith(
    std::optional<int64_t> viewId,
    std::optional<int64_t> embedderId,
    std::optional<Duration> timeStamp,
    std::optional<int64_t> pointer,
    std::optional<PointerDeviceKind> kind,
    std::optional<int64_t> device,
    std::optional<Offset> position,
    std::optional<Offset> delta,
    std::optional<int64_t> buttons,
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
            nullptr).transformed(transform_);
}

class TransformedPointerHoverEvent : public PointerHoverEvent {
public:
    TransformedPointerHoverEvent(int64_t viewId,
                                int64_t embedderId,
                                Duration timeStamp,
                                int64_t pointer,
                                PointerDeviceKind kind,
                                int64_t device,
                                Offset position,
                                Offset delta,
                                int64_t buttons,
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
        this->transform_ = transform;
        assert(original->getType() == PointerEventType::kPointerHover ||
                original->getType() == PointerEventType::kTransPointerHover);
        this->original_ = original;
        this->isTransformed_ = isTransformed;
    }

    PointerEventType getType() const override {
        return PointerEventType::kTransPointerHover;
    }

    virtual ~TransformedPointerHoverEvent() = default;
    
    std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override {
        assert(original_ != nullptr);
        assert(original_->getType() == PointerEventType::kPointerHover ||
               original_->getType() == PointerEventType::kTransPointerHover);
        return original_->transformed(transform);
    }
};

PointerEventType PointerHoverEvent::getType() const {
    return PointerEventType::kPointerHover;
}

std::shared_ptr<PointerEvent> PointerHoverEvent::transformed(
    std::shared_ptr<Matrix4> transform) const {
    if (transform == nullptr || transform == this->transform_) {
        return std::make_shared<PointerHoverEvent>(*this);
    }
    return std::make_shared<TransformedPointerHoverEvent>(
        viewId_, embedderId_, timeStamp_, pointer_, kind_, device_, position_, delta_,
        buttons_, obscured_, pressureMin_, pressureMax_, distance_, distanceMax_,
        size_, radiusMajor_, radiusMinor_, radiusMin_, radiusMax_, orientation_, tilt_,
        synthesized_,
        (original_ == nullptr ||
         (original_->getType()!= PointerEventType::kPointerHover &&
          original_->getType()!= PointerEventType::kTransPointerHover))?
            std::make_shared<PointerHoverEvent>(*this) : original_,
        transform, true);
}

std::shared_ptr<PointerEvent> PointerHoverEvent::copyWith(
    std::optional<int64_t> viewId,
    std::optional<int64_t> embedderId,
    std::optional<Duration> timeStamp,
    std::optional<int64_t> pointer,
    std::optional<PointerDeviceKind> kind,
    std::optional<int64_t> device,
    std::optional<Offset> position,
    std::optional<Offset> delta,
    std::optional<int64_t> buttons,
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
        ).transformed(transform_);
}

class TransformedPointerDownEvent : public PointerDownEvent {
public:
    TransformedPointerDownEvent(int64_t viewId,
                                int64_t embedderId,
                                Duration timeStamp,
                                int64_t pointer,
                                PointerDeviceKind kind,
                                int64_t device,
                                Offset position,
                                int64_t buttons,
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
        this->transform_ = transform;
        assert(original->getType() == PointerEventType::kPointerDown ||
                original->getType() == PointerEventType::kTransPointerDown);
        this->original_ = original;
        this->isTransformed_ = isTransformed;
    }

    virtual ~TransformedPointerDownEvent() = default;
    
    PointerEventType getType() const override {
        return PointerEventType::kTransPointerDown;
    }

    std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override {
        assert(original_ != nullptr);
        assert(original_->getType() == PointerEventType::kPointerDown ||
               original_->getType() == PointerEventType::kTransPointerDown);
        return original_->transformed(transform);
    }
};

PointerEventType PointerDownEvent::getType() const {
    return PointerEventType::kPointerDown;
}

std::shared_ptr<PointerEvent> PointerDownEvent::transformed(
    std::shared_ptr<Matrix4> transform) const {
    if (transform == nullptr || transform == this->transform_) {
        return std::make_shared<PointerDownEvent>(*this);
    }
    return std::make_shared<TransformedPointerDownEvent>(
        viewId_, embedderId_, timeStamp_, pointer_, kind_, device_, position_, buttons_,
        obscured_, pressure_, pressureMin_, pressureMax_, distanceMax_, size_,
        radiusMajor_, radiusMinor_, radiusMin_, radiusMax_, orientation_, tilt_,
        (original_ == nullptr ||
         (original_->getType()!= PointerEventType::kPointerDown &&
          original_->getType()!= PointerEventType::kTransPointerDown))?
            std::make_shared<PointerDownEvent>(*this) : original_,
        transform, true);
}

std::shared_ptr<PointerEvent> PointerDownEvent::copyWith(
    std::optional<int64_t> viewId,
    std::optional<int64_t> embedderId,
    std::optional<Duration> timeStamp,
    std::optional<int64_t> pointer,
    std::optional<PointerDeviceKind> kind,
    std::optional<int64_t> device,
    std::optional<Offset> position,
    std::optional<Offset> delta,
    std::optional<int64_t> buttons,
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
        ).transformed(transform_);
}

class TransformedPointerMoveEvent : public PointerMoveEvent {
public:
    TransformedPointerMoveEvent(int64_t viewId,
                                int64_t embedderId,
                                Duration timeStamp,
                                int64_t pointer,
                                PointerDeviceKind kind,
                                int64_t device,
                                Offset position,
                                Offset delta,
                                int64_t buttons,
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
                                int64_t platformData,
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
        this->transform_ = transform;
        assert(original->getType() == PointerEventType::kPointerMove ||
                original->getType() == PointerEventType::kTransPointerMove);
        this->original_ = original;
        this->isTransformed_ = isTransformed;
    }

    virtual ~TransformedPointerMoveEvent() = default;
    
    virtual PointerEventType getType() const override {
        return PointerEventType::kTransPointerMove;
    }

    virtual std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override {
        assert(original_ != nullptr);
        assert(original_->getType() == PointerEventType::kPointerMove ||
               original_->getType() == PointerEventType::kTransPointerMove);
        return original_->transformed(transform);
    }
};

PointerEventType PointerMoveEvent::getType() const {
    return PointerEventType::kPointerMove;
}

std::shared_ptr<PointerEvent> PointerMoveEvent::transformed(
    std::shared_ptr<Matrix4> transform) const {
    if (transform == nullptr || transform == this->transform_) {
        return std::make_shared<PointerMoveEvent>(*this);
    }
    return std::make_shared<TransformedPointerMoveEvent>(
        viewId_, embedderId_, timeStamp_, pointer_, kind_, device_, position_, delta_,
        buttons_, obscured_, pressure_, pressureMin_, pressureMax_, distanceMax_,
        size_, radiusMajor_, radiusMinor_, radiusMin_, radiusMax_, orientation_, tilt_,
        platformData_, synthesized_,
        (original_ == nullptr ||
         (original_->getType() != PointerEventType::kPointerMove &&
          original_->getType() != PointerEventType::kTransPointerMove))
            ? std::make_shared<PointerMoveEvent>(*this)
            : original_,
        transform, true);
}

std::shared_ptr<PointerEvent> PointerMoveEvent::copyWith(
    std::optional<int64_t> viewId,
    std::optional<int64_t> embedderId,
    std::optional<Duration> timeStamp,
    std::optional<int64_t> pointer,
    std::optional<PointerDeviceKind> kind,
    std::optional<int64_t> device,
    std::optional<Offset> position,
    std::optional<Offset> delta,
    std::optional<int64_t> buttons,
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
        .transformed(transform_);
}

class TransformedPointerUpEvent : public PointerUpEvent {
public:
    TransformedPointerUpEvent(int64_t viewId,
                            int64_t embedderId,
                            Duration timeStamp,
                            int64_t pointer,
                            PointerDeviceKind kind,
                            int64_t device,
                            Offset position,
                            int64_t buttons,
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
        this->transform_ = transform;
        assert(original->getType() == PointerEventType::kPointerUp ||
                original->getType() == PointerEventType::kTransPointerUp);
        this->original_ = original;
        this->isTransformed_ = isTransformed;
    }

    virtual ~TransformedPointerUpEvent() = default;
    
    virtual PointerEventType getType() const override {
        return PointerEventType::kTransPointerUp;
    }

    std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override {
        assert(original_ != nullptr);
        assert(original_->getType() == PointerEventType::kPointerUp ||
                original_->getType() == PointerEventType::kTransPointerUp);
        return original_->transformed(transform);
    }
};

PointerEventType PointerUpEvent::getType() const {
    return PointerEventType::kPointerUp;
}

std::shared_ptr<PointerEvent> PointerUpEvent::transformed(
    std::shared_ptr<Matrix4> transform) const {
    if (transform == nullptr || transform == this->transform_) {
        return std::make_shared<PointerUpEvent>(*this);
    }
    return std::make_shared<TransformedPointerUpEvent>(
        viewId_, embedderId_, timeStamp_, pointer_, kind_, device_, position_, buttons_,
        obscured_, pressure_, pressureMin_, pressureMax_, distance_, distanceMax_,
        size_, radiusMajor_, radiusMinor_, radiusMin_, radiusMax_, orientation_, tilt_,
        (original_ == nullptr ||
         (original_->getType()!= PointerEventType::kPointerUp &&
          original_->getType()!= PointerEventType::kTransPointerUp))?
            std::make_shared<PointerUpEvent>(*this) : original_,
        transform, true);
}

std::shared_ptr<PointerEvent> PointerUpEvent::copyWith(
    std::optional<int64_t> viewId,
    std::optional<int64_t> embedderId,
    std::optional<Duration> timeStamp,
    std::optional<int64_t> pointer,
    std::optional<PointerDeviceKind> kind,
    std::optional<int64_t> device,
    std::optional<Offset> position,
    std::optional<Offset> delta,
    std::optional<int64_t> buttons,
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
        .transformed(transform_);
}

class TransformedPointerPanZoomStartEvent : public PointerPanZoomStartEvent {
public:
    TransformedPointerPanZoomStartEvent(
        int64_t viewId,
        int64_t embedderId,
        Duration timeStamp,
        int64_t pointer,
        int64_t device,
        Offset position,
        bool synthesized,
        std::shared_ptr<PointerEvent> original,
        std::shared_ptr<Matrix4> transform,
        bool isTransformed)
        : PointerPanZoomStartEvent(viewId,
                                    embedderId,
                                    timeStamp,
                                    pointer,
                                    device,
                                    position,
                                    synthesized) {
        this->transform_ = transform;
        assert(original->getType() == PointerEventType::kPointerPanZoomStart ||
                original->getType() == PointerEventType::kTransPointerPanZoomStart);
        this->original_ = original;
        this->isTransformed_ = isTransformed;
    }

    virtual ~TransformedPointerPanZoomStartEvent() = default;
    
    virtual PointerEventType getType() const override {
        return PointerEventType::kTransPointerPanZoomStart;
    }

    std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override {
        assert(original_ != nullptr);
        assert(original_->getType() == PointerEventType::kPointerPanZoomStart ||
                original_->getType() == PointerEventType::kTransPointerPanZoomStart);
        return original_->transformed(transform);
    }
};

PointerEventType PointerPanZoomStartEvent::getType() const {
    return PointerEventType::kPointerPanZoomStart;
}

std::shared_ptr<PointerEvent> PointerPanZoomStartEvent::transformed(
    std::shared_ptr<Matrix4> transform) const {
    if (transform == nullptr || transform == this->transform_) {
        return std::make_shared<PointerPanZoomStartEvent>(*this);
    }
    return std::make_shared<TransformedPointerPanZoomStartEvent>(
        viewId_, embedderId_, timeStamp_, pointer_, device_, position_, synthesized_,
        (original_ == nullptr ||
         (original_->getType()!= PointerEventType::kPointerPanZoomStart &&
          original_->getType()!= PointerEventType::kTransPointerPanZoomStart))?
            std::make_shared<PointerPanZoomStartEvent>(*this) : original_,
        transform, true); 
}

std::shared_ptr<PointerEvent> PointerPanZoomStartEvent::copyWith(
    std::optional<int64_t> viewId,
    std::optional<int64_t> embedderId,
    std::optional<Duration> timeStamp,
    std::optional<int64_t> pointer,
    std::optional<PointerDeviceKind> kind,
    std::optional<int64_t> device,
    std::optional<Offset> position,
    std::optional<Offset> delta,
    std::optional<int64_t> buttons,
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
    assert(kind == std::nullopt || kind == PointerDeviceKind::TRACKPAD);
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
        .transformed(transform_);
}

class TransformedPointerPanZoomUpdateEvent : public PointerPanZoomUpdateEvent {
public:
    TransformedPointerPanZoomUpdateEvent(
        int64_t viewId,
        int64_t embedderId,
        Duration timeStamp,
        int64_t pointer,
        int64_t device,
        Offset position,
        Offset pan,
        Offset panDelta,
        double scale,
        double rotation,
        bool synthesized,
        std::shared_ptr<PointerEvent> original,
        std::shared_ptr<Matrix4> transform,
        bool isTransformed)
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
        this->transform_ = transform;
        assert(original->getType() == PointerEventType::kPointerPanZoomUpdate ||
                original->getType() == PointerEventType::kTransPointerPanZoomUpdate);
        this->original_ = original;
        this->isTransformed_ = isTransformed;
    }

    virtual ~TransformedPointerPanZoomUpdateEvent() = default;
    
    virtual PointerEventType getType() const override {
        return PointerEventType::kTransPointerPanZoomUpdate;
    }

    std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override {
        assert(original_ != nullptr);
        assert(original_->getType() == PointerEventType::kPointerPanZoomUpdate ||
                original_->getType() == PointerEventType::kTransPointerPanZoomUpdate);
        return original_->transformed(transform);
    }
};

PointerEventType PointerPanZoomUpdateEvent::getType() const {
    return PointerEventType::kPointerPanZoomUpdate;
}

std::shared_ptr<PointerEvent> PointerPanZoomUpdateEvent::transformed(
    std::shared_ptr<Matrix4> transform) const {
    if (transform == nullptr || transform == this->transform_) {
        return std::make_shared<PointerPanZoomUpdateEvent>(*this);
    }
    return std::make_shared<TransformedPointerPanZoomUpdateEvent>(
        viewId_, embedderId_, timeStamp_, pointer_, device_, position_, pan_,
        panDelta_, scale_, rotation_, synthesized_,
        (original_ == nullptr ||
         (original_->getType()!= PointerEventType::kPointerPanZoomUpdate &&
          original_->getType()!= PointerEventType::kTransPointerPanZoomUpdate))?
            std::make_shared<PointerPanZoomUpdateEvent>(*this) : original_,
        transform, true);
}

std::shared_ptr<PointerEvent> PointerPanZoomUpdateEvent::copyWith(
    std::optional<int64_t> viewId,
    std::optional<int64_t> embedderId,
    std::optional<Duration> timeStamp,
    std::optional<int64_t> pointer,
    std::optional<PointerDeviceKind> kind,
    std::optional<int64_t> device,
    std::optional<Offset> position,
    std::optional<Offset> delta,
    std::optional<int64_t> buttons,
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
    assert(kind == std::nullopt || kind == PointerDeviceKind::TRACKPAD);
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
        .transformed(transform_);
}

Offset PointerPanZoomUpdateEvent::getPan() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        assert(original_->getType() == PointerEventType::kTransPointerPanZoomUpdate);
        return static_cast<TransformedPointerPanZoomUpdateEvent*>(original_.get())->pan_;
    }
    return pan_;
}

Offset PointerPanZoomUpdateEvent::getLocalPan() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        assert(original_->getType() == PointerEventType::kTransPointerPanZoomUpdate);
        assert(transform_ != nullptr);
        return PointerEvent::transformPosition(transform_.get(), getPan());
    }
    return pan_;
}

Offset PointerPanZoomUpdateEvent::getPanDelta() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        assert(original_->getType() == PointerEventType::kTransPointerPanZoomUpdate);
        assert(transform_ != nullptr);
        return static_cast<TransformedPointerPanZoomUpdateEvent*>(original_.get())->panDelta_;
    }
    return panDelta_;
}

Offset PointerPanZoomUpdateEvent::getLocalPanDelta() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        assert(original_->getType() == PointerEventType::kTransPointerPanZoomUpdate);
        return PointerEvent::transformDeltaViaPositions(transform_.get(), getLocalPan(),
                                                        getPan(), getPanDelta());
    }
    return panDelta_;
}

double PointerPanZoomUpdateEvent::getscale() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        assert(original_->getType() == PointerEventType::kTransPointerPanZoomUpdate);
        return static_cast<TransformedPointerPanZoomUpdateEvent*>(original_.get())->scale_;
    }
    return scale_;
}

double PointerPanZoomUpdateEvent::getRotation() const {
    if (isTransformed_) {
        assert(original_ != nullptr);
        assert(original_->getType() == PointerEventType::kTransPointerPanZoomUpdate);
        return static_cast<TransformedPointerPanZoomUpdateEvent*>(original_.get())->rotation_;
    }
    return rotation_;
}

class TransformedPointerPanZoomEndEvent : public PointerPanZoomEndEvent {
public:
    TransformedPointerPanZoomEndEvent(
        int64_t viewId,
        int64_t embedderId,
        Duration timeStamp,
        int64_t pointer,
        int64_t device,
        Offset position,
        bool synthesized,
        std::shared_ptr<PointerEvent> original,
        std::shared_ptr<Matrix4> transform,
        bool isTransformed)
        : PointerPanZoomEndEvent(viewId,
                                embedderId,
                                timeStamp,
                                pointer,
                                device,
                                position,
                                synthesized) {
        this->transform_ = transform;
        assert(original->getType() == PointerEventType::kPointerPanZoomEnd ||
            original->getType() == PointerEventType::kTransPointerPanZoomEnd);
        this->original_ = original;
        this->isTransformed_ = isTransformed;
    }

    virtual ~TransformedPointerPanZoomEndEvent() = default;

    virtual PointerEventType getType() const override {
        return PointerEventType::kTransPointerPanZoomEnd;
    }

    std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override {
        assert(original_ != nullptr);
        assert(original_->getType() == PointerEventType::kPointerPanZoomEnd ||
                original_->getType() == PointerEventType::kTransPointerPanZoomEnd);
        return original_->transformed(transform);
    }
};

PointerEventType PointerPanZoomEndEvent::getType() const {
    return PointerEventType::kPointerPanZoomEnd;
}

std::shared_ptr<PointerEvent> PointerPanZoomEndEvent::transformed(
    std::shared_ptr<Matrix4> transform) const {
    if (transform == nullptr || transform == this->transform_){
        return std::make_shared<PointerPanZoomEndEvent>(*this);
    }
    return std::make_shared<TransformedPointerPanZoomEndEvent>(
        viewId_, embedderId_, timeStamp_, pointer_, device_, position_, synthesized_,
        (original_ == nullptr ||
         (original_->getType()!= PointerEventType::kPointerPanZoomEnd &&
          original_->getType()!= PointerEventType::kTransPointerPanZoomEnd))?
            std::make_shared<PointerPanZoomEndEvent>(*this) : original_,
        transform, true);
}

std::shared_ptr<PointerEvent> PointerPanZoomEndEvent::copyWith(
    std::optional<int64_t> viewId,
    std::optional<int64_t> embedderId,
    std::optional<Duration> timeStamp,
    std::optional<int64_t> pointer,
    std::optional<PointerDeviceKind> kind,
    std::optional<int64_t> device,
    std::optional<Offset> position,
    std::optional<Offset> delta,
    std::optional<int64_t> buttons,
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
    assert(kind == std::nullopt || kind == PointerDeviceKind::TRACKPAD);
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
        .transformed(transform_);
}

class TransformedPointerCancelEvent : public PointerCancelEvent {
public:
    TransformedPointerCancelEvent(
        int64_t viewId,
        int64_t embedderId,
        Duration timeStamp,
        int64_t pointer,
        PointerDeviceKind kind,
        int64_t device,
        Offset position,
        int64_t buttons,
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
        std::shared_ptr<PointerEvent> original,
        std::shared_ptr<Matrix4> transform,
        bool isTransformed)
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
        this->transform_ = transform;
        assert(original->getType() == PointerEventType::kPointerCancel ||
                original->getType() == PointerEventType::kTransPointerCancel);
        this->original_ = original;
        this->isTransformed_ = isTransformed;
    }

    virtual ~TransformedPointerCancelEvent() = default;
    
    virtual PointerEventType getType() const override {
        return PointerEventType::kTransPointerCancel;
    }

    std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override {
        assert(original_ != nullptr);
        assert(original_->getType() == PointerEventType::kPointerCancel ||
                original_->getType() == PointerEventType::kTransPointerCancel);
        return original_->transformed(transform);
    }
};

PointerEventType PointerCancelEvent::getType() const {
    return PointerEventType::kPointerCancel;
}

std::shared_ptr<PointerEvent> PointerCancelEvent::transformed(
    std::shared_ptr<Matrix4> transform) const {
    if (transform == nullptr || transform == this->transform_){
        return std::make_shared<PointerCancelEvent>(*this);
    }
    return std::make_shared<TransformedPointerCancelEvent>(
        viewId_, embedderId_, timeStamp_, pointer_, kind_, device_, position_, buttons_,
        obscured_, pressureMin_, pressureMax_, distance_, distanceMax_, size_,
        radiusMajor_, radiusMinor_, radiusMin_, radiusMax_, orientation_, tilt_,
        (original_ == nullptr ||
         (original_->getType()!= PointerEventType::kPointerCancel &&
          original_->getType()!= PointerEventType::kTransPointerCancel))?
            std::make_shared<PointerCancelEvent>(*this) : original_,
        transform, true);
}

std::shared_ptr<PointerEvent> PointerCancelEvent::copyWith(
    std::optional<int64_t> viewId,
    std::optional<int64_t> embedderId,
    std::optional<Duration> timeStamp,
    std::optional<int64_t> pointer,
    std::optional<PointerDeviceKind> kind,
    std::optional<int64_t> device,
    std::optional<Offset> position,
    std::optional<Offset> delta,
    std::optional<int64_t> buttons,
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
        .transformed(transform_);
}

class TransformedPointerScrollEvent : public PointerScrollEvent {
public:
    TransformedPointerScrollEvent(
        int64_t viewId,
        int64_t embedderId,
        Duration timeStamp,
        int64_t pointer,
        PointerDeviceKind kind,
        int64_t device,
        Offset position,
        Offset scrollDelta,
        std::shared_ptr<PointerEvent> original,
        std::shared_ptr<Matrix4> transform,
        bool isTransformed)
        : PointerScrollEvent(viewId,
                            embedderId,
                            timeStamp,
                            pointer,
                            kind,
                            device,
                            position,
                            scrollDelta) {
        this->transform_ = transform;
        assert(original->getType() == PointerEventType::kPointerScroll ||
                original->getType() == PointerEventType::kTransPointerScroll);
        this->original_ = original;
        this->isTransformed_ = isTransformed;
    }

    virtual ~TransformedPointerScrollEvent() = default;

    virtual PointerEventType getType() const override {
        return PointerEventType::kTransPointerScroll;
    }

    std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override {
        assert(original_ != nullptr);
        assert(original_->getType() == PointerEventType::kPointerScroll ||
                original_->getType() == PointerEventType::kTransPointerScroll);
        return original_->transformed(transform);
    }
};

PointerEventType PointerScrollEvent::getType() const {
    return PointerEventType::kPointerScroll;
}

std::shared_ptr<PointerEvent> PointerScrollEvent::transformed(
    std::shared_ptr<Matrix4> transform) const {
    if (transform == nullptr || transform == this->transform_){
        return std::make_shared<PointerScrollEvent>(*this);
    }
    return std::make_shared<TransformedPointerScrollEvent>(
        viewId_, embedderId_, timeStamp_, pointer_, kind_, device_, position_,
        scrollDelta_,
        (original_ == nullptr ||
         (original_->getType()!= PointerEventType::kPointerScroll &&
          original_->getType()!= PointerEventType::kTransPointerScroll))?
            std::make_shared<PointerScrollEvent>(*this) : original_,
        transform, true);
}

std::shared_ptr<PointerEvent> PointerScrollEvent::copyWith(
    std::optional<int64_t> viewId,
    std::optional<int64_t> embedderId,
    std::optional<Duration> timeStamp,
    std::optional<int64_t> pointer,
    std::optional<PointerDeviceKind> kind,
    std::optional<int64_t> device,
    std::optional<Offset> position,
    std::optional<Offset> delta,
    std::optional<int64_t> buttons,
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
        scrollDelta_).transformed(transform_);
}

Offset PointerScrollEvent::getScrollDelta() {
    if (isTransformed_) {
        assert(original_ != nullptr);
        assert(original_->getType() == PointerEventType::kPointerScroll  ||
                original_->getType() == PointerEventType::kTransPointerScroll);
        return static_cast<TransformedPointerScrollEvent*>(original_.get())->scrollDelta_;
    }
    return scrollDelta_;
}

class TransformedPointerScrollInertiaCancelEvent : public PointerScrollInertiaCancelEvent {
public:
    TransformedPointerScrollInertiaCancelEvent(
        int64_t viewId,
        int64_t embedderId,
        Duration timeStamp,
        PointerDeviceKind kind,
        int64_t device,
        Offset position,
        std::shared_ptr<PointerEvent> original,
        std::shared_ptr<Matrix4> transform,
        bool isTransformed)
        : PointerScrollInertiaCancelEvent(viewId,
                                        embedderId,
                                        timeStamp,
                                        kind,
                                        device,
                                        position) {
        this->transform_ = transform;
        assert(original->getType() ==
                    PointerEventType::kPointerScrollInertiaCancel ||
                original->getType() ==
                    PointerEventType::kTransPointerScrollInertiaCancel);
        this->original_ = original;
        this->isTransformed_ = isTransformed;
    }

    virtual ~TransformedPointerScrollInertiaCancelEvent() = default;
    
    virtual PointerEventType getType() const override {
        return PointerEventType::kTransPointerScrollInertiaCancel;
    }

    std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override {
        assert(original_ != nullptr);
        assert(original_->getType() == PointerEventType::kPointerScrollInertiaCancel ||
                original_->getType() == PointerEventType::kTransPointerScrollInertiaCancel);
        return original_->transformed(transform);
    }
};

PointerEventType PointerScrollInertiaCancelEvent::getType() const {
    return PointerEventType::kPointerScrollInertiaCancel;
}

std::shared_ptr<PointerEvent> PointerScrollInertiaCancelEvent::transformed(
    std::shared_ptr<Matrix4> transform) const {
    if (transform == nullptr || transform == this->transform_){
        return std::make_shared<PointerScrollInertiaCancelEvent>(*this);
    }
    return std::make_shared<TransformedPointerScrollInertiaCancelEvent>(
        viewId_, embedderId_, timeStamp_, kind_, device_, position_,
        (original_ == nullptr ||
         (original_->getType()!= PointerEventType::kPointerScrollInertiaCancel &&
          original_->getType()!= PointerEventType::kTransPointerScrollInertiaCancel))?
            std::make_shared<PointerScrollInertiaCancelEvent>(*this) : original_,
        transform, true);
}

std::shared_ptr<PointerEvent> PointerScrollInertiaCancelEvent::copyWith(
    std::optional<int64_t> viewId,
    std::optional<int64_t> embedderId,
    std::optional<Duration> timeStamp,
    std::optional<int64_t> pointer,
    std::optional<PointerDeviceKind> kind,
    std::optional<int64_t> device,
    std::optional<Offset> position,
    std::optional<Offset> delta,
    std::optional<int64_t> buttons,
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
        .transformed(transform_);
}

class TransformedPointerScaleEvent : public PointerScaleEvent {
public:
    TransformedPointerScaleEvent(int64_t viewId,
                                int64_t embedderId,
                                Duration timeStamp,
                                PointerDeviceKind kind,
                                int64_t device,
                                Offset position,
                                double scale,
                                std::shared_ptr<PointerEvent> original,
                                std::shared_ptr<Matrix4> transform,
                                bool isTransformed)
        : PointerScaleEvent(viewId,
                            embedderId,
                            timeStamp,
                            kind,
                            device,
                            position,
                            scale) {
        this->transform_ = transform;
        assert(original->getType() == PointerEventType::kPointerScale ||
                original->getType() == PointerEventType::kTransPointerScale);
        this->original_ = original;
        this->isTransformed_ = isTransformed;
    }

    virtual ~TransformedPointerScaleEvent() = default;

    virtual PointerEventType getType() const override {
        return PointerEventType::kTransPointerScale;
    }

    std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override {
        assert(original_ != nullptr);
        assert(original_->getType() == PointerEventType::kPointerScale ||
                original_->getType() == PointerEventType::kTransPointerScale);
        return original_->transformed(transform);
    }
};

double PointerScaleEvent::getScale() {
    if (isTransformed_) {
        assert(original_ != nullptr);
        assert(original_->getType() == PointerEventType::kTransPointerScale);
        return static_cast<TransformedPointerScaleEvent*>(original_.get())->scale_;
    }
    return scale_;
}

PointerEventType PointerScaleEvent::getType() const {
    return PointerEventType::kPointerScale;
}

std::shared_ptr<PointerEvent> PointerScaleEvent::transformed(
    std::shared_ptr<Matrix4> transform) const {
    if (transform == nullptr || transform == this->transform_){
        return std::make_shared<PointerScaleEvent>(*this);
    }
    return std::make_shared<TransformedPointerScaleEvent>(
        viewId_, embedderId_, timeStamp_, kind_, device_, position_, scale_,
        (original_ == nullptr ||
         (original_->getType()!= PointerEventType::kPointerScale &&
          original_->getType()!= PointerEventType::kTransPointerScale))?
            std::make_shared<PointerScaleEvent>(*this) : original_,
        transform, true);
}

std::shared_ptr<PointerEvent> PointerScaleEvent::copyWith(
    std::optional<int64_t> viewId,
    std::optional<int64_t> embedderId,
    std::optional<Duration> timeStamp,
    std::optional<int64_t> pointer,
    std::optional<PointerDeviceKind> kind,
    std::optional<int64_t> device,
    std::optional<Offset> position,
    std::optional<Offset> delta,
    std::optional<int64_t> buttons,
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
        .transformed(transform_);
}

class TransformedPointerEnterEvent : public PointerEnterEvent {
public:
 TransformedPointerEnterEvent(
        int64_t viewId,
        int64_t embedderId,
        Duration timeStamp,
        int64_t pointer,
        PointerDeviceKind kind,
        int64_t device,
        Offset position,
        Offset delta,
        int64_t buttons,
        bool down,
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
        this->transform_ = transform;
        assert(original->getType() == PointerEventType::kPointerEnter ||
                original->getType() == PointerEventType::kTransPointerEnter);
        this->original_ = original;
        this->isTransformed_ = isTransformed;
    }

    virtual ~TransformedPointerEnterEvent() = default;
    
    PointerEventType getType() const override {
        return PointerEventType::kTransPointerEnter;
    }

    std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override {
        assert(original_ != nullptr);
        assert(original_->getType() == PointerEventType::kPointerEnter ||
                original_->getType() == PointerEventType::kTransPointerEnter);
        return original_->transformed(transform);
    }
};

PointerEventType PointerEnterEvent::getType() const {
    return PointerEventType::kPointerEnter;
}

std::shared_ptr<PointerEvent> PointerEnterEvent::transformed(
    std::shared_ptr<Matrix4> transform) const {
    if (transform == nullptr || transform == this->transform_){
        return std::make_shared<PointerEnterEvent>(*this);
    }
    bool flag = isFromMouseEvent_ ? false : true;
    return std::make_shared<TransformedPointerEnterEvent>(
        viewId_, embedderId_, timeStamp_, pointer_, kind_, device_, position_, delta_,
        buttons_, down_, obscured_, pressureMin_, pressureMax_, distance_,
        distanceMax_, size_, radiusMajor_, radiusMinor_, radiusMin_, radiusMax_,
        orientation_, tilt_, synthesized_,
        (original_ == nullptr ||
         (original_->getType()!= PointerEventType::kPointerEnter &&
          original_->getType()!= PointerEventType::kTransPointerEnter))?
            std::make_shared<PointerEnterEvent>(*this) : original_,
        transform, flag);
}

std::shared_ptr<PointerEvent> PointerEnterEvent::copyWith(
    std::optional<int64_t> viewId,
    std::optional<int64_t> embedderId,
    std::optional<Duration> timeStamp,
    std::optional<int64_t> pointer,
    std::optional<PointerDeviceKind> kind,
    std::optional<int64_t> device,
    std::optional<Offset> position,
    std::optional<Offset> delta,
    std::optional<int64_t> buttons,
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
        .transformed(transform_);
}

void PointerEnterEvent::setIsFromMouseEvent(bool isFromMouseEvent) {
    isFromMouseEvent_ = isFromMouseEvent;
}

std::shared_ptr<PointerEvent> PointerEnterEvent::fromMouseEvent(
    const PointerEvent& event) {
   auto pe = PointerEnterEvent(
             event.getViewId(), event.getEmbedderId(), event.getTimeStamp(),
             event.getPointer(), event.getKind(), event.getDevice(),
             event.getPosition(), event.getDelta(), event.getButtons(),
             event.isDown(), event.isObscured(), event.getPressureMin(),
             event.getPressureMax(), event.getDistance(),
             event.getDistanceMax(), event.getSize(), event.getRadiusMajor(),
             event.getRadiusMinor(), event.getRadiusMin(), event.getRadiusMax(),
             event.getOrientation(), event.getTilt(), event.isSynthesized());
    pe.setIsFromMouseEvent(true);
    return pe.transformed(event.getTransform());
}

class TransformedPointerExitEvent : public PointerExitEvent {
public:
    TransformedPointerExitEvent(
        int64_t viewId,
        int64_t embedderId,
        Duration timeStamp,
        int64_t pointer,
        PointerDeviceKind kind,
        int64_t device,
        Offset position,
        Offset delta,
        int64_t buttons,
        bool down,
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
        this->transform_ = transform;
        assert(original->getType() == PointerEventType::kPointerExit ||
                original->getType() == PointerEventType::kTransPointerExit);
        this->original_ = original;
        this->isTransformed_ = isTransformed;
    }

    virtual ~TransformedPointerExitEvent() = default;
    
    PointerEventType getType() const override {
        return PointerEventType::kTransPointerExit;
    }

    std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override {
        assert(original_ != nullptr);
        assert(original_->getType() == PointerEventType::kPointerExit ||
                original_->getType() == PointerEventType::kTransPointerExit);
        return original_->transformed(transform);
    }
};

PointerEventType PointerExitEvent::getType() const {
    return PointerEventType::kPointerExit;
}

std::shared_ptr<PointerEvent> PointerExitEvent::transformed(
    std::shared_ptr<Matrix4> transform) const {
    if (transform == nullptr || transform == this->transform_){
        return std::make_shared<PointerExitEvent>(*this);
    }
    bool flag = isFromMouseEvent_ ? false : true;
    return std::make_shared<TransformedPointerExitEvent>(
        viewId_, embedderId_, timeStamp_, pointer_, kind_, device_, position_, delta_,
        buttons_, down_, obscured_, pressureMin_, pressureMax_, distance_,
        distanceMax_, size_, radiusMajor_, radiusMinor_, radiusMin_, radiusMax_,
        orientation_, tilt_, synthesized_,
        (original_ == nullptr ||
         (original_->getType()!= PointerEventType::kPointerEnter &&
          original_->getType()!= PointerEventType::kTransPointerEnter))?
            std::make_shared<PointerExitEvent>(*this) : original_,
        transform, flag);
}

void PointerExitEvent::setIsFromMouseEvent(bool isFromMouseEvent) {
    isFromMouseEvent_ = isFromMouseEvent;
}

std::shared_ptr<PointerEvent> PointerExitEvent::copyWith(
    std::optional<int64_t> viewId,
    std::optional<int64_t> embedderId,
    std::optional<Duration> timeStamp,
    std::optional<int64_t> pointer,
    std::optional<PointerDeviceKind> kind,
    std::optional<int64_t> device,
    std::optional<Offset> position,
    std::optional<Offset> delta,
    std::optional<int64_t> buttons,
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
        .transformed(transform_);
}

std::shared_ptr<PointerEvent> PointerExitEvent::fromMouseEvent(const PointerEvent& event) {
  auto pe =  PointerExitEvent(
             event.getViewId(), event.getEmbedderId(), event.getTimeStamp(),
             event.getPointer(), event.getKind(), event.getDevice(),
             event.getPosition(), event.getDelta(), event.getButtons(),
             event.isDown(), event.isObscured(), event.getPressureMin(),
             event.getPressureMax(), event.getDistance(),
             event.getDistanceMax(), event.getSize(), event.getRadiusMajor(),
             event.getRadiusMinor(), event.getRadiusMin(), event.getRadiusMax(),
             event.getOrientation(), event.getTilt(), event.isSynthesized());
    pe.setIsFromMouseEvent(true);
    return pe.transformed(event.getTransform());
}

bool PointerEvent::operator==(const PointerEvent& other) const {
    return viewId_ == other.viewId_ &&
           embedderId_ == other.embedderId_ &&
           timeStamp_ == other.timeStamp_ &&
           pointer_ == other.pointer_ &&
           kind_ == other.kind_ &&
           device_ == other.device_ &&
           position_ == other.position_ &&
           delta_ == other.delta_ &&
           buttons_ == other.buttons_ &&
           down_ == other.down_ &&
           obscured_ == other.obscured_ &&
           pressure_ == other.pressure_ &&
           pressureMin_ == other.pressureMin_ &&
           pressureMax_ == other.pressureMax_ &&
           distance_ == other.distance_ &&
           distanceMax_ == other.distanceMax_ &&
           size_ == other.size_ &&
           radiusMajor_ == other.radiusMajor_ &&
           radiusMinor_ == other.radiusMinor_ &&
           radiusMin_ == other.radiusMin_ &&
           radiusMax_ == other.radiusMax_ &&
           orientation_ == other.orientation_ &&
           tilt_ == other.tilt_ &&
           synthesized_ == other.synthesized_;
}
}  // namespace keels