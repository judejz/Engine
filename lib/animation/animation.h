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

/// Callback function type for listening to animation status changes.
using AnimationStatusListener = std::function<void(AnimationStatus)>;

/// Base class for animations of type `T`.
template <typename T>
class Animation : public ValueListenable<T>, public std::enable_shared_from_this<Animation<T>> {
public:
    virtual ~Animation() = default;

    /// Adds a listener that is called whenever the animation's value changes.
    void addListener(const std::shared_ptr<VoidCallback>& listener) override {
        valueListeners_.emplace_back(listener);
    }

    /// Removes a listener.
    void removeListener(const std::shared_ptr<VoidCallback>& listener) override {
        // [TODO]: listener comparation
        // auto it = std::find(valueListeners_.begin(), valueListeners_.end(), listener);
        // if (it != valueListeners_.end()) {
        //     valueListeners_.erase(it);
        // }
    }

    /// Adds a status listener that is called whenever the animation's status changes.
    virtual void addStatusListener(AnimationStatusListener listener) = 0;

    /// Removes a status listener.
    virtual void removeStatusListener(AnimationStatusListener listener) = 0;

    /// Gets the current status of the animation.
    virtual AnimationStatus getStatus() const = 0;

    /// Gets the current value of the animation.
    T getValue() const override = 0;

    /// Checks if the animation is dismissed (stopped at the beginning).
    bool isDismissed() const { return getStatus() == AnimationStatus::dismissed; }

    /// Checks if the animation is completed (stopped at the end).
    bool isCompleted() const { return getStatus() == AnimationStatus::completed; }

    /// Links the animation with an [Animatable] object to generate a new animation.
    // template <typename U>
    // std::shared_ptr<Animation<U>> drive(std::shared_ptr<Animatable<U>> child) {
    //     return child->animate(std::dynamic_pointer_cast<Animation<double>>(shared_from_this()));
    // }

    /// Returns a string representation of the animation.
    std::string toString() const override {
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
    std::vector<std::shared_ptr<VoidCallback>> valueListeners_;
    uint64_t nextListenerId_ = 0;  // Used to generate unique identifiers
};

/// An animation implementation that delegates to [ValueListenable].
template <typename T>
class ValueListenableDelegateAnimation : public Animation<T> {
public:
    ValueListenableDelegateAnimation(
        std::shared_ptr<ValueListenable<T>> listenable,
        std::function<T(T)> transformer = nullptr
    ) : listenable_(listenable), transformer_(transformer) {
        listenable_->addListener([this]() { this->notifyListeners(); });
    }

    ~ValueListenableDelegateAnimation() override {
        listenable_->removeListener([this]() { this->notifyListeners(); });
    }

    void addStatusListener(AnimationStatusListener listener) override {
        // Status does not change, so no need to handle.
    }

    void removeStatusListener(AnimationStatusListener listener) override {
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
};
}  // namespace keels
#endif // ANIMATION_H