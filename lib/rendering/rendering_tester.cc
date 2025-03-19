#include "rendering_tester.h"

namespace keels {
    
TestDefaultBinaryMessengerBinding& TestDefaultBinaryMessengerBinding::getInstance() {
    static std::unique_ptr<TestDefaultBinaryMessengerBinding> instance = nullptr;
    if (!instance) {
        instance = std::make_unique<TestDefaultBinaryMessengerBinding>();
        instance->initInstances();
        instance->initServiceExtensions();
        BindingBase::checkInstance(instance);
    }
    return *instance;
}

TestRenderingFlutterBinding::TestRenderingFlutterBinding(std::function<void()> onErrors)
    : onErrors_(std::move(onErrors)) {
        // [TODO] FlutterErrorDetails in foundation
    // FlutterError::onError = [](const FlutterErrorDetails& details) {
    //     FlutterError::dumpErrorToConsole(details);
    //     Zone::getCurrent()->parent->handleUncaughtError(details.exception, details.stack);
    // };
}

TestRenderingFlutterBinding& TestRenderingFlutterBinding::getInstance(std::function<void()> onErrors) {
    static std::unique_ptr<TestRenderingFlutterBinding> instance;
    if (!instance) {
        instance = std::make_unique<TestRenderingFlutterBinding>(onErrors);
        instance->initInstances();
        BindingBase::checkInstance(instance);
    }
    return *instance;
}

void TestRenderingFlutterBinding::initInstances() {
    RendererBinding::initInstances();
    // assert(platformDispatcher.implicitView != nullptr);
    _renderView = initRenderView(PlatformDispatcher::instance().implicitView());
}

std::shared_ptr<RenderView> TestRenderingFlutterBinding::getRenderView() const {
    return _renderView;
}

std::shared_ptr<PipelineOwner> TestRenderingFlutterBinding::getPipelineOwner() const {
    if (rootPipelineOwner == nullptr) {
        return std::make_shared<PipelineOwner>();
    }
    return rootPipelineOwner;
}

std::shared_ptr<RenderView> TestRenderingFlutterBinding::initRenderView(std::shared_ptr<FlutterView> view) {
    auto renderView = std::make_shared<RenderView>(nullptr, nullptr, view);
    getPipelineOwner()->setRootNode(renderView);
    addRenderView(*renderView);
    renderView->prepareInitialFrame();
    return renderView;
}

std::shared_ptr<PipelineOwner> TestRenderingFlutterBinding::createRootPipelineOwner() {
    // return std::make_shared<PipelineOwner>(
    //     nullptr,
    //     [this]() { getRenderView()->scheduleInitialSemantics(); },
    //     [this](flutter::SemanticsUpdate& update) { getRenderView()->updateSemantics(update); },
    //     [this]() { getRenderView()->clearSemantics(); }
    // );
    return std::make_shared<PipelineOwner>();
}

TestRenderingFlutterBinding& TestRenderingFlutterBinding::ensureInitialized(std::function<void()> onErrors) {
    // [TODO] _instance = new TestRenderingFlutterBinding(onErrors);
    auto& instance = getInstance(onErrors);
    // instance.
    return instance;
}

// [TODO] FlutterErrorDetails in foundation
// std::shared_ptr<FlutterErrorDetails> TestRenderingFlutterBinding::takeFlutterErrorDetails() {
//     if (_errors.empty()) return nullptr;
//     auto details = _errors.front();
//     _errors.erase(_errors.begin());
//     return details;
// }

// [TODO] FlutterErrorDetails in foundation
// std::vector<std::shared_ptr<FlutterErrorDetails>> TestRenderingFlutterBinding::takeAllFlutterErrorDetails() {
//     std::vector<std::shared_ptr<FlutterErrorDetails>> result;
//     std::swap(result, _errors);
//     return result;
// }

// [TODO] FlutterErrorDetails in foundation
void TestRenderingFlutterBinding::pumpCompleteFrame() {
    // auto oldHandler = FlutterError::onError;
    // FlutterError::onError = [this](const FlutterErrorDetails& details) {
    //     _errors.push_back(std::make_shared<FlutterErrorDetails>(details));
    // };

    // try {
    //     handleBeginFrame(nullptr);
    //     handleDrawFrame();
    // } catch (...) {
    //     FlutterError::onError = oldHandler;
    //     throw;
    // }

    // FlutterError::onError = oldHandler;
    // if (!_errors.empty()) {
    //     if (onErrors_) {
    //         onErrors_();
    //         if (!_errors.empty()) {
    //             for (const auto& error : _errors) {
    //                 FlutterError::dumpErrorToConsole(error);
    //             }
    //             throw std::runtime_error("Uninspected errors");
    //         }
    //     } else {
    //         for (const auto& error : _errors) {
    //             FlutterError::dumpErrorToConsole(error);
    //         }
    //         throw std::runtime_error("Errors during frame rendering");
    //     }
    // }
}

// [TODO] FlutterErrorDetails in foundation
void TestRenderingFlutterBinding::drawFrame() {
    // if (phase == EnginePhase::build) {
    //     throw std::runtime_error("Build phase not supported");
    // }

    // auto oldHandler = FlutterError::onError;
    // FlutterError::onError = [this](const FlutterErrorDetails& details) {
    //     _errors.push_back(details);
    // };

    // try {
    //     rootPipelineOwner->flushLayout();
    //     if (phase == EnginePhase::layout) return;

    //     rootPipelineOwner->flushCompositingBits();
    //     if (phase == EnginePhase::compositingBits) return;

    //     rootPipelineOwner->flushPaint();
    //     if (phase == EnginePhase::paint) return;

    //     for (auto renderView : renderViews) {
    //         renderView->compositeFrame();
    //     }
    //     if (phase == EnginePhase::composite) return;

    //     rootPipelineOwner->flushSemantics();
    // } catch (...) {
    //     FlutterError::onError = oldHandler;
    //     throw;
    // }

    // FlutterError::onError = oldHandler;
    // if (!_errors.empty()) {
    //     if (onErrors_) {
    //         onErrors_();
    //         if (!_errors.empty()) {
    //             for (const auto& error : _errors) {
    //                 FlutterError::dumpErrorToConsole(error);
    //             }
    //             throw std::runtime_error("Uninspected errors");
    //         }
    //     } else {
    //         for (const auto& error : _errors) {
    //             FlutterError::dumpErrorToConsole(error);
    //         }
    //         throw std::runtime_error("Errors during frame rendering");
    //     }
    // }
}

void pumpFrame(EnginePhase phase,std::function<void()> onErrors) {
    assert(TestRenderingFlutterBinding::getInstance().getRenderView()->getChild() != nullptr); // 确保已经调用了 layout

    if (onErrors) {
        TestRenderingFlutterBinding::getInstance().setOnErrors(onErrors);
    }

    TestRenderingFlutterBinding::getInstance().setPhase(phase);

    TestRenderingFlutterBinding::getInstance().drawFrame();
}

void layout(
    std::shared_ptr<RenderBox> box,
    std::optional<BoxConstraints> constraints,
    Alignment alignment,
    EnginePhase phase,
    std::function<void()> onErrors
) {
    assert(box->getParent() == nullptr);
    auto& instance = TestRenderingFlutterBinding::getInstance();
    instance.setOnErrors(onErrors);

    instance.getRenderView()->setChild(nullptr);

    if (constraints.has_value()) {
        auto constrainedBox = std::make_shared<RenderConstrainedBox>(
            box,
            constraints.value()
        );

        auto positionedBox = std::make_shared<RenderPositionedBox>(
            constrainedBox,
            alignment
        );

        box = positionedBox;
    }

    instance.getRenderView()->setChild(box);

    pumpFrame(phase, onErrors);
}

FakeTicker::FakeTicker(TickerCallback on_tick, const std::string& debug_label)
    : Ticker(std::move(on_tick), debug_label) {}

void absorbOverflowedErrors() {
    // auto errorDetails = TestRenderingFlutterBinding::instance().takeAllFlutterErrorDetails();
    // std::vector<FlutterErrorDetails> filtered;

    // std::copy_if(errorDetails.begin(), errorDetails.end(), std::back_inserter(filtered),
    //     [](const FlutterErrorDetails& details) {
    //         return details.toString().find("overflowed") == std::string::npos;
    //     });

    // for (const auto& details : filtered) {
    //     FlutterError::reportError(details);
    // }
}

void expectNoFlutterErrors() { 
    // auto errorDetails = TestRenderingFlutterBinding::instance().takeAllFlutterErrorDetails();
    // for (const auto& details : errorDetails) {
    //     FlutterError::reportError(details);
    // }
}

RenderConstrainedBox box200x200() {
    return RenderConstrainedBox(nullptr, BoxConstraints::tightFor(200.0, 200.0));
}
}