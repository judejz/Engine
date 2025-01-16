#include "listenable.h"
namespace flutter {
// Listenable 的 merge 方法实现
std::shared_ptr<Listenable> Listenable::merge(const std::vector<std::shared_ptr<Listenable>>& listenables) {
    return std::make_shared<_MergingListenable>(listenables);
}

// _MergingListenable 类的实现
_MergingListenable::_MergingListenable(const std::vector<std::shared_ptr<Listenable>>& children)
    : _children(children) {}

void _MergingListenable::addListener(VoidCallback listener) {
    for (const auto& child : _children) {
        if (child) {
            child->addListener(listener);
        }
    }
}

void _MergingListenable::removeListener(VoidCallback listener) {
    for (const auto& child : _children) {
        if (child) {
            child->removeListener(listener);
        }
    }
}

std::string _MergingListenable::toString() const {
    std::string result = "Listenable.merge([";
    for (size_t i = 0; i < _children.size(); ++i) {
        if (i > 0) {
            result += ", ";
        }
        result += _children[i] ? _children[i]->toString() : "null";
    }
    result += "])";
    return result;
}

// ValueNotifier 类的实现
template <typename T>
ValueNotifier<T>::ValueNotifier(T value) : _value(value) {}

template <typename T>
T ValueNotifier<T>::getValue() const {
    return _value;
}

template <typename T>
void ValueNotifier<T>::setValue(T newValue) {
    if (_value == newValue) {
        return;
    }
    _value = newValue;

    // 通知所有监听器
    for (const auto& listener : _listeners) {
        listener();
    }
}

template <typename T>
void ValueNotifier<T>::addListener(VoidCallback listener) {
    _listeners.push_back(listener);
}

template <typename T>
void ValueNotifier<T>::removeListener(VoidCallback listener) {
    _listeners.erase(std::remove(_listeners.begin(), _listeners.end(), listener), _listeners.end());
}

template <typename T>
std::string ValueNotifier<T>::toString() const {
    return "ValueNotifier(" + std::to_string(_value) + ")";
}
}