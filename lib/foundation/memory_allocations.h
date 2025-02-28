#ifndef FLUTTER_LIB_FOUNDATION_MEMORY_ALLOCATIONS_H_
#define FLUTTER_LIB_FOUNDATION_MEMORY_ALLOCATIONS_H_

#include "constants.h"
#include "flutter/lib/ui/painting.h"
#include "flutter/lib/ui/painting/picture.h"

#include <optional>
#include <string>
#include <vector>
#include <functional>
#include <any>
#include <unordered_map>

namespace keels {
    extern const std::string dartUiLibrary;

    class FieldNames {
    public:
        static const std::string eventType;
        static const std::string libraryName;
        static const std::string className;
    };

    // A lifecycle event of an object.
    template <typename T>
    class ObjectEvent {
    public:
        ObjectEvent(const T& object) : object(object) {};

        virtual ~ObjectEvent() = default;

        virtual std::unordered_map<T, std::unordered_map<std::string, std::any>> toMap() = 0;

        // TODO T object change to std::shared_ptr<T> object to support object like A extends B
        // member
        T object;
    };

    // A listener of [ObjectEvent]
    template <typename T>
    using ObjectEventListener = std::function<void(const std::shared_ptr<ObjectEvent<T>>& event)>;

    // An event that describes creation of an object.
    template <typename T>
    class ObjectCreated : public ObjectEvent<T> {
    public:
        ObjectCreated(
            const std::string& library,
            const std::string& className,
            const T& object
        ) : ObjectEvent<T>(object), library(library), className(className) {};

        std::unordered_map<T, std::unordered_map<std::string, std::any>> toMap() override {
            std::unordered_map<std::string, std::any> value = {
                {FieldNames::libraryName, library},
                {FieldNames::className, className},
                {FieldNames::eventType, "created"}
            };
            return {{this->object, value}};
        }

        // member
        const std::string library;
        const std::string className;
    };


    template <typename T>
    class ObjectDisposed : public ObjectEvent<T> {
    public:
        ObjectDisposed(const T& object) : ObjectEvent<T>(object) {}

        std::unordered_map<T, std::unordered_map<std::string, std::any>> toMap() override {
            std::unordered_map<std::string, std::any> value = {
                {FieldNames::eventType, "disposed"}
            };
            return  {{this->object, value}};
        }
    };

    // An interface for listening to object lifecycle events.
    template <typename T>
    class FlutterMemoryAllocations {
    public:
        FlutterMemoryAllocations() = default;

        void addListener(const ObjectEventListener<T>& listener) {
            if (!kFlutterMemoryAllocationsEnabled) {
                return;
            }
            if (!listeners_.has_value()) {
                listeners_ = {};
                subscribeToSdkObjects();
            }
            listeners_.value().add(listener);
        }

        void removeListener(const ObjectEventListener<T>& listener) {
            if (!kFlutterMemoryAllocationsEnabled) {
                return;
            }
            std::optional<std::vector<std::optional<ObjectEventListener<T>>>> listeners = listeners_;
            if (!listeners.has_value()) {
                return;
            }
            if (activeDispatchLoops_ > 0) {
                for (size_t i = 0; i < listeners.value().size(); i++) {
                    if (listeners.value()[i].has_value() && (&listeners[i].value() == &listener)) {
                        listeners.value()[i] = std::nullopt;
                    }
                    listenersContainNulls_ = true;
                }
            } else {
                listeners.value().erase(std::remove_if(
                    listeners.value().begin(),
                    listeners.value().end(),
                    [&](const std::optional<ObjectEventListener<T>>& l) {
                        return l.has_value() && (&l.value() == &listener);
                    }),
                    listeners.value().end()
                );
                checkListenersForEmptiness();
            }
        }

        void tryDefragmentListeners() {
            if (activeDispatchLoops_ > 0 || !listenersContainNulls_) {
                return;
            }
            if (!listeners_.has_value()) {
                return;
            }
            listeners_.value().erase(std::remove_if(
                listeners_.value().begin(),
                listeners_.value().end(),
                [&](const std::optional<ObjectEventListener<T>>& e) {
                    return !e.has_value();
                }),
                listeners_.value().end()
            );
            listenersContainNulls_ = false;
            checkListenersForEmptiness();
        }

