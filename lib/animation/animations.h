#ifndef ANIMATIONS_H
#define ANIMATIONS_H

#include <functional>
#include <memory>
#include <cmath>
#include <string>
#include <optional>

#include "animation.h"
#include "curves.h"

namespace flutter {
/// An animation that is always complete.
///
/// Using this constant is more efficient than building an [AnimationController] with an initial value of 1.0.
/// This is useful when an API requires an animation but you don't want to actually animate.
class AlwaysCompleteAnimation : public Animation<double> {
public:
    AlwaysCompleteAnimation() = default;

    void addListener(VoidCallback listener) override {}
    void removeListener(VoidCallback listener) override {}
    void addStatusListener(std::function<void(AnimationStatus)> listener) override {}
    void removeStatusListener(std::function<void(AnimationStatus)> listener) override {}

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

    void addListener(VoidCallback listener) override {}
    void removeListener(VoidCallback listener) override {}
    void addStatusListener(std::function<void(AnimationStatus)> listener) override {}
    void removeStatusListener(std::function<void(AnimationStatus)> listener) override {}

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

    void addListener(std::function<void()> listener) override {}
    void removeListener(std::function<void()> listener) override {}
    void addStatusListener(std::function<void(AnimationStatus)> listener) override {}
    void removeStatusListener(std::function<void(AnimationStatus)> listener) override {}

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
class ProxyAnimation : public Animation<double> {
public:
    explicit ProxyAnimation(std::shared_ptr<Animation<double>> animation = nullptr);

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
class ReverseAnimation : public Animation<double> {
public:
    explicit ReverseAnimation(std::shared_ptr<Animation<double>> parent);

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

    AnimationStatus getStatus() const override;
    double getValue() const override;

    std::string toString() const override;

private:
    std::shared_ptr<Animation<double>> parent;
    std::shared_ptr<Curve> curve;
    std::shared_ptr<Curve> reverseCurve;

    AnimationStatus curveDirection = AnimationStatus::dismissed;
    bool useForwardCurve() const;
};

/// An interface for combining multiple animations.
template <typename T>
class CompoundAnimation : public Animation<T> {
public:
    CompoundAnimation(
        std::shared_ptr<Animation<T>> first,
        std::shared_ptr<Animation<T>> next
    );

    AnimationStatus getStatus() const override;

protected:
    std::shared_ptr<Animation<T>> first;
    std::shared_ptr<Animation<T>> next;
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
}  // namespace flutter
#endif // ANIMATIONS_H