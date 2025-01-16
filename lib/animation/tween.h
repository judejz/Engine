#ifndef TWEEN_H
#define TWEEN_H

#include <functional>
#include <memory>
#include <string>
#include <cmath>
#include <iostream>
#include <cassert>
#include <cstdint>
#include "flutter/shell/platform/common/geometry.h"

namespace flutter {
// 前向声明 Animation
template <typename T>
class Animation;

enum class AnimationStatus;

class Color {
public:
    // 默认构造函数，创建一个透明的黑色（ARGB: 0x00000000）
    constexpr Color() : value_(0x00000000) {}

    // 从 ARGB 值构造颜色
    constexpr explicit Color(uint32_t argb) : value_(argb) {}

    // 从单独的 A、R、G、B 分量构造颜色
    constexpr Color(uint8_t a, uint8_t r, uint8_t g, uint8_t b)
        : value_((static_cast<uint32_t>(a) << 24) |
                 (static_cast<uint32_t>(r) << 16) |
                 (static_cast<uint32_t>(g) << 8)  |
                 static_cast<uint32_t>(b)) {}

    // 获取颜色的 ARGB 值
    constexpr uint32_t value() const { return value_; }

    // 获取 Alpha 分量
    constexpr uint8_t alpha() const { return static_cast<uint8_t>((value_ >> 24) & 0xFF); }

    // 获取 Red 分量
    constexpr uint8_t red() const { return static_cast<uint8_t>((value_ >> 16) & 0xFF); }

    // 获取 Green 分量
    constexpr uint8_t green() const { return static_cast<uint8_t>((value_ >> 8) & 0xFF); }

    // 获取 Blue 分量
    constexpr uint8_t blue() const { return static_cast<uint8_t>(value_ & 0xFF); }

    // 设置 Alpha 分量
    constexpr void setAlpha(uint8_t a) {
        value_ = (value_ & 0x00FFFFFF) | (static_cast<uint32_t>(a) << 24);
    }

    // 设置 Red 分量
    constexpr void setRed(uint8_t r) {
        value_ = (value_ & 0xFF00FFFF) | (static_cast<uint32_t>(r) << 16);
    }

    // 设置 Green 分量
    constexpr void setGreen(uint8_t g) {
        value_ = (value_ & 0xFFFF00FF) | (static_cast<uint32_t>(g) << 8);
    }

    // 设置 Blue 分量
    constexpr void setBlue(uint8_t b) {
        value_ = (value_ & 0xFFFFFF00) | static_cast<uint32_t>(b);
    }

    // 返回颜色的字符串表示
    std::string toString() const {
        char buffer[9];  // 8 个字符 + 1 个终止符
        snprintf(buffer, sizeof(buffer), "%08X", value_);
        return "Color(ARGB: 0x" + std::string(buffer) + ")";
    }

    // 判断两个颜色是否相等
    constexpr bool operator==(const Color& other) const {
        return value_ == other.value_;
    }

    // 判断两个颜色是否不相等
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
    // 存储颜色的 ARGB 值
    uint32_t value_;
};


template <typename T>
class Animatable {
public:
    virtual ~Animatable() = default;

    virtual T transform(double t) = 0;

    T evaluate(Animation<double>& animation);

    virtual std::shared_ptr<Animation<T>> animate(Animation<double>& parent);

    virtual std::shared_ptr<Animatable<T>> chain(Animatable<double>& parent);
};

// 定义 _AnimatedEvaluation 类
template <typename T>
class _AnimatedEvaluation : public Animation<T> {
public:
    _AnimatedEvaluation(Animation<double>& parent, Animatable<T>& evaluatable);

    AnimationStatus getStatus() const override;

    T getValue() const override;

    std::string toString() const override;

private:
    Animation<double>& parent_;
    Animatable<T>& evaluatable_;
};

// 定义 _ChainedEvaluation 类
template <typename T>
class _ChainedEvaluation : public Animatable<T> {
public:
    _ChainedEvaluation(Animatable<double>& parent, Animatable<T>& evaluatable);

    T transform(double t) override;

    std::string toString() const override;

private:
    Animatable<double>& parent_;
    Animatable<T>& evaluatable_;
};

// 定义 Tween 类
template <typename T>
class Tween : public Animatable<T> {
public:
    Tween(T begin, T end);

    T transform(double t) override;

protected:
    virtual T lerp(double t);

    T begin_;
    T end_;
};

// 定义 ReverseTween 类
template <typename T>
class ReverseTween : public Tween<T> {
public:
    ReverseTween(Tween<T>& parent);

    T lerp(double t) override;

private:
    Tween<T>& parent_;
};

// 定义 ColorTween 类
class ColorTween : public Tween<Color> {
public:
    ColorTween(Color begin, Color end);

    Color lerp(double t) override;
};

// 定义 SizeTween 类
class SizeTween : public Tween<Size> {
public:
    SizeTween(Size begin, Size end);

    Size lerp(double t) override;
};

// 定义 RectTween 类
class RectTween : public Tween<Rect> {
public:
    RectTween(Rect begin, Rect end);

    Rect lerp(double t) override;
};

// 定义 IntTween 类
class IntTween : public Tween<int> {
public:
    IntTween(int begin, int end);

    int lerp(double t) override;
};

// 定义 StepTween 类
class StepTween : public Tween<int> {
public:
    StepTween(int begin, int end);

    int lerp(double t) override;
};

// 定义 ConstantTween 类
template <typename T>
class ConstantTween : public Tween<T> {
public:
    ConstantTween(T value);

    T lerp(double t) override;
};

// 定义 CurveTween 类
class CurveTween : public Animatable<double> {
public:
    CurveTween(std::function<double(double)> curve);

    double transform(double t) override;

private:
    std::function<double(double)> curve_;
};
} // namespace flutter
#endif // TWEEN_H