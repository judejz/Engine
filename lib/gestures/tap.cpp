// tap.cpp
#include "tap.h"

namespace flutter {

TapGestureRecognizer::TapGestureRecognizer(GestureArenaManager* arena_manager)
    : OneSequenceGestureRecognizer(arena_manager) {
}

void TapGestureRecognizer::handlePointerDown(const PointerData& event) {
  down_position_ = event.position;
  down_time_ = event.timestamp;

  if (onTapDown_) {
    onTapDown_(TapDownDetails(down_position_));
  }
}

void TapGestureRecognizer::handlePointerMove(const PointerData& event) {
  if ((event.position - down_position_).distance() > kTouchSlop) {
    reject();
  }
}

void TapGestureRecognizer::handlePointerUp(const PointerData& event) {
  // Check if the pointer is released within a reasonable time
  int64_t duration = event.timestamp - down_time_;
  if (duration > kLongPressTimeout) {
    reject();
    return;
  }

  // Check if the release position is within a reasonable range
  if ((event.position - down_position_).distance() > kTouchSlop) {
    reject();
    return;
  }

  if (onTapUp_) {
    onTapUp_(TapUpDetails(event.position));
  }

  if (onTap_) {
    onTap_();
  }

  accept();
}

void TapGestureRecognizer::handlePointerCancel(const PointerData& event) {
  if (onTapCancel_) {
    onTapCancel_();
  }
  reject();
}

} // namespace flutter