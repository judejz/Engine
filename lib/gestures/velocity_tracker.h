#ifndef FLUTTER_LIB_GESTURES_VELOCITY_TRACKER_H_
#define FLUTTER_LIB_GESTURES_VELOCITY_TRACKER_H_

#include <vector>
#include <optional>
#include <memory>
#include <cmath>
#include <iostream>
#include <chrono>
#include <cassert>

#include "flutter/lib/base/geometry.h"
#include "flutter/lib/base/stopwatch.h"
#include "duration.h"
#include "gesture_binding.h"
#include "events.h"

namespace keels {

class _PointAtTime {
public:
    _PointAtTime(const Offset& point, const Duration& time) 
        : time(time), point(point) {}
    Duration time;
    Offset point;

    std::string toString() const {
        return "_PointAtTime(" + point.toString() + " at " + time.toString() + "s)";
    }
};

class Velocity {
public:
    Velocity(const Offset& pixelsPerSecond) : pixelsPerSecond(pixelsPerSecond) {}

    static const Velocity zero;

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
    VelocityTracker(PointerDeviceKind kind);
    virtual ~VelocityTracker() {};
    static const int _assumePointerMoveStoppedMilliseconds;
    static const int _historySize;
    static const int _horizonMilliseconds;
    static const int _minSampleSize;

    virtual void addPosition(const Duration& time, const Offset& position);

    virtual std::shared_ptr<VelocityEstimate> getVelocityEstimate();

    Velocity getVelocity();
    PointerDeviceKind kind;

   protected:
    std::shared_ptr<Stopwatch> getSinceLastSample();
    int _index = 0;

private:
    std::shared_ptr<Stopwatch> _stopwatch;
    std::vector<std::shared_ptr<_PointAtTime>> _samples;
};

class IOSScrollViewFlingVelocityTracker : public VelocityTracker {
public:
    /// Create a new IOSScrollViewFlingVelocityTracker.
    IOSScrollViewFlingVelocityTracker(PointerDeviceKind kind);
    void addPosition(const Duration& time, const Offset& position) override;
    std::shared_ptr<VelocityEstimate> getVelocityEstimate() override;

protected:
    Offset _previousVelocityAt(int index);
    std::vector<std::shared_ptr<_PointAtTime>> _touchSamples;
    static const int _sampleSize;
};

class MacOSScrollViewFlingVelocityTracker : public IOSScrollViewFlingVelocityTracker {
public:
    MacOSScrollViewFlingVelocityTracker(PointerDeviceKind kind) : IOSScrollViewFlingVelocityTracker(kind) {}
    std::shared_ptr<VelocityEstimate> getVelocityEstimate() override;
};

} // namespace keels
#endif // FLUTTER_LIB_GESTURES_VELOCITY_TRACKER_H_