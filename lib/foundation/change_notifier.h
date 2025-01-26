#ifndef CHANGE_NOTIFIER_H
#define CHANGE_NOTIFIER_H

#include "memory_allocations.h"

#include <functional>
#include <optional>
#include <string>
#include <cassert>

namespace keels {
    const std::string flutterFoundationLibrary = "package:flutter/foundation.dart";

    class Listenable {
    public:
        Listenable() = default;
        virtual ~Listenable() =  default;

    };


    template <typename T>
    class ValueListenable : public Listenable {
    public:
        ValueListenable() = default;
    };

    // TODO replace with VoidCallback in lib/ui
    using VoidCallback = std::function<void()>;

    // mixin
    class ChangeNotifier : public Listenable {
    public:
        ChangeNotifier() = default;
        static const std::vector<std::optional<VoidCallback>> emptyListeners_;

        std::vector<std::optional<VoidCallback>> listeners_ = emptyListeners_;

        static bool debugAssertNotDisposed(ChangeNotifier* notifier);

        void addListener(VoidCallback listener);

        bool debugDisposed_ = false;

        bool creationDispatched_ = false;

        int count_ = 0;
    protected:
        static void maybeDispatchObjectCreation(ChangeNotifier* object);

    };

    template <typename T>
    class ValueNotifier : public ChangeNotifier, ValueListenable<T> {
    public:
        ValueNotifier(T& value) : value_(value) {
           if (kFlutterMemoryAllocationsEnabled) {
               ChangeNotifier::maybeDispatchObjectCreation(this);
           }
       }

        T value_;
    };

}

#endif // CHANGE_NOTIFIER_H