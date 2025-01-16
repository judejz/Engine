// rotate.cpp
#include "rotate.h"

namespace flutter {

RotateGestureRecognizer::RotateGestureRecognizer(
    GestureArenaManager* arena_manager)
    : OneSequenceGestureRecognizer(arena_manager) {
}

void RotateGestureRecognizer::handlePointerDown(const PointerData& event) {
  pointers_[event.pointer] = event.position;
  
  if (pointers_.size() == 2) {
    auto points = getPoints();
    initial_line_ = points.second - points.first;
    focal_point_ = (points.first + points.second) / 2.0;
    
    if (!has_started_) {
      has_started_ = true;
      if (onRotateStart_) {
        onRotateStart_(RotateStartDetails(
          focal_point_
        ));
      }
    }
  }
}

void RotateGestureRecognizer::handlePointerMove(const PointerData& event) {
  pointers_[event.pointer] = event.position;
  
  if (pointers_.size() >= 2) {
    auto points = getPoints();
    Offset new_line = points.second - points.first;
    Offset new_focal_point = (points.first + points.second) / 2.0;
    
    double rotation = initial_line_.angleTo(new_line);
    
    if (onRotateUpdate_) {
      onRotateUpdate_(RotateUpdateDetails(
        new_focal_point,
        rotation,
        rotation - last_rotation_
      ));
    }
    
    last_rotation_ = rotation;
    focal_point_ = new_focal_point;
  }
}

void RotateGestureRecognizer::handlePointerUp(const PointerData& event) {
  pointers_.erase(event.pointer);
  
  if (has_started_ && pointers_.size() < 2) {
    if (onRotateEnd_) {
      onRotateEnd_(RotateEndDetails(
        velocity_tracker_.getVelocity()
      ));
    }
    reset();
  }
}

void RotateGestureRecognizer::handlePointerCancel(const PointerData& event) {
  pointers_.erase(event.pointer);
  
  if (has_started_ && onRotateEnd_) {
    onRotateEnd_(RotateEndDetails(Velocity::zero()));
  }
  reset();
}

void RotateGestureRecognizer::reset() {
  has_started_ = false;
  pointers_.clear();
  initial_line_ = Offset::zero();
  focal_point_ = Offset::zero();
  last_rotation_ = 0.0;
  velocity_tracker_.reset();
}

std::pair<Offset, Offset> RotateGestureRecognizer::getPoints() const {
  auto it = pointers_.begin();
  Offset first = it->second;
  ++it;
  Offset second = it->second;
  return {first, second};
}

} // namespace flutter