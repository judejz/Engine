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

class MicrotaskQueue {
private:
    std::queue<std::function<void()>> queue;
    std::queue<std::function<void()>> timers;
    std::mutex mtx;
    std::mutex mtx_timer;
    std::condition_variable cv;
    std::condition_variable cv_timer;

public:
    void schedule(std::function<void()> callback) {
        std::lock_guard<std::mutex> lock(mtx);
        queue.push(std::move(callback));
        cv.notify_one();
    }

    void scheduleTimer(std::function<void()> callback) {
        std::lock_guard<std::mutex> lock(mtx_timer);
        timers.push(std::move(callback));
        cv_timer.notify_one();
    }

    void flush() {
        std::unique_lock<std::mutex> lock(mtx);
        while (!queue.empty()) {
            auto callback = queue.front();
            queue.pop();
            lock.unlock();
            callback();
            lock.lock();
        }
    }

    void flush_timer() {
        std::unique_lock<std::mutex> lock(mtx_timer);
        while (!timers.empty()) {
            auto callback = timers.front();
            timers.pop();
            lock.unlock();
            callback();
            lock.lock();
        }
    }

    void scheduleMicrotask(std::function<void()> callback) {
        MicrotaskQueue::instance().schedule(std::move(callback));
    }

    void scheduleTimerMicrotask(std::function<void()> callback) {
        MicrotaskQueue::instance().scheduleTimer(std::move(callback));
    }

    static MicrotaskQueue& instance() {
        static MicrotaskQueue instance;
        return instance;
    }
};

class Timer {
public:
    Timer() : running(false) {}

    ~Timer() {
        stop();
    }

    void start(std::chrono::milliseconds duration,
               std::function<void()> callback) {
        if (running) {
            return;
        }
        running = true;
        timerThread = std::thread([this, duration, callback]() {
            std::this_thread::sleep_for(duration);
            if (running) {
                callback();
            }
        });
    }

    void stop() {
        running = false;
        if (timerThread.joinable()) {
            timerThread.join();
        }
    }

    bool isActive;

private:
    std::atomic<bool> running;
    std::thread timerThread;
};

// class FakeTimer;

// typedef std::function<void(FakeTimer *)> PeriodicTimerCallback;
// typedef std::function<void()> NonPeriodicTimerCallback;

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

    void scheduleTimer(Duration duration, std::function<void()> callback,
                       bool isPeriodic = false);

    FakeAsync &getInstance();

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