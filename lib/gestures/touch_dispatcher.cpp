// touch_dispatcher.cpp
#include "touch_dispatcher.h"

namespace flutter {

class TouchDispatcher {
public:
  void addTarget(GestureRecognizer* recognizer) {
    targets_.push_back(recognizer);
  }
  
  void removeTarget(GestureRecognizer* recognizer) {
    auto it = std::find(targets_.begin(), targets_.end(), recognizer);
    if (it != targets_.end()) {
      targets_.erase(it);
    }
  }
  
  void dispatchTouchEvent(const PointerData& event) {
    switch (event.change) {
      case PointerChange::kDown:
        // 开始新的触摸序列
        active_pointers_.insert(event.pointer);
        break;
        
      case PointerChange::kUp:
      case PointerChange::kCancel:
        active_pointers_.erase(event.pointer);
        break;
        
      default:
        break;
    }
    
    // 使用线程池并行分发事件
    ThreadPool::instance().parallel_for(
        targets_.begin(),
        targets_.end(),
        [&](GestureRecognizer* target) {
          target->handlePointerEvent(event);
        });
    
    // 如果所有触摸点都抬起,清理状态
    if (active_pointers_.empty()) {
      cleanup();
    }
  }
  
private:
  void cleanup() {
    // 清理状态
    for (auto* target : targets_) {
      target->reset();
    }
  }
  
  std::vector<GestureRecognizer*> targets_;
  std::unordered_set<int> active_pointers_;
};

} // namespace flutter