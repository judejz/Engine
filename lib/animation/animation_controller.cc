// animation_controller.cpp
#include "animation_controller.h"
#include <algorithm>
#include <iostream>
#include "flutter/lib/base/clamp.h"

namespace keels {

AnimationController::AnimationController(
    TickerProvider& vsync,
    double lowerBound_,
    double upperBound_,
    std::optional<double> initialValue_,
    const Duration& duration_,
    const Duration& reverseDuration_,
    AnimationBehavior behavior_
) : lowerBound(lowerBound_),
    upperBound(upperBound_),
    behavior(behavior_),
    direction(AnimationDirection::Forward),
    duration(duration_),
    reverseDuration(reverseDuration_),
    ticker(vsync.createTicker([this](const Duration& tickerDuration) { this->tick(tickerDuration); }))
{
    internalSetValue(initialValue_.has_value() ? initialValue_.value() : lowerBound_);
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
    ticker(vsync.createTicker([this](const Duration& tickerDuration) { this->tick(tickerDuration); }))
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

bool AnimationController::isAnimating() const {
    return ticker && ticker->isActive();
}

double AnimationController::getVelocity() const {
    if (!isAnimating()) {
      return 0.0;
    }
    return simulation->dx((double)lastElapsedDuration.value().inMicroseconds() / (double)1e6 );
}

void AnimationController::addListener(const std::shared_ptr<VoidCallback>& listener) {
    AnimationLocalListeners::addListener(listener);
}

void AnimationController::removeListener(const std::shared_ptr<VoidCallback>& listener) {
    AnimationLocalListeners::removeListener(listener);
}

void AnimationController::addStatusListener(const std::shared_ptr<AnimationStatusListener>& listener) {
    AnimationLocalListeners::addStatusListener(listener);
}

void AnimationController::removeStatusListener(const std::shared_ptr<AnimationStatusListener>& listener) {
    AnimationLocalListeners::removeStatusListener(listener);
}

void AnimationController::setValue(double newValue) {
    stop();
    internalSetValue(newValue);
    notifyListeners();
    checkStatusChanged();
}

void AnimationController::setDuration(const Duration& duration) {
    this->duration = duration;
}

void AnimationController::setReverseDuration(const Duration& duration) {
    reverseDuration = duration;
}

void AnimationController::internalSetValue(double newValue) {
    value = clampDouble(newValue, lowerBound, upperBound);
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
            notifyStatusListeners(status);
    }
}

void AnimationController::directionSetter(AnimationDirection direction_) {
    direction = direction_;
    status = (direction == AnimationDirection::Forward) ? AnimationStatus::forward : AnimationStatus::reverse;
    checkStatusChanged();
}

void AnimationController::tick(Duration elapsed) {      // on_tick called by Ticker::Tick(const Duration& timeStamp)
    if (!simulation) return;
    double elapsedInSeconds = (double)elapsed.inMicroseconds() / (double)1e6;
    lastElapsedDuration = elapsed;
    value = clampDouble(simulation->x(elapsedInSeconds), lowerBound, upperBound);

    if (simulation->isDone(elapsedInSeconds)) {
        status = (direction == AnimationDirection::Forward) ? 
                 AnimationStatus::completed : 
                 AnimationStatus::dismissed;
        stop(false);
    }
    notifyListeners();
    checkStatusChanged();
}

/// TODO:: resync needed by rendering module
// void AnimationController::resync(TickerProvider vsync) {
//     auto oldTicker = std::move(ticker);
//     // ticker = vsync.createTicker(tick);
//     ticker = vsync.createTicker([this](const Duration& duration) 
//         { this->tick(Duration(milliseconds)); });
//     ticker->absorbTicker(*oldTicker);
// }

void AnimationController::stop(bool canceled) {
    lastElapsedDuration = std::nullopt;
    simulation.reset();
    ticker->Stop(canceled);
}

void AnimationController::reset() {
    setValue(lowerBound);
}

void AnimationController::dispose() {
    ticker->dispose();
    // simulation.reset();
    clearListeners();
    clearStatusListeners();
}

std::shared_ptr<TickerFuture> AnimationController::forward(double from) {
    assert(duration.inMicroseconds() > 0 && "Duration must be set before calling forward()");
    assert(ticker && "AnimationController.forward() called after dispose()");

    direction = AnimationDirection::Forward;
    if (!std::isnan(from)) {
        setValue(from);
    }
    return animateToInternal(upperBound, std::nullopt);
}

std::shared_ptr<TickerFuture> AnimationController::reverse(double from) {
    assert((duration.inMicroseconds() > 0 || reverseDuration.inMicroseconds() > 0) && 
           "Duration or reverseDuration must be set before calling reverse()");
    assert(ticker && "AnimationController.reverse() called after dispose()");

    direction = AnimationDirection::Reverse;
    if (!std::isnan(from)) {
        setValue(from);
    }
    return animateToInternal(lowerBound, std::nullopt);
}

std::shared_ptr<TickerFuture> AnimationController::animateTo(double target, const std::optional<Duration>& duration_, const Curve& curve) {
    assert((duration.inMicroseconds() > 0 
            || (duration_.has_value() && duration_.value().inMicroseconds() > 0)) && 
           "Duration must be set before calling animateTo()");
    assert(ticker && "AnimationController.animateTo() called after dispose()");

    direction = AnimationDirection::Forward;
    return animateToInternal(target, duration_, curve);
}

std::shared_ptr<TickerFuture> AnimationController::animateBack(double target, const std::optional<Duration>& duration_, const Curve& curve) {
    assert((duration.inMicroseconds() > 0 || reverseDuration.inMicroseconds() > 0
            || (duration_.has_value() && duration_.value().inMicroseconds() > 0)) && 
           "Duration or reverseDuration must be set before calling animateBack()");
    assert(ticker && "AnimationController.animateBack() called after dispose()");

    direction = AnimationDirection::Reverse;
    return animateToInternal(target, duration_, curve);
}

std::shared_ptr<TickerFuture> AnimationController::repeat(bool reverse, double min_, double max_, const Duration& period) {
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

std::shared_ptr<TickerFuture> AnimationController::fling(double velocity, const SpringDescription& springDescription_, std::optional<AnimationBehavior> animationBehavior) {
    direction = velocity < 0.0 ? AnimationDirection::Reverse : AnimationDirection::Forward;
    double target = velocity < 0.0 ? lowerBound - kFlingTolerance.getDistance()
                                   : upperBound + kFlingTolerance.getDistance();
    
    AnimationBehavior currentBehavior = animationBehavior.has_value() ? animationBehavior.value() : behavior;
    // Todo: Now, multiple Binding::getInstance() will cause error in BindingBase::initServiceExtensions().
    // double scale = [&] {  
    //     if (currentBehavior == AnimationBehavior::Normal &&  
    //         SemanticsBinding::getInstance().getDisableAnimations()) {  
    //         return 200.0;  
    //     } else if (currentBehavior == AnimationBehavior::Normal ||  
    //                 currentBehavior == AnimationBehavior::Preserve) {  
    //         return 1.0;  
    //     }
    //     assert(false);  
    //     return 1.0;  
    //     }();
    double scale = (currentBehavior == AnimationBehavior::Normal || currentBehavior == AnimationBehavior::Preserve) 
                   ? 1.0 : 200.0;
    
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

std::shared_ptr<TickerFuture> AnimationController::animateWith(std::unique_ptr<Simulation> simulation) {
    assert(ticker && "AnimationController.animateWith() called after dispose()");
    stop();
    direction = AnimationDirection::Forward;
    return startSimulation(std::move(simulation));
}


std::shared_ptr<TickerFuture> AnimationController::animateToInternal(double target, const std::optional<Duration>& duration_, const Curve& curve) {
    // Todo: Now, multiple Binding::getInstance() will cause error in BindingBase::initServiceExtensions().
    // double scale = [&] {
    //     if (behavior == AnimationBehavior::Normal && SemanticsBinding::getInstance().getDisableAnimations()) {
    //         return 0.05;
    //     } else if (behavior == AnimationBehavior::Normal || behavior == AnimationBehavior::Preserve) {
    //         return 1.0;
    //     }
    //     assert(false);
    //     return 1.0;
    //     }();
    double scale = (behavior == AnimationBehavior::Normal || behavior == AnimationBehavior::Preserve)
                   ? 1.0 : 0.05;

    std::optional<Duration> simulationDuration = duration_;
    if (simulationDuration == std::nullopt) {
        assert(!(duration == Duration::Zero() && direction == AnimationDirection::Forward));
        assert(!(duration == Duration::Zero() && direction == AnimationDirection::Reverse && reverseDuration == Duration::Zero()));
        double range = upperBound - lowerBound;
        double remainingFraction = std::isfinite(range) ? std::abs(target - value) / range : 1.0;
        Duration directionDuration =
            direction == AnimationDirection::Reverse && reverseDuration != Duration::Zero()
            ? reverseDuration
            : duration;
        simulationDuration = Duration((int64_t)(directionDuration.inMicroseconds() * remainingFraction));
    }
    else if(target == value){
        simulationDuration = Duration::Zero();
    }

    stop();
    if (simulationDuration.value().inMicroseconds() == 0) {
        if (value != target) {
            value = clampDouble(target, lowerBound, upperBound);
            notifyListeners();
        }
        status = (direction == AnimationDirection::Forward) ? AnimationStatus::completed : AnimationStatus::dismissed;
        checkStatusChanged();
        auto ret = std::make_shared<TickerFuture>();
        ret->Complete();
        return ret;
    }

    assert(simulationDuration.value().inMicroseconds() > 0);
    assert(!isAnimating());
    return startSimulation(std::make_unique<InterpolationSimulation>(
        value, target, simulationDuration.value(), curve, scale
    ));
}

std::shared_ptr<TickerFuture> AnimationController::startSimulation(std::unique_ptr<Simulation> simulation_) {
    simulation = std::move(simulation_);
    lastElapsedDuration = Duration::Zero();
    value = clampDouble(simulation->x(0.0), lowerBound, upperBound);
    auto future_ = ticker->Start();
    status = (direction == AnimationDirection::Forward) ? AnimationStatus::forward : AnimationStatus::reverse;
    checkStatusChanged();
    return future_;
}

InterpolationSimulation::InterpolationSimulation(
    double begin_, 
    double end_,
    const Duration& duration_,
    const Curve& curve_,
    double scale_)
    : Simulation(),
      durationInMicroseconds(std::round(duration_.inMicroseconds() * scale_)),
      begin(begin_),
      end(end_),
      curve(curve_)
{
    assert(duration_.inMicroseconds() > 0 && "Duration must be positive");
}

double InterpolationSimulation::x(double timeInSeconds) {
    const double t = clampDouble(timeInSeconds * 1e6 / durationInMicroseconds, 0.0, 1.0);
    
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
    return timeInSeconds * 1e6 >= durationInMicroseconds;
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