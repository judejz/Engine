#ifndef ANIMATIONS_H
#define ANIMATIONS_H

#include <functional>
#include <memory>
#include <cmath>
#include <string>
#include <optional>

#include "animation.h"  // 假设 Animation 类已经定义
#include "curves.h"     // 假设 Curve 类已经定义

namespace flutter {
/// 一个始终完成的动画。
///
/// 使用这个常量比构建一个初始值为 1.0 的 [AnimationController] 更高效。
/// 当 API 需要一个动画但你不想实际动画时，这很有用。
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

/// 一个始终被取消的动画。
///
/// 使用这个常量比构建一个初始值为 0.0 的 [AnimationController] 更高效。
/// 当 API 需要一个动画但你不想实际动画时，这很有用。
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

/// 一个始终停止在给定值的动画。
///
/// [status] 始终为 [AnimationStatus.forward]。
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

/// 一个代理另一个动画的动画。
///
/// 代理动画很有用，因为父动画可以被修改。例如，一个对象可以创建一个代理动画，
/// 将代理交给另一个对象，然后稍后更改代理从中获取其值的动画。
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

/// 一个反向动画。
///
/// 如果父动画从 0.0 到 1.0 正向运行，这个动画将从 1.0 到 0.0 反向运行。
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

/// 一个应用曲线到另一个动画的动画。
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

/// 一个组合多个动画的接口。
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

/// 一个跟踪两个动画平均值的动画。
class AnimationMean : public CompoundAnimation<double> {
public:
    AnimationMean(
        std::shared_ptr<Animation<double>> left,
        std::shared_ptr<Animation<double>> right
    );

    double getValue() const override;
};

/// 一个跟踪两个动画最大值的动画。
template <typename T>
class AnimationMax : public CompoundAnimation<T> {
public:
    AnimationMax(
        std::shared_ptr<Animation<T>> first,
        std::shared_ptr<Animation<T>> next
    );

    T getValue() const override;
};

/// 一个跟踪两个动画最小值的动画。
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