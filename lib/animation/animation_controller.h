// animation_controller.h
#ifndef FLUTTER_LIB_ANIMATION_ANIMATION_CONTROLLER_H
#define FLUTTER_LIB_ANIMATION_ANIMATION_CONTROLLER_H

#include <memory>
#include <functional>
#include <cassert>
#include <cmath>

#include "animation.h"
#include "curves.h"
#include "listener_helpers.h"
#include "flutter/lib/scheduler/ticker.h"
#include "flutter/lib/physics/simulation.h"
#include "flutter/lib/physics/spring_simulation.h"
#include "flutter/lib/physics/tolerance.h"
#include "flutter/lib/base/duration.h"

namespace keels {

enum class AnimationDirection {
    Forward,
    Reverse
};

enum class AnimationBehavior {
    Normal,
    Preserve
};

const Tolerance kFlingTolerance = Tolerance(
  std::numeric_limits<double>::infinity(),
  0.01
);

class AnimationController : public Animation<double> {
public:
    AnimationController(
        double lowerBound,
        double upperBound,
        TickerProvider& vsync,
        double initialValue = 0.0,
        const Duration& duration = Duration::Zero(),
        const Duration& reverseDuration = Duration::Zero(),
        AnimationBehavior behavior = AnimationBehavior::Normal
    );

    AnimationController(
        TickerProvider& vsync,
        double initialValue = 0.0,
        const Duration& duration = Duration::Zero(),
        const Duration& reverseDuration = Duration::Zero(),
        AnimationBehavior behavior = AnimationBehavior::Normal
    );

    ~AnimationController() override;

    // Control methods
    TickerFuture forward(double from = std::numeric_limits<double>::quiet_NaN());
    TickerFuture reverse(double from = std::numeric_limits<double>::quiet_NaN());
    TickerFuture animateTo(double target, const Duration& duration, const Curve& curve = Linear());
    TickerFuture animateBack(double target, const Duration& duration, const Curve& curve = Linear());
    TickerFuture repeat(double min = std::numeric_limits<double>::quiet_NaN(), double max = std::numeric_limits<double>::quiet_NaN(), bool reverse = false, const Duration& period = Duration(0));
    TickerFuture fling(double velocity = 1.0, const SpringDescription& springDescription = SpringDescription(), AnimationBehavior animationBehavior = AnimationBehavior::Normal);
    TickerFuture animateWith(std::unique_ptr<Simulation> simulation);
    TickerFuture animateToInternal(double target, const Duration& duration, const Curve& curve);
    TickerFuture startSimulation(std::unique_ptr<Simulation> simulation);

    void stop(bool canceled = true);
    void reset();
    void dispose();

    // Properties
    double getValue() const override;
    AnimationStatus getStatus() const override;
    double getLowerBound() const { return lowerBound; }
    double getUpperBound() const { return upperBound; }
    AnimationBehavior getAnimationBehavior() const { return behavior; }

    // Configuration
    void setDuration(const Duration& duration);
    void setReverseDuration(const Duration& duration);

private:
    void internalSetValue(double newValue);
    void directionSetter(AnimationDirection direction);
    void checkStatusChanged();
    void tick(Duration elapsed);

    // void updateValue(double newValue);
    // void startSimulation(std::unique_ptr<Simulation> simulation);

    double lowerBound;
    double upperBound;
    double value;
    AnimationStatus status;
    AnimationStatus lastReportedStatus = AnimationStatus::dismissed;
    AnimationBehavior behavior;
    AnimationDirection direction;
    Duration duration;
    Duration reverseDuration;
    std::unique_ptr<Ticker> ticker;
    std::unique_ptr<Simulation> simulation;

    AnimationLocalListeners localListeners = AnimationLocalListeners();
    AnimationLocalStatusListeners localStatusListeners = AnimationLocalStatusListeners();
};

class InterpolationSimulation final : public Simulation {
public:
    /// Creates an interpolation simulation between two values
    InterpolationSimulation(double begin, 
                            double end,
                            const Duration& duration,
                            const Curve& curve,
                            double scale);

    double x(double timeInSeconds) override;
    double dx(double timeInSeconds) override;
    bool isDone(double timeInSeconds) override;

private:
    const double durationInSeconds;
    const double begin;
    const double end;
    const Curve& curve;
};

class RepeatingSimulation final : public Simulation {
public:
    using DirectionSetter = std::function<void(AnimationDirection)>;

    RepeatingSimulation(double initialValue,
                        double min,
                        double max,
                        bool reverse,
                        const Duration& period,
                        DirectionSetter directionSetter);

    double x(double timeInSeconds) override;
    double dx(double timeInSeconds) override;
    bool isDone(double timeInSeconds) override;

private:
    const double periodInSeconds;
    const double initialT;
    const double min;
    const double max;
    const bool reverse;
    const DirectionSetter directionSetter;
};

}   // namespace keels
#endif // ANIMATION_CONTROLLER_H