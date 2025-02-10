#ifndef KEELS_UTILS_H
#define KEELS_UTILS_H

#include <chrono>
#include <thread>
#include <functional>
#include <atomic>
#include <memory>
namespace keels {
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

private:
    std::atomic<bool> running;
    std::thread timerThread;
};
} // namespace keels
#endif // KEELS_UTILS_H
