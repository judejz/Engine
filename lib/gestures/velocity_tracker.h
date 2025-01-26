#ifndef VELOCITY_TRACKER_H
#define VELOCITY_TRACKER_H

#include <vector>
#include <optional>
#include <memory>
#include <cmath>
#include <iostream>
#include <chrono>
#include <cassert>

// #include "offset.h"
#include "flutter/lib/base/geometry.h"
#include "duration.h"
#include "pointer_event.h"

namespace keels {
class Velocity {
public:
    Velocity(const Offset& pixelsPerSecond) : pixelsPerSecond(pixelsPerSecond) {}

    static const Velocity zero;

    Offset pixelsPerSecond;

    Velocity operator-() const {
        return Velocity(-pixelsPerSecond);
    }

    Velocity operator-(const Velocity& other) const {
        return Velocity(pixelsPerSecond - other.pixelsPerSecond);
    }

    Velocity operator+(const Velocity& other) const {
        return Velocity(pixelsPerSecond + other.pixelsPerSecond);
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

    Offset pixelsPerSecond;
    double confidence;
    Duration duration;
    Offset offset;

    std::string toString() const {
        return "VelocityEstimate(" + std::to_string(pixelsPerSecond.dx()) + ", " + std::to_string(pixelsPerSecond.dy()) + 
               "; offset: " + offset.toString() + ", duration: " + duration.toString() + 
               ", confidence: " + std::to_string(confidence) + ")";
    }
};

class VelocityTracker {
public:
    VelocityTracker(PointerDeviceKind kind) : kind(kind) {}

    static const int assumePointerMoveStoppedMilliseconds = 40;
    static const int historySize = 20;
    static const int horizonMilliseconds = 100;
    static const int minSampleSize = 3;

    void addPosition(const Duration& time, const Offset& position);

    std::optional<VelocityEstimate> getVelocityEstimate();

    Velocity getVelocity();

protected:
    PointerDeviceKind kind;

private:
    struct PointAtTime {
        Offset point;
        Duration time;

        PointAtTime(const Offset& point, const Duration& time) : point(point), time(time) {}

        std::string toString() const {
            return "PointAtTime(" + point.toString() + " at " + time.toString() + ")";
        }
    };

    std::vector<std::optional<PointAtTime>> samples = std::vector<std::optional<PointAtTime>>(historySize);
    int index = 0;

    std::chrono::steady_clock::time_point lastSampleTime;
};
} // namespace keels
#endif // VELOCITY_TRACKER_H