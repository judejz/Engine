#ifndef LISTENABLE_H
#define LISTENABLE_H

#include <functional>
#include <vector>
#include <memory>
#include <string>
#include <iostream>
#include <cassert>

// 定义 VoidCallback 类型
static uint64_t nextId = 0;
static uint64_t getNextId() {
    return nextId++;
}
struct VoidCallback {
    std::function<void()> callback;
    uint64_t id;  // 唯一标识符

    VoidCallback(std::function<void()>  cb) : callback(cb), id(getNextId()) {}

    bool operator==(const VoidCallback& other) const {
        return id == other.id;
    }
    void operator()() const {
        callback();
    }
};

// 定义 Listenable 接口
class Listenable {
public:
    virtual ~Listenable() = default;

    // 注册一个回调函数，当对象通知其监听器时调用
    virtual void addListener(VoidCallback listener) = 0;

    // 移除之前注册的回调函数
    virtual void removeListener(VoidCallback listener) = 0;

    // 创建一个合并的 Listenable，当任何一个 Listenable 触发时都会通知
    static std::shared_ptr<Listenable> merge(const std::vector<std::shared_ptr<Listenable>>& listenables);
};

// 定义 ValueListenable 接口
template <typename T>
class ValueListenable : public Listenable {
public:
    virtual ~ValueListenable() = default;

    // 获取当前值
    virtual T getValue() const = 0;
};

// 定义 _MergingListenable 类
class _MergingListenable : public Listenable {
public:
    _MergingListenable(const std::vector<std::shared_ptr<Listenable>>& children);

    void addListener(VoidCallback listener) override;
    void removeListener(VoidCallback listener) override;

    std::string toString() const;

private:
    std::vector<std::shared_ptr<Listenable>> _children;
};

// 定义 ValueNotifier 类
template <typename T>
class ValueNotifier : public ValueListenable<T> {
public:
    ValueNotifier(T value);

    // 获取当前值
    T getValue() const override;

    // 设置当前值，并在值变化时通知监听器
    void setValue(T newValue);

    // 注册监听器
    void addListener(VoidCallback listener) override;

    // 移除监听器
    void removeListener(VoidCallback listener) override;

    std::string toString() const;

private:
    T _value;
    std::vector<VoidCallback> _listeners;
};


#endif // LISTENABLE_H