#ifndef FLUTTER_LIB_ANIMATION_TWEEN_H
#define FLUTTER_LIB_ANIMATION_TWEEN_H

#include <functional>
#include <memory>
#include <string>
#include <cmath>
#include <iostream>
#include <cassert>
#include <cstdint>

#include "animation.h"
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/ui/painting.h"

namespace keels {

template <typename T>
class Animatable {
public:
    virtual ~Animatable() = default;

    virtual T transform(double t) = 0;

    virtual std::string toString() const = 0;

    T evaluate(Animation<double>& animation);

    std::shared_ptr<Animation<T>> animate(Animation<double>& parent);

    std::shared_ptr<Animatable<T>> chain(Animatable<double>& parent);

    static Animatable<T> fromCallback(std::function<T(double)> callback_);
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

// Define AnimatedEvaluation class
template <typename T>
class AnimatedEvaluation : public Animation<T> {
public:
    AnimatedEvaluation(Animation<double>& parent, Animatable<T>& evaluatable);

    AnimationStatus getStatus() const override;

    T getValue() const override;

    std::string toString() const override;

    void addStatusListener(std::function<void(AnimationStatus)> listener) override {}
    void removeStatusListener(std::function<void(AnimationStatus)> listener) override {}

private:
    Animation<double>& parent_;
    Animatable<T>& evaluatable_;
};

// Define _ChainedEvaluation class
template <typename T>
class ChainedEvaluation : public Animatable<T> {
public:
    ChainedEvaluation(Animatable<double>& parent, Animatable<T>& evaluatable);

    T transform(double t) override;

    std::string toString() const override;

private:
    Animatable<double>& parent_;
    Animatable<T>& evaluatable_;
};

// Define Tween class
template <typename T>
class Tween : public Animatable<T> {
public:
    Tween(T begin, T end);

    T transform(double t) override;

    virtual T lerp(double t) = 0;
    
protected:
    T begin_;
    T end_;
};

// Define ReverseTween class
template <typename T>
class ReverseTween : public Tween<T> {
public:
    ReverseTween(Tween<T>& parent);

    T lerp(double t) override;

private:
    Tween<T>& parent_;
};

// Define ColorTween class
class ColorTween : public Tween<Color> {
public:
    ColorTween(Color begin, Color end);

    Color lerp(double t) override;
};

// Define SizeTween class
class SizeTween : public Tween<Size> {
public:
    SizeTween(Size begin, Size end);

    Size lerp(double t) override;
};

// Define RectTween class
class RectTween : public Tween<Rect> {
public:
    RectTween(Rect begin, Rect end);

    Rect lerp(double t) override;
};

// Define IntTween class
class IntTween : public Tween<int64_t> {
public:
    IntTween(int64_t begin, int64_t end);

    int64_t lerp(double t) override;
};

// Define StepTween class
class StepTween : public Tween<int64_t> {
public:
    StepTween(int64_t begin, int64_t end);

    int64_t lerp(double t) override;
};

// Define ConstantTween class
template <typename T>
class ConstantTween : public Tween<T> {
public:
    ConstantTween(T value);

    T lerp(double t) override;
};

// Define CurveTween class
class CurveTween : public Animatable<double> {
public:
    CurveTween(std::function<double(double)> curve);

    double transform(double t) override;

private:
    std::function<double(double)> curve_;
};

} // namespace keels

#endif // TWEEN_H