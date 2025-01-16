// compound_gesture.cpp
#include "compound_gesture.h"

namespace flutter {

class CompoundGestureRecognizer : public GestureRecognizer {
public:
  void addChild(std::unique_ptr<GestureRecognizer> child) {
    children_.push_back(std::move(child));
  }
  
  void handlePointerEvent(const PointerData& event) override {
    switch (event.change) {
      case PointerChange::kDown:
        startTrackingPointer(event.pointer);
        break;
        
      case PointerChange::kUp:
      case PointerChange::kCancel:
        stopTrackingPointer(event.pointer);
        break;
        
      default:
        break;
    }
    
    // 分发给所有子手势识别器
    for (auto& child : children_) {
      child->handlePointerEvent(event);
    }
  }
  
  void acceptGesture(int pointer) override {
    // 通知所有子手势识别器
    for (auto& child : children_) {
      child->acceptGesture(pointer);
    }
  }
  
  void rejectGesture(int pointer) override {
    // 通知所有子手势识别器
    for (auto& child : children_) {
      child->rejectGesture(pointer);
    }
  }
  
private:
  std::vector<std::unique_ptr<GestureRecognizer>> children_;
};

// 同时识别多个手势的组合手势
class SimultaneousGestureRecognizer : public CompoundGestureRecognizer {
public:
  void handlePointerEvent(const PointerData& event) override {
    CompoundGestureRecognizer::handlePointerEvent(event);
    
    // 检查是否所有子手势都已识别
    bool allRecognized = true;
    for (auto& child : children_) {
      if (!child->isRecognized()) {
        allRecognized = false;
        break;
      }
    }
    
    if (allRecognized) {
      // 触发组合手势回调
      if (onGestureRecognized_) {
        onGestureRecognized_();
      }
    }
  }
  
  void setOnGestureRecognized(std::function<void()> callback) {
    onGestureRecognized_ = std::move(callback);
  }
  
private:
  std::function<void()> onGestureRecognized_;
};

} // namespace flutter