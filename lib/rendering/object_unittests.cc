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
  bool isRepaintBoundary() override {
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
  void describeSemanticsConfiguration(SemanticsConfiguration& config) override { 
        // 调用基类的 describeSemanticsConfiguration 方法 
        RenderObject::describeSemanticsConfiguration(config); 
        config.isSemanticBoundary  = true; 
        describeSemanticsConfigurationCallCount++; 
    } 

    bool allowPaintBounds; 
    int describeSemanticsConfigurationCallCount = 0; 
}; 

// class ObjectTest : public ::testing::Test {
// protected:
//     void SetUp() override {
//         // object = std::make_unique<TestRenderObject>();
//     }

//     void TearDown() override {
//         // object = nullptr;
//     }

//     // std::unique_ptr<TestRenderObject> object;
// };

// TEST_F(ObjectTest, FirstTest) {
//     auto object = std::make_shared<TestRenderObject>();
//     EXPECT_TRUE(true);
// }

TEST(ObjectTest, FirstTest) {
    auto object = std::make_shared<TestRenderObject>();
    // TestRenderObject test;
    EXPECT_TRUE(object->describeSemanticsConfigurationCallCount == 0);
}
} // namespace keels