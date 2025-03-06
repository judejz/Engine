#ifndef FLUTTER_LIB_GESTURES_VELOCITY_TRACKER_H_
#define FLUTTER_LIB_GESTURES_VELOCITY_TRACKER_H_

#include <vector>
#include <optional>
#include <memory>
#include <cmath>
#include <iostream>
#include <chrono>
#include <cassert>

#include "flutter/lib/base/duration.h"
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/base/stopwatch.h"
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
    Velocity(const Offset& pixelsPerSecond);
    static const Velocity zero;
    const Offset pixelsPerSecond;
    Velocity operator-() const;
    Velocity operator-(const Velocity& other) const;
    Velocity operator+(const Velocity& other) const;
    std::size_t getHashCode() const;
    Velocity clampMagnitude(double minValue, double maxValue) const;
    bool operator==(const Velocity& other) const;
    std::string toString() const;
    // assists
    Velocity& operator=(const Velocity& other);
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

    virtual Velocity getVelocity();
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
    Velocity getVelocity() override;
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