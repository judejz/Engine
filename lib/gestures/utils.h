#ifndef FLUTTER_LIB_GESTURES_UTILS_H_
#define FLUTTER_LIB_GESTURES_UTILS_H_

#include <chrono>
#include <thread>
#include <functional>
#include <atomic>
#include <memory>
namespace keels {
// enum class PointerDeviceKind {
//     Touch,      // Touch device
//     Mouse,      // Mouse device
//     Stylus,     // Stylus device
//     InvertedStylus, // Inverted stylus device
//     Trackpad,   // Trackpad device
//     Unknown     // Unknown device
// };
    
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
#endif  // FLUTTER_LIB_GESTURES_UTILS_H_