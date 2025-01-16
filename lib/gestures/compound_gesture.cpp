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

    // Dispatch to all child gesture recognizers
    for (auto& child : children_) {
      child->handlePointerEvent(event);
    }
  }

  void acceptGesture(int pointer) override {
    // Notify all child gesture recognizers
    for (auto& child : children_) {
      child->acceptGesture(pointer);
    }
  }

  void rejectGesture(int pointer) override {
    // Notify all child gesture recognizers
    for (auto& child : children_) {
      child->rejectGesture(pointer);
    }
  }

private:
  std::vector<std::unique_ptr<GestureRecognizer>> children_;
};

// Compound gesture that recognizes multiple gestures simultaneously
class SimultaneousGestureRecognizer : public CompoundGestureRecognizer {
public:
  void handlePointerEvent(const PointerData& event) override {
    CompoundGestureRecognizer::handlePointerEvent(event);

    // Check if all child gestures are recognized
    bool allRecognized = true;
    for (auto& child : children_) {
      if (!child->isRecognized()) {
        allRecognized = false;
        break;
      }
    }

    if (allRecognized) {
      // Trigger compound gesture callback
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