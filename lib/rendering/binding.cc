#include "binding.h"

namespace keels {
_DefaultRootPipelineOwner::_DefaultRootPipelineOwner()
    : PipelineOwner(nullptr, nullptr, _onSemanticsUpdate, nullptr) {}

// [TODO] ut error need fix
RendererBinding::RendererBinding() {
    // RendererBinding::initInstances();
}

RendererBinding& RendererBinding::getInstance() {
    static std::unique_ptr<RendererBinding> instance;
    if (!instance) {
        instance = std::make_unique<RendererBinding>();
        instance->initInstances();
        instance->initServiceExtensions();
        BindingBase::checkInstance(instance);
    }
    return *instance;
}

void RendererBinding::initInstances() {
    // [TODO] need fix
    // BindingBase::initInstances();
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
    BindingBase::initServiceExtensions();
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

PipelineOwner& RendererBinding::getRootPipelineOwner() {
    return _rootPipelineOwner;
}

void RendererBinding::addRenderView(RenderView& view) {
    int64_t viewId = view.getFlutterView() != nullptr ? view.getFlutterView()->viewId : 0;
    _viewIdToRenderView[viewId] = &view;
    view.setConfiguration(createViewConfigurationFor(view));
}

void RendererBinding::removeRenderView(RenderView& view) {
    int64_t viewId = view.getFlutterView()->viewId;
    _viewIdToRenderView.erase(viewId);
}

std::shared_ptr<ViewConfiguration> RendererBinding::createViewConfigurationFor(RenderView& renderView) {
    return ViewConfiguration::fromView(*renderView.getFlutterView());
}

void RendererBinding::handleMetricsChanged() {
    bool forceFrame = false;
    for (auto& it : _viewIdToRenderView) {
        RenderView* view = it.second;
        forceFrame = forceFrame || view->getChild();
        view->setConfiguration(createViewConfigurationFor(*view));
    }
    if (forceFrame) {
        scheduleForcedFrame();
    }
}

void RendererBinding::dispatchEvent(std::shared_ptr<PointerEvent> event, std::shared_ptr<HitTestResult> hitTestResult) {
    // [TODO] need HitTestResult PointerEvent and mousetracker
}

void RendererBinding::performSemanticsAction(SemanticsActionEvent action) {
    auto it = _viewIdToRenderView.find(action.viewId);
    if (it != _viewIdToRenderView.end()) {
        RenderView* view = it->second;
        if (view && view->getOwner() && view->getOwner()->getSemanticsOwner()) {
            view->getOwner()->getSemanticsOwner()->performAction(
                action.viewId,
                action.nodeId,
                action.arguments
            );
        }
    }
}

void RendererBinding::_handleWebFirstFrame(Duration _) {
    // [TODO] flutter/service_worker
    // const MethodChannel methodChannel = MethodChannel('flutter/service_worker');
    // methodChannel.invokeMethod<void>('first-frame');
}

void RendererBinding::_handlePersistentFrameCallback(Duration timeStamp) {
    drawFrame();
    // [TODO] _scheduleMouseTrackerUpdate();
}

void RendererBinding::_scheduleMouseTrackerUpdate() {
    assert(!_debugMouseTrackerUpdateScheduled);
    auto debugSetFlag = [this]() {
        _debugMouseTrackerUpdateScheduled = true;
        return true;
    };
    assert(debugSetFlag());
    SchedulerBinding::addPostFrameCallback([&](Duration _) {
        assert(_debugMouseTrackerUpdateScheduled);
        auto debugResetFlag = [this]() {
            _debugMouseTrackerUpdateScheduled = false;
            return true;
        };
        assert(debugResetFlag());
        if (_mouseTracker) {
            _mouseTracker->updateAllDevices();
        }
    }, "RendererBinding.mouseTrackerUpdate");
}

bool RendererBinding::getSendFramesToEngine() {
    return _firstFrameSent || _firstFrameDeferredCount == 0;
}

void RendererBinding::deferFirstFrame() {
    assert(_firstFrameDeferredCount >= 0);
    _firstFrameDeferredCount += 1;
}

void RendererBinding::allowFirstFrame() {
    assert(_firstFrameDeferredCount > 0);
    _firstFrameDeferredCount -= 1;
    if (!_firstFrameSent) {
        SchedulerBinding::scheduleWarmUpFrame();
    }
}

void RendererBinding::resetFirstFrameSent() {
    _firstFrameSent = false;
}

void RendererBinding::initMouseTracker(std::optional<MouseTracker> tracker) {
    // [TODO] only used for test by mouse
}

MouseTracker& RendererBinding::getMouseTracker() {
    return *_mouseTracker;
}

std::vector<RenderView*> RendererBinding::getRenderViews() {
    std::vector<RenderView*> views;
    views.reserve(_viewIdToRenderView.size());
    for (const auto& [_, view] : _viewIdToRenderView) {
        views.push_back(view);
    }
    return views;
}

void RendererBinding::drawFrame() {
    _rootPipelineOwner.flushLayout();
    _rootPipelineOwner.flushCompositingBits();
    _rootPipelineOwner.flushPaint();
    if (getSendFramesToEngine()) {
        for (auto& it : _viewIdToRenderView) {
            RenderView* view = it.second;
            view->compositeFrame();
        }
        _rootPipelineOwner.flushSemantics();
        _firstFrameSent = true;
    }
}

std::future<void> RendererBinding::performReassemble() {
    std::future<void> future = std::async(std::launch::async, [this](){
        BindingBase::performReassemble();
        if (!kReleaseMode) {
            std::cout << "Preparing Hot Reload (layout)" << std::endl;
        }

        // [TODO] try catch
        for (auto it : _viewIdToRenderView) {
            RenderView* renderView = it.second;
            renderView->reassemble();
        }

        scheduleWarmUpFrame();
    });

    return future;
}

void RendererBinding::hitTestInView(HitTestResult& result, const Offset& position, int64_t viewId) {
    auto it = _viewIdToRenderView.find(viewId);
    if (it != _viewIdToRenderView.end()) {
        it->second->hitTest(result, position);
    }
    
    HitTestable::hitTestInView(result, position, viewId);
}

std::future<void> RendererBinding::_forceRepaint() {
    std::future<void> future = std::async(std::launch::async, [this](){
        std::function<void(std::shared_ptr<RenderObject>)> visitor;
        visitor = [&visitor](std::shared_ptr<RenderObject> child) {
            child->markNeedsPaint();
            child->visitChildren(visitor);
        };

        for (auto renderView : getRenderViews()) {
            renderView->visitChildren(visitor);
        }
    });

    return future;
}

std::string RendererBinding::_debugCollectRenderTrees() {
    if (_viewIdToRenderView.empty()) {
        return "No render tree root was added to the binding.";
    }
    std::string res = "";
    for (auto& it : _viewIdToRenderView) {
        RenderView* renderView = it.second;
        // [TODO] RenderObject::toStringDeep
        // res += renderView->toStringDeep("", "", DiagnosticLevel::DEBUG);
        res += "\n\n";
    }
    return res;
}

RenderingFlutterBinding& RenderingFlutterBinding::getInstance() {
    static RenderingFlutterBinding instance{};
    return instance;
}

RenderingFlutterBinding& RenderingFlutterBinding::ensureInitialized() {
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

std::string _BindingPipelineManifold::toString() const {
    return "";
}

void _ReusableRenderView::prepareInitialFrame() {
    if (_initialFramePrepared) {
        return;
    }
    RenderView::prepareInitialFrame();
    _initialFramePrepared = true;
}

void _ReusableRenderView::scheduleInitialSemantics() {
    clearSemantics();
    RenderObject::scheduleInitialSemantics();
}

} // namespace keels