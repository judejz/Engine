#ifndef FLUTTER_LIB_GESTURES_UTILS_H_
#define FLUTTER_LIB_GESTURES_UTILS_H_

#include "flutter/lib/base/duration.h"
#include <chrono>
#include <functional>
#include <memory>
#include <queue>
#include <set>

#include <atomic>
#include <mutex>
#include <thread>

using namespace std::chrono;
namespace keels {
class FakeTimer {
public:
    FakeTimer(Duration duration, std::function<void()> callback,
              bool isPeriodic, Duration initialTime);
    Duration getNextCall() const;

    bool isActive();

    void cancel();

    void fire();

    bool checkPeriodic();

private:
    Duration duration;
    bool isPeriodic;
    Duration initialTime;
    std::function<void()> callback;
    Duration _nextCall;
    int tick;
    bool _isActive = true;
};

class FakeAsync {
public:
    FakeAsync();

    ~FakeAsync() = default;

    Duration elapsed() const;

    Duration currentTime() const;

    void elapse(Duration duration);

    // void run(std::function<void(FakeAsync &)> callback);

    void flushMicrotasks();

    void flushTimers(Duration timeout = Duration::OneDay(),
                     bool flushPeriodicTimers = true);

    void scheduleMicrotask(std::function<void()> microtask);

    std::shared_ptr<FakeTimer> scheduleTimer(Duration duration,
                                             std::function<void()> callback,
                                             bool isPeriodic = false);

    static FakeAsync &getInstance();

    void clear();

private:
    Duration _elapsed;
    Duration _initialTime;
    Duration _elapsingTo = Duration::Zero();
    std::queue<std::function<void()>> _microtasks{};
    std::set<std::shared_ptr<FakeTimer>> _timers{};

    void
    fireTimersWhile(std::function<bool(std::shared_ptr<FakeTimer>)> predicate);
};

} // namespace keels
#endif  // FLUTTER_LIB_GESTURES_UTILS_H_