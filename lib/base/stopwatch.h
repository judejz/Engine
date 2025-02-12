#ifndef STOPWATCH_H
#define STOPWATCH_H

#include "duration.h"

namespace keels {

class Stopwatch {
public:
    // Creates a Stopwatch in stopped state with a zero elapsed count.
    explicit Stopwatch() {
        Stopwatch::_initTicker();
        _start = _now();
        _stop = std::make_shared<int64_t>(_start);
    }

    // Frequency of the elapsed counter in Hz.
    int64_t getFrequency() const { return Stopwatch::_frequency; }

    // Starts the Stopwatch.
    void start() {
        if (_stop.get() != nullptr) {
            // (Re)start this stopwatch.
            // Don't count the time while the stopwatch has been stopped.
            _start += _now() - *_stop;
            _stop.reset(); // Equivalent to _stop = null in Dart
        }
    }
    // Stops the Stopwatch.
    void stop() {
        if (_stop.get() == nullptr) {
            _stop = std::make_shared<int64_t>(_now());
        }
    }
    // Resets the elapsed count to zero.
    void reset() {
        _start = (_stop.get() != nullptr ? *_stop : _now());
    }

    // The elapsed number of clock ticks since calling start while the
    // Stopwatch is running.
    int64_t elapsedTicks() const {
        return (_stop.get() != nullptr ? *_stop : _now()) - _start;
    }

    // The elapsedTicks counter converted to a Duration.
    Duration elapsed() const {
        return Duration(elapsedMicroseconds());
    }

    // The elapsedTicks counter converted to microseconds.
    int64_t elapsedMicroseconds() const {
        return elapsedTicks();
    }

    // The elapsedTicks counter converted to milliseconds.
    int64_t elapsedMilliseconds() const {
        return elapsedTicks() / 1000;
    }

    // Whether the Stopwatch is currently running.
    bool isRunning() const { return _stop.get() == nullptr; }

    // Initializes the time-measuring system. *Must* return the _frequency
    // variable. May do other necessary initialization.
    static int64_t _initTicker() {
        // [TODO] this need to be checked.
        return 1000000; // microseconds per second
    }

private:
    // Cached frequency of the system in Hz (ticks per second).
    // Value must be returned by _initTicker, which is called only once.
    static int64_t _frequency;

    // The _start and _stop fields capture the time when start and stop
    // are called respectively.
    // If _stop is nullptr, the stopwatch is running.
    int64_t _start;
    std::shared_ptr<int64_t> _stop;

    // Current time in ticks microseconds since epoch.
    static int64_t _now() {
        // Get the current time in microseconds since epoch
        auto now = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(now.time_since_epoch());
        // Return the time in microseconds as int64_t
        return static_cast<int64_t>(duration.count());
    }
};

int64_t Stopwatch::_frequency = Stopwatch::_initTicker(); // Initialized by _frequency

} // namespace keels

#endif // STOPWATCH_H