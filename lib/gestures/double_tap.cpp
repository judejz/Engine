#include "double_tap.h"

namespace keels {

DoubleTapGestureRecognizer::DoubleTapGestureRecognizer(
    GestureArenaManager* arena_manager)
    : OneSequenceGestureRecognizer(arena_manager) {
}

void DoubleTapGestureRecognizer::handlePointerDown(const flutter::PointerData& event) {
  if (first_tap_time_ == 0) {
    // First tap
    first_tap_position_ = event.position;
    first_tap_time_ = event.timestamp;

    if (onDoubleTapDown_) {
      onDoubleTapDown_(TapDownDetails(event.position));
    }

    // Start timer to wait for the second tap
    timer_ = FakeAsync::getInstance().scheduleTimer(
        kDoubleTapTimeout, [this]() { this->reset(); });

  } else {
    // Second tap, check time and position
    int64_t time_delta = event.timestamp - first_tap_time_;
    double distance = (event.position - first_tap_position_).distance();

    if (time_delta <= kDoubleTapTimeout && distance <= kDoubleTapSlop) {
      if (onDoubleTap_) {
        onDoubleTap_();
      }
      accept();
    }

    reset();
  }
}

void DoubleTapGestureRecognizer::handlePointerUp(const flutter::PointerData& event) {
  // Only need to handle down events
}

void DoubleTapGestureRecognizer::handlePointerCancel(const flutter::PointerData& event) {
  reset();
}

void DoubleTapGestureRecognizer::reset() {
  first_tap_time_ = 0;
  first_tap_position_ = Offset::zero;
  timer_.reset();
}

} // namespace keels