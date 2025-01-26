#include "change_notifier.h"

namespace keels {
    const std::vector<std::optional<VoidCallback>> ChangeNotifier::emptyListeners_ = {};

    bool ChangeNotifier::debugAssertNotDisposed(ChangeNotifier* notifier) {
        assert([&notifier](){
            if (notifier->debugDisposed_) {
                return false;
            }
            return true;
        }());

        return true;
    }


    void ChangeNotifier::maybeDispatchObjectCreation(ChangeNotifier* object) {
        if (kFlutterMemoryAllocationsEnabled && !object->creationDispatched_) {
            FlutterMemoryAllocations::Instance().DispatchObjectCreated(
                flutterFoundationLibrary,
                "ChangeNotifier",
                object
            );
            object->creationDispatched_ = true;
        }
    }

    void ChangeNotifier::addListener(VoidCallback listener) {
        assert(ChangeNotifier::debugAssertNotDisposed(this));

        if (kFlutterMemoryAllocationsEnabled) {
            maybeDispatchObjectCreation(this);
        }

        if (count_ == static_cast<int>(listeners_.size())) {
            if (count_ == 0) {
                listeners_ = std::vector<std::optional<VoidCallback>>(1, std::nullopt);
            } else {
                std::vector<std::optional<VoidCallback>> newListeners = std::vector<std::optional<VoidCallback>>(listeners_.size() * 2, std::nullopt);
                for (int i = 0; i < count_; i++) {
                    newListeners[i] = listeners_[i];
                }
                listeners_ = newListeners;
            }
        }
        listeners_[count_++] = listener;
    }
}