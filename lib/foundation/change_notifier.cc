#include "change_notifier.h"

// [TODO] temporarily to ignore compiling error caused by:
//        unused private field, ChangeNotifier::debugDisposed_, which is only used in assertion
#pragma clang diagnostic ignored "-Wunused-private-field"

namespace keels {
    const std::string flutterFoundationLibrary = "package:flutter/foundation.dart";

    // Listenable
    std::string Listenable::getType() const {
        return "Listenable";
    }

    std::shared_ptr<Listenable> Listenable::merge(const std::vector<std::shared_ptr<Listenable>>& listenables) {
        return std::make_shared<MergingListenable>(listenables);
    }

    bool Listenable::operator==(const Listenable& other) const {
        return this == &other;
    }

    // ChangeNotifier
    std::vector<std::optional<VoidCallback>> ChangeNotifier::emptyListeners_ = {};

    bool ChangeNotifier::debugAssertNotDisposed(const std::shared_ptr<ChangeNotifier>& notifier) {
        assert([&notifier](){
            if (notifier && notifier->debugDisposed_) {
                std::cerr << "A " << notifier->getType() << " was used after being disposed.\n"
                    << "Once you have called dispose() on a " << notifier->getType() << ", it "
                    << "can no longer be used." << std::endl;
                return false;
            }
            return true;
        }());
        return true;
    }

    bool ChangeNotifier::hasListeners() {
        return count_ > 0;
    }

    void ChangeNotifier::maybeDispatchObjectCreation(const std::shared_ptr<ChangeNotifier>& object) {
        if (kFlutterMemoryAllocationsEnabled && object && !object->creationDispatched_) {
            FlutterMemoryAllocations<ChangeNotifier>::getInstance()->dispatchObjectCreated(
                flutterFoundationLibrary,
                "ChangeNotifier",
                *object
            );
            object->creationDispatched_ = true;
        }
    }

    void ChangeNotifier::addListener(VoidCallback listener) {
        assert(ChangeNotifier::debugAssertNotDisposed(std::make_shared<ChangeNotifier>(*this)));

        if (kFlutterMemoryAllocationsEnabled) {
            maybeDispatchObjectCreation(std::make_shared<ChangeNotifier>(*this));
        }

        if (count_ == static_cast<int64_t>(listeners_.size())) {
            if (count_ == 0) {
                listeners_ = std::vector<std::optional<VoidCallback>>(1, std::nullopt);
            } else {
                std::vector<std::optional<VoidCallback>> newListeners = std::vector<std::optional<VoidCallback>>(listeners_.size() * 2, std::nullopt);
                for (int64_t i = 0; i < count_; i++) {
                    newListeners[i] = listeners_[i];
                }
                listeners_ = newListeners;
            }
        }
        listeners_[count_++] = listener;
    }

    void ChangeNotifier::removeListener(VoidCallback listener) {
        for (int64_t i = 0; i < count_; i++) {
            std::optional<VoidCallback> listenerAtIndex = listeners_[i];
            if (listenerAtIndex.has_value() && (&(listenerAtIndex.value()) == &listener)) {
              if (notificationCallStackDepth_ > 0) {
                // We don't resize the list during notifyListeners iterations
                // but we set to null, the listeners we want to remove. We will
                // effectively resize the list at the end of all notifyListeners
                // iterations.
                listeners_[i] = std::nullopt;
                reentrantlyRemovedListeners_++;
              } else {
                // When we are outside the notifyListeners iterations we can
                // effectively shrink the list.
                removeAt(i);
              }
              break;
            }
          }
    }

    void ChangeNotifier::removeAt(int64_t index) {
        count_ -= 1;
        if (count_ * 2 <= static_cast<int64_t>(listeners_.size())) {
            std::vector<std::optional<VoidCallback>> newListeners = std::vector<std::optional<VoidCallback>>(count_, std::nullopt);
            for (int64_t i = 0; i < index; i++) {
                newListeners[i] = listeners_[i];
            }
            for (int64_t i = index; i < count_; i++) {
                newListeners[i] = listeners_[i + 1];
            }
            listeners_ = newListeners;
        } else {
            for (int64_t i = index; i < count_; i++) {
                listeners_[i] = listeners_[i + 1];
            }
            listeners_[count_] = std::nullopt;
        }
    }

