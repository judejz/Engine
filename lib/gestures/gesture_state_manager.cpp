// gesture_state_manager.cpp
#include "gesture_state_manager.h"

namespace flutter {

class GestureState {
public:
  enum class Phase {
    kPossible,
    kBegan,
    kChanged,
    kEnded,
    kCancelled,
    kFailed
  };
  
  GestureState() : phase_(Phase::kPossible) {}
  
  bool tryChange(Phase newPhase) {
    switch (phase_) {
      case Phase::kPossible:
        if (newPhase == Phase::kBegan || 
            newPhase == Phase::kFailed) {
          phase_ = newPhase;
          return true;
        }
        break;
        
      case Phase::kBegan:
      case Phase::kChanged:
        if (newPhase == Phase::kChanged || 
            newPhase == Phase::kEnded ||
            newPhase == Phase::kCancelled) {
          phase_ = newPhase;
          return true;
        }
        break;
        
      case Phase::kEnded:
      case Phase::kCancelled:
      case Phase::kFailed:
        return false;
    }
    return false;
  }
  
  Phase phase() const { return phase_; }
  
private:
  Phase phase_;
};

class GestureStateManager {
public:
  void update(int pointer, GestureState::Phase phase) {
    if (!states_.contains(pointer)) {
      states_[pointer] = std::make_unique<GestureState>();
    }
    
    auto& state = states_[pointer];
    if (!state->tryChange(phase)) {
      // 状态转换失败,发出警告
      LOG(WARNING) << "Invalid gesture state transition: " 
                  << static_cast<int>(state->phase())
                  << " -> "
                  << static_cast<int>(phase);
    }
  }
  
  GestureState::Phase getPhase(int pointer) const {
    if (states_.contains(pointer)) {
      return states_[pointer]->phase();
    }
    return GestureState::Phase::kPossible;
  }
  
  void remove(int pointer) {
    states_.erase(pointer);
  }
  
private:
  std::unordered_map<int, std::unique_ptr<GestureState>> states_;
};

} // namespace flutter