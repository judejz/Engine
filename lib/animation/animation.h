#ifndef FLUTTER_LIB_ANIMATION_ANIMATION_H
#define FLUTTER_LIB_ANIMATION_ANIMATION_H

#include <functional>
#include <string>
#include <memory>
#include "flutter/lib/foundation/change_notifier.h"

namespace keels {
/// The status of an animation.
enum class AnimationStatus {
    unknown = 0,// Animation is unknown
    dismissed,  // Animation is stopped at the beginning
    forward,    // Animation runs from start to end
    reverse,    // Animation runs from end to start
    completed   // Animation is stopped at the end
};

using AnimationStatusListener = std::function<void(AnimationStatus)>;

template <typename T>
class Animation;

template <typename T>
class AnimatedEvaluation;

template <typename T>
class ChainedEvaluation;

template <typename T>
class CallbackAnimatable;

template <typename T>
class Animatable {
public:
    virtual ~Animatable() = default;

    virtual T transform(double t) = 0;

    virtual std::string toString() const = 0;

    T evaluate(Animation<double>& animation);

    std::shared_ptr<Animation<T>> animate(Animation<double>& parent) {
        return std::make_shared<AnimatedEvaluation<T>>(parent, *this);
    }

    std::shared_ptr<Animatable<T>> chain(Animatable<double>& parent) {
        return std::make_shared<ChainedEvaluation<T>>(parent, *this);
    }

    static Animatable<T> fromCallback(std::function<T(double)> callback_) {
        return CallbackAnimatable<T>(std::move(callback_));
    }
};

/// A concrete subclass of `Animatable` used by `Animatable.fromCallback`.
template<typename T>
class CallbackAnimatable : public Animatable<T> {
public:
    explicit CallbackAnimatable(std::function<T(double)> callback_)
        : callback(std::move(callback_)) {}

    T transform(double t) override {
        return callback(t);
    }

private:
    std::function<T(double)> callback;
};

// Define _ChainedEvaluation class
template <typename T>
class ChainedEvaluation : public Animatable<T> {
public:
    ChainedEvaluation(Animatable<double>& parent, Animatable<T>& evaluatable)
        : parent_(parent), evaluatable_(evaluatable) {}

    T transform(double t) override {
        return evaluatable_.transform(parent_.transform(t));
    }

    std::string toString() const {
        return parent_.toString() + "->" + evaluatable_.toString();
    }

private:
    Animatable<double>& parent_;
    Animatable<T>& evaluatable_;
};

/// Base class for animations of type `T`.
template <typename T>
class Animation : public ValueListenable<T>, public std::enable_shared_from_this<Animation<T>> {
public:
    virtual ~Animation() = default;

    /// Adds a listener that is called whenever the animation's value changes.
    virtual void addListener(const std::shared_ptr<VoidCallback>& listener) override {}

    /// Removes a listener.
    virtual void removeListener(const std::shared_ptr<VoidCallback>& listener) override {}

    /// Adds a status listener that is called whenever the animation's status changes.
    virtual void addStatusListener(const std::shared_ptr<AnimationStatusListener>& listener) = 0;

    /// Removes a status listener.
    virtual void removeStatusListener(const std::shared_ptr<AnimationStatusListener>& listener) = 0;

    /// Gets the current status of the animation.
    virtual AnimationStatus getStatus() const = 0;

    /// Gets the current value of the animation.
    T getValue() const override = 0;

    /// Checks if the animation is dismissed (stopped at the beginning).
    bool isDismissed() const { return getStatus() == AnimationStatus::dismissed; }

    /// Checks if the animation is completed (stopped at the end).
    bool isCompleted() const { return getStatus() == AnimationStatus::completed; }

    /// Links the animation with an [Animatable] object to generate a new animation.
    template <typename U>
    std::shared_ptr<Animation<U>> drive(std::shared_ptr<Animatable<U>> child) {
        auto parent = std::dynamic_pointer_cast<Animation<double>>(this->shared_from_this());
        assert(parent != nullptr);
        return child->animate(*parent);
        // return child->animate(*(std::dynamic_pointer_cast<Animation<double>>(this->shared_from_this())));
    }

    /// Returns a string representation of the animation.
    virtual std::string toString() const override {
        return "Animation(" + toStringDetails() + ")";
    }

    /// Provides a string description of the animation status.
    virtual std::string toStringDetails() const {
        switch (getStatus()) {
            case AnimationStatus::forward:   return "▶";
            case AnimationStatus::reverse:   return "◀";
            case AnimationStatus::completed: return "⏭";
            case AnimationStatus::dismissed: return "⏮";
            default: return "unknown";
        }
    }

private:
    uint64_t nextListenerId_ = 0;  // Used to generate unique identifiers
};

// Define AnimatedEvaluation class
template <typename T>
class AnimatedEvaluation : public Animation<T> {
public:
    AnimatedEvaluation(Animation<double>& parent, Animatable<T>& evaluatable)
        : parent_(parent), evaluatable_(evaluatable) {}

    AnimationStatus getStatus() const override {
        return parent_.getStatus();
    }

    T getValue() const override {
        return evaluatable_.evaluate(parent_);
    }

    std::string toString() const override {
        return parent_.toString() + "->" + evaluatable_.toString();
    }

    void addListener(const std::shared_ptr<VoidCallback>& listener) override {
        parent_.addListener(listener);
    }
    void removeListener(const std::shared_ptr<VoidCallback>& listener) override {
        parent_.removeListener(listener);
    }

    void addStatusListener(const std::shared_ptr<AnimationStatusListener>& listener) override {
        parent_.addStatusListener(listener);
    }
    void removeStatusListener(const std::shared_ptr<AnimationStatusListener>& listener) override {
        parent_.removeStatusListener(listener);
    }

private:
    Animation<double>& parent_;
    Animatable<T>& evaluatable_;
};

template <typename T>
T Animatable<T>::evaluate(Animation<double>& animation) {
    return transform(animation.getValue());
}

/// An animation implementation that delegates to [ValueListenable].
template <typename T>
class ValueListenableDelegateAnimation : public Animation<T> {
public:
    ValueListenableDelegateAnimation(
        std::shared_ptr<ValueListenable<T>> listenable,
        std::function<T(T)> transformer = nullptr
    ) : listenable_(listenable), transformer_(transformer) {}

    ~ValueListenableDelegateAnimation() override {}

    void addListener(const std::shared_ptr<VoidCallback>& listener) override {
        listenable_->addListener(listener);
    }

    void removeListener(const std::shared_ptr<VoidCallback>& listener) override {
        listenable_->removeListener(listener);
    }

    void addStatusListener(const std::shared_ptr<AnimationStatusListener>& listener) override {
        // Status does not change, so no need to handle.
    } 

    void removeStatusListener(const std::shared_ptr<AnimationStatusListener>& listener) override {
        // Status does not change, so no need to handle.
    }

    AnimationStatus getStatus() const override {
        return AnimationStatus::forward;
    }

    T getValue() const override {
        return transformer_ ? transformer_(listenable_->getValue()) : listenable_->getValue();
    }

private:
    std::shared_ptr<ValueListenable<T>> listenable_;
    std::function<T(T)> transformer_;
    std::vector<std::shared_ptr<VoidCallback>> valueListeners_;
    int64_t valueListenerCounter = 0;
};

template class Animation<double>;
}  // namespace keels
#endif // ANIMATION_H