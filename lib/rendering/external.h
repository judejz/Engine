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
namespace keels {
// gestures/events.dart
struct PointerEvent{

};
// gestures/hit_test.dart
class HitTestResult {
    // TODO
};
// Engine/lib/ui/geometry.dart
class Offset {
    // TODO
};
// Engine/lib/ui/geometry.dart
struct Size{
    int64_t x;
    int64_t y;
};
// foundation/diagnostics.dart
enum DiagnosticLevel {
    debug,
};
// Engine/lib/ui/platform_dispatcher.dart
class SemanticsActionEvent {
public:
    int64_t viewId;
    int64_t nodeId;
    
};

// Engine/lib/ui/platform_dispatcher.dart
class PlatformDispatcher {
public:
    PlatformDispatcher() {}
    static PlatformDispatcher& getInstance();
    std::function<void()> onMetricsChanged;
    std::function<void()> onTextScaleFactorChanged;
    std::function<void()> onPlatformBrightnessChanged;
};

// Keels/packages/flutter/lib/src/foundation/change_notifier.dart
class ChangeNotifier {
public:
    void maybeDispatchObjectCreation() {
        // TODO
    }
};

// Keels/packages/flutter/lib/src/foundation/binding.dart
class BindingBase {
public:
    BindingBase() {
        if (!kReleaseMode) {
            //TODO: Add debug print
        }

        initInstances();
        initServiceExtensions();

        if (!kReleaseMode) {
             //TODO: Add debug print
        }
    }

    virtual ~BindingBase() = default;

    virtual void initInstances() {
        assert(!_debugInitialized);
        _debugInitialized = true;
    }

    virtual void initServiceExtensions() {
        assert(!_debugServiceExtensionsRegistered);

        registerSignalServiceExtension("reassemble", [this]() {
            return reassembleApplication();
        });

        if (!kReleaseMode) {
            registerSignalServiceExtension("exit", [this]() {
                return _exitApplication();
            });
        }

        _debugServiceExtensionsRegistered = true;
    }

    void registerSignalServiceExtension(const std::string& name, std::function<void()> callback) {
        registerServiceExtension(name, [callback](const std::map<std::string, std::string>& parameters) {
            callback();
            return std::map<std::string, std::string>{};
        });
    }
    using ServiceExtensionCallback = std::function<std::future<std::map<std::string, std::variant<int64_t, double, std::string>>> (const std::map<std::string, std::string>& parameters)>;

    // void registerServiceExtension_(const std::string& name, ServiceExtensionCallback callback) {
    //     _serviceExtensions[name] = callback;
    // }

    void registerServiceExtension(const std::string& name, std::function<std::map<std::string, std::string>(const std::map<std::string, std::string>&)> callback) {
        _serviceExtensions[name] = callback;
    }

    std::future<void> lockEvents(std::function<std::future<void>()> callback) {
        _lockCount++;
        auto future = callback();
        future.wait();
        _lockCount--;
        if (!locked()) {
            unlocked();
        }
        return future;
    }

    bool locked() const {
        return _lockCount > 0;
    }

    virtual void unlocked() {
        assert(!locked());
    }

    std::future<void> reassembleApplication() {
        return lockEvents([this]() {
            return performReassemble();
        });
    }

    virtual std::future<void> performReassemble() {
        return std::async(std::launch::async, []() {
            //TODO: Add debug print
        });
    }

    std::future<void> _exitApplication() {
        return std::async(std::launch::async, []() {
            // TODO: Add debug print
            std::exit(0);
        });
    }

    static void checkInstance(bool initialized) {
        if (!initialized) {
            std::cerr << "Binding has not yet been initialized." << std::endl;
        }
    }
public:
    static PlatformDispatcher platformDispatcher;
protected:
    bool _debugInitialized = false;
    bool _debugServiceExtensionsRegistered = false;
    int64_t _lockCount = 0;
    std::map<std::string, std::function<std::map<std::string, std::string>(const std::map<std::string, std::string>&)>> _serviceExtensions;

    static constexpr bool kReleaseMode = false;
};

class Duration {
public:
    int64_t microsecondsPerMillisecond = 1000;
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

class GestureBinding : public BindingBase {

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

class HitTestable {

};
struct ChildType {
    int64_t x;
};
} // namespace keels
#endif // RENDERING_BINDING_EXTERNAL_H