    void ChangeNotifier::dispose() {
        assert(ChangeNotifier::debugAssertNotDisposed(std::make_shared<ChangeNotifier>(*this)));

        assert([&](){
            bool result = notificationCallStackDepth_ == 0;
            if (!result) {
                std::cerr << "The 'dispose()' method on ChangeNotifier was called during the call to "
                    << "'notifyListeners()'. This is likely to cause errors since it modifies "
                    << "the list of listeners while the list is being used."
                    << std::endl;
            }
            return result;
        }());

        assert([&](){
            debugDisposed_ = true;
            return true;
        }());

        if(kFlutterMemoryAllocationsEnabled && creationDispatched_) {
            FlutterMemoryAllocations<ChangeNotifier>::getInstance()->dispatchObjectDisposed(*this);
        }

        listeners_ = emptyListeners_;
        count_ = 0;
    }

    void ChangeNotifier::notifyListeners() {
        assert(ChangeNotifier::debugAssertNotDisposed(std::make_shared<ChangeNotifier>(*this)));
        if (count_ == 0) {
            return;
        }
        notificationCallStackDepth_++;
        int64_t end = count_;
        for (int64_t i = 0; i < end; i++) {
            if (listeners_[i].has_value()) {
                listeners_[i].value()();
                // TODO replace with try catch
                // try {
                //     listeners_[i].value()();
                // } catch(const std::exception& e) {
                //     std::string context = "while dispatching notifications for" + getType();
                //     FlutterError::reportError(std::make_shared<FlutterErrorDetails<std::exception>>(
                //         e,
                //         nullptr,
                //         "foundation library",
                //         std::make_shared<ErrorDescription>(context),
                //         std::nullopt,
                //         []()->std::vector<std::shared_ptr<DiagnosticsNode> {
                //             std::string name = "The " + getType() + " sending notification was"
                //             auto node = std::make_shared<DiagnosticsProperty<ChangeNotifier>>(
                //                 name
                //                 &this,
                //                 std::nullopt,
                //                 std::nullopt,
                //                 std::nullopt,
                //                 true,
                //                 true,
                //                 kNoDefaultValue,
                //                 std::nullopt,
                //                 false,
                //                 std::nullopt,
                //                 false,
                //                 true,
                //                 true,
                //                 DiagnosticsTreeStyle::ERROR_PROPERTY
                //             )
                //         }
                //     ))
                // }
            }

            notificationCallStackDepth_--;
            if (notificationCallStackDepth_ == 0 && reentrantlyRemovedListeners_ > 0) {
                // We really remove the listeners when all notifications are done.
                int64_t newLength = count_ - reentrantlyRemovedListeners_;
                // As in _removeAt, we only shrink the list when the real number of
                // listeners is half the length of our list.
                if (newLength * 2 <= static_cast<int64_t>(listeners_.size())) {
                    std::vector<std::optional<VoidCallback>> newListeners = std::vector<std::optional<VoidCallback>>(newLength, std::nullopt);
                    int64_t newIndex = 0;
                    for (int64_t i = 0; i < count_; i++) {
                        std::optional<VoidCallback> listener = listeners_[i];
                        if (listener.has_value()) {
                            newListeners[newIndex++] = listener;
                        }
                    }
                    listeners_ = newListeners;
                } else {
                    // Otherwise we put all the null references at the end.
                    for (int64_t i = 0; i < newLength; i += 1) {
                        if (!listeners_[i].has_value()) {
                            // We swap this item with the next not null item.
                            int64_t swapIndex = i + 1;
                            while (swapIndex < static_cast<int64_t>(listeners_.size()) && !listeners_[swapIndex].has_value()) {
                                swapIndex += 1;
                            }
                            listeners_[i] = listeners_[swapIndex];
                            listeners_[swapIndex] = std::nullopt;
                        }
                    }
                }

                reentrantlyRemovedListeners_ = 0;
                count_ = newLength;
            }
        }
    }

    std::string ChangeNotifier::toString() const {
        return "ChangeNotifier";
    }

    std::string ChangeNotifier::getType() const {
        return "ChangeNotifier";
    }

    // MergingListenable
    void MergingListenable::addListener(VoidCallback listener) {
        for (const auto& child : children_) {
            if (child) {
                child->addListener(listener);
            }
        }
    }

    void MergingListenable::removeListener(VoidCallback listener) {
        for (const auto& child : children_) {
            if (child) {
                child->removeListener(listener);
            }
        }
    }

    std::string MergingListenable::toString() const {
        std::ostringstream oss;
        oss << "Listenable.merge([";
        for (size_t i = 0; i < children_.size(); i++) {
            if (children_[i]) {
                oss << children_[i]->toString();
                if (i < children_.size() - 1) {
                    oss << ", ";
                }
            }
        }
        oss << "])";
        return oss.str();
    }

    std::string MergingListenable::getType() const {
        return "MergingListenable";
    }
}