#include "binding.h"
namespace keels {
// [TODO]: binding instance
// RendererBinding& RendererBinding::getInstance() {
//     static RendererBinding rendererBinding;
//     return rendererBinding;
// }
void RendererBinding::initInstances() {
    // TODO: 此单例需要联合整改
    // _instance = this;
    _rootPipelineOwner = createRootPipelineOwner();
    PlatformDispatcher& platformDispatcher = PlatformDispatcher::instance();
    platformDispatcher.setOnMetricsChanged([&](){handleMetricsChanged();});
    platformDispatcher.setOnTextScaleFactorChanged([&](){handleTextScaleFactorChanged();});
    platformDispatcher.setOnPlatformBrightnessChanged([&](){handlePlatformBrightnessChanged();});
    addPersistentFrameCallback([&](Duration timeStamp){_handlePersistentFrameCallback(timeStamp);});
    initMouseTracker();
    if (kIsWeb) {
        addPostFrameCallback([&](Duration _){_handleWebFirstFrame(_);}, "RendererBinding.webFirstFrame");
    }
    _manifold = new _BindingPipelineManifold(this);
    _rootPipelineOwner.attach(_manifold);
}
void RendererBinding::initServiceExtensions() {
    // TODO ASSERT
    // if (!kReleaseMode) {
    //     [TODO]: match to registerServiceExtension
    //     ServicesBinding::registerServiceExtension(
    //         "debugDumpRenderTree",
    //         [&](const std::map<std::string, std::string>& parameters) {
    //             _debugCollectRenderTrees();
    //             return std::map<std::string, std::string>{};
    //         }
    //     );
    //     // TODO these service extensions work in debug or profile mode
    // }
}
PipelineOwner RendererBinding::createRootPipelineOwner() {
    return _DefaultRootPipelineOwner();
}
void RendererBinding::addRenderView(RenderView& view) {
    int64_t viewId = view.getFlutterView().viewId;
    renderViews[viewId] = &view;
    view.setConfiguration(createViewConfigurationFor(view));
}

void RendererBinding::removeRenderView(RenderView& view) {
    int64_t viewId = view.getFlutterView().viewId;
    renderViews.erase(viewId);
}

std::shared_ptr<ViewConfiguration> RendererBinding::createViewConfigurationFor(RenderView& renderView) {
    return ViewConfiguration::fromView(renderView.getFlutterView());
}

void RendererBinding::handleMetricsChanged() {
    bool forceFrame = false;
    for (auto& it : renderViews) {
        RenderView* view = it.second;
        forceFrame = forceFrame || view->getChild();
        view->setConfiguration(createViewConfigurationFor(*view));
    }
    if (forceFrame) {
        scheduleForcedFrame();
    }
}
void RendererBinding::dispatchEvent(std::shared_ptr<PointerEvent> event, std::shared_ptr<HitTestResult> hitTestResult) {
    // TODO: need HitTestResult PointerEvent
}
void RendererBinding::performSemanticsAction(SemanticsActionEvent action) {
    RenderView* viewPtr = nullptr;
    if (renderViews.find(action.viewId) != renderViews.end()) {
        viewPtr = renderViews[action.viewId];
        // TODO: viewPtr->performAction(action);
    }
}
void RendererBinding::_handleWebFirstFrame(Duration _) {
    // TODO: const MethodChannel methodChannel = MethodChannel('flutter/service_worker');
    // TODO: methodChannel.invokeMethod<void>('first-frame');
}
void RendererBinding::_handlePersistentFrameCallback(Duration timeStamp) {
    drawFrame();
    _scheduleMouseTrackerUpdate();
}
void RendererBinding::_scheduleMouseTrackerUpdate() {
    // TODO: ASSERT
    SchedulerBinding::addPostFrameCallback([&](Duration _) {
        mouseTracker->updateAllDevices();
    }, "RendererBinding.mouseTrackerUpdate");
}
void RendererBinding::deferFirstFrame() {
    _firstFrameDeferredCount += 1;
}
void RendererBinding::allowFirstFrame() {
    _firstFrameDeferredCount -= 1;
    if (!_firstFrameSent) {
        SchedulerBinding::scheduleWarmUpFrame();
    }
}
void RendererBinding::resetFirstFrameSent() {
    _firstFrameSent = false;
}

void RendererBinding::initMouseTracker(std::optional<MouseTracker> tracker) {
    // TODO: only used for test by mouse
}
std::future<void> RendererBinding::performReassemble() {
    // TODO: BindingBase::performReassemble();
    std::future<void> future = std::async(std::launch::async, [&](){
        if (!kReleaseMode) {
            std::cout << "Preparing Hot Reload (layout)" << std::endl;
        }
        for (auto it : renderViews) {
            RenderView* renderView = it.second;
            renderView->reassemble();
        }
        scheduleWarmUpFrame();
        return;
    });
    return future;
}
void RendererBinding::hitTestInView(HitTestResult& result, const Offset& position, int64_t viewId) {
    if (renderViews.find(viewId) != renderViews.end()) {
        renderViews[viewId]->hitTest(result, position);
    }
    // TODO: super.hitTestInView(result, position, viewId);
}
std::future<void> RendererBinding::_forceRepaint() {
    std::future<void> future = std::async(std::launch::async, [&](){
        // TODO: RenderObject
    });
    return future;
}
std::string RendererBinding::_debugCollectRenderTrees() {
    if (renderViews.empty()) {
        return "No render tree root was added to the binding.";
    }
    std::string res = "";
    for (auto& it : renderViews) {
        RenderView* renderView = it.second;
        // [TODO] RenderObject::toStringDeep
        // res += renderView->toStringDeep();
        res += "\n\n";
    }
    return res;
}
void RendererBinding::drawFrame() {
    _rootPipelineOwner.flushLayout();
    _rootPipelineOwner.flushCompositingBits();
    _rootPipelineOwner.flushPaint();
    if (sendFramesToEngine()) {
        for (auto& it : renderViews) {
            RenderView* view = it.second;
            view->compositeFrame();
        }
        _rootPipelineOwner.flushSemantics();
        _firstFrameSent = true;
    }
}
bool RendererBinding::sendFramesToEngine() {
    return _firstFrameSent || _firstFrameDeferredCount == 0;
}
RendererBinding* RendererBinding::instance_ = nullptr;
_BindingPipelineManifold::_BindingPipelineManifold(RendererBinding* binding) {
    _binding = binding;
    if (kFlutterMemoryAllocationsEnabled) {
        maybeDispatchObjectCreation(nullptr);
    }
    _binding->addSemanticsEnabledListener(notifyListeners);
}
_BindingPipelineManifold::~_BindingPipelineManifold() {
    dispose();
}
void _BindingPipelineManifold::requestVisualUpdate() {
    _binding->ensureVisualUpdate();
}
bool _BindingPipelineManifold::getSemanticsEnabled() const {
    return _binding->semanticsEnabled;
}
void _BindingPipelineManifold::dispose() {
    _binding->removeSemanticsEnabledListener(notifyListeners);
}

// [TODO]
std::string _BindingPipelineManifold::toString() const {
    return "";
}
} // namespace keels