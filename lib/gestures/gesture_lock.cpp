// gesture_lock.cpp
#include "gesture_lock.h"

namespace flutter {

bool GestureLock::tryLock(int pointer) {
  std::lock_guard<std::mutex> lock(mutex_);
  if (locked_pointers_.find(pointer) != locked_pointers_.end()) {
    return false;
  }
  locked_pointers_.insert(pointer);
  return true;
}

void GestureLock::unlock(int pointer) {
  std::lock_guard<std::mutex> lock(mutex_);
  locked_pointers_.erase(pointer);
}

bool GestureLock::isLocked(int pointer) const {
  std::lock_guard<std::mutex> lock(mutex_);
  return locked_pointers_.find(pointer) != locked_pointers_.end();
}

} // namespace flutter