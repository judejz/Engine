#include "drag.h"

namespace keels {

DragGestureRecognizer::DragGestureRecognizer(GestureArenaManager* arena_manager)
    : OneSequenceGestureRecognizer(arena_manager)
    , velocity_tracker_(std::make_unique<VelocityTracker>()) {
}

void DragGestureRecognizer::handlePointerDown(const flutter::PointerData& event) {
  start_position_ = event.position;
  last_position_ = event.position;
  
  if (onDown_) {
    onDown_(DragDownDetails(event.position));
  }
  
  velocity_tracker_->addPosition(event.timestamp, event.position);
}

void DragGestureRecognizer::handlePointerMove(const flutter::PointerData& event) {
  if (!dragging_) {
    Offset delta = event.position - start_position_;
    if (delta.distance() > kTouchSlop) {
      dragging_ = true;
      if (onStart_) {
        onStart_(DragStartDetails(event.position));
      }
    }
  }
  
  if (dragging_) {
    Offset delta = event.position - last_position_;
    if (onUpdate_) {
      onUpdate_(DragUpdateDetails(event.position, delta));
    }
  }
  
  velocity_tracker_->addPosition(event.timestamp, event.position);
  last_position_ = event.position;
}

void DragGestureRecognizer::handlePointerUp(const flutter::PointerData& event) {
  if (dragging_) {
    dragging_ = false;
    
    Velocity velocity = velocity_tracker_->getVelocity();
    if (onEnd_) {
      onEnd_(DragEndDetails(velocity));
    }
  }
  
  velocity_tracker_->addPosition(event.timestamp, event.position);
}

void DragGestureRecognizer::handlePointerCancel(const flutter::PointerData& event) {
  dragging_ = false;
  if (onCancel_) {
    onCancel_();
  }
}

} // namespace keels