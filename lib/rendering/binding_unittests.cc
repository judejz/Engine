#include "binding.h"
#include <gtest/gtest.h>
namespace keels {
// [TODO]: binding instance
// TEST(RendererBindingTest, SingletonInstance) {
//     RendererBinding& bindingInst1 = RendererBinding::getInstance();
//     RendererBinding& bindingInst2 = RendererBinding::getInstance();
//     ASSERT_EQ(&bindingInst1, &bindingInst2);
// }
TEST(RendererBindingTest, RenderingFlutterBinding_SingletonInstance) {
    RendererBinding* bindingInst1 = RenderingFlutterBinding::ensureInitialized();
    RendererBinding* bindingInst2 = RenderingFlutterBinding::ensureInitialized();
    ASSERT_EQ(bindingInst1, bindingInst2);
}
} // namespace keels

