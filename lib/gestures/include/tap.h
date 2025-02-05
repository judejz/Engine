#pragma once

#include "gesture_recognizer.h"
#include "gesture_callbacks.h"

namespace keels {

class TapGestureRecognizer : public OneSequenceGestureRecognizer {
public:
  explicit TapGestureRecognizer(GestureArenaManager* arena_manager);
  
  void onTapDown(GestureTapDownCallback callback) { onTapDown_ = std::move(callback); }
  void onTapUp(GestureTapUpCallback callback) { onTapUp_ = std::move(callback); }
  void onTap(GestureTapCallback callback) { onTap_ = std::move(callback); }
  void onTapCancel(GestureTapCancelCallback callback) { onTapCancel_ = std::move(callback); }

protected:
  void handlePointerDown(const flutter::PointerData& event) override;
  void handlePointerMove(const flutter::PointerData& event) override;
  void handlePointerUp(const flutter::PointerData& event) override;
  void handlePointerCancel(const flutter::PointerData& event) override;

private:
  GestureTapDownCallback onTapDown_;
  GestureTapUpCallback onTapUp_;
  GestureTapCallback onTap_;
  GestureTapCancelCallback onTapCancel_;
  
  bool hasTapDown_ = false;
  Offset downPosition_;
  int primaryPointer_ = 0;
  
  static constexpr double kTouchSlop = 18.0;
  static constexpr double kTapTimeout = 500000.0; // microseconds
};

} // namespace keels