#ifndef FLUTTER_LIB_RENDERING_BINDING_H
#define FLUTTER_LIB_RENDERING_BINDING_H

#include "mouse_tracker.h"
#include "object.h"
#include "view.h"
#include "flutter/lib/foundation/binding.h"
#include "flutter/lib/foundation/change_notifier.h"
#include "flutter/lib/gestures/hit_test.h"
#include "flutter/lib/gestures/gesture_binding.h"
#include "flutter/lib/painting/binding.h"
#include "flutter/lib/scheduler/binding.h"
#include "flutter/lib/semantics/binding.h"
#include "service_extensions.h"
#include <optional>
namespace keels {


// A [PipelineOwner] that cannot have a root node.
class _DefaultRootPipelineOwner : public PipelineOwner {
public:
    _DefaultRootPipelineOwner();
    void setRootNode(RenderObject* node) { assert(false); }

private:
    static void _onSemanticsUpdate() {
        // Never called because we don't have a root node.
        assert(false);
    }
};

class RendererBinding;

/// A [PipelineManifold] implementation that is backed by the [RendererBinding].
class _BindingPipelineManifold : public PipelineManifold, public ChangeNotifier {
public:
    _BindingPipelineManifold(RendererBinding* binding);
    ~_BindingPipelineManifold();
    void requestVisualUpdate() override;
    bool getSemanticsEnabled() const override;
    void dispose();
    std::string toString() const override;
    void addListener(const std::shared_ptr<VoidCallback>& listener) override {}
    void removeListener(const std::shared_ptr<VoidCallback>& listener) override {}
private:
    RendererBinding* _binding;
    std::function<void()> notifyListeners;
};

// [TODO]: multi inheritance need correction
class RendererBinding : public ServicesBinding, public virtual SchedulerBinding, public GestureBinding, public SemanticsBinding {
public:
    static RendererBinding& getInstance();
    RendererBinding();
    ~RendererBinding() = default;
    void initInstances() override;
    virtual void initServiceExtensions() override;
    PipelineOwner createRootPipelineOwner();
    PipelineOwner& getRootPipelineOwner();
    void addRenderView(RenderView& view);
    void removeRenderView(RenderView& view);
    void handleMetricsChanged();
    void dispatchEvent(std::shared_ptr<PointerEvent> event, std::shared_ptr<HitTestResult> hitTestResult = nullptr) override;
    void performSemanticsAction(SemanticsActionEvent action);
    void _handleWebFirstFrame(Duration _);
    void _handlePersistentFrameCallback(Duration timeStamp);
    void _scheduleMouseTrackerUpdate();
    void deferFirstFrame();
    void allowFirstFrame();
    void resetFirstFrameSent();
    void initMouseTracker(std::optional<MouseTracker> tracker = std::nullopt);
    MouseTracker& getMouseTracker();
    std::vector<RenderView*> getRenderViews();
    std::future<void> performReassemble() override;
    bool getSendFramesToEngine();
    void hitTestInView(HitTestResult& result, const Offset& position, int64_t viewId) override;
    std::future<void> _forceRepaint();
    std::string _debugCollectRenderTrees();
    bool semanticsEnabled;

protected:
    void drawFrame();
    void handleTextScaleFactorChanged() { }
    void handlePlatformBrightnessChanged() { }
    std::shared_ptr<ViewConfiguration> createViewConfigurationFor(RenderView& renderView);

private:
    PipelineOwner _rootPipelineOwner;
    std::map<int64_t, RenderView*> _viewIdToRenderView;
    PipelineManifold* _manifold;
    bool _debugMouseTrackerUpdateScheduled = false;
    int64_t _firstFrameDeferredCount = 0;
    bool _firstFrameSent = false;
    MouseTracker* _mouseTracker;
};

/// A concrete binding for applications that use the Rendering framework
/// directly. This is the glue that binds the framework to the Flutter engine.
class RenderingFlutterBinding : public RendererBinding, public PaintingBinding {
public:
    RenderingFlutterBinding(const RenderingFlutterBinding&) = delete;
    RenderingFlutterBinding& operator=(const RenderingFlutterBinding&) = delete;
    RenderingFlutterBinding(RenderingFlutterBinding&&) = delete;
    RenderingFlutterBinding& operator=(RenderingFlutterBinding&&) = delete;

    static RenderingFlutterBinding& getInstance() {
        static RenderingFlutterBinding instance{};
        return instance;
    }

    static RenderingFlutterBinding& ensureInitialized() {
        auto& instance = getInstance();
        // [TODO] init instances
        // BindingBase::initInstances();
        // GestureBinding::initInstances();
        // SchedulerBinding::initInstances();
        // ServicesBinding::initInstances();
        // SemanticsBinding::initInstances();
        // PaintingBinding::initInstances();
        instance.RendererBinding::initInstances();
        return instance;
    }

    void initInstances() override {}
    void initServiceExtensions() override {}

private:
    RenderingFlutterBinding() {}
};

// Prior to multi view support, the [RendererBinding] would own a long-lived
// [RenderView], that was never disposed (see [RendererBinding.renderView]).
// With multi view support, the [RendererBinding] no longer owns a [RenderView]
// and instead higher level abstractions (like the [View] widget) can add/remove
// multiple [RenderView]s to the binding as needed. When the [View] widget is no
// longer needed, it expects to dispose its [RenderView].
//
// This special version of a [RenderView] now exists as a bridge between those
// worlds to continue supporting the [RendererBinding.renderView] property
// through its deprecation period. Per the property's contract, it is supposed
// to be long-lived, but it is also managed by a [View] widget (introduced by
// [WidgetsBinding.wrapWithDefaultView]), that expects to dispose its render
// object at the end of the widget's life time. This special version now
// implements logic to reset the [RenderView] when it is "disposed" so it can be
// reused by another [View] widget.
//
// Once the deprecated [RendererBinding.renderView] property is removed, this
// class is no longer necessary.
class _ReusableRenderView : public RenderView{
public:
    void prepareInitialFrame();
    void scheduleInitialSemantics();
    void dispose() { _child = nullptr; }

private:
    bool _initialFramePrepared = false;
};

} // namespace keels
#endif // RENDERING_BINDING_H