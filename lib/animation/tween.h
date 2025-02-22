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

namespace keels {

class Color {
public:
    // Default constructor, creates a transparent black color (ARGB: 0x00000000)
    constexpr Color() : value_(0x00000000) {}

    // Construct color from ARGB value
    constexpr explicit Color(uint32_t argb) : value_(argb) {}

    // Construct color from individual A, R, G, B components
    constexpr Color(uint8_t a, uint8_t r, uint8_t g, uint8_t b)
        : value_((static_cast<uint32_t>(a) << 24) |
                 (static_cast<uint32_t>(r) << 16) |
                 (static_cast<uint32_t>(g) << 8)  |
                 static_cast<uint32_t>(b)) {}

    // Get the ARGB value of the color
    constexpr uint32_t value() const { return value_; }

    // Get the Alpha component
    constexpr uint8_t alpha() const { return static_cast<uint8_t>((value_ >> 24) & 0xFF); }

    // Get the Red component
    constexpr uint8_t red() const { return static_cast<uint8_t>((value_ >> 16) & 0xFF); }

    // Get the Green component
    constexpr uint8_t green() const { return static_cast<uint8_t>((value_ >> 8) & 0xFF); }

    // Get the Blue component
    constexpr uint8_t blue() const { return static_cast<uint8_t>(value_ & 0xFF); }

    // Set the Alpha component
    constexpr void setAlpha(uint8_t a) {
        value_ = (value_ & 0x00FFFFFF) | (static_cast<uint32_t>(a) << 24);
    }

    // Set the Red component
    constexpr void setRed(uint8_t r) {
        value_ = (value_ & 0xFF00FFFF) | (static_cast<uint32_t>(r) << 16);
    }

    // Set the Green component
    constexpr void setGreen(uint8_t g) {
        value_ = (value_ & 0xFFFF00FF) | (static_cast<uint32_t>(g) << 8);
    }

    // Set the Blue component
    constexpr void setBlue(uint8_t b) {
        value_ = (value_ & 0xFFFFFF00) | static_cast<uint32_t>(b);
    }

    // Return a string representation of the color
    std::string toString() const {
        char buffer[9];  // 8 characters + 1 null terminator
        snprintf(buffer, sizeof(buffer), "%08X", value_);
        return "Color(ARGB: 0x" + std::string(buffer) + ")";
    }

    // Check if two colors are equal
    constexpr bool operator==(const Color& other) const {
        return value_ == other.value_;
    }

    // Check if two colors are not equal
    constexpr bool operator!=(const Color& other) const {
        return value_ != other.value_;
    }

    static Color lerp(const Color& begin, const Color& end, double t) {
        return Color(
            static_cast<uint8_t>(begin.alpha() + (end.alpha() - begin.alpha()) * t),
            static_cast<uint8_t>(begin.red() + (end.red() - begin.red()) * t),
            static_cast<uint8_t>(begin.green() + (end.green() - begin.green()) * t),
            static_cast<uint8_t>(begin.blue() + (end.blue() - begin.blue()) * t)
        );
    }

private:
    // Store the ARGB value of the color
    uint32_t value_;
};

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