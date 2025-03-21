#include <gtest/gtest.h>
#include <sstream>
#include <optional>
#include "sliver.h"
#include "viewport.h"
#include "rendering_tester.h"

namespace keels {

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