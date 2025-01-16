// double_tap.cpp
#include "double_tap.h"

namespace flutter {

DoubleTapGestureRecognizer::DoubleTapGestureRecognizer(
    GestureArenaManager* arena_manager)
    : OneSequenceGestureRecognizer(arena_manager) {
}

void DoubleTapGestureRecognizer::handlePointerDown(const PointerData& event) {
  if (first_tap_time_ == 0) {
    // 第一次点击
    first_tap_position_ = event.position;
    first_tap_time_ = event.timestamp;
    
    if (onDoubleTapDown_) {
      onDoubleTapDown_(TapDownDetails(event.position));
    }
    
    // 启动定时器等待第二次点击
    timer_ = std::make_unique<Timer>(kDoubleTapTimeout, [this]() {
      reset();
    });
    
  } else {
    // 第二次点击,检查时间和位置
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

void DoubleTapGestureRecognizer::handlePointerUp(const PointerData& event) {
  // 只需要处理down事件即可
}

void DoubleTapGestureRecognizer::handlePointerCancel(const PointerData& event) {
  reset();
}

void DoubleTapGestureRecognizer::reset() {
  first_tap_time_ = 0;
  first_tap_position_ = Offset::zero();
  timer_.reset();
}

} // namespace flutter