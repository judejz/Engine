// animation_controller.cpp
#include "animation_controller.h"
#include <algorithm>

namespace keels {

AnimationController::AnimationController(
    double lowerBound_,
    double upperBound_,
    TickerProvider& vsync,
    double initialValue_,
    const Duration& duration_,
    const Duration& reverseDuration_,
    AnimationBehavior behavior_
) : lowerBound(lowerBound_),
    upperBound(upperBound_),
    behavior(behavior_),
    direction(AnimationDirection::Forward),
    duration(duration_),
    reverseDuration(reverseDuration_),
    ticker(vsync.createTicker([this](const std::chrono::milliseconds& milliseconds) { this->tick(Duration(milliseconds)); }))
{
    internalSetValue(initialValue_);
}

AnimationController::AnimationController(
    TickerProvider& vsync,
    double initialValue_,
    const Duration& duration_,
    const Duration& reverseDuration_,
    AnimationBehavior behavior_
) : lowerBound(-std::numeric_limits<double>::infinity()),
    upperBound(std::numeric_limits<double>::infinity()),
    behavior(behavior_),
    direction(AnimationDirection::Forward),
    duration(duration_),
    reverseDuration(reverseDuration_),
    ticker(vsync.createTicker([this](const std::chrono::milliseconds& milliseconds) { this->tick(Duration(milliseconds)); }))
{
    internalSetValue(initialValue_);
}

AnimationController::~AnimationController() {
    dispose();
}

double AnimationController::getValue() const {
    return value;
}

AnimationStatus AnimationController::getStatus() const {
    return status;
}

void AnimationController::setDuration(const Duration& duration) {
    this->duration = duration;
}

void AnimationController::setReverseDuration(const Duration& duration) {
    reverseDuration = duration;
}

void AnimationController::internalSetValue(double newValue) {
    value = std::clamp(newValue, lowerBound, upperBound);
    if (value == lowerBound) {
        status = AnimationStatus::dismissed;
    } else if (value == upperBound) {
        status = AnimationStatus::completed;
    } else {
        status = (direction == AnimationDirection::Forward) ? AnimationStatus::forward : AnimationStatus::reverse;
    }
}

void AnimationController::checkStatusChanged() {
    if (lastReportedStatus != status) {
        lastReportedStatus = status;
            localStatusListeners.notifyStatusListeners(status);
    }
}

void AnimationController::directionSetter(AnimationDirection direction_) {
    direction = direction_;
    status = (direction == AnimationDirection::Forward) ? AnimationStatus::forward : AnimationStatus::reverse;
    checkStatusChanged();
}

void AnimationController::tick(Duration elapsed) {
    if (!simulation) return;
    
    double newValue = simulation->x(elapsed.inMicroseconds());
    newValue = std::clamp(newValue, lowerBound, upperBound);

    if (simulation->isDone(elapsed.inMicroseconds())) {
        status = (direction == AnimationDirection::Forward) ? 
                 AnimationStatus::completed : 
                 AnimationStatus::dismissed;
        stop(false);
    }
    localListeners.notifyListeners();
    checkStatusChanged();
}

void AnimationController::stop(bool canceled) {
    ticker->Stop(canceled);
    simulation.reset();
}

void AnimationController::reset() {
    stop();
    internalSetValue(lowerBound);
    localListeners.notifyListeners();
    checkStatusChanged();
}

void AnimationController::dispose() {
    stop();
    simulation.reset();
    localListeners.clearListeners();
    localStatusListeners.clearStatusListeners();
}

TickerFuture AnimationController::forward(double from) {
    assert(duration.inMicroseconds() > 0 && "Duration must be set before calling forward()");
    assert(ticker && "AnimationController.forward() called after dispose()");

    direction = AnimationDirection::Forward;
    if (!std::isnan(from)) {
        internalSetValue(from);
    }
    return animateToInternal(upperBound, duration, Linear());
}

TickerFuture AnimationController::reverse(double from) {
    assert((duration.inMicroseconds() > 0 || reverseDuration.inMicroseconds() > 0) && 
           "Duration or reverseDuration must be set before calling reverse()");
    assert(ticker && "AnimationController.reverse() called after dispose()");

    direction = AnimationDirection::Reverse;
    if (!std::isnan(from)) {
        internalSetValue(from);
    }
    return animateToInternal(lowerBound, 
        reverseDuration.inMicroseconds() > 0 ? reverseDuration : duration, Linear());
}

TickerFuture AnimationController::animateTo(double target, const Duration& duration_, const Curve& curve) {
    assert((duration.inMicroseconds() > 0 || duration_.inMicroseconds() > 0) && 
           "Duration must be set before calling animateTo()");
    assert(ticker && "AnimationController.animateTo() called after dispose()");

    direction = AnimationDirection::Forward;
    return animateToInternal(target, duration_, curve);
}

TickerFuture AnimationController::animateBack(double target, const Duration& duration_, const Curve& curve) {
    assert((duration.inMicroseconds() > 0 || reverseDuration.inMicroseconds() > 0 || duration_.inMicroseconds() > 0) && 
           "Duration or reverseDuration must be set before calling animateBack()");
    assert(ticker && "AnimationController.animateBack() called after dispose()");

    direction = AnimationDirection::Reverse;
    return animateToInternal(target, duration_, curve);
}

TickerFuture AnimationController::repeat(double min_, double max_, bool reverse, const Duration& period) {
    double min, max;
    if (std::isnan(min_)) min = lowerBound;
    else min = min_;
    if (std::isnan(max_)) max = upperBound;
    else max = max_;

    Duration period_ = period;
    if (period_.inMicroseconds() == 0) period_ = duration;

    assert(period_.inMicroseconds() > 0 && "Period must be set before calling repeat()");
    assert(max >= min && "Max must be greater than or equal to min");
    assert(max <= upperBound && min >= lowerBound && "Bounds must be within controller bounds");

    stop();
    return startSimulation(std::make_unique<RepeatingSimulation>(
        value, min, max, reverse, period_, 
        [this](AnimationDirection direction) { this->directionSetter(direction); }
    ));
}

TickerFuture AnimationController::fling(double velocity, const SpringDescription& springDescription_, AnimationBehavior animationBehavior) {
    direction = velocity < 0.0 ? AnimationDirection::Reverse : AnimationDirection::Forward;
    double target = velocity < 0.0 ? lowerBound - kFlingTolerance.getDistance()
                                   : upperBound + kFlingTolerance.getDistance();
    // Todo: SemanticsBinding
    // double scale = (animationBehavior == AnimationBehavior::Normal && SemanticsBinding::instance().disableAnimations()) 
    //                ? 200.0 : 1.0;

    double scale = (animationBehavior == AnimationBehavior::Normal) 
                   ? 200.0 : 1.0;
    SpringDescription springDescription = springDescription_;
    auto simulation = std::make_unique<SpringSimulation>(
        springDescription, value, target, velocity * scale
    );
    simulation->setTolerance(kFlingTolerance);

    // assert(simulation->type() != SpringType::UnderDamped && 
    //        "Underdamped spring results in oscillation. Use animateWith() if intentional.");

    stop();
    return startSimulation(std::move(simulation));
}

TickerFuture AnimationController::animateWith(std::unique_ptr<Simulation> simulation) {
    assert(ticker && "AnimationController.animateWith() called after dispose()");
    stop();
    direction = AnimationDirection::Forward;
    return startSimulation(std::move(simulation));
}


TickerFuture AnimationController::animateToInternal(double target, const Duration& duration_, const Curve& curve) {
    // TODO: SemanticsBinding
    // double scale = (behavior == AnimationBehavior::Normal && SemanticsBinding::instance().disableAnimations())
    //                ? 0.05 : 1.0;

    double scale = (behavior == AnimationBehavior::Normal)
                   ? 0.05 : 1.0;

    Duration duration = duration_;
    if (duration.inMicroseconds() == 0) {
        duration = (direction == AnimationDirection::Reverse && reverseDuration.inMicroseconds() > 0)
                   ? reverseDuration : duration;
    }

    if (target == value) {
        stop();
        status = (direction == AnimationDirection::Forward) ? AnimationStatus::completed : AnimationStatus::dismissed;
        checkStatusChanged();
        ticker->future_->Complete();
        return *(ticker->future_);
    }

    stop();
    if (duration.inMicroseconds() == 0) {
        internalSetValue(target);
        localListeners.notifyListeners();
        checkStatusChanged();
        ticker->future_->Complete();
        return *(ticker->future_);
    }

    return startSimulation(std::make_unique<InterpolationSimulation>(
        value, target, duration, curve, scale
    ));
}

TickerFuture AnimationController::startSimulation(std::unique_ptr<Simulation> simulation) {
    this->simulation = std::move(simulation);
    value = std::clamp(simulation->x(0.0), lowerBound, upperBound);
    TickerFuture future_ = ticker->Start();
    status = (direction == AnimationDirection::Forward) ? AnimationStatus::forward : AnimationStatus::reverse;
    checkStatusChanged();
    return future_;
}

InterpolationSimulation::InterpolationSimulation(
    double begin, 
    double end,
    const Duration& duration,
    const Curve& curve,
    double scale)
    : Simulation(),
      durationInSeconds((duration.inMicroseconds() * scale) / 1e6),
      begin(begin),
      end(end),
      curve(curve)
{
    assert(duration.inMicroseconds() > 0 && "Duration must be positive");
}

double InterpolationSimulation::x(double timeInSeconds) {
    const double t = std::clamp(timeInSeconds / durationInSeconds, 0.0, 1.0);
    
    if (t <= 0.0) {
        return begin;
    }
    if (t >= 1.0) {
        return end;
    }
    return begin + (end - begin) * curve.transform(t);
}

// FIXME: Central difference method may cause performance issues due to 
// multiple x() calculations. Consider analytical derivatives.
double InterpolationSimulation::dx(double timeInSeconds) {
    const double epsilon = tolerance().getTime();
    return (x(timeInSeconds + epsilon) - x(timeInSeconds - epsilon)) / (2 * epsilon);
}

bool InterpolationSimulation::isDone(double timeInSeconds) {
    return timeInSeconds > durationInSeconds;
}


double clampDouble(double value, double min, double max) {
    return (value < min) ? min : (value > max) ? max : value;
}

RepeatingSimulation::RepeatingSimulation(
    double initialValue_,
    double min_,
    double max_,
    bool reverse_,
    const Duration& period,
    DirectionSetter directionSetter)
    : Simulation(),
      periodInSeconds(period.inMicroseconds() / 1e6),
      initialT ((max_ == min_) ? 0.0 : 
               (clampDouble(initialValue_, min_, max_) - min_) / (max_ - min_) * periodInSeconds),
      min(min_),
      max(max_),
      reverse(reverse_),
      directionSetter(std::move(directionSetter))
{
    assert(periodInSeconds > 0.0);
    assert(initialT >= 0.0);
}

double RepeatingSimulation::x(double timeInSeconds) {
    const double totalTime = timeInSeconds + initialT;
    const double t = std::fmod(totalTime / periodInSeconds, 1.0);
    const bool isPlayingReverse = static_cast<int>(totalTime / periodInSeconds) % 2;

    if (reverse && isPlayingReverse) {
        directionSetter(AnimationDirection::Reverse);
        return lerpDouble(max, min, t);
    }
    directionSetter(AnimationDirection::Forward);
    return lerpDouble(min, max, t);
}

double RepeatingSimulation::dx(double timeInSeconds) {
    return (max - min) / periodInSeconds;
}

bool RepeatingSimulation::isDone(double /*timeInSeconds*/) {
    return false; // Never completes
}

}   // namespace keels