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
  // 检查是否在合理时间内抬起
  int64_t duration = event.timestamp - down_time_;
  if (duration > kLongPressTimeout) {
    reject();
    return;
  }
  
  // 检查抬起位置是否在合理范围内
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