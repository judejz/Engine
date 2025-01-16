// gesture_binding.cpp
#include "gesture_binding.h"

namespace flutter {

GestureBinding::GestureBinding() {
  arena_manager_ = std::make_unique<GestureArenaManager>();
}

void GestureBinding::handlePointerEvent(const PointerData& event) {
  switch (event.change) {
    case PointerChange::kDown:
      handlePointerDown(event);
      break;
    case PointerChange::kMove:
      handlePointerMove(event);
      break;
    case PointerChange::kUp:
      handlePointerUp(event);
      break;
    case PointerChange::kCancel:
      handlePointerCancel(event);
      break;
    default:
      break;
  }
}

void GestureBinding::handlePointerDown(const PointerData& event) {
  // 创建新的指针路由
  auto route = std::make_shared<PointerRouter>();
  pointer_routers_[event.device] = route;
  
  // 分发给所有注册的手势识别器
  for (auto* recognizer : gesture_recognizers_) {
    recognizer->addPointer(event);
  }
  
  // 关闭竞技场
  arena_manager_->close(event.device);
}

void GestureBinding::handlePointerMove(const PointerData& event) {
  auto it = pointer_routers_.find(event.device);
  if (it != pointer_routers_.end()) {
    it->second->route(event);
  }
}

void GestureBinding::handlePointerUp(const PointerData& event) {
  auto it = pointer_routers_.find(event.device);
  if (it != pointer_routers_.end()) {
    it->second->route(event);
    pointer_routers_.erase(it);
  }
}

void GestureBinding::handlePointerCancel(const PointerData& event) {
  auto it = pointer_routers_.find(event.device);
  if (it != pointer_routers_.end()) {
    it->second->route(event);
    pointer_routers_.erase(it);
  }
}

void GestureBinding::registerGestureRecognizer(GestureRecognizer* recognizer) {
  gesture_recognizers_.insert(recognizer);
}

void GestureBinding::unregisterGestureRecognizer(GestureRecognizer* recognizer) {
  gesture_recognizers_.erase(recognizer);
}

} // namespace flutter