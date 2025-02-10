#ifndef VELOCITY_TRACKER_H
#define VELOCITY_TRACKER_H

#include <vector>
#include <optional>
#include <memory>
#include <cmath>
#include <iostream>
#include <chrono>
#include <cassert>

#include "flutter/lib/base/geometry.h"
#include "flutter/flow/stopwatch.h"
#include "duration.h"
#include "pointer_event.h"

namespace keels {

class _PointAtTime {
public:
    _PointAtTime(const Offset& point, const Duration& time) 
        : time(time), point(point) {}
    const Duration time;
    const Offset point;

    std::string toString() const {
        return "_PointAtTime(" + point.toString() + " at " + time.toString() + "s)";
    }
};

class Velocity {
public:
    Velocity(const Offset& pixelsPerSecond) : pixelsPerSecond(pixelsPerSecond) {}

    static const Velocity zero = Velocity(Offset::zero);

    const Offset pixelsPerSecond;

    Velocity operator-() const {
        return Velocity(-pixelsPerSecond);
    }

    Velocity operator-(const Velocity& other) const {
        return Velocity(pixelsPerSecond - other.pixelsPerSecond);
    }

    Velocity operator+(const Velocity& other) const {
        return Velocity(pixelsPerSecond + other.pixelsPerSecond);
    }

    int getHashCode() const {
        return pixelsPerSecond.hashCode();
    }

    Velocity clampMagnitude(double minValue, double maxValue) const {
        assert(minValue >= 0.0);
        assert(maxValue >= 0.0 && maxValue >= minValue);
        double valueSquared = pixelsPerSecond.distanceSquared();
        if (valueSquared > maxValue * maxValue) {
            return Velocity((pixelsPerSecond / pixelsPerSecond.distance()) * maxValue);
        }
        if (valueSquared < minValue * minValue) {
            return Velocity((pixelsPerSecond / pixelsPerSecond.distance()) * minValue);
        }
        return *this;
    }

    bool operator==(const Velocity& other) const {
        return pixelsPerSecond == other.pixelsPerSecond;
    }

    int hashCode() const {
        return pixelsPerSecond.hashCode();
    }

    std::string toString() const {
        return "Velocity(" + std::to_string(pixelsPerSecond.dy()) + ", " + std::to_string(pixelsPerSecond.dy()) + ")";
    }
};

class VelocityEstimate {
public:
    VelocityEstimate(const Offset& pixelsPerSecond, double confidence, const Duration& duration, const Offset& offset)
        : pixelsPerSecond(pixelsPerSecond), confidence(confidence), duration(duration), offset(offset) {}

    const Offset pixelsPerSecond;
    const double confidence;
    const Duration duration;
    const Offset offset;

    std::string toString() const {
        return "VelocityEstimate(" + std::to_string(pixelsPerSecond.dx()) + ", " + std::to_string(pixelsPerSecond.dy()) + 
               "; offset: " + offset.toString() + ", duration: " + duration.toString() + 
               ", confidence: " + std::to_string(confidence) + ")";
    }
};

class VelocityTracker {
public:
    VelocityTracker(PointerDeviceKind kind) : kind(kind) {}

    static const int _assumePointerMoveStoppedMilliseconds = 40;
    static const int _historySize = 20;
    static const int _horizonMilliseconds = 100;
    static const int _minSampleSize = 3;

    void addPosition(const Duration& time, const Offset& position);

    std::shared_ptr<VelocityEstimate> getVelocityEstimate();

    Velocity getVelocity();

protected:
    flutter::Stopwatch getSinceLastSample() const {
        if (!_stopwatch) {
            return GestureBinding::instance().getSamplingClock().stopwatch();
        }
        return _stopwatch;
    }
    const PointerDeviceKind kind;

private:
    struct PointAtTime {
        Offset point;
        Duration time;

        PointAtTime(const Offset& point, const Duration& time) : point(point), time(time) {}

        std::string toString() const {
            return "PointAtTime(" + point.toString() + " at " + time.toString() + ")";
        }
    };
    std::shared_ptr<flutter::Stopwatch> _stopwatch = std::make_shared<flutter::Stopwatch>();
    std::vector<std::shared_ptr<_PointAtTime>> _samples(VelocityTracker::_historySize);
    int _index = 0;
};

// class IOSScrollViewFlingVelocityTracker : public VelocityTracker {
// public:
//     /// Create a new IOSScrollViewFlingVelocityTracker.
//     IOSScrollViewFlingVelocityTracker(int kind) : VelocityTracker(kind), _index(0) {
//         _touchSamples(_sampleSize);
//     }
//     void addPosition(Duration time, Offset position);
//     VelocityEstimate getVelocityEstimate();

// protected:
//     Offset _previousVelocityAt(int index);
    
// private:
//     static constexpr int _sampleSize = 20;
//     std::vector<std::shared_ptr<_PointAtTime>> _touchSamples;
// };

} // namespace keels
#endif // VELOCITY_TRACKER_H