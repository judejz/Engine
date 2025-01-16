// gesture_monitor.cpp
#include "gesture_monitor.h"

namespace flutter {

class GestureMonitor {
public:
  static GestureMonitor& instance() {
    static GestureMonitor monitor;
    return monitor;
  }
  
  void beginFrame() {
    frameStartTime_ = std::chrono::steady_clock::now();
  }
  
  void endFrame() {
    auto duration = std::chrono::steady_clock::now() - frameStartTime_;
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(duration);
    
    frameTimes_.push_back(ms.count());
    if (frameTimes_.size() > maxSamples_) {
      frameTimes_.pop_front();
    }
    
    // 检查性能
    checkPerformance();
  }
  
  void recordGestureLatency(const std::string& gesture, int latencyMs) {
    gestureLatencies_[gesture].push_back(latencyMs);
    if (gestureLatencies_[gesture].size() > maxSamples_) {
      gestureLatencies_[gesture].pop_front();
    }
  }
  
  double getAverageFrameTime() const {
    if (frameTimes_.empty()) return 0.0;
    
    double sum = 0.0;
    for (int time : frameTimes_) {
      sum += time;
    }
    return sum / frameTimes_.size();
  }
  
  double getAverageGestureLatency(const std::string& gesture) const {
    auto it = gestureLatencies_.find(gesture);
    if (it == gestureLatencies_.end() || it->second.empty()) {
      return 0.0;
    }
    
    double sum = 0.0;
    for (int latency : it->second) {
      sum += latency;
    }
    return sum / it->second.size();
  }
  
private:
  void checkPerformance() {
    double avgFrameTime = getAverageFrameTime();
    if (avgFrameTime > 16.0) {  // 60fps = 16.67ms/frame
      LOG(WARNING) << "Frame time too high: " << avgFrameTime << "ms";
    }
    
    for (const auto& pair : gestureLatencies_) {
      double avgLatency = getAverageGestureLatency(pair.first);
      if (avgLatency > 100.0) {  // 100ms latency threshold
        LOG(WARNING) << "High gesture latency for " << pair.first
                    << ": " << avgLatency << "ms";
      }
    }
  }
  
  std::chrono::steady_clock::time_point frameStartTime_;
  std::deque<int> frameTimes_;
  std::unordered_map<std::string, std::deque<int>> gestureLatencies_;
  const size_t maxSamples_ = 60;  // 1秒@60fps
};

} // namespace flutter