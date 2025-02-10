#ifndef STOPWATCH_H
#define STOPWATCH_H

#include "duration.h"

namespace keels {

class Stopwatch {
public:
    // Creates a Stopwatch in stopped state with a zero elapsed count.
    explicit Stopwatch();

    // Frequency of the elapsed counter in Hz.
    int64_t getFrequency() const;

    // Starts the Stopwatch.
    void start();
    // Stops the Stopwatch.
    void stop();
    // Resets the elapsed count to zero.
    void reset();

    // The elapsed number of clock ticks since calling start while the
    // Stopwatch is running.
    int64_t elapsedTicks() const;

    // The elapsedTicks counter converted to a Duration.
    Duration elapsed() const;

    // The elapsedTicks counter converted to microseconds.
    int64_t elapsedMicroseconds() const;

    // The elapsedTicks counter converted to milliseconds.
    int64_t elapsedMilliseconds() const;

    // Whether the Stopwatch is currently running.
    bool isRunning() const;
    // Initializes the time-measuring system. *Must* return the _frequency
    // variable. May do other necessary initialization.
    static int64_t _initTicker();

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
    static int64_t _now();
};

} // namespace keels

#endif // STOPWATCH_H