        void checkListenersForEmptiness() {
            if (listeners_.has_value() ? listeners_.value().empty() : false) {
                listeners_ = std::nullopt;
                unSubscribeFromSdkObjects();
            }
        }

        // Return true if there are listeners.
        bool hasListeners() const {
            if (!kFlutterMemoryAllocationsEnabled) {
                return false;
              }
              if (listenersContainNulls_) {
                if (!listeners_.has_value()) {
                    return false;
                }
                for (const auto& listener : listeners_.value()) {
                    if (listener.has_value()) {
                        return true;
                    }
                }
                return false;
            }

            return listeners_.has_value() ? !listeners_.value().empty() : false;
        }

        // Dispatch a new object event to listeners.
        void dispatchObjectEvent(const std::shared_ptr<ObjectEvent<T>>& event) {
            if (!kFlutterMemoryAllocationsEnabled) {
                return;
            }
            std::optional<std::vector<std::optional<ObjectEventListener<T>>>> listeners = listeners_;
            if (!listeners.has_value() || listeners.value().empty()) {
                return;
            }
            activeDispatchLoops_++;
            int64_t end = listeners.value().size();
            for (int64_t i = 0; i < end; i++) {
                if (listeners.value()[i].has_value()) {
                    listeners.value()[i].value()(event);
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

        void dispatchObjectCreated(
            const std::string& library,
            const std::string& className,
            const T& object
        ) {
            if (!hasListeners()) {
                return;
            }
            auto ptr = std::static_pointer_cast<ObjectEvent<T>>(std::make_shared<ObjectCreated<T>>(library, className, object));
            dispatchObjectEvent(ptr);
        }

        void dispatchObjectDisposed(const T& object) {
            if (!hasListeners()) {
                return;
            }

            auto ptr = std::static_pointer_cast<ObjectEvent<T>>(std::make_shared<ObjectDisposed<T>>(object));
            dispatchObjectEvent(ptr);
        }

        void subscribeToSdkObjects() {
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

        void unSubscribeFromSdkObjects() {
            // TODO check function equal
            Image::onCreate = std::nullopt;
            Image::onDispose = std::nullopt;
            Picture::onCreate = nullptr;
            Picture::onDispose = nullptr;
        }

        void imageOnCreate(Image& image) {
            dispatchObjectEvent(std::make_shared<ObjectCreated<Image>>(dartUiLibrary, "ui.Image", image));
        }

        void imageOnDispose(Image& image) {
            dispatchObjectEvent(std::make_shared<ObjectDisposed<Image>>(image));
        }

        void pictureOnCreate(const Picture& picture) {
            dispatchObjectEvent(std::make_shared<ObjectCreated<Picture>>(dartUiLibrary, "ui.Picture", picture));
        }

        void pictureOnDispose(const Picture& picture) {
            dispatchObjectEvent(std::make_shared<ObjectDisposed<Picture>>(picture));
        }

        std::string getType() {
            return "FlutterMemoryAllocations";
        }

        static std::shared_ptr<FlutterMemoryAllocations<T>> instance;

        static std::shared_ptr<FlutterMemoryAllocations<T>> getInstance() {
            return instance;
        };
    private:
        FlutterMemoryAllocations(const FlutterMemoryAllocations&) = delete;

        FlutterMemoryAllocations& operator=(const FlutterMemoryAllocations&) = delete;

        // member
        std::optional<std::vector<std::optional<ObjectEventListener<T>>>> listeners_;

        int64_t activeDispatchLoops_ = 0;

        bool listenersContainNulls_ = false;
    };

    template <typename T>
    std::shared_ptr<FlutterMemoryAllocations<T>> FlutterMemoryAllocations<T>::instance = std::make_shared<FlutterMemoryAllocations<T>>();
} // namespace keels

#endif // FLUTTER_LIB_FOUNDATION_MEMORY_ALLOCATIONS_H_