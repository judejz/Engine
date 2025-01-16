#pragma once

#include "gesture_recognizer.h"

namespace keels {

struct ScaleStartDetails {
  Offset focal_point;
  ScaleStartDetails(const Offset& point) : focal_point(point) {}
};

struct ScaleUpdateDetails {
  Offset focal_point;
  double scale;
  double rotation;
  
  ScaleUpdateDetails(const Offset& point, double s, double r)
    : focal_point(point)
    , scale(s)
    , rotation(r) {}
};

struct ScaleEndDetails {
  double velocity;
  ScaleEndDetails(double v) : velocity(v) {}
};

class ScaleGestureRecognizer : public OneSequenceGestureRecognizer {
public:
  explicit ScaleGestureRecognizer(GestureArenaManager* arena_manager);
  
  void onStart(std::function<void(const ScaleStartDetails&)> callback) {
    onStart_ = std::move(callback);
  }
  
  void onUpdate(std::function<void(const ScaleUpdateDetails&)> callback) {
    onUpdate_ = std::move(callback);
  }
  
  void onEnd(std::function<void(const ScaleEndDetails&)> callback) {
    onEnd_ = std::move(callback);
  }

protected:
  void handlePointerDown(const flutter::PointerData& event) override;
  void handlePointerMove(const flutter::PointerData& event) override;
  void handlePointerUp(const flutter::PointerData& event) override;
  void handlePointerCancel(const flutter::PointerData& event) override;

private:
  std::function<void(const ScaleStartDetails&)> onStart_;
  std::function<void(const ScaleUpdateDetails&)> onUpdate_;
  std::function<void(const ScaleEndDetails&)> onEnd_;
  
  struct PointerPanZoomData {
    Offset position;
    double scale;
    double rotation;
  };
  
  std::unordered_map<int, PointerPanZoomData> pointers_;
  bool scaling_ = false;
  Offset focal_point_;
  double scale_ = 1.0;
  double rotation_ = 0.0;
  
  void computeFocalPoint();
  void computeScale();
  void computeRotation();
};

} // namespace keels