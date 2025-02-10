
#include "stopwatch.h"

namespace keels {

// Implementation of Stopwatch constructor
Stopwatch::Stopwatch() {
    Stopwatch::_initTicker();
    _start = _now();
    _stop = std::make_shared<int64_t>(_start);
}

// Implementation of getFrequency function
int64_t Stopwatch::getFrequency() const {
    return Stopwatch::_frequency;
}

// Implementation of start function
void Stopwatch::start() {
    if (_stop.get() != nullptr) {
        // (Re)start this stopwatch.
        // Don't count the time while the stopwatch has been stopped.
        _start += _now() - *_stop;
        _stop.reset(); // Equivalent to _stop = null in Dart
    }
}

// Implementation of stop function
void Stopwatch::stop() {
    if (_stop.get() == nullptr) {
        _stop = std::make_shared<int64_t>(_now());
    }
}

// Implementation of reset function
void Stopwatch::reset() {
    _start = (_stop.get() != nullptr ? *_stop : _now());
}

// Implementation of elapsedTicks function
int64_t Stopwatch::elapsedTicks() const {
    return (_stop.get() != nullptr ? *_stop : _now()) - _start;
}

// Implementation of elapsed function
Duration Stopwatch::elapsed() const {
    return Duration(elapsedMicroseconds());
}

// Implementation of elapsedMicroseconds function
int64_t Stopwatch::elapsedMicroseconds() const {
    return elapsedTicks();
}

// Implementation of elapsedMilliseconds function
int64_t Stopwatch::elapsedMilliseconds() const {
    return elapsedTicks() / 1000;
}

// Implementation of isRunning function
bool Stopwatch::isRunning() const {
    return _stop.get() == nullptr;
}

// Implementation of _initTicker function
int64_t Stopwatch::_initTicker() {
    // [TODO] this need to be checked.
    return 1000000; // microseconds per second
}

// Implementation of _now function
int64_t Stopwatch::_now() {
    // Get the current time in microseconds since epoch
    auto now = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(now.time_since_epoch());
    // Return the time in microseconds as int64_t
    return static_cast<int64_t>(duration.count());
}

// Static member initialization
int64_t Stopwatch::_frequency = Stopwatch::_initTicker();

}  // namespace keels
