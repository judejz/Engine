#ifndef FLUTTER_LIB_FOUNDATION_CHANGE_NOTIFIER_H
#define FLUTTER_LIB_FOUNDATION_CHANGE_NOTIFIER_H

#include <functional>
#include <vector>
#include <memory>
#include <string>
#include <iostream>
#include <cassert>
#include "flutter/lib/ui/platform_dispatcher.h"

namespace keels {

// Define Listenable interface
class Listenable {
public:
    virtual ~Listenable() = default;

    // Register a callback function to be called when the object notifies its listeners
    virtual void addListener(VoidCallback listener) = 0;

    // Remove a previously registered callback function
    virtual void removeListener(VoidCallback listener) = 0;

    // Create a merged Listenable that notifies when any of the Listenable objects trigger
    static std::shared_ptr<Listenable> merge(const std::vector<std::shared_ptr<Listenable>>& listenables);

    virtual std::string toString() const = 0;
};

// Define ValueListenable interface
template <typename T>
class ValueListenable : public Listenable {
public:
    virtual ~ValueListenable() = default;

    // Get the current value
    virtual T getValue() const = 0;
};

// Define _MergingListenable class
class _MergingListenable : public Listenable {
public:
    _MergingListenable(const std::vector<std::shared_ptr<Listenable>>& children);

    void addListener(VoidCallback listener) override;
    void removeListener(VoidCallback listener) override;

    std::string toString() const override;

private:
    std::vector<std::shared_ptr<Listenable>> _children;
};

// Define ValueNotifier class
template <typename T>
class ValueNotifier : public ValueListenable<T> {
public:
    ValueNotifier(T value);

    // Get the current value
    T getValue() const override;

    // Set the current value and notify listeners if the value changes
    void setValue(T newValue);

    // Register a listener
    void addListener(VoidCallback listener) override;

    // Remove a listener
    void removeListener(VoidCallback listener) override;

    std::string toString() const override;

private:
    T _value;
    std::vector<VoidCallback> _listeners;
};

class ChangeNotifier :public Listenable {
public:
    void maybeDispatchObjectCreation() {
        // TODO
    }
};
} // namespace keels
#endif