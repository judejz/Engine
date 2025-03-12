#ifndef FLUTTER_LIB_FOUNDATION_CHANGE_NOTIFIER_H_
#define FLUTTER_LIB_FOUNDATION_CHANGE_NOTIFIER_H_

#include "flutter/lib/foundation/memory_allocations.h"
#include <functional>
#include <optional>
#include <string>
#include <cassert>
#include <memory>
#include <iostream>
#include <sstream>

namespace keels {
    using VoidCallback = std::function<void()>;

    class Listenable {
    public:
        virtual ~Listenable() =  default;

        // Register a callback function to be called when the object notifies its listeners
        virtual void addListener(const std::shared_ptr<VoidCallback>& listener) = 0;

        // Remove a previously registered callback function
        virtual void removeListener(const std::shared_ptr<VoidCallback>& listener) = 0;

        virtual std::string toString() const = 0;

        virtual std::string getType() const;

        bool operator==(const Listenable& other) const;

        // Create a merged Listenable that notifies when any of the Listenable objects trigger
        static std::shared_ptr<Listenable> merge(const std::vector<std::shared_ptr<Listenable>>& listenables);
    };


    template <typename T>
    class ValueListenable : virtual public Listenable {
    public:
        ValueListenable() = default;

        virtual ~ValueListenable() = default;

        virtual T getValue() const = 0;
    };

    extern const std::string flutterFoundationLibrary;

    class ChangeNotifier : public std::enable_shared_from_this<ChangeNotifier>, virtual public Listenable {
    public:
        ChangeNotifier() = default;

        static bool debugAssertNotDisposed(const std::shared_ptr<ChangeNotifier>& notifier);

        void addListener(const std::shared_ptr<VoidCallback>& listener) override;

        void removeListener(const std::shared_ptr<VoidCallback>& listener) override;

        virtual void dispose();

        virtual void notifyListeners();

        virtual std::string toString() const override;

        virtual std::string getType() const override;
        
    protected:
        bool hasListeners();

        static void maybeDispatchObjectCreation(const std::shared_ptr<ChangeNotifier>& object);

    private:
        void removeAt(int64_t index);

        // member
        int64_t count_ = 0;
        std::vector<std::shared_ptr<VoidCallback>> listeners_ = emptyListeners_;
        int64_t notificationCallStackDepth_ = 0;
        int64_t reentrantlyRemovedListeners_ = 0;
        [[maybe_unused]] int64_t debugDisposed_ = false;
        bool creationDispatched_ = false;

        static std::vector<std::shared_ptr<VoidCallback>> emptyListeners_;
    };

    class MergingListenable : public Listenable {
    public:
        MergingListenable(const std::vector<std::shared_ptr<Listenable>>& children) : children_(children) {}

        void addListener(const std::shared_ptr<VoidCallback>& listener) override;

        void removeListener(const std::shared_ptr<VoidCallback>& listener) override;

        virtual std::string toString() const override;

        virtual std::string getType() const override;

    private:
        // member
        std::vector<std::shared_ptr<Listenable>> children_;
    };

    template <typename T>
    class ValueNotifier : public ChangeNotifier, public ValueListenable<T> {
    public:
        ValueNotifier(const T& value) : value_(value) {}

        T getValue() const override {
            return value_;
        }

        void setValue(const T& newValue) {
            // TODO T must implement operator== function
            if (value_ == newValue) {
                return;
            }
            value_ = newValue;
            notifyListeners();
        }

        void addListener(const std::shared_ptr<VoidCallback>& listener) override {
            ChangeNotifier::addListener(listener);
        }

        void removeListener(const std::shared_ptr<VoidCallback>& listener) override {
            ChangeNotifier::removeListener(listener);
        }

        virtual std::string toString() const override {
            // TODO T must implement toString()
            return getType() + "(" + std::to_string(getValue()) + ")";
        }

        virtual std::string getType() const override {
            return "ValueNotifier";
        }

        virtual void initialize() {
            if (kFlutterMemoryAllocationsEnabled) {
                ChangeNotifier::maybeDispatchObjectCreation(
                    std::static_pointer_cast<ValueNotifier<T>>(std::enable_shared_from_this<ChangeNotifier>::shared_from_this())
                );
            }
        }

        static std::shared_ptr<ValueNotifier<T>> create(const T& value) {
            auto obj  = std::make_shared<ValueNotifier<T>>(value);
            obj->initialize();
            return obj;
        }

    private:
        T value_;
    };
} // namespace keels

namespace std {
    template <>
    struct hash<keels::Listenable> {
        std::size_t operator()(const keels::Listenable& obj) const {
            return std::hash<const void*>()(&obj);
        }
    };

    template <>
    struct hash<keels::ChangeNotifier> {
        std::size_t operator()(const keels::ChangeNotifier& obj) const {
            return std::hash<const void*>()(&obj);
        }
    };
} // namespace std


#endif // FLUTTER_LIB_FOUNDATION_CHANGE_NOTIFIER_H_