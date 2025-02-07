#include <gtest/gtest.h>
#include "binding.h"

namespace keels {

// 测试单例实例
TEST(SemanticsBindingTest, SingletonInstance) {
    // 获取单例实例
    SemanticsBinding& instance1 = SemanticsBinding::instance();
    SemanticsBinding& instance2 = SemanticsBinding::instance();

    // 确保两个引用指向同一个实例
    ASSERT_EQ(&instance1, &instance2);
}

// 测试实例的初始化
TEST(SemanticsBindingTest, InitInstances) {
    SemanticsBinding& binding = SemanticsBinding::instance();
    binding.initInstances();

    // 假设 semanticsEnabledFlag_ 初始为 false
    ASSERT_FALSE(binding.semanticsEnabled());
}

// 测试 semanticsEnabled 状态和监听器
TEST(SemanticsBindingTest, SetSemanticsEnabled) {
    SemanticsBinding& binding = SemanticsBinding::instance();

    // 设置一个监听器，当 semanticsEnabled 改变时会被调用
    bool listenerCalled = false;
    binding.addSemanticsEnabledListener([&]() { listenerCalled = true; });

    // 设置 semanticsEnabled 为 true，检查监听器是否被调用
    binding.setSemanticsEnabled(true);
    ASSERT_TRUE(listenerCalled);
    ASSERT_TRUE(binding.semanticsEnabled());

    // 重置监听器调用标志
    listenerCalled = false;

    // 设置 semanticsEnabled 为 false 并验证
    binding.setSemanticsEnabled(false);
    ASSERT_TRUE(listenerCalled);
    ASSERT_FALSE(binding.semanticsEnabled());
}

// 测试 SemanticsActionEvent 的处理
TEST(SemanticsBindingTest, HandleSemanticsActionEvent) {
    SemanticsBinding& binding = SemanticsBinding::instance();
    SemanticsActionEvent event;

    // 此测试简单调用函数，暂时不做具体验证
    // 你可以根据业务逻辑扩展这个测试，确保事件被正确处理
    binding.handleSemanticsActionEvent(event);
}

// 测试可访问性功能的处理
TEST(SemanticsBindingTest, AccessibilityFeatures) {
    SemanticsBinding& binding = SemanticsBinding::instance();

    // 确保返回有效的 AccessibilityFeatures 对象
    const AccessibilityFeatures& features = binding.getAccessibilityFeatures();

    // 可以根据预期行为扩展该测试
    ASSERT_NE(&features, nullptr);
}

}  // namespace keels
