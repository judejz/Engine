#ifndef FLUTTER_LIB_ANIMATION_TWEEN_H
#define FLUTTER_LIB_ANIMATION_TWEEN_H

#include <functional>
#include <memory>
#include <string>
#include <cmath>
#include <iostream>
#include <cassert>
#include <cstdint>
#include <type_traits>
#include <utility>

#include "animation.h"
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/ui/painting.h"

namespace keels {

// check + - * operator
template <typename T, typename = void>
struct has_addition : std::false_type {};

template <typename T>
struct has_addition<T, std::void_t<decltype(std::declval<T>() + std::declval<T>())>> 
    : std::true_type {};

template <typename T, typename = void>
struct has_subtraction : std::false_type {};

template <typename T>
struct has_subtraction<T, std::void_t<decltype(std::declval<T>() - std::declval<T>())>> 
    : std::true_type {};

template <typename T, typename = void>
struct has_multiplication : std::false_type {};

template <typename T>
struct has_multiplication<T, std::void_t<decltype(std::declval<T>() * std::declval<T>())>> 
    : std::true_type {};

template <typename T>
struct has_arithmetic_operators 
    : std::integral_constant<bool,
        has_addition<T>::value &&
        has_subtraction<T>::value &&
        has_multiplication<T>::value> {};

// Define Tween class
template <typename T>
class Tween : public Animatable<T> {
public:
    Tween(T begin, T end): begin_(begin), end_(end) {}

    T transform(double t) override {
        if (t == 0.0) {
            return begin_;
        }
        if (t == 1.0) {
            return end_;
        }
        return lerp(t);
    }

    virtual T lerp(double t) {
        if constexpr (has_arithmetic_operators<T>::value) {
            // support operator +-*/
            return begin_ + (end_ - begin_) * t;
        } else {
            // TODO: check conditions where type do not support +-*
            // method 1
            return T();

            // method 2: build_error
            // static_assert(has_arithmetic_operators<T>::value,
            //     "Type T must support +, -, * operators");
            
            // method 3: runtime_error
            // throw std::runtime_error("Arithmetic operators not supported");
        }
    }
    
    virtual std::string toString() const override { return "Tween"; }

    T getBegin() { return begin_; }
    T getEnd() { return end_; }

protected:
    T begin_;
    T end_;
};

// Define ReverseTween class
template <typename T>
class ReverseTween : public Tween<T> {
public:
    ReverseTween(Tween<T>& parent): Tween<T>(parent.getEnd(), parent.getBegin()), parent_(parent) {}

    T lerp(double t) override { return parent_.lerp(1.0 - t); }

    std::string toString() const override { return "ReverseTween"; }

private:
    Tween<T>& parent_;
};

// Define ColorTween class
class ColorTween : public Tween<Color> {
public:
    ColorTween(Color begin, Color end);

    Color lerp(double t) override;

    std::string toString() const override;
};

// Define SizeTween class
class SizeTween : public Tween<Size> {
public:
    SizeTween(Size begin, Size end);

    Size lerp(double t) override;

    std::string toString() const override;
};

// Define RectTween class
class RectTween : public Tween<Rect> {
public:
    RectTween(Rect begin, Rect end);

    Rect lerp(double t) override;

    std::string toString() const override;
};

// Define IntTween class
class IntTween : public Tween<int64_t> {
public:
    IntTween(int64_t begin, int64_t end);

    int64_t lerp(double t) override;

    std::string toString() const override;
};

// Define StepTween class
class StepTween : public Tween<int64_t> {
public:
    StepTween(int64_t begin, int64_t end);

    int64_t lerp(double t) override;

    std::string toString() const override;
};

// Define ConstantTween class
template <typename T>
class ConstantTween : public Tween<T> {
public:
    ConstantTween(T value): Tween<T>(value, value) {}

    T lerp(double t) override { return this->getBegin();}

    std::string toString() const override { return "ConstantTween"; }
};

// Define CurveTween class
class CurveTween : public Animatable<double> {
public:
    CurveTween(std::function<double(double)> curve);

    double transform(double t) override;

    std::string toString() const override;

private:
    std::function<double(double)> curve_;
};

} // namespace keels

#endif // TWEEN_H