// gesture_config.cpp
#include "gesture_config.h"

namespace flutter {

class GestureConfig {
public:
  static GestureConfig& instance() {
    static GestureConfig config;
    return config;
  }
  
  // 双击配置
  struct DoubleTapConfig {
    double maxDistance = 10.0;  // 两次点击最大距离
    int maxDuration = 300;      // 两次点击最大间隔(ms)
  };
  
  // 长按配置
  struct LongPressConfig {
    int duration = 500;         // 长按触发时间(ms)
    double maxDistance = 10.0;  // 最大移动距离
  };
  
  // 拖动配置
  struct DragConfig {
    double minDistance = 10.0;  // 最小拖动距离
    double maxVelocity = 2000;  // 最大速度(px/s)
  };
  
  // 缩放配置
  struct ScaleConfig {
    double minScale = 0.5;      // 最小缩放比例
    double maxScale = 3.0;      // 最大缩放比例
  };
  
  void setDoubleTapConfig(const DoubleTapConfig& config) {
    doubleTapConfig_ = config;
  }
  
  void setLongPressConfig(const LongPressConfig& config) {
    longPressConfig_ = config;
  }
  
  void setDragConfig(const DragConfig& config) {
    dragConfig_ = config;
  }
  
  void setScaleConfig(const ScaleConfig& config) {
    scaleConfig_ = config;
  }
  
  const DoubleTapConfig& doubleTapConfig() const {
    return doubleTapConfig_;
  }
  
  const LongPressConfig& longPressConfig() const {
    return longPressConfig_;
  }
  
  const DragConfig& dragConfig() const {
    return dragConfig_;
  }
  
  const ScaleConfig& scaleConfig() const {
    return scaleConfig_;
  }
  
private:
  DoubleTapConfig doubleTapConfig_;
  LongPressConfig longPressConfig_;
  DragConfig dragConfig_;
  ScaleConfig scaleConfig_;
};

} // namespace flutter