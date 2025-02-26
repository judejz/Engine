#include <gtest/gtest.h>
#include <sstream>
#include <optional>
#include "object.h"
#include "box.h"

namespace keels {

class TestRenderObject : public RenderObject { 
 public: 
  // 构造函数，初始化allowPaintBounds成员变量 
  TestRenderObject(bool allowPaintBounds = false) : RenderObject() {
    this->allowPaintBounds = allowPaintBounds;
  }
 
  // 重写的重绘边界标记 
  bool isRepaintBoundary() const override {
    return false;
  } 
 
  // 调试断言，确保满足约束条件 
  void debugAssertDoesMeetConstraints() const override { }

  Rect getPaintBounds() const override { 
        // 断言 allowPaintBounds 为 true 
        assert(this->allowPaintBounds); 
        return Rect::zero; 
    } 
 
  // 执行布局操作 
  void performLayout() override { }
 
  // 执行调整大小操作 
  void performResize() override { }
 
  // 获取语义边界 
  Rect getSemanticBounds() const override {
    return Rect::fromLTWH(0.0, 0.0, 10.0, 20.0);
  }
 
  // 描述语义配置 
  void describeSemanticsConfiguration(std::shared_ptr<SemanticsConfiguration> config) override { 
        // 调用基类的 describeSemanticsConfiguration 方法 
        RenderObject::describeSemanticsConfiguration(config); 
        config->isSemanticBoundary  = true; 
        describeSemanticsConfigurationCallCount++; 
    } 

    bool allowPaintBounds; 
    int describeSemanticsConfigurationCallCount = 0; 
};

using LayerTestPaintCallback = std::function<std::shared_ptr<Layer>(
        std::function<void(PaintingContext&, Offset)>, PaintingContext&, Offset, std::shared_ptr<Layer>)>;


class TestCustomLayerBox : public RenderBox {
  public:
    explicit TestCustomLayerBox(LayerTestPaintCallback painter)
        : painter_(std::move(painter)) {}

    void performLayout() override {
        // [TODO] keels::Constraints" has no "smallest"
        // size_ = constraints_.smallest;
        size_ = Size(0.0, 0.0);
    }

    void paint(PaintingContext& context, const Offset& offset) override {
        auto oldLayer = layer_;
        auto paintedLayer = painter_(
            [this](PaintingContext& context, Offset offset) {
                RenderBox::paint(context, offset);
            },
            context, offset, oldLayer
        );
        paintedLayers_.push_back(paintedLayer);
        layer_ = std::static_pointer_cast<ContainerLayer>(paintedLayer);
    }

    bool isRepaintBoundary() const override {
      return false;
    }

    std::optional<double> computeDistanceToActualBaseline(TextBaseline baseline) override {
      return std::make_optional(0.0);
    }

  // private:
    LayerTestPaintCallback painter_;
    std::vector<std::shared_ptr<Layer>> paintedLayers_;
    std::shared_ptr<ContainerLayer> layer_;
    Size size_;
    Constraints constraints_;

};

// Tests the create-update cycle by pumping two frames. The first frame has no
// prior layer and forces the painting context to create a new one. The second
// frame reuses the layer painted on the first frame.
template <typename L>
void _testPaintingContextLayerReuse(LayerTestPaintCallback painter) {
    TestCustomLayerBox box(painter);
    PaintingContext context(std::make_shared<ContainerLayer>(), Rect(0.0, 0.0, 0.0, 0.0));

    // Perform layout and paint
    box.performLayout();
    box.paint(context, Offset{0, 0});

    // // Force a repaint
    box.markNeedsPaint();
    box.paint(context, Offset{0, 0});

    // // Verify painted layers
    const auto& paintedLayers = box.paintedLayers_;
    std::vector<int>::size_type compareSize = 2;
    ASSERT_EQ(paintedLayers.size(), compareSize);
    ASSERT_NE(std::static_pointer_cast<L>(paintedLayers[0]), nullptr);
    ASSERT_EQ(paintedLayers[0], paintedLayers[1]);
}

// PaintingContext.pushClipRect reuses the layer
TEST(ObjectTest, pushClipRectTest) {
  auto painter = [](auto superPaint, auto& context, auto offset, auto oldLayer) {
        return context.pushClipRect(true, offset, Rect::zero, superPaint, Clip::HardEdge ,std::static_pointer_cast<ClipRectLayer>(oldLayer));
    };

    _testPaintingContextLayerReuse<ClipRectLayer>(painter);
}

// PaintingContext.pushClipRRect reuses the layer
TEST(ObjectTest, pushClipRRectTest) {
  auto painter = [](auto superPaint, auto& context, auto offset, auto oldLayer) {
    // [TODO] Radius.circular(1.0)
        return context.pushClipRRect(true, offset, Rect::zero, RRect::fromRectAndRadius(Rect::zero, Radius(1.0)), superPaint, Clip::HardEdge ,std::static_pointer_cast<ClipRRectLayer>(oldLayer));
    };

    _testPaintingContextLayerReuse<ClipRRectLayer>(painter);
}

// PaintingContext.pushClipPath reuses the layer
TEST(ObjectTest, pushClipPathTest) {
  auto painter = [](auto superPaint, auto& context, auto offset, auto oldLayer) {
        Path path = Path();
        return context.pushClipPath(true, offset, Rect::zero, path, superPaint, Clip::HardEdge ,std::static_pointer_cast<ClipPathLayer>(oldLayer));
    };

    _testPaintingContextLayerReuse<ClipPathLayer>(painter);
}

// PaintingContext.pushColorFilter reuses the layer
TEST(ObjectTest, pushColorFilterTest) {
  // [TODO] ColorFilter is needed 
  // auto painter = [](auto superPaint, auto& context, auto offset, auto oldLayer) {
  //       return context.pushColorFilter(offset, ColorFilter.mode(Color.fromRGBO(0, 0, 0, 1.0), BlendMode.clear), superPaint, std::static_pointer_cast<ColorFilterLayer>(oldLayer));
  //   };

  //   _testPaintingContextLayerReuse<ColorFilterLayer>(painter);
}

// PaintingContext.pushTransform reuses the layer
TEST(ObjectTest, pushTransformTest) {
  auto painter = [](auto superPaint, auto& context, auto offset, auto oldLayer) {
        return context.pushTransform(true, offset, Matrix4::identity(), superPaint, std::static_pointer_cast<TransformLayer>(oldLayer));
    };

    _testPaintingContextLayerReuse<TransformLayer>(painter);
}

// PaintingContext.pushOpacity reuses the layer
TEST(ObjectTest, pushOpacityTest) {
  auto painter = [](auto superPaint, auto& context, auto offset, auto oldLayer) {
        return context.pushOpacity(offset, 100, superPaint, std::static_pointer_cast<OpacityLayer>(oldLayer));
    };

    _testPaintingContextLayerReuse<OpacityLayer>(painter);
}

// onSemanticsUpdate during sendSemanticsUpdate
TEST(ObjectTest, onSemanticsUpdateTest) {
    int onSemanticsUpdateCallCount = 0;
    // [TODO] SemanticsUpdate and  sendSemanticsUpdate
    // auto owner = std::make_shared<SemanticsOwner>([&](const SemanticsUpdate& update) {
    //   onSemanticsUpdateCallCount++;
    // });
    // auto node = SemanticsNode::root(owner);
    // node->setRect(Rect::largest);
    // EXPECT_EQ(onSemanticsUpdateCallCount, 0);
    // owner->sendSemanticsUpdate();
    // EXPECT_EQ(onSemanticsUpdateCallCount, 1);
}

// detached RenderObject does not do semantics
TEST(ObjectTest, DetachedRenderObjectTest) {
    auto renderObject = std::make_shared<TestRenderObject>();
    // TestRenderObject test;
    EXPECT_TRUE(!renderObject->attached());
    EXPECT_TRUE(renderObject->describeSemanticsConfigurationCallCount == 0);
    renderObject->markNeedsSemanticsUpdate();
    EXPECT_TRUE(renderObject->describeSemanticsConfigurationCallCount == 0);
}

// RenderObject.dispose sets debugDisposed to true
TEST(ObjectTest, DisposeSetsDebugDisposedToTrue) {
    auto renderObject = std::make_shared<TestRenderObject>();
    if (renderObject->getDebugDisposed().has_value()) {
        bool value = renderObject->getDebugDisposed().value(); // 获取值
        EXPECT_FALSE(value);
    }
    renderObject->dispose();
    if (renderObject->getDebugDisposed().has_value()) {
        bool value = renderObject->getDebugDisposed().value(); // 获取值
        EXPECT_TRUE(value);
        EXPECT_NE(renderObject->toStringShort().find("DISPOSED"), std::string::npos);
    }
}

// RenderObject.dispose nulls the layer on non-repaint boundaries
TEST(ObjectTest, nonRepaintBoundaryTest) {
    // auto renderObject = std::make_shared<TestRenderObject>();
    TestRenderObject renderObject = TestRenderObject(true);
    renderObject.setRepaintBoundary(true);
    PaintingContext::repaintCompositedChild(renderObject, true);
    renderObject.setRepaintBoundary(false);
    renderObject.dispose();
    EXPECT_EQ(renderObject.getDebugLayer(), nullptr);
}

// RenderObject.getTransformTo asserts is argument is not descendant
TEST(ObjectTest, GetTransformToTest) {
    std::shared_ptr<PipelineOwner> owner = std::make_shared<PipelineOwner>();
    TestRenderObject renderObject1 = TestRenderObject(true);
    renderObject1.attach(owner.get());
    TestRenderObject renderObject2 = TestRenderObject(true);
    renderObject2.attach(owner.get());
    // cannot use 'try' with exceptions disabled
    // EXPECT_THROW(renderObject1->getTransformTo(renderObject2), std::logic_error);
}

} // namespace keels