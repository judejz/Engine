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

class _DefaultRootPipelineOwner : public PipelineOwner {
public:
    _DefaultRootPipelineOwner() : PipelineOwner(_onSemanticsUpdate) {}
    void setRootNode(RenderObject* node) {
        std::cout << "Cannot set a rootNode on the default root pipeline owner.";
    }
    static void _onSemanticsUpdate() {
        assert(false);
    }
};

class RendererBinding;
class _BindingPipelineManifold : public PipelineManifold, public ChangeNotifier {
public:
    _BindingPipelineManifold(RendererBinding* binding);

    ~_BindingPipelineManifold();
    void requestVisualUpdate();
    bool getSemanticsEnabled() const;
    void dispose();
    std::string toString() const;
    void addListener(const VoidCallback& listener) {}
    void removeListener(const VoidCallback& listener) {}
private:
    RendererBinding* _binding;
    std::function<void()> notifyListeners;
};

// [TODO]: multi inheritance need correction
class RendererBinding : virtual public ServicesBinding, virtual public SchedulerBinding, virtual public GestureBinding, virtual public SemanticsBinding {
public:
    void initInstances() override;
    static std::unique_ptr<RendererBinding> getInstance();
    void initServiceExtensions() override;
    PipelineOwner createRootPipelineOwner();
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
    std::future<void> performReassemble() override;
    void hitTestInView(HitTestResult& result, const Offset& position, int64_t viewId) override;
    std::future<void> _forceRepaint();
    std::string _debugCollectRenderTrees();
protected:
    void drawFrame();
    bool sendFramesToEngine();
    void handleTextScaleFactorChanged() { }
    void handlePlatformBrightnessChanged() { }
    std::shared_ptr<ViewConfiguration> createViewConfigurationFor(RenderView& renderView);
public:
    bool semanticsEnabled;
    PipelineOwner _rootPipelineOwner;
    std::map<int64_t, RenderView*> renderViews;
    PipelineManifold* _manifold;
    bool _debugMouseTrackerUpdateScheduled = false;
    int64_t _firstFrameDeferredCount = 0;
    bool _firstFrameSent = false;
    MouseTracker* mouseTracker;
    static RendererBinding* instance_;
};

class RenderingFlutterBinding : public RendererBinding, public PaintingBinding {
public:
    static RendererBinding* ensureInitialized() {
        // [TODO]: instance in binding
        if (RendererBinding::getInstance() == nullptr) {
            ;
        }
        return instance_;
    }
};
class _ReusableRenderView : public RenderView{
public:
    void prepareInitialFrame() {
        if (_initialFramePrepared) {
            return;
        }
        RenderView::prepareInitialFrame();
        _initialFramePrepared = true;
    }
    void scheduleInitialSemantics() {
        clearSemantics();
        RenderView::scheduleInitialSemantics();
    }
    void dispose() {
        // TODO clear all children
    }
public:
    bool _initialFramePrepared = false;
};
} // namespace keels
#endif // RENDERING_BINDING_H