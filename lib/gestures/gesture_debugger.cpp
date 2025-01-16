// gesture_debugger.cpp
#include "gesture_debugger.h"

namespace flutter {

class GestureDebugger {
public:
  static GestureDebugger& instance() {
    static GestureDebugger debugger;
    return debugger;
  }
  
  void logPointerEvent(const PointerData& event) {
    if (!enabled_) return;
    
    events_.push_back(event);
    
    LOG(INFO) << "Pointer Event: "
              << "pointer=" << event.pointer
              << " change=" << static_cast<int>(event.change)
              << " position=(" << event.physical_x << "," << event.physical_y << ")";
  }
  
  void logGestureState(int pointer, const std::string& recognizer,
                      const std::string& state) {
    if (!enabled_) return;
    
    LOG(INFO) << "Gesture State: "
              << "pointer=" << pointer
              << " recognizer=" << recognizer
              << " state=" << state;
  }
  
  void logArenaUpdate(int pointer, const std::string& message) {
    if (!enabled_) return;
    
    LOG(INFO) << "Arena Update: "
              << "pointer=" << pointer
              << " " << message;
  }
  
  void enable() { enabled_ = true; }
  void disable() { enabled_ = false; }
  
  void dumpEventHistory() {
    for (const auto& event : events_) {
      LOG(INFO) << "Event History: "
                << "pointer=" << event.pointer
                << " change=" << static_cast<int>(event.change)
                << " position=(" << event.physical_x << "," << event.physical_y << ")";
    }
  }
  
  void clear() {
    events_.clear();
  }
  
private:
  bool enabled_ = false;
  std::vector<PointerData> events_;
};

} // namespace flutter