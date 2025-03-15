#ifndef FLUTTER_LIB_GESTURES_UTILS_H_
#define FLUTTER_LIB_GESTURES_UTILS_H_

#include <chrono>
#include <thread>
#include <queue>
#include <functional>
#include <atomic>
#include <memory>
#include <mutex>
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

    void start(std::chrono::milliseconds duration, std::function<void()> callback) {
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
} // namespace keels
#endif  // FLUTTER_LIB_GESTURES_UTILS_H_