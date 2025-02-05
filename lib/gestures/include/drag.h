#pragma once

#include "gesture_recognizer.h"
#include "velocity_tracker.h"

namespace keels {

struct DragDownDetails {
  Offset global_position;
  DragDownDetails(const Offset& position) : global_position(position) {}
};

struct DragStartDetails {
  Offset global_position;
  DragStartDetails(const Offset& position) : global_position(position) {}
};

struct DragUpdateDetails {
  Offset global_position;
  Offset delta;
  DragUpdateDetails(const Offset& position, const Offset& d) 
    : global_position(position), delta(d) {}
};

struct DragEndDetails {
  Velocity velocity;
  DragEndDetails(const Velocity& v) : velocity(v) {}
};

class DragGestureRecognizer : public OneSequenceGestureRecognizer {
public:
  explicit DragGestureRecognizer(GestureArenaManager* arena_manager);
  
  void onDown(std::function<void(const DragDownDetails&)> callback) {
    onDown_ = std::move(callback);
  }
  
  void onStart(std::function<void(const DragStartDetails&)> callback) {
    onStart_ = std::move(callback);
  }
  
  void onUpdate(std::function<void(const DragUpdateDetails&)> callback) {
    onUpdate_ = std::move(callback);
  }
  
  void onEnd(std::function<void(const DragEndDetails&)> callback) {
    onEnd_ = std::move(callback);
  }
  
  void onCancel(std::function<void()> callback) {
    onCancel_ = std::move(callback);
  }

protected:
  void handlePointerDown(const flutter::PointerData& event) override;
  void handlePointerMove(const flutter::PointerData& event) override;
  void handlePointerUp(const flutter::PointerData& event) override;
  void handlePointerCancel(const flutter::PointerData& event) override;

private:
  std::function<void(const DragDownDetails&)> onDown_;
  std::function<void(const DragStartDetails&)> onStart_;
  std::function<void(const DragUpdateDetails&)> onUpdate_;
  std::function<void(const DragEndDetails&)> onEnd_;
  std::function<void()> onCancel_;
  
  bool dragging_ = false;
  Offset start_position_;
  Offset last_position_;
  std::unique_ptr<VelocityTracker> velocity_tracker_;
  
  static constexpr double kMinFlingVelocity = 50.0;
  static constexpr double kMinFlingDistance = 10.0;
};

} // namespace keels