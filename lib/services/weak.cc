#include "weak.h"
#include "binary_messenger.h"
#include <unordered_map>
#include <iostream>

namespace keels {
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

template <typename T>
Expando<T>::Expando(const std::string& name) : impl(new Impl()), name(name) {}

template <typename T>
Expando<T>::~Expando() {
    delete impl;
}

template <typename T>
T* Expando<T>::operator[](void* object) {
    return impl->get(object);
}

template <typename T>
std::string Expando<T>::toString() const {
    return "Expando:" + (name.empty() ? "null" : name);
}

template class Expando<BinaryMessenger>;

}