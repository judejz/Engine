#include <map>
#include <functional>
#include <future>
#include <cassert>
#include <memory>

#include "flutter/lib/foundation/assertions.h"
#include "flutter/lib/foundation/utils.h"
#include "flutter/lib/rendering/binding.h"
#include "flutter/lib/rendering/box.h"
#include "flutter/lib/rendering/object.h"
#include "flutter/lib/rendering/proxy_box.h"
#include "flutter/lib/rendering/shifted_box.h"
#include "flutter/lib/scheduler/ticker.h"
#include "flutter/lib/services/binding.h"
#include "flutter/lib/services/binary_messenger.h"
#include "flutter/lib/painting/binding.h"
#include "flutter/lib/gestures/gesture_binding.h"
#include "flutter/lib/ui/window.h"
#include "flutter/lib/ui/semantics.h"
#include "flutter/lib/ui/platform_dispatcher.h"

namespace keels {

using VoidCallback = std::function<void()>;

// [TODO] from flutter_test
class TestDefaultBinaryMessengerBinding : public ServicesBinding {
public:
    void initInstances() override {
        ServicesBinding::initInstances();
    }

    static TestDefaultBinaryMessengerBinding& getInstance();

    BinaryMessenger* getDefaultBinaryMessenger() const override {
        return ServicesBinding::getDefaultBinaryMessenger();
    }

    std::shared_ptr<BinaryMessenger> createBinaryMessenger() override {
        // [TODO] createBinaryMessenger in services
        return std::make_shared<BinaryMessenger>();
    }
};

// [TODO] from flutter_test
/// Phases that can be reached by [WidgetTester.pumpWidget] and
/// [TestWidgetsFlutterBinding.pump].
///
/// See [WidgetsBinding.drawFrame] for a more detailed description of some of
/// these phases.
enum EnginePhase {
  /// The build phase in the widgets library. See [BuildOwner.buildScope].
  BUILD,

  /// The layout phase in the rendering library. See [PipelineOwner.flushLayout].
  LAYOUT,

  /// The compositing bits update phase in the rendering library. See
  /// [PipelineOwner.flushCompositingBits].
  COMPOSITINGBITS,

  /// The paint phase in the rendering library. See [PipelineOwner.flushPaint].
  PAINT,

  /// The compositing phase in the rendering library. See
  /// [RenderView.compositeFrame]. This is the phase in which data is sent to
  /// the GPU. If semantics are not enabled, then this is the last phase.
  COMPOSITE,

  /// The semantics building phase in the rendering library. See
  /// [PipelineOwner.flushSemantics].
  FLUSHSEMANTICS,

  /// The final phase in the rendering library, wherein semantics information is
  /// sent to the embedder. See [SemanticsOwner.sendSemanticsUpdate].
  SENDSEMANTICSUPDATE,
};

class TestRenderingFlutterBinding : public TestDefaultBinaryMessengerBinding,
                                    public PaintingBinding,
                                    public RendererBinding {
public:
    explicit TestRenderingFlutterBinding(std::function<void()> onErrors = nullptr);
    static TestRenderingFlutterBinding& getInstance(std::function<void()> onErrors = nullptr);
    void initInstances() override;

    using RendererBinding::addRenderView;

    std::shared_ptr<RenderView> getRenderView() const;
    std::shared_ptr<RenderView> initRenderView(std::shared_ptr<FlutterView> view);
    std::shared_ptr<PipelineOwner> createRootPipelineOwner();
    static TestRenderingFlutterBinding& ensureInitialized(std::function<void()> onErrors = nullptr);
    // [TODO] FlutterErrorDetails in foundation
    // std::shared_ptr<FlutterErrorDetails> takeFlutterErrorDetails();
    // std::vector<std::shared_ptr<FlutterErrorDetails>> takeAllFlutterErrorDetails();
    void pumpCompleteFrame();
    void drawFrame();
    void setOnErrors(std::function<void()> errors) {
        onErrors_ = std::move(errors);
    }

    void initServiceExtensions() override {}
    void setPhase(EnginePhase phase) {
        _phase = phase;
    }

private:
    std::shared_ptr<RenderView> _renderView;
    // std::vector<std::shared_ptr<FlutterErrorDetails>> _errors;
    std::function<void()> onErrors_;
    std::shared_ptr<PipelineOwner> rootPipelineOwner;
    // [TODO] used in drawFrame()
    EnginePhase _phase = EnginePhase::COMPOSITE;
};

/// Pumps a single frame.
///
/// If `onErrors` is not null, it is set as [TestRenderingFlutterBinding.onError].
void pumpFrame(EnginePhase phase = EnginePhase::LAYOUT, std::function<void()> onErrors = nullptr);

/// Place the box in the render tree, at the given size and with the given
/// alignment on the screen.
///
/// If you've updated `box` and want to lay it out again, use [pumpFrame].
///
/// Once a particular [RenderBox] has been passed to [layout], it cannot easily
/// be put in a different place in the tree or passed to [layout] again, because
/// [layout] places the given object into another [RenderBox] which you would
/// need to unparent it from (but that box isn't itself made available).
///
/// The EnginePhase must not be [EnginePhase.build], since the rendering layer
/// has no build phase.
///
/// If `onErrors` is not null, it is set as [TestRenderingFlutterBinding.onError].
void layout(
    std::shared_ptr<RenderBox> box,
    std::optional<BoxConstraints> constraints = std::nullopt,
    Alignment alignment = Alignment::center,
    EnginePhase phase = EnginePhase::LAYOUT,
    std::function<void()> onErrors = nullptr
);

// [TODO] custom_paint in rendering
// class TestCallbackPainter : public CustomPainter {
// public:
//     explicit TestCallbackPainter(VoidCallback onPaint)
//         : onPaint_(std::move(onPaint)) {}

//     void paint(Canvas& canvas, const Size& size) override {
//         if (onPaint_) {
//             onPaint_();
//         }
//     }

//     bool shouldRepaint(const CustomPainter& oldPainter) const override {
//         return true;
//     }

// private:
//     VoidCallback onPaint_;
// };

class RenderSizedBox : public RenderBox {
    const Size fixed_size_;

public:
    explicit RenderSizedBox(Size size)
        : fixed_size_(size) {}

