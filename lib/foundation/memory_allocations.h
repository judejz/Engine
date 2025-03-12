#ifndef FLUTTER_LIB_FOUNDATION_MEMORY_ALLOCATIONS_H_
#define FLUTTER_LIB_FOUNDATION_MEMORY_ALLOCATIONS_H_

#include "flutter/lib/foundation/constants.h"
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
    class ObjectEvent {
    public:
        ObjectEvent(const std::any& object) : object(object) {};

        virtual ~ObjectEvent() = default;

        virtual std::unordered_map<std::shared_ptr<std::any>, std::unordered_map<std::string, std::any>> toMap() = 0;

        // member
        std::any object;
    };

    // A listener of [ObjectEvent]
    using ObjectEventListener = std::function<void(const std::shared_ptr<ObjectEvent>& event)>;

    // An event that describes creation of an object.
    class ObjectCreated : public ObjectEvent {
    public:
        ObjectCreated(
            const std::string& library,
            const std::string& className,
            const std::any& object
        ) : ObjectEvent(object), library(library), className(className) {};

        std::unordered_map<std::shared_ptr<std::any>, std::unordered_map<std::string, std::any>> toMap() override;

        // member
        const std::string library;
        const std::string className;
    };


    class ObjectDisposed : public ObjectEvent {
    public:
        ObjectDisposed(const std::any& object) : ObjectEvent(object) {}

        std::unordered_map<std::shared_ptr<std::any>, std::unordered_map<std::string, std::any>> toMap() override;
    };

    // An interface for listening to object lifecycle events.
    class FlutterMemoryAllocations {
    public:
        FlutterMemoryAllocations() = default;

        void addListener(const std::shared_ptr<ObjectEventListener>& listener);

        void removeListener(const std::shared_ptr<ObjectEventListener>& listener);

        void tryDefragmentListeners();

        void checkListenersForEmptiness();

        // Return true if there are listeners.
        bool hasListeners() const;

        // Dispatch a new object event to listeners.
        void dispatchObjectEvent(const std::shared_ptr<ObjectEvent>& event);

        void dispatchObjectCreated(
            const std::string& library,
            const std::string& className,
            const std::any& object
        );

        void dispatchObjectDisposed(const std::any& object);

        void subscribeToSdkObjects();

        void unSubscribeFromSdkObjects();

        void imageOnCreate(Image& image);

        void imageOnDispose(Image& image);

        void pictureOnCreate(const Picture& picture);

        void pictureOnDispose(const Picture& picture);

        std::string getType();

        static std::shared_ptr<FlutterMemoryAllocations> instance;

        static std::shared_ptr<FlutterMemoryAllocations> getInstance();
    private:
        FlutterMemoryAllocations(const FlutterMemoryAllocations&) = delete;

        FlutterMemoryAllocations& operator=(const FlutterMemoryAllocations&) = delete;

        // member
        std::optional<std::vector<std::shared_ptr<ObjectEventListener>>> listeners_;

        int64_t activeDispatchLoops_ = 0;

        bool listenersContainNulls_ = false;
    };
} // namespace keels

#endif // FLUTTER_LIB_FOUNDATION_MEMORY_ALLOCATIONS_H_