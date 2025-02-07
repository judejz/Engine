#include "weak.h"
#include "binary_messenger.h"
#include <unordered_map>
#include <iostream>

namespace keels {
// Impl 类实现
template <typename T>
class Expando<T>::Impl {
public:
    std::unordered_map<void*, T> map;

    T* get(void* object) {
        return nullptr;
    }

    void set(void* object, T* value) {
        return;
    }
};

// 构造函数
template <typename T>
Expando<T>::Expando(const std::string& name) : impl(new Impl()), name(name) {}

// 析构函数
template <typename T>
Expando<T>::~Expando() {
    delete impl;  // 释放 Impl 对象
}

// 获取附加的数据
template <typename T>
T* Expando<T>::operator[](void* object) {
    return impl->get(object);
}

// toString 方法：返回 Expando 的名称
template <typename T>
std::string Expando<T>::toString() const {
    return "Expando:" + (name.empty() ? "null" : name);
}

// 明确实例化
template class Expando<BinaryMessenger>;

}