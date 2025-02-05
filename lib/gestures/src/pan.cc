#include "pan.h"

namespace keels {

PanGestureRecognizer::PanGestureRecognizer(
    GestureArenaManager* arena_manager)
    : OneSequenceGestureRecognizer(arena_manager) {
}

void PanGestureRecognizer::handlePointerDown(const flutter::PointerData& event) {
  start_position_ = event.position;
  last_position_ = event.position;
  velocity_tracker_.addPosition(event.timestamp, event.position);
}

void PanGestureRecognizer::handlePointerMove(const flutter::PointerData& event) {
  velocity_tracker_.addPosition(event.timestamp, event.position);
  
  Offset delta = event.position - last_position_;
  if (!has_started_) {
    if (delta.distance() > kTouchSlop) {
      has_started_ = true;
      if (onPanStart_) {
        onPanStart_(PanStartDetails(
          event.position,
          start_position_
        ));
      }
    }
  } else {
    if (onPanUpdate_) {
      onPanUpdate_(PanUpdateDetails(
        event.position,
        delta,
        velocity_tracker_.getVelocity()
      ));
    }
  }
  
  last_position_ = event.position;
}

void PanGestureRecognizer::handlePointerUp(const flutter::PointerData& event) {
  if (has_started_) {
    if (onPanEnd_) {
      onPanEnd_(PanEndDetails(
        velocity_tracker_.getVelocity()
      ));
    }
  }
  reset();
}

void PanGestureRecognizer::handlePointerCancel(const flutter::PointerData& event) {
  if (has_started_ && onPanCancel_) {
    onPanCancel_();
  }
  reset();
}

void PanGestureRecognizer::reset() {
  has_started_ = false;
  start_position_ = Offset::zero();
  last_position_ = Offset::zero();
  velocity_tracker_.reset();
}

} // namespace keels