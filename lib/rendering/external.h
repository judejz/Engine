// MOCK：mock other classes and functions in other modules, but used by Rendering module

#ifndef RENDERING_BINDING_EXTERNAL_H
#define RENDERING_BINDING_EXTERNAL_H

#include <cstring>
#include <queue>
#include <unordered_map>
#include <memory>
#include <functional>
#include <optional>
#include <iostream>
#include <chrono>
#include <map>
#include <vector>
#include <future>
#include <cassert>
#include <variant>
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/base/matrix4.h"
#include "flutter/lib/ui/platform_dispatcher.h"
#include "flutter/lib/ui/painting/canvas.h"
#include "flutter/lib/semantics/semantics.h"
#include "flutter/lib/foundation/binding.h"

namespace keels {

// Keels/packages/flutter/lib/src/foundation/change_notifier.dart
class ChangeNotifier {
public:
    void maybeDispatchObjectCreation() {
        // TODO
    }
};

class SchedulerBinding : public BindingBase {
public:
    using FrameCallback = std::function<void(Duration)>;
    void addPersistentFrameCallback(FrameCallback callback) {
        _persistentCallbacks.push_back(callback);
    }
    void addPostFrameCallback(FrameCallback callback, std::string debugLabel = "callback") {
        // TODO
    }
    void ensureVisualUpdate() {
        // TODO
    }
    void scheduleForcedFrame() {
        // TODO
    }
    void scheduleWarmUpFrame() {
        // TODO
    }
    std::vector<FrameCallback> _persistentCallbacks;
};

class ServicesBinding : public SchedulerBinding {

};
class SemanticsBinding : public BindingBase {
public:
    void addSemanticsEnabledListener(std::function<void()> listener) {
        // TODO
    }
    void removeSemanticsEnabledListener(std::function<void()> listener) {
        // TODO
    }
};

struct ChildType {
    int64_t x;
};

class Path {
public:
    Path() = default;
    Rect getBounds() {
        return rect_;
    }
    bool operator==(const Path& other) const {
        return false;
    }

    void addRect(Rect value) {
        rect_ = value;
    }

    Rect rect_ = Rect::zero;
};

class FlutterMemoryAllocations {
public:
    static FlutterMemoryAllocations& instance() {
        static FlutterMemoryAllocations instance;
        return instance;
    }
 
    void dispatchObjectCreated(const std::string& library, const std::string& className, void* object) {
        // 实现根据需要 
    }
 
    void dispatchObjectDisposed(void* object) {
        // 实现根据需要 
    }
};

class ChildSemanticsConfigurationsDelegate {
    public:
    virtual ~ChildSemanticsConfigurationsDelegate() = default;
};

class SemanticsEvent {
    public:
    virtual ~SemanticsEvent() = default;
};

class SemanticsNode {
    public:
    virtual ~SemanticsNode() = default;
    bool isMergedIntoParent() {
        return false;
    }
    void sendEvent(const SemanticsEvent& semanticsEvent) {}
    void sendSemanticsEvent(const SemanticsEvent& semanticsEvent) {}
    int getId() {return 0;}
};

class SemanticsOwner {
    public:
    virtual ~SemanticsOwner() = default;
};

} // namespace keels
#endif // RENDERING_BINDING_EXTERNAL_H