    RenderSizedBox(const RenderSizedBox&) = delete;
    RenderSizedBox& operator=(const RenderSizedBox&) = delete;

    double computeMinIntrinsicWidth(double) override {
        return fixed_size_.width();
    }

    double computeMaxIntrinsicWidth(double) override {
        return fixed_size_.width();
    }

    double computeMinIntrinsicHeight(double) override {
        return fixed_size_.height();
    }

    double computeMaxIntrinsicHeight(double) override {
        return fixed_size_.height();
    }

    bool sizedByParent() const override { return true; }

    void performResize() override {
        auto curConstraint = std::static_pointer_cast<const BoxConstraints>(this->constraints());
        _size = curConstraint->constrain(fixed_size_);
    }

    void performLayout() override {
    }

    bool hitTestSelf(const Offset&) override {
        return true;
    }
};

class FakeTicker : public Ticker {
public:
    explicit FakeTicker(TickerCallback onTick, const std::string& debug_level= "");

    bool isMuted() const {
        return _muted;
    }

    void setMuted(bool muted) {
        _muted = muted;
    }

    void absorbTicker(Ticker* originalTicker) {
    }

    // [TODO] ticker in scheduler, cannot use 'throw' with exceptions disabled
    // std::optional<std::string> debugLabel() const override {
    //     return std::nullopt;
    // }

    bool isActive() const {
        // throw std::runtime_error("Unimplemented: isActive");
        return true;
    }

    bool isTicking() const {
        // throw std::runtime_error("Unimplemented: isTicking");
        return true;
    }

    bool isScheduled() const {
        // throw std::runtime_error("Unimplemented: isScheduled");
        return true;
    }

    bool shouldScheduleTick() const {
        // throw std::runtime_error("Unimplemented: shouldScheduleTick");
        return true;
    }

    void dispose() {
    }

    void scheduleTick(bool rescheduling= false) {
    }

    void start() {
        // throw std::runtime_error("Unimplemented: start");
    }

    void stop(bool canceled= false) {
    }

    void unscheduleTick() {
    }

    std::string toString(bool debugIncludeStack= false) const {
        return "FakeTicker";
    }

    void describeForError(const std::string& name) const {
    }

private:
    bool _muted = false;
    TickerCallback onTick_;
};

class FakeTickerProvider : public TickerProvider {
public:
    std::unique_ptr<Ticker> createTicker(TickerCallback onTick) override {
        return std::make_unique<FakeTicker>(std::move(onTick), "");
    }
};

class TestClipPaintingContext : public PaintingContext {
public:
    TestClipPaintingContext()
        : TestClipPaintingContext(std::make_shared<ContainerLayer>()) {}

    explicit TestClipPaintingContext(std::shared_ptr<ContainerLayer> containerLayer)
        : PaintingContext(containerLayer, Rect::zero) {}

    std::shared_ptr<ClipRectLayer> pushClipRect(
        bool needsCompositing,
        const Offset& offset,
        const Rect& clipRect,
        PaintingContextCallback painter,
        Clip clipBehavior = Clip::HARD_EDGE,
        std::shared_ptr<ClipRectLayer> oldLayer = nullptr) {
        this->clipBehavior = clipBehavior;
        return nullptr;
    }

    void dispose() {
        containerLayer_->dispose();
    }

    Clip clipBehavior = Clip::NONE;

private:
    std::shared_ptr<ContainerLayer> containerLayer_;
};

class TestPushLayerPaintingContext : public PaintingContext {
public:
    TestPushLayerPaintingContext()
        : PaintingContext(std::make_shared<ContainerLayer>(), Rect::zero) {}

    void pushLayer(
        std::shared_ptr<ContainerLayer> childLayer,
        const PaintingContextCallback& painter,
        const Offset& offset,
        Rect* childPaintBounds = nullptr) {
        pushedLayers_.push_back(childLayer);
        PaintingContext::pushLayer(childLayer, painter, offset, childPaintBounds);
    }

private:
    std::vector<std::shared_ptr<ContainerLayer>> pushedLayers_;
};

void absorbOverflowedErrors();

void expectNoFlutterErrors();

RenderConstrainedBox box200x200();
}