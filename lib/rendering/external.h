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
namespace keels {

// foundation/diagnostics.dart
enum DiagnosticLevel {
    debug,
    info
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
    //TODO, PlatformDispatcher::instance() to get PlatformDispatcher
    PlatformDispatcher *platformDispatcher;
protected:
    bool _debugInitialized = false;
    bool _debugServiceExtensionsRegistered = false;
    int64_t _lockCount = 0;
    std::map<std::string, std::function<std::map<std::string, std::string>(const std::map<std::string, std::string>&)>> _serviceExtensions;

    static constexpr bool kReleaseMode = false;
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

struct ChildType {
    int64_t x;
};

class Picture {
public:
    Picture(const std::string& description) : _description(description) {
        std::cout << "Picture created: " << _description << std::endl;
    }

    ~Picture() {
        std::cout << "Picture disposed: " << _description << std::endl;
    }

    void dispose() {
        std::cout << "Picture dispose(): " << _description << std::endl;
    }

private:
    std::string _description;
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

enum class BlendMode;

class Color {
public:
    Color(int value) {
        value_ = value & 0xFFFFFFFF;
    } 

    int value_;
};

class ColorFilter {
public:
    bool operator==(const ColorFilter& other) const {
        return false;
    }

    ColorFilter(Color color, BlendMode blendMode) : color_(color), blendMode_(blendMode) {}

    Color color_;
    BlendMode blendMode_;
};

class Image {

};

// ui.FilterQuality
enum class FilterQuality {
    none,
    low,
    medium,
    high
};

class SemanticsHandle {
public:
    virtual ~SemanticsHandle() {}
    virtual void dispose() = 0;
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

class DiagnosticableTreeMixin {
public:
    virtual ~DiagnosticableTreeMixin() = default;
    
    void debugFillProperties() {
        // 实现调试信息填充逻辑 
        // 这里保持空实现作为示例 
    }
};

class ChildSemanticsConfigurationsDelegate {
    public:
    virtual ~ChildSemanticsConfigurationsDelegate() = default;
};

// [TODO] SemanticsConfiguration in semantics
class SemanticsConfiguration {
    public:
    virtual ~SemanticsConfiguration() = default;
    bool isSemanticBoundary = false;
    bool explicitChildNodes = false;
    bool isBlockingSemanticsOfPreviouslyPaintedNodes = false;
    bool hasBeenAnnotated = false;
    bool isBlockingUserActions = false;
    bool isMergingSemanticsOfDescendants = false;

    ChildSemanticsConfigurationsDelegate* getChildSemanticsConfigurationsDelegate() {
        return _childConfigurationsDelegate;
    }
    double getElevation() { return 0.0; }
    bool isCompatibleWith(std::shared_ptr<SemanticsConfiguration> cofig) { return true;}

    ChildSemanticsConfigurationsDelegate* _childConfigurationsDelegate;
private:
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

class EdgeInsetsGeometry {
public:
    double horizontal() const {return 0.0;}
    double vertical() const {return 0.0;}
};

enum Clip {
    None,
    HardEdge,
    AntiAlias,
    AntiAliasWithSaveLayer
};

class SemanticsTag {};

/// Clip utilities used by [PaintingContext].
class ClipContextMock {
public:
    virtual ~ClipContextMock() = default;

    /// The canvas on which to paint.
    virtual flutter::Canvas& getCanvas() = 0;

    void clipAndPaint(

    );

    /// Clip [canvas] with [Path] according to [Clip] and then paint. [canvas] is
    /// restored to the pre-clip status afterwards.
    ///
    /// `bounds` is the saveLayer bounds used for [Clip.antiAliasWithSaveLayer].
    void clipPathAndPaint(

    );

    /// Clip [canvas] with [Path] according to `rrect` and then paint. [canvas] is
    /// restored to the pre-clip status afterwards.
    ///
    /// `bounds` is the saveLayer bounds used for [Clip.antiAliasWithSaveLayer].
    void clipRRectAndPaint(

    );

    /// Clip [canvas] with [Path] according to `rect` and then paint. [canvas] is
    /// restored to the pre-clip status afterwards.
    ///
    /// `bounds` is the saveLayer bounds used for [Clip.antiAliasWithSaveLayer].
    void clipRectAndPaint(

    );
};

class DiagnosticsNode {

};

// TODO mock this is fake
template <typename T>
 class DiagnosticsProperty {
    public:
        DiagnosticsProperty(bool b){}
    };

enum class BlendMode {
    clear,
    src,
    dst,
    srcOver,
    dstOver,
    srcIn,
    dstIn,
    srcOut,
    dstOut,
    srcATop,
    dstATop,
    Xor,
    plus,
    modulate,
    screen,
    overlay,
    darken,
    lighten,
    colorDodge,
    colorBurn,
    hardLight,
    softLight,
    difference,
    exclusion,
    multiply,
    hue,
    saturation,
    color,
    luminosity
};

enum class TextBaseline {
    alphabetic,
    ideographic,
};

// [TODO] mock lib\painting\marix_utils.cc
class MatrixUtils {
public:
    static Offset transformPoint(const Matrix4& transform, const Offset& point) { return Offset::zero; }
    static Rect inverseTransformRect2(Matrix4& transform, Rect& rect) { return rect; };
};

class SemanticsOwner {
    public:
    virtual ~SemanticsOwner() = default;
};

class Diagnosticable {
    public:
    virtual ~Diagnosticable() = default;
};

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

    // virtual std::string toString() const = 0;
};

template <typename T>
class ValueListenable : public Listenable {
public:
    virtual ~ValueListenable() = default;

    // Get the current value
    virtual T getValue() const = 0;

    virtual void removeListener(VoidCallback listener) {}
    virtual void addListener(VoidCallback listener) {}
};

} // namespace keels
#endif // RENDERING_BINDING_EXTERNAL_H
