#include "resampler.h"
#include "events.h"

namespace keels {
void PointerEventResampler::addEvent(std::shared_ptr<PointerEvent> event) {
  queuedEvents_.push_back(event);
}

void PointerEventResampler::sample(const Duration& sampleTime,
                                   const Duration& nextSampleTime,
                                   HandleEventCallback callback) {
  processPointerEvents(sampleTime);
  dequeueAndSampleNonHoverOrMovePointerEventsUntil(sampleTime, nextSampleTime,
                                                   callback);

  if (isTracked_) {
    samplePointerPosition(sampleTime, callback);
  }
}

void PointerEventResampler::stop(HandleEventCallback callback) {
  while (!queuedEvents_.empty()) {
    callback(queuedEvents_.front());
    queuedEvents_.pop_front();
  }
  pointerIdentifier_ = 0;
  isDown_ = false;
  isTracked_ = false;
  position_ = Offset::zero;
  next_ = nullptr;
  last_ = nullptr;
}

bool PointerEventResampler::IsDown() const {
  return isDown_;
}

bool PointerEventResampler::IsTracked() const {
  return isTracked_;
}

bool PointerEventResampler::hasPendingEvents() const {
  return queuedEvents_.size() > 0;
}

std::shared_ptr<PointerEvent> PointerEventResampler::toHoverEvent(
    std::shared_ptr<PointerEvent> event,
    const Offset& position,
    const Offset& delta,
    const Duration& timeStamp,
    int64_t buttons) {
  return std::make_shared<PointerHoverEvent>(
      event->getViewId(),       // viewId
      event->getEmbedderId(),   // embedderId
      timeStamp,                // timeStamp
      event->getPointer(),      // pointer
      event->getKind(),         // kind
      event->getDevice(),       // device
      position,                 // position
      delta,                    // delta
      event->getButtons(),      // buttons
      event->isObscured(),      // obscured
      event->getPressureMin(),  // pressureMin
      event->getPressureMax(),  // pressureMax
      event->getDistance(),     // distance
      event->getDistanceMax(),  // distanceMax
      event->getSize(),         // size
      event->getRadiusMajor(),  // radiusMajor
      event->getRadiusMinor(),  // radiusMinor
      event->getRadiusMin(),    // radiusMin
      event->getRadiusMax(),    // radiusMax
      event->getOrientation(),  // orientation
      event->getTilt(),         // tilt
      event->isSynthesized()    // synthesized
  );
}

std::shared_ptr<PointerEvent> PointerEventResampler::toMoveEvent(
    std::shared_ptr<PointerEvent> event,
    const Offset& position,
    const Offset& delta,
    int64_t pointerIdentifier,
    const Duration& timeStamp,
    int64_t buttons)
{
  return std::make_shared<PointerMoveEvent>(
      event->getViewId(),        // viewId
      event->getEmbedderId(),    // embedderId
      timeStamp,                 // timeStamp
      pointerIdentifier,         // pointer
      event->getKind(),          // kind
      event->getDevice(),        // device
      position,                  // position
      delta,                     // delta
      buttons,                   // buttons
      event->isObscured(),       // obscured
      event->getPressureMin(),   // pressureMin
      event->getPressureMax(),   // pressureMax
      event->getDistance(),      // distance
      event->getDistanceMax(),   // distanceMax
      event->getSize(),          // size
      event->getRadiusMajor(),   // radiusMajor
      event->getRadiusMinor(),   // radiusMinor
      event->getRadiusMin(),     // radiusMin
      event->getRadiusMax(),     // radiusMax
      event->getOrientation(),   // orientation
      event->getTilt(),          // tilt
      event->getPlatformData(),  // platformData
      event->isSynthesized()     // synthesized
  );
}

std::shared_ptr<PointerEvent> PointerEventResampler::toMoveOrHoverEvent(
     std::shared_ptr<PointerEvent> event,
     const Offset& position,
     const Offset& delta,
     int64_t pointerIdentifier,
     const Duration& timeStamp,
     bool isdown,
     int64_t buttons){
    return isdown?
        toMoveEvent(event, position, delta, pointerIdentifier, timeStamp, buttons) :
        toHoverEvent(event, position, delta, timeStamp, buttons);
}

Offset PointerEventResampler::positionAt(const Duration& sampleTime) {
    double x = next_ != nullptr ? next_->getPosition().dx()  : 0.0;
    double y = next_ != nullptr ? next_->getPosition().dy()  : 0.0;

    const auto& nextTimeStamp = next_ ? next_->getTimeStamp() : Duration::Zero();
    const auto& lastTimeStamp = last_ ? last_->getTimeStamp() : Duration::Zero();
    
    if (nextTimeStamp > sampleTime && nextTimeStamp > lastTimeStamp) {
        const double interval = 
            static_cast<double>((nextTimeStamp - lastTimeStamp).inMicroseconds());
        const double scalar = 
            static_cast<double>((sampleTime - lastTimeStamp).inMicroseconds()) / interval;
        
        const double lastX = last_ ? last_->getPosition().dx()  : 0.0;
        const double lastY = last_ ? last_->getPosition().dy()  : 0.0;
        
        x = lastX + (x - lastX) * scalar;
        y = lastY + (y - lastY) * scalar;
    }
    return Offset{x, y};
}

void PointerEventResampler::processPointerEvents(const Duration& sampleTime) {
  for (auto& event : queuedEvents_) {
    // Update both `last` and `next` pointer event if time stamp is older
    // or equal to `sampleTime`.
    if (event->getTimeStamp() <= sampleTime || last_ == nullptr) {
      last_ = event;
      next_ = event;
      continue;
    }

    // Update only `next` pointer event if time stamp is more recent than
    // `sampleTime` and next event is not already more recent.
    Duration nextTimeStamp = next_ ? next_->getTimeStamp() : Duration::Zero();
    if (nextTimeStamp < sampleTime) {
      next_ = event;
      break;
    }
  }
}

void PointerEventResampler::dequeueAndSampleNonHoverOrMovePointerEventsUntil(
    const Duration& sampleTime,
    const Duration& nextSampleTime,
    HandleEventCallback callback) {
  Duration endTime = sampleTime;

  // Scan queued events to determine end time.
  for (const auto& event : queuedEvents_) {
    // Potentially stop dispatching events if more recent than `sampleTime`.
    if (event->getTimeStamp() <= sampleTime) {
      continue;
    }
    // Definitely stop if more recent than `nextSampleTime`.
    if (event->getTimeStamp() >= nextSampleTime) {
      break;
    }
    // Update `endTime` to allow early processing of up and removed
    // events as this improves resampling of these events, which is
    // important for fling animations.
    if (event->getType() == PointerEventType::kPointerUp ||
        event->getType() == PointerEventType::kTransPointerUp ||
        event->getType() == PointerEventType::kPointerRemoved ||
        event->getType() == PointerEventType::kTransPointerRemoved) {
      endTime = event->getTimeStamp();
      continue;
    }

    // Stop if event is not move or hover.
    if (event->getType() != PointerEventType::kPointerRemoved &&
        event->getType() != PointerEventType::kTransPointerRemoved &&
        event->getType() != PointerEventType::kPointerHover &&
        event->getType() != PointerEventType::kTransPointerHover) {
      break;
    }
  }

  while (!queuedEvents_.empty()) {
    std::shared_ptr<PointerEvent> event = queuedEvents_.front();

    // Stop dispatching events if more recent than `endTime`.
    if (event->getTimeStamp() > endTime) {
      break;
    }

    bool wasTracked = isTracked_;
    bool wasDown = isDown_;
    int hadButtons = hasButtons_;

    // Update pointer state.
    isTracked_ = event->getType() != PointerEventType::kPointerRemoved &&
                 event->getType() != PointerEventType::kTransPointerRemoved;
    isDown_ = event->isDown();
    hasButtons_ = event->getButtons();

    // Position at `sampleTime`.
    Offset position = positionAt(sampleTime);

    // Initialize position if we are starting to track this pointer.
    if (isTracked_ && !wasTracked) {
      position_ = position;
    }

    // Current pointer identifier.
    int pointerIdentifier = event->getPointer();

    // Initialize pointer identifier for `move` events.
    // Identifier is expected to be the same while `down`.
    assert(!wasDown || pointerIdentifier_ == pointerIdentifier);
    pointerIdentifier_ = pointerIdentifier;

    // Skip `move` and `hover` events as they are automatically
    // generated when the position has changed.
    if (event->getType() != PointerEventType::kPointerRemoved &&
        event->getType() != PointerEventType::kTransPointerRemoved &&
        event->getType() != PointerEventType::kPointerHover &&
        event->getType() != PointerEventType::kTransPointerHover) {
      // Add synthetics `move` or `hover` event if position has changed.
      //
      // Devices without `hover` events are expected to always have
      // `add` and `down` events with the same position and this logic will
      // therefore never produce `hover` events.
      if (position != position_) {
        Offset delta = position - position_;
        callback(toMoveOrHoverEvent(event, position, delta, pointerIdentifier_,
                                    sampleTime, wasDown, hadButtons));
        position_ = position;
      }
      callback(event->copyWith(
          std::nullopt,                           // viewId
          std::nullopt,                           // embedderId
          std::make_optional(sampleTime),         // timeStamp
          std::make_optional(pointerIdentifier),  // pointer
          std::nullopt,                           // kind
          std::nullopt,                           // device
          std::make_optional(position),           // position
          std::make_optional(Offset::zero),     // delta
          std::nullopt,                           // buttons
          std::nullopt,                           // obscured
          std::nullopt,                           // pressure
          std::nullopt,                           // pressureMin
          std::nullopt,                           // pressureMax
          std::nullopt,                           // distance
          std::nullopt,                           // distanceMax
          std::nullopt,                           // size
          std::nullopt,                           // radiusMajor
          std::nullopt,                           // radiusMinor
          std::nullopt,                           // radiusMin
          std::nullopt,                           // radiusMax
          std::nullopt,                           // orientation
          std::nullopt,                           // tilt
          std::nullopt                            // synthesized
          ));
    }
    queuedEvents_.pop_front();
  }
}

void PointerEventResampler::samplePointerPosition(
    const Duration& sampleTime,
    HandleEventCallback callback) {
  // Position at `sampleTime`.
  Offset position = positionAt(sampleTime);

  // Add `move` or `hover` events if position has changed.
  std::shared_ptr<PointerEvent> next = next_;
  if (position != position_ && next != nullptr) {
    Offset delta = position - position_;
    callback(toMoveOrHoverEvent(next, position, delta, pointerIdentifier_,
                                sampleTime, isDown_, hasButtons_));
    position_ = position;
  }
}
}  // namespace keels