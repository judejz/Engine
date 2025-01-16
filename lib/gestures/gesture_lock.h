// gesture_lock.h
namespace flutter {

// 手势锁定机制
class GestureLock {
public:
  bool tryLock(int pointer);
  void unlock(int pointer); 
  bool isLocked(int pointer) const;
  
private:
  std::set<int> locked_pointers_;
  std::mutex mutex_;
};

} // namespace flutter