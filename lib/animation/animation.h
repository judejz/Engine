#ifndef ANIMATION_H
#define ANIMATION_H

#include <functional>
#include <string>
#include <memory>
// #include "tween.h"
#include "listenable.h"

/// 动画的状态。
enum class AnimationStatus {
    dismissed,  // 动画在开始处停止
    forward,    // 动画从开始到结束运行
    reverse,    // 动画从结束到开始运行
    completed   // 动画在结束处停止
};

/// 用于监听动画状态变化的回调函数类型。
using AnimationStatusListener = std::function<void(AnimationStatus)>;

/// 动画的基类，表示一个类型为 `T` 的动画。
template <typename T>
class Animation : public ValueListenable<T>, public std::enable_shared_from_this<Animation<T>> {
public:
    virtual ~Animation() = default;

    /// 添加一个监听器，每当动画的值发生变化时调用。
    void addListener(VoidCallback listener) override {
        valueListeners_.emplace_back(listener);
    }

    /// 移除一个监听器。
    void removeListener(VoidCallback listener) override {
        auto it = std::find(valueListeners_.begin(), valueListeners_.end(), listener);
        if (it != valueListeners_.end()) {
            valueListeners_.erase(it);
        }
    }

    /// 添加一个状态监听器，每当动画的状态发生变化时调用。
    virtual void addStatusListener(AnimationStatusListener listener) = 0;

    /// 移除一个状态监听器。
    virtual void removeStatusListener(AnimationStatusListener listener) = 0;

    /// 获取当前动画的状态。
    virtual AnimationStatus getStatus() const = 0;

    /// 获取当前动画的值。
    T getValue() const override = 0;

    /// 判断动画是否在开始处停止。
    bool isDismissed() const { return getStatus() == AnimationStatus::dismissed; }

    /// 判断动画是否在结束处停止。
    bool isCompleted() const { return getStatus() == AnimationStatus::completed; }

    /// 将动画与一个 [Animatable] 对象链接，生成一个新的动画。
    // template <typename U>
    // std::shared_ptr<Animation<U>> drive(std::shared_ptr<Animatable<U>> child) {
    //     return child->animate(std::dynamic_pointer_cast<Animation<double>>(shared_from_this()));
    // }

    /// 返回动画的字符串表示。
    virtual std::string toString() const {
        return "Animation(" + toStringDetails() + ")";
    }

    /// 提供动画状态的字符串描述。
    virtual std::string toStringDetails() const {
        switch (getStatus()) {
            case AnimationStatus::forward:   return "▶";
            case AnimationStatus::reverse:   return "◀";
            case AnimationStatus::completed: return "⏭";
            case AnimationStatus::dismissed: return "⏮";
        }
    }

protected:
    /// 通知所有监听器值已发生变化。
    void notifyListeners() {
        for (const auto& listener : valueListeners_) {
            listener();
        }
    }

private:
    std::vector<VoidCallback> valueListeners_;
    uint64_t nextListenerId_ = 0;  // 用于生成唯一标识符
};

/// 一个委托给 [ValueListenable] 的动画实现。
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
        // 状态不会改变，因此不需要处理。
    }

    void removeStatusListener(AnimationStatusListener listener) override {
        // 状态不会改变，因此不需要处理。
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

#endif // ANIMATION_H