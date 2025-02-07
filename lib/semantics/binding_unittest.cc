#include <gtest/gtest.h>
#include "binding.h"

namespace keels {

TEST(SemanticsBindingTest, SingletonInstance) {
    SemanticsBinding& instance1 = SemanticsBinding::instance();
    SemanticsBinding& instance2 = SemanticsBinding::instance();

    ASSERT_EQ(&instance1, &instance2);
}

TEST(SemanticsBindingTest, InitInstances) {
    SemanticsBinding& binding = SemanticsBinding::instance();
    binding.initInstances();

    ASSERT_FALSE(binding.semanticsEnabled());
}

TEST(SemanticsBindingTest, SetSemanticsEnabled) {
    SemanticsBinding& binding = SemanticsBinding::instance();

    bool listenerCalled = false;
    binding.addSemanticsEnabledListener([&]() { listenerCalled = true; });

    binding.setSemanticsEnabled(true);
    ASSERT_TRUE(listenerCalled);
    ASSERT_TRUE(binding.semanticsEnabled());

    listenerCalled = false;

    binding.setSemanticsEnabled(false);
    ASSERT_TRUE(listenerCalled);
    ASSERT_FALSE(binding.semanticsEnabled());
}

TEST(SemanticsBindingTest, HandleSemanticsActionEvent) {
    SemanticsBinding& binding = SemanticsBinding::instance();
    SemanticsActionEvent event;

    binding.handleSemanticsActionEvent(event);
}

TEST(SemanticsBindingTest, AccessibilityFeatures) {
    SemanticsBinding& binding = SemanticsBinding::instance();

    const AccessibilityFeatures& features = binding.getAccessibilityFeatures();

    ASSERT_NE(&features, nullptr);
}

}  // namespace keels
