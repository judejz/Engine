#include <gtest/gtest.h>
#include "binding.h"

namespace keels {

TEST(SemanticsBindingTest, SingletonInstance) {
    SemanticsBinding& instance1 = SemanticsBinding::getInstance();
    SemanticsBinding& instance2 = SemanticsBinding::getInstance();

    ASSERT_EQ(&instance1, &instance2);
}

TEST(SemanticsBindingTest, InitInstances) {
    SemanticsBinding& binding = SemanticsBinding::getInstance();
    binding.initInstances();

    ASSERT_FALSE(binding.semanticsEnabled());
}

TEST(SemanticsBindingTest, SetSemanticsEnabled) {
    SemanticsBinding& binding = SemanticsBinding::getInstance();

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

TEST(SemanticsBindingTest, AccessibilityFeatures) {
    SemanticsBinding& binding = SemanticsBinding::getInstance();

    const AccessibilityFeatures& features = binding.getAccessibilityFeatures();

    ASSERT_NE(&features, nullptr);
}

}  // namespace keels
