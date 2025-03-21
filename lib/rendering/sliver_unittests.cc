#include <gtest/gtest.h>
#include <sstream>
#include <optional>
#include "sliver.h"
#include "viewport.h"
#include "rendering_tester.h"

namespace keels {


// class Base {
// public:
//     virtual void func() { }
//     virtual void call() { func(); }  // 非虚函数调用虚函数
// };

// class SubBase : public Base {
// public:
//     void func() override { std::cout << "SubBase" << std::endl; }
// };

// class Sub1Base : public Base {
// public:
//     void func() override { std::cout << "Sub1Base" << std::endl; }
// };


// template <typename SuperClass, typename ChildType, typename ParentDataType>
// class ContainerBaseMixin : public SuperClass {
//     static_assert(std::is_base_of_v<Base, ChildType>,
//         "ChildType must be derived from Base");
// public:
//     /// The number of children.
//     int64_t getChildCount() const { return _childCount; }

// private:
//     int64_t _childCount = 0;
// };

// template<typename T>
// class Derived : public ContainerBaseMixin<SubBase, Sub1Base, T> {
// public:
//     T member;
//     void func() override { std::cout << "Derived" << std::endl; }
// };

// class SubDerived : public Derived<int> {
// public:
//     void func() override { std::cout << "SubDerived" << std::endl; }
// };


TEST(RenderViewportBasicTest, DOWN)
{
    TestRenderingFlutterBinding::ensureInitialized();
    std::shared_ptr<RenderBox> a = std::make_shared<RenderSizedBox>(Size{100.0, 400.0});
    std::shared_ptr<RenderBox> b = std::make_shared<RenderSizedBox>(Size{100.0, 400.0});
    std::shared_ptr<RenderBox> c = std::make_shared<RenderSizedBox>(Size{100.0, 400.0});
    std::shared_ptr<RenderBox> d = std::make_shared<RenderSizedBox>(Size{100.0, 400.0});
    std::shared_ptr<RenderBox> e = std::make_shared<RenderSizedBox>(Size{100.0, 400.0});

    std::vector<std::shared_ptr<RenderSliver>> children = {
        std::make_shared<RenderSliverToBoxAdapter>(a), std::make_shared<RenderSliverToBoxAdapter>(b),
        std::make_shared<RenderSliverToBoxAdapter>(c), std::make_shared<RenderSliverToBoxAdapter>(d),
        std::make_shared<RenderSliverToBoxAdapter>(e),
    };

    std::shared_ptr<RenderViewport> root = std::make_shared<RenderViewport>(
        AxisDirection::RIGHT, std::make_shared<_FixedViewportOffset>(_FixedViewportOffset::zero()), AxisDirection::DOWN,
        0.0, children);

    static_assert(std::is_base_of_v<RenderObject, RenderViewport>, "Not a subclass");

    auto& instance = TestRenderingFlutterBinding::getInstance();
    instance.getRenderView()->setConfiguration(std::make_shared<ViewConfiguration>(
        std::make_shared<const BoxConstraints>(1280.0, 1280.0, 720.0, 720.0),
        std::make_shared<const BoxConstraints>(1280.0, 1280.0, 720.0, 720.0)));

    // [TODO]
    // layout(root);

    // [TODO]
    // EXPECT_EQ(root->getSize().width(), 1280.0);
    // EXPECT_EQ(root->getSize().height(), 720.0);

    // EXPECT_EQ(a->localToGlobal(Offset::zero), Offset::zero);
    // EXPECT_EQ(b->localToGlobal(Offset::zero), Offset(0.0, 400.0));
}

} // namespace keels