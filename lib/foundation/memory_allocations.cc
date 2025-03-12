#include "memory_allocations.h"

namespace keels {
    const std::string dartUiLibrary = "dart:ui";

    // FieldNames
    const std::string FieldNames::eventType = "eventType";
    const std::string FieldNames::libraryName = "libraryName";
    const std::string FieldNames::className = "className";

    // ObjectCreated
    std::unordered_map<std::shared_ptr<std::any>, std::unordered_map<std::string, std::any>> ObjectCreated::toMap() {
        std::unordered_map<std::string, std::any> value = {
            {FieldNames::libraryName, library},
            {FieldNames::className, className},
            {FieldNames::eventType, "created"}
        };
        return {{std::make_shared<std::any>(this->object), value}};
    }

    // ObjectDisposed
    std::unordered_map<std::shared_ptr<std::any>, std::unordered_map<std::string, std::any>> ObjectDisposed::toMap() {
        std::unordered_map<std::string, std::any> value = {
            {FieldNames::eventType, "disposed"}
        };
        return  {{std::make_shared<std::any>(this->object), value}};
    }

    // FlutterMemoryAllocations
    void FlutterMemoryAllocations::addListener(const std::shared_ptr<ObjectEventListener>& listener) {
        if (!kFlutterMemoryAllocationsEnabled) {
            return;
        }
        if (!listeners_.has_value()) {
            listeners_ = std::vector<std::shared_ptr<ObjectEventListener>>{};   
            subscribeToSdkObjects();
        }
        listeners_.value().push_back(listener);
    }

    void FlutterMemoryAllocations::removeListener(const std::shared_ptr<ObjectEventListener>& listener) {
        if (!kFlutterMemoryAllocationsEnabled) {
            return;
        }
        std::optional<std::vector<std::shared_ptr<ObjectEventListener>>> listeners = listeners_;
        if (!listeners.has_value()) {
            return;
        }
        if (activeDispatchLoops_ > 0) {
            for (size_t i = 0; i < listeners.value().size(); i++) {
                if (listeners.value()[i] && (listeners.value()[i] == listener)) {
                    listeners.value()[i] = nullptr;
                    listenersContainNulls_ = true;
                }       
            }
            listeners_ = listeners;
        } else {
            listeners.value().erase(std::remove_if(
                listeners.value().begin(),
                listeners.value().end(),
                [&](const std::shared_ptr<ObjectEventListener>& l) {
                    return l && (l == listener);
                }),
                listeners.value().end()
            );
            listeners_ = listeners;
            checkListenersForEmptiness();
        }
    }

    void FlutterMemoryAllocations::tryDefragmentListeners() {
        if (activeDispatchLoops_ > 0 || !listenersContainNulls_) {
            return;
        }
        if (!listeners_.has_value()) {
            return;
        }
        listeners_.value().erase(std::remove_if(
            listeners_.value().begin(),
            listeners_.value().end(),
            [&](const std::shared_ptr<ObjectEventListener>& e) {
                return !e;
            }),
            listeners_.value().end()
        );
        listenersContainNulls_ = false;
        checkListenersForEmptiness();
    }

    void FlutterMemoryAllocations::checkListenersForEmptiness() {
        if (listeners_.has_value() ? listeners_.value().empty() : false) {
            listeners_ = std::nullopt;
            unSubscribeFromSdkObjects();
        }
    }

    bool FlutterMemoryAllocations::hasListeners() const {
        if (!kFlutterMemoryAllocationsEnabled) {
            return false;
          }
          if (listenersContainNulls_) {
            if (!listeners_.has_value()) {
                return false;
            }
            for (const auto& listener : listeners_.value()) {
                if (listener) {
                    return true;
                }
            }
            return false;
        }

        return listeners_.has_value() ? !listeners_.value().empty() : false;
    }

    void FlutterMemoryAllocations::dispatchObjectEvent(const std::shared_ptr<ObjectEvent>& event) {
        if (!kFlutterMemoryAllocationsEnabled) {
            return;
        }
        if (!listeners_.has_value() || listeners_.value().empty()) {
            return;
        }
        activeDispatchLoops_++;
        int64_t end = listeners_.value().size();
        for (int64_t i = 0; i < end; i++) {
            if (listeners_.value()[i]) {
                (*listeners_.value()[i])(event);
                // TODO replace with try catch
                // try {
                //     listeners.value()[i].value()(event);
                // } catch (const std::exception& exception) {
                //     std::string type = event.getType();
                //     FlutterError::reportError(std::make_shared<FlutterErrorDetails<std::exception>>(
                //         exception,
                //         nullptr,
                //         "foundation library",
                //         std::make_shared<ErrorDescription>("MemoryAllocations while dispatching notifications for $type"),
                //         std::nullopt,
                //         []()->std::vector<std::shared_ptr<DiagnosticsNode>> {
                //             auto name = "The " + getType() + " sending notification was";
                //             return {std::make_shared<DiagnosticsProperty<T>>(
                //                 name,
                //                 event.object,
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
                //             )};
                //         }

                //     ));
            }
        }

        activeDispatchLoops_--;
        tryDefragmentListeners();
    }

    void FlutterMemoryAllocations::dispatchObjectCreated(
        const std::string& library,
        const std::string& className,
        const std::any& object
    ) {
        if (!hasListeners()) {
            return;
        }
        auto ptr = std::static_pointer_cast<ObjectEvent>(std::make_shared<ObjectCreated>(library, className, object));
        dispatchObjectEvent(ptr);
    }

    void FlutterMemoryAllocations::dispatchObjectDisposed(const std::any& object) {
        if (!hasListeners()) {
            return;
        }

        auto ptr = std::static_pointer_cast<ObjectEvent>(std::make_shared<ObjectDisposed>(object));
        dispatchObjectEvent(ptr);
    }

    void FlutterMemoryAllocations::subscribeToSdkObjects() {
        assert(!Image::onCreate.has_value());
        assert(!Image::onDispose.has_value());
        assert(!Picture::onCreate);
        assert(!Picture::onDispose);
        auto imageOnCreateFn =  [](Image& image){ getInstance()->imageOnCreate(image);};
        auto imageOnDisposeFn = [](Image& image){ getInstance()->imageOnDispose(image);};
        auto pictureOnCreateFn = [](const Picture& picture){ getInstance()->pictureOnCreate(picture);};
        auto pictureOnDisposeFn = [](const Picture& picture){ getInstance()->pictureOnDispose(picture);};

        Image::onCreate = imageOnCreateFn;
        Image::onDispose = imageOnDisposeFn;
        Picture::onCreate = pictureOnCreateFn;
        Picture::onDispose = pictureOnDisposeFn;
    }

    void FlutterMemoryAllocations::unSubscribeFromSdkObjects() {
        // TODO check function equal
        Image::onCreate = std::nullopt;
        Image::onDispose = std::nullopt;
        Picture::onCreate = nullptr;
        Picture::onDispose = nullptr;
    }

    void FlutterMemoryAllocations::imageOnCreate(Image& image) {
        dispatchObjectEvent(std::make_shared<ObjectCreated>(dartUiLibrary, "ui.Image", image));
    }

    void FlutterMemoryAllocations::imageOnDispose(Image& image) {
        dispatchObjectEvent(std::make_shared<ObjectDisposed>(image));
    }

    void FlutterMemoryAllocations::pictureOnCreate(const Picture& picture) {
        // TODO picture not support to std::any
        // dispatchObjectEvent(std::make_shared<ObjectCreated>(dartUiLibrary, "ui.Picture", picture));
    }

    void FlutterMemoryAllocations::pictureOnDispose(const Picture& picture) {
        // TODO picture not support to std::any
        // dispatchObjectEvent(std::make_shared<ObjectDisposed>(picture));
    }

    std::string FlutterMemoryAllocations::getType() {
        return "FlutterMemoryAllocations";
    }

    std::shared_ptr<FlutterMemoryAllocations> FlutterMemoryAllocations::instance = std::make_shared<FlutterMemoryAllocations>();

    std::shared_ptr<FlutterMemoryAllocations> FlutterMemoryAllocations::getInstance() {
        return instance;
    };
} // namespace keels