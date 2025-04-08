// animation_controller.h
#ifndef FLUTTER_LIB_ANIMATION_ANIMATION_CONTROLLER_H
#define FLUTTER_LIB_ANIMATION_ANIMATION_CONTROLLER_H

#include <memory>
#include <functional>
#include <cassert>
#include <cmath>
#include <optional>

#include "animation.h"
#include "curves.h"
#include "listener_helpers.h"
#include "flutter/lib/scheduler/ticker.h"
#include "flutter/lib/physics/simulation.h"
#include "flutter/lib/physics/spring_simulation.h"
#include "flutter/lib/physics/tolerance.h"
#include "flutter/lib/base/duration.h"
#include "flutter/lib/semantics/binding.h"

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
    0.01,   // distance
    1e-3,   // time
    std::numeric_limits<double>::infinity()     // velocity
);

class AnimationController : public Animation<double>,
                            public AnimationLocalListeners {
public:
    AnimationController(
        TickerProvider& vsync,
        double lowerBound = 0.0,
        double upperBound = 1.0,
        std::optional<double> initialValue = std::nullopt,
        const Duration& duration = Duration::Zero(),
        const Duration& reverseDuration = Duration::Zero(),
        AnimationBehavior behavior = AnimationBehavior::Normal
    );

    AnimationController(
        TickerProvider& vsync,
        double initialValue = 0.0,
        const Duration& duration = Duration::Zero(),
        const Duration& reverseDuration = Duration::Zero(),
        AnimationBehavior behavior = AnimationBehavior::Preserve
    );

    ~AnimationController() override;

    // override add/remove listeners, using funcs from AnimationLocalListeners
    void addStatusListener(const std::shared_ptr<AnimationStatusListener>& listener) override;
    void removeStatusListener(const std::shared_ptr<AnimationStatusListener>& listener) override;
    void addListener(const std::shared_ptr<VoidCallback>& listener) override;
    void removeListener(const std::shared_ptr<VoidCallback>& listener) override;

    // Control methods
    std::shared_ptr<TickerFuture> forward(double from = std::numeric_limits<double>::quiet_NaN());
    std::shared_ptr<TickerFuture> reverse(double from = std::numeric_limits<double>::quiet_NaN());
    std::shared_ptr<TickerFuture> animateTo(double target, const std::optional<Duration>& duration = std::nullopt, const Curve& curve = Curves::_Linear_);
    std::shared_ptr<TickerFuture> animateBack(double target, const std::optional<Duration>& duration = std::nullopt, const Curve& curve = Curves::_Linear_);
    std::shared_ptr<TickerFuture> repeat(bool reverse = false, double min = std::numeric_limits<double>::quiet_NaN(), double max = std::numeric_limits<double>::quiet_NaN(), const Duration& period = Duration(0));
    std::shared_ptr<TickerFuture> fling(double velocity = 1.0, const SpringDescription& springDescription = SpringDescription(), std::optional<AnimationBehavior> animationBehavior = std::nullopt);
    std::shared_ptr<TickerFuture> animateWith(std::unique_ptr<Simulation> simulation);
    std::shared_ptr<TickerFuture> animateToInternal(double target, const std::optional<Duration>& duration, const Curve& curve = Curves::_Linear_);
    std::shared_ptr<TickerFuture> startSimulation(std::unique_ptr<Simulation> simulation);

    // TODO: resync used by rendering module
    // void resync(TickerProvider vsync);
    void stop(bool canceled = true);
    void reset();
    void dispose();

    // Properties
    bool isAnimating() const;
    double getValue() const override;
    double getVelocity() const;
    AnimationStatus getStatus() const override;
    double getLowerBound() const { return lowerBound; }
    double getUpperBound() const { return upperBound; }
    std::optional<Duration> getlastElapsedDuration() const { return lastElapsedDuration; }
    AnimationBehavior getAnimationBehavior() const { return behavior; }

    // Configuration
    void setValue(double newValue);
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
    std::optional<Duration> lastElapsedDuration = std::nullopt;
    std::unique_ptr<Ticker> ticker;
    std::unique_ptr<Simulation> simulation;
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
    const int64_t durationInMicroseconds;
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