#ifndef FLUTTER_LIB_ANIMATION_ANIMATIONS_H
#define FLUTTER_LIB_ANIMATION_ANIMATIONS_H

#include <functional>
#include <memory>
#include <cmath>
#include <string>
#include <optional>

#include "animation.h"
#include "curves.h"
#include "listener_helpers.h"

namespace keels {
/// An animation that is always complete.
///
/// Using this constant is more efficient than building an [AnimationController] with an initial value of 1.0.
/// This is useful when an API requires an animation but you don't want to actually animate.
class AlwaysCompleteAnimation : public Animation<double> {
public:
    AlwaysCompleteAnimation() = default;

    void addListener(const std::shared_ptr<VoidCallback>& listener) override {}
    void removeListener(const std::shared_ptr<VoidCallback>& listener) override {}
    void addStatusListener(const std::shared_ptr<AnimationStatusListener>& listener) override {}
    void removeStatusListener(const std::shared_ptr<AnimationStatusListener>& listener) override {}

    AnimationStatus getStatus() const override { return AnimationStatus::completed; }
    double getValue() const override { return 1.0; }

    std::string toString() const override { return "kAlwaysCompleteAnimation"; }
};

/// An animation that is always dismissed.
///
/// Using this constant is more efficient than building an [AnimationController] with an initial value of 0.0.
/// This is useful when an API requires an animation but you don't want to actually animate.
class AlwaysDismissedAnimation : public Animation<double> {
public:
    AlwaysDismissedAnimation() = default;

    void addListener(const std::shared_ptr<VoidCallback>& listener) override {}
    void removeListener(const std::shared_ptr<VoidCallback>& listener) override {}
    void addStatusListener(const std::shared_ptr<AnimationStatusListener>& listener) override {}
    void removeStatusListener(const std::shared_ptr<AnimationStatusListener>& listener) override {}

    AnimationStatus getStatus() const override { return AnimationStatus::dismissed; }
    double getValue() const override { return 0.0; }

    std::string toString() const override { return "kAlwaysDismissedAnimation"; }
};

/// An animation that is always stopped at a given value.
///
/// [status] is always [AnimationStatus.forward].
template <typename T>
class AlwaysStoppedAnimation : public Animation<T> {
public:
    explicit AlwaysStoppedAnimation(T value) : value(value) {}

    void addListener(const std::shared_ptr<VoidCallback>& listener) override {}
    void removeListener(const std::shared_ptr<VoidCallback>& listener) override {}
    void addStatusListener(const std::shared_ptr<AnimationStatusListener>& listener) override {}
    void removeStatusListener(const std::shared_ptr<AnimationStatusListener>& listener) override {}

    AnimationStatus getStatus() const override { return AnimationStatus::forward; }
    T getValue() const override { return value; }

    std::string toStringDetails() const override {
        return "AlwaysStoppedAnimation " + std::to_string(value) + "; paused";
    }

private:
    T value;
};

/// An animation that proxies another animation.
///
/// Proxy animations are useful because the parent animation can be modified. For example, an object can create a proxy animation,
/// hand the proxy off to another object, and then later change the animation from which the proxy gets its value.
class ProxyAnimation : public Animation<double>,
                       public AnimationLocalListeners {
public:
    explicit ProxyAnimation(std::shared_ptr<Animation<double>> animation = nullptr);

    void didStartListening() override;

    void didStopListening() override;

    std::shared_ptr<Animation<double>> getParent() const { return parent; }
    void setParent(std::shared_ptr<Animation<double>> value);

    AnimationStatus getStatus() const override;
    double getValue() const override;

    std::string toString() const override;

private:
    std::shared_ptr<Animation<double>> parent;
    AnimationStatus status = AnimationStatus::dismissed;
    double value = 0.0;
};

/// An animation that runs in reverse.
///
/// If the parent animation runs from 0.0 to 1.0 in the forward direction, this animation runs from 1.0 to 0.0 in the reverse direction.
class ReverseAnimation : public Animation<double>,
                         public AnimationLocalStatusListeners {
public:
    explicit ReverseAnimation(std::shared_ptr<Animation<double>> parent_);

    // AnimationLazyListener lazyListener = AnimationLazyListener();
    // AnimationLocalStatusListeners localStatusListeners = AnimationLocalStatusListeners();

    void addListener(const std::shared_ptr<VoidCallback>& listener) override;
    void removeListener(const std::shared_ptr<VoidCallback>& listener) override;
    void didStartListening() override;
    void didStopListening() override;

    AnimationStatus getStatus() const override;
    double getValue() const override;

    std::string toString() const override;

private:
    std::shared_ptr<Animation<double>> parent;

    AnimationStatus reverseStatus(AnimationStatus status) const;
};

/// An animation that applies a curve to another animation.
class CurvedAnimation : public Animation<double> {
public:
    CurvedAnimation(
        std::shared_ptr<Animation<double>> parent,
        std::shared_ptr<Curve> curve,
        std::shared_ptr<Curve> reverseCurve = nullptr
    );

