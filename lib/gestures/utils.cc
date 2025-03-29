#include "utils.h"
#include <algorithm>
#include <iostream>

namespace keels {
FakeTimer::FakeTimer(Duration duration, std::function<void()> callback,
                     bool isPeriodic, Duration initialTime)
    : duration(duration), isPeriodic(isPeriodic), initialTime(initialTime),
      callback(callback), tick(0) {
    _nextCall = initialTime + duration;
}

Duration FakeTimer::getNextCall() const { return _nextCall; }

bool FakeTimer::isActive() { return _isActive; }

void FakeTimer::cancel() { _isActive = false; }

bool FakeTimer::checkPeriodic() { return isPeriodic; }

void FakeTimer::fire() {
    if (_isActive) {
        tick++;
        if (isPeriodic) {
            callback();
            _nextCall = _nextCall + duration;
        } else {
            cancel();
            callback();
        }
    }
}

FakeAsync::FakeAsync()
    : _elapsed(Duration::Zero()), _initialTime(Duration::Now()) {}

Duration FakeAsync::elapsed() const { return _elapsed; }

Duration FakeAsync::currentTime() const { return _initialTime + _elapsed; }

void FakeAsync::elapse(Duration duration) {
    if (duration < Duration::Zero()) {
        // throw std::invalid_argument("Duration may not be negative");
        std::cout << "Duration may not be negative" << std::endl;
        return;
    } else if (_elapsingTo != Duration::Zero()) {
        // throw std::runtime_error(
        //     "Cannot elapse until previous elapse is complete.");
        std::cout << "Cannot elapse until previous elapse is complete."
                  << std::endl;
        return;
    }

    _elapsingTo = _elapsed + duration;
    fireTimersWhile([&](std::shared_ptr<FakeTimer> timer) {
        return timer->getNextCall() <= _elapsingTo;
    });
    _elapsed = _elapsingTo;
    _elapsingTo = Duration::Zero();
}

void FakeAsync::flushMicrotasks() {
    while (!_microtasks.empty()) {
        _microtasks.front()();
        _microtasks.pop();
    }
}

void FakeAsync::flushTimers(Duration timeout, bool flushPeriodicTimers) {
    Duration absoluteTimeout = _elapsed + timeout;
    fireTimersWhile([&](std::shared_ptr<FakeTimer> timer) {
        if (timer->getNextCall() > absoluteTimeout) {
            // throw std::runtime_error("Exceeded timeout " +
            //                          std::to_string(timeout.count()) +
            //                          "ms while flushing timers");
            std::cout << "Exceeded timeout " << timeout.inMilliseconds()
                      << "ms while flushing timers" << std::endl;
            return false;
        }

        if (flushPeriodicTimers) {
            return !_timers.empty();
        }

        return std::any_of(_timers.begin(), _timers.end(),
                           [this](std::shared_ptr<FakeTimer> timer) {
                               return !timer->checkPeriodic() ||
                                      timer->getNextCall() <= _elapsed;
                           });
    });
}

void FakeAsync::scheduleMicrotask(std::function<void()> microtask) {
    _microtasks.push(microtask);
}

std::shared_ptr<FakeTimer>
FakeAsync::scheduleTimer(Duration duration, std::function<void()> callback,
                         bool isPeriodic) {
    auto timer =
        std::make_shared<FakeTimer>(duration, callback, isPeriodic, _elapsed);
    _timers.insert(timer);
    return timer;
}

void FakeAsync::fireTimersWhile(
    std::function<bool(std::shared_ptr<FakeTimer> timer)> predicate) {
    flushMicrotasks();
    for (;;) {
        if (_timers.empty()) {
            break;
        }

        auto timer = *(_timers.begin());
        if (!predicate(timer)) {
            break;
        }
        _elapsed = timer->getNextCall();
        timer->fire();
        _timers.erase(timer);
        if (timer->checkPeriodic()) {
            _timers.insert(timer);
        }
        flushMicrotasks();
    }
    // Remove inactive timers
    for (auto it = _timers.begin(); it != _timers.end();) {
        if (!(*it)->isActive()) {
            it = _timers.erase(it);
        } else {
            ++it;
        }
    }
}

keels::FakeAsync &keels::FakeAsync::getInstance() {
    static FakeAsync instance;
    return instance;
}

void FakeAsync::clear() {
    _timers.clear();
    _microtasks = std::queue<std::function<void()>>();
    _elapsed = Duration::Zero();
    _initialTime = Duration::Zero();
    _elapsingTo = Duration::Zero();
}
} // namespace keels