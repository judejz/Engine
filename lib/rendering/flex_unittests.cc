#include <gtest/gtest.h>
#include <memory>
#include <vector>
#include <cstdint>
#include <cmath>

#include "flutter/lib/painting/box_decoration.h"
#include "flutter/lib/rendering/flex.h"
#include "flutter/lib/rendering/proxy_box.h"
#include "flutter/lib/rendering/rendering_tester.h"

using namespace keels;

TEST(FlexTest, OverconstrainedFlex) {
    auto decoration = std::make_shared<BoxDecoration>();
    auto box = std::make_shared<RenderDecoratedBox>(
        decoration,
        nullptr,
        DecorationPosition::background,
        ImageConfiguration::empty
    );
    std::vector<std::shared_ptr<RenderBox>> children = {box};
    auto flex = std::make_shared<RenderFlex>(
        children,
        Axis::HORIZONTAL,
        MainAxisSize::MAX,
        MainAxisAlignment::START,
        CrossAxisAlignment::CENTER,
        TextDirection::LTR,
        VerticalDirection::DOWN,
        std::optional<TextBaseline>(),
        Clip::NONE
    );

    auto constraints = std::make_shared<BoxConstraints>(200.0, 200.0, 200.0, 200.0);
    // [TODO] support layout
    // flex->layout(constraints, true);
    // EXPECT_DOUBLE_EQ(flex->getSize().width(), 200.0) << "flex width";
    // EXPECT_DOUBLE_EQ(flex->getSize().height(), 200.0) << "flex height";
}

TEST(FlexTest, InconsequentialOverflowIsIgnored) {
    // These values are meant to simulate slight rounding errors in addition
    // or subtraction in the layout code for Flex.
    const double slightlyLarger = 438.8571428571429;
    const double slightlySmaller = 438.85714285714283;

    auto box1 = std::make_shared<RenderConstrainedBox>(
        nullptr,
        BoxConstraints::tightFor(slightlyLarger, 100.0)
    );

    auto flex = std::make_shared<RenderFlex>(
        std::vector<std::shared_ptr<RenderBox>>{},
        Axis::HORIZONTAL,
        MainAxisSize::MIN,
        MainAxisAlignment::START,
        CrossAxisAlignment::CENTER,
        TextDirection::LTR,
        VerticalDirection::DOWN,
        std::nullopt,
        Clip::NONE
    );
    // [TODO] error
    //flex->add(box1);

    // [TODO] support class RenderConstrainedOverflowBox
    // auto parent = std::make_shared<RenderConstrainedOverflowBox>(
    //     BoxConstraints(0.0, slightlySmaller, 0.0, 400.0),
    //     flex
    // );

    // [TODO] support layout
    // parent->layout(BoxConstraints::Loose(Size(800, 600)));
    // EXPECT_NEAR(flex->getSize().width(), slightlySmaller, 1e-10);
    // EXPECT_DOUBLE_EQ(flex->getSize().height(), 100.0);
}

TEST(FlexTest, ClipBehaviorIsRespected) {
    const BoxConstraints viewport(0.0, 100.0, 0.0, 100.0);
    // [TODO] support class TestClipPaintingContext
    // TestClipPaintingContext context;
    bool hadErrors = false;

    const std::vector<std::optional<Clip>> clips = {
        std::nullopt,
        Clip::NONE,
        Clip::HARD_EDGE,
        Clip::ANTI_ALIAS,
        Clip::ANTI_ALIAS_WITH_SAVE_LAYER
    };

    for (const auto& clip : clips) {
        auto flex = std::make_shared<RenderFlex>(
            // [TODO] error in using box200x200()
            // std::vector<std::shared_ptr<RenderBox>>{box200x200()},
            std::vector<std::shared_ptr<RenderBox>>{},
            Axis::VERTICAL,
            MainAxisSize::MAX,
            MainAxisAlignment::START,
            CrossAxisAlignment::CENTER,
            TextDirection::LTR,
            VerticalDirection::DOWN,
            std::nullopt,
            clip.value_or(Clip::NONE)
        );

        // [TODO] support layout
        // try {
        //     flex->layout(viewport);
        // } catch (...) {
        //     hadErrors = true;
        // }

        // context.paintChild(flex, Offset::zero());

        // EXPECT_EQ(context.lastClipBehavior(), clip.value_or(Clip::None));
        // EXPECT_TRUE(hadErrors) << "Missing overflow error for clip: " << static_cast<int>(clip.value_or(Clip::None));
        
        // hadErrors = false;
    }
}

TEST(FlexTest, VerticalOverflow) {
    auto flexible = std::make_shared<RenderConstrainedBox>(
        nullptr,
        BoxConstraints::expand(std::nullopt, std::nullopt)
    );
    auto box1 = std::make_shared<RenderConstrainedBox>(
        nullptr,
        BoxConstraints::expand(std::nullopt, 200.0)
    );
    std::vector<std::shared_ptr<RenderBox>> children = {box1,flexible};
    auto flex = std::make_shared<RenderFlex>(
        children,
        Axis::VERTICAL,
        MainAxisSize::MAX,
        MainAxisAlignment::START,
        CrossAxisAlignment::CENTER,
        TextDirection::LTR,
        VerticalDirection::DOWN,
        std::optional<TextBaseline>(),
        Clip::NONE
    );

    auto flex_parent_data = std::static_pointer_cast<FlexParentData>(flexible->parentData);
    flex_parent_data->flex = 1;

    auto constraints = std::make_shared<BoxConstraints>(0.0, 0.0, 100.0, 100.0);
    // [TODO] support layout
    // flex->layout(constraints, true);
    
    // EXPECT_DOUBLE_EQ(flexible->getSize().height(), 0.0);
    // EXPECT_DOUBLE_EQ(flex->getMinIntrinsicHeight(100.0), 200.0);
    // EXPECT_DOUBLE_EQ(flex->getMaxIntrinsicHeight(100.0), 200.0);
    // EXPECT_DOUBLE_EQ(flex->getMinIntrinsicWidth(100.0), 0.0);
    // EXPECT_DOUBLE_EQ(flex->getMaxIntrinsicWidth(100.0), 0.0);
}

TEST(FlexTest, HorizontalOverflow) {
    auto flexible = std::make_shared<RenderConstrainedBox>(
        nullptr,
        BoxConstraints::expand(std::nullopt, std::nullopt)
    );
    auto box1 = std::make_shared<RenderConstrainedBox>(
        nullptr,
        BoxConstraints::expand(200.0, std::nullopt)
    );
    std::vector<std::shared_ptr<RenderBox>> children = {box1,flexible};
    auto flex = std::make_shared<RenderFlex>(
        children,
        Axis::VERTICAL,
        MainAxisSize::MAX,
        MainAxisAlignment::START,
        CrossAxisAlignment::CENTER,
        TextDirection::LTR,
        VerticalDirection::DOWN,
        std::optional<TextBaseline>(),
        Clip::NONE
    );

    auto flex_parent_data = std::static_pointer_cast<FlexParentData>(flexible->parentData);
    flex_parent_data->flex = 1;

    auto constraints = std::make_shared<BoxConstraints>(0.0, 0.0, 100.0, 100.0);
    // [TODO] support layout
    // flex->layout(constraints, true);
    
    // EXPECT_DOUBLE_EQ(flexible->getSize().height(), 0.0);
    // EXPECT_DOUBLE_EQ(flex->getMinIntrinsicHeight(100.0), 0.0);
    // EXPECT_DOUBLE_EQ(flex->getMaxIntrinsicHeight(100.0), 0.0);
    // EXPECT_DOUBLE_EQ(flex->getMinIntrinsicWidth(100.0), 200.0);
    // EXPECT_DOUBLE_EQ(flex->getMaxIntrinsicWidth(100.0), 200.0);
}

TEST(FlexTest, VerticalFlippedConstraints) {
    // auto flex = std::make_shared<RenderFlex>(
    //     std::vector<std::shared_ptr<RenderBox>>{
    //         // [TODO] support class RenderAspectRatio
    //         std::make_shared<RenderAspectRatio>(1.0f)
    //     },
    //     Axis::VERTICAL,
    //     MainAxisSize::MAX,
    //     MainAxisAlignment::START,
    //     CrossAxisAlignment::CENTER,
    //     TextDirection::UNSET,
    //     VerticalDirection::DOWN,
    //     std::optional<TextBaseline>(),
    //     Clip::NONE
    // );
    
    // BoxConstraints viewport(0.0f, 1000.0f, 0.0f, 200.0f);
    // Layout(flex.get(), viewport);
    
    // EXPECT_FLOAT_EQ(flex->GetMaxIntrinsicWidth(200.0f), 0.0f);
}

TEST(FlexTest, Defaults) {
    auto flex = std::make_shared<RenderFlex>();

    EXPECT_EQ(flex->crossAxisAlignment(), CrossAxisAlignment::CENTER);
    EXPECT_EQ(flex->direction(), Axis::HORIZONTAL);
    EXPECT_EQ(flex->mainAxisSize(), MainAxisSize::MAX);
    EXPECT_EQ(flex->mainAxisAlignment(), MainAxisAlignment::START);
    EXPECT_EQ(flex->textDirection(), TextDirection::UNSET);
    EXPECT_EQ(flex->verticalDirection(), VerticalDirection::DOWN);

    // [TODO] support toStringDeep
    // std::string expected = 
    //     "RenderFlex#00000 NEEDS-LAYOUT NEEDS-PAINT DETACHED\n"
    //     "   parentData: MISSING\n"
    //     "   constraints: MISSING\n"
    //     "   size: MISSING\n"
    //     "   direction: horizontal\n"
    //     "   mainAxisAlignment: start\n"
    //     "   mainAxisSize: max\n"
    //     "   crossAxisAlignment: center\n"
    //     "   verticalDirection: down\n";
    
    // EXPECT_EQ(flex->toStringDeep(DiagnosticLevel::INFO), expected);
}