    void updateCurveDirection(AnimationStatus status);
    void dispose();
    AnimationStatus getStatus() const override;
    double getValue() const override;
    std::shared_ptr<Animation<double>> getParent() const;

    std::string toString() const override;

    void addListener(const std::shared_ptr<VoidCallback>& listener) override;
    void removeListener(const std::shared_ptr<VoidCallback>& listener) override;
    void addStatusListener(const std::shared_ptr<AnimationStatusListener>& listener) override;
    void removeStatusListener(const std::shared_ptr<AnimationStatusListener>& listener) override;

private:
    std::shared_ptr<Animation<double>> parent;
    std::shared_ptr<Curve> curve;
    std::shared_ptr<Curve> reverseCurve;
    bool isDisposed = false;

    AnimationStatus curveDirection = AnimationStatus::dismissed;
    bool useForwardCurve() const;
};

enum class TrainHoppingMode { Minimize, Maximize };
/// This animation starts by proxying one animation, but when the value of that
/// animation crosses the value of the second (either because the second is
/// going in the opposite direction, or because the one overtakes the other),
/// the animation hops over to proxying the second animation.
class TrainHoppingAnimation : public Animation<double>,
                              public AnimationLocalListeners {
public:
    /// Creates a train-hopping animation.
    ///
    /// The current train argument must not be null but the next train argument
    /// can be null. If the next train is null, then this object will just proxy
    /// the first animation and never hop.
    TrainHoppingAnimation(
        std::shared_ptr<Animation<double>> currentTrain,
        std::shared_ptr<Animation<double>> nextTrain,
        std::function<void()> onSwitchedTrain = nullptr
    );

    /// The animation that is currently driving this animation.
    ///
    /// The identity of this object will change from the first animation to the
    /// second animation when [onSwitchedTrain] is called.
    std::shared_ptr<Animation<double>> getCurrentTrain() const {
        return currentTrain;
    }

    /// Called when this animation switches to be driven by the second animation.
    ///
    /// This is not called if the two animations provided to the constructor have
    /// the same value at the time of the call to the constructor. In that case,
    /// the second animation is used from the start, and the first is ignored.
    std::function<void()> onSwitchedTrain;

    AnimationStatus getStatus() const override {
        return currentTrain->getStatus();
    }

    double getValue() const override {
        return currentTrain->getValue();
    }

    /// Frees all the resources used by this performance.
    /// After this is called, this object is no longer usable.
    void dispose();

    std::string toString() const override;

protected:
    /// This implementation ignores listener registrations.
    void didRegisterListener() override {};

    /// This implementation ignores listener registrations.
    void didUnregisterListener() override {};

private:
    void statusChangeHandler(AnimationStatus status);
    void valueChangeHandler();

    std::shared_ptr<Animation<double>> currentTrain;
    std::shared_ptr<Animation<double>> nextTrain;
    std::optional<TrainHoppingMode> mode;
    std::optional<AnimationStatus> lastStatus;
    std::optional<double> lastValue;
    
};

/// An interface for combining multiple animations.
template <typename T>
class CompoundAnimation : public Animation<T>,
                          public AnimationLocalListeners {
public:
    CompoundAnimation(
        std::shared_ptr<Animation<T>> first,
        std::shared_ptr<Animation<T>> next
    );

    void didStartListening() override;
    void didStopListening() override;
    void maybeNotifyStatusListeners(AnimationStatus _);
    void maybeNotifyListeners();

    AnimationStatus getStatus() const override;
    // T getValue() const override;

protected:
    std::shared_ptr<Animation<T>> first;
    std::shared_ptr<Animation<T>> next;
    AnimationStatus lastStatus;
    T lastValue;
};

/// An animation that tracks the average value of two animations.
class AnimationMean : public CompoundAnimation<double> {
public:
    AnimationMean(
        std::shared_ptr<Animation<double>> left,
        std::shared_ptr<Animation<double>> right
    );

    double getValue() const override;
};

/// An animation that tracks the maximum value of two animations.
template <typename T>
class AnimationMax : public CompoundAnimation<T> {
public:
    AnimationMax(
        std::shared_ptr<Animation<T>> first,
        std::shared_ptr<Animation<T>> next
    );

    T getValue() const override;
};

/// An animation that tracks the minimum value of two animations.
template <typename T>
class AnimationMin : public CompoundAnimation<T> {
public:
    AnimationMin(
        std::shared_ptr<Animation<T>> first,
        std::shared_ptr<Animation<T>> next
    );

    T getValue() const override;
};
}  // namespace keels
#endif // ANIMATIONS_H