#include "scale.h"

namespace keels {

ScaleGestureRecognizer::ScaleGestureRecognizer(
    GestureArenaManager* arena_manager)
    : OneSequenceGestureRecognizer(arena_manager) {
}

void ScaleGestureRecognizer::handlePointerDown(const flutter::PointerData& event) {
  pointers_[event.pointer] = event.position;

  if (pointers_.size() == 1) {
    // First finger down
    focal_point_ = event.position;
    start_focal_point_ = event.position;
  } else if (pointers_.size() == 2) {
    // Second finger down, start scaling
    auto points = getPoints();
    initial_span_ = (points.second - points.first).distance();
    initial_span_vector_ = points.second - points.first;

    if (!has_started_) {
      has_started_ = true;
      if (onScaleStart_) {
        onScaleStart_(ScaleStartDetails(
          focal_point_,
          pointers_.size()
        ));
      }
    }
  }
}

void ScaleGestureRecognizer::handlePointerMove(const flutter::PointerData& event) {
  pointers_[event.pointer] = event.position;

  if (pointers_.size() >= 2) {
    auto points = getPoints();
    Offset new_focal_point = (points.first + points.second) / 2.0;
    double new_span = (points.second - points.first).distance();
    Offset new_span_vector = points.second - points.first;

    double scale = initial_span_ > 0 ? new_span / initial_span_ : 1.0;
    double rotation = initial_span_vector_.angleTo(new_span_vector);

    if (onScaleUpdate_) {
      onScaleUpdate_(ScaleUpdateDetails(
        new_focal_point,
        scale,
        rotation,
        new_focal_point - focal_point_,
        pointers_.size()
      ));
    }

    focal_point_ = new_focal_point;
  }
}

void ScaleGestureRecognizer::handlePointerUp(const flutter::PointerData& event) {
  pointers_.erase(event.pointer);

  if (has_started_ && pointers_.size() < 2) {
    if (onScaleEnd_) {
      onScaleEnd_(ScaleEndDetails(
        velocity_tracker_.getVelocity()
      ));
    }
    reset();
  }
}

void ScaleGestureRecognizer::handlePointerCancel(const flutter::PointerData& event) {
  pointers_.erase(event.pointer);

  if (has_started_ && onScaleEnd_) {
    onScaleEnd_(ScaleEndDetails(Velocity::zero()));
  }
  reset();
}

void ScaleGestureRecognizer::reset() {
  has_started_ = false;
  pointers_.clear();
  initial_span_ = 0.0;
  initial_span_vector_ = Offset::zero();
  focal_point_ = Offset::zero();
  start_focal_point_ = Offset::zero();
  velocity_tracker_.reset();
}

std::pair<Offset, Offset> ScaleGestureRecognizer::getPoints() const {
  // Get the first two touch points
  auto it = pointers_.begin();
  Offset first = it->second;
  ++it;
  Offset second = it->second;
  return {first, second};
}

} // namespace keels