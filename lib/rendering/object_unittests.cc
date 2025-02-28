#include <gtest/gtest.h>
#include <sstream>
#include <optional>
#include "object.h"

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
        config->setIsSemanticBoundary(true); 
        describeSemanticsConfigurationCallCount++; 
    } 

    bool allowPaintBounds; 
    int describeSemanticsConfigurationCallCount = 0; 
}; 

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

} // namespace keels