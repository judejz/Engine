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
    flex->layout(constraints, true);
    EXPECT_DOUBLE_EQ(flex->getSize().width(), 200.0) << "flex width";
    EXPECT_DOUBLE_EQ(flex->getSize().height(), 200.0) << "flex height";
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
    flex->add(box1);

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

    auto constraints = std::make_shared<BoxConstraints>(0.0, 100.0, 0.0, 100.0);
    flex->layout(constraints, true);
    
    EXPECT_DOUBLE_EQ(flexible->getSize().height(), 0.0);
    EXPECT_DOUBLE_EQ(flex->getMinIntrinsicHeight(100.0), 200.0);
    EXPECT_DOUBLE_EQ(flex->getMaxIntrinsicHeight(100.0), 200.0);
    EXPECT_DOUBLE_EQ(flex->getMinIntrinsicWidth(100.0), 0.0);
    EXPECT_DOUBLE_EQ(flex->getMaxIntrinsicWidth(100.0), 0.0);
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

    auto constraints = std::make_shared<BoxConstraints>(0.0, 100.0, 0.0, 100.0);
    flex->layout(constraints, true);
    
    EXPECT_DOUBLE_EQ(flexible->getSize().height(), 0.0);
    EXPECT_DOUBLE_EQ(flex->getMinIntrinsicHeight(100.0), 0.0);
    EXPECT_DOUBLE_EQ(flex->getMaxIntrinsicHeight(100.0), 0.0);
    EXPECT_DOUBLE_EQ(flex->getMinIntrinsicWidth(100.0), 200.0);
    EXPECT_DOUBLE_EQ(flex->getMaxIntrinsicWidth(100.0), 200.0);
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

TEST(FlexTest, ParentData) {
    auto box1 = std::make_shared<RenderDecoratedBox>(
        std::make_shared<BoxDecoration>(),
        nullptr,
        DecorationPosition::background,
        ImageConfiguration::empty
    );
    auto box2 = std::make_shared<RenderDecoratedBox>(
        std::make_shared<BoxDecoration>(),
        nullptr,
        DecorationPosition::background,
        ImageConfiguration::empty
    );
    
    std::vector<std::shared_ptr<RenderBox>> children = {box1, box2};
    auto flex = std::make_shared<RenderFlex>(
        children,
        Axis::HORIZONTAL,
        MainAxisSize::MAX,
        MainAxisAlignment::START,
        CrossAxisAlignment::CENTER,
        TextDirection::LTR,
        VerticalDirection::DOWN,
        std::nullopt,
        Clip::NONE
    );

    auto constraints = std::make_shared<BoxConstraints>(0.0, 100.0, 0.0, 100.0);
    flex->layout(constraints, true);
    
    EXPECT_DOUBLE_EQ(box1->getSize().width(), 0.0);
    EXPECT_DOUBLE_EQ(box1->getSize().height(), 0.0);
    EXPECT_DOUBLE_EQ(box2->getSize().width(), 0.0);
    EXPECT_DOUBLE_EQ(box2->getSize().height(), 0.0);

    auto parent_data = std::static_pointer_cast<FlexParentData>(box2->parentData);
    parent_data->flex = 1;
    flex->markNeedsLayout();
    // [TODO] change to pumpFrame() if possible
    flex->layout(constraints, true);
    
    EXPECT_DOUBLE_EQ(box1->getSize().width(), 0.0);
    EXPECT_DOUBLE_EQ(box1->getSize().height(), 0.0);
    EXPECT_DOUBLE_EQ(box2->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().height(), 0.0);
}

TEST(FlexTest, Stretch) {
    auto box1 = std::make_shared<RenderDecoratedBox>(
        std::make_shared<BoxDecoration>(),
        nullptr,
        DecorationPosition::background,
        ImageConfiguration::empty
    );
    auto box2 = std::make_shared<RenderDecoratedBox>(
        std::make_shared<BoxDecoration>(),
        nullptr,
        DecorationPosition::background,
        ImageConfiguration::empty
    );

    auto flex = std::make_shared<RenderFlex>(
        std::vector<std::shared_ptr<RenderBox>>{},
        Axis::HORIZONTAL,
        MainAxisSize::MAX,
        MainAxisAlignment::START,
        CrossAxisAlignment::CENTER,
        TextDirection::LTR,
        VerticalDirection::DOWN,
        std::nullopt,
        Clip::NONE
    );

    flex->setupParentData(*box2);
    auto parent_data = std::static_pointer_cast<FlexParentData>(box2->parentData);
    parent_data->flex = 2;
    std::vector<std::shared_ptr<RenderBox>> children = {box1, box2};
    flex->addAll(children);

    auto constraints = std::make_shared<BoxConstraints>(0.0, 100.0, 0.0, 100.0);
    flex->layout(constraints, true);
    EXPECT_DOUBLE_EQ(box1->getSize().width(), 0.0);
    EXPECT_DOUBLE_EQ(box1->getSize().height(), 0.0);
    EXPECT_DOUBLE_EQ(box2->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().height(), 0.0);

    flex->setCrossAxisAlignment(CrossAxisAlignment::STRETCH);
    flex->markNeedsLayout();
    // [TODO] change to pumpFrame() if possible
    flex->layout(constraints, true);
    EXPECT_DOUBLE_EQ(box1->getSize().width(), 0.0);
    EXPECT_DOUBLE_EQ(box1->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().height(), 100.0);
    
    flex->setDirection(Axis::VERTICAL);
    flex->markNeedsLayout();
    // [TODO] change to pumpFrame() if possible
    flex->layout(constraints, true);
    EXPECT_DOUBLE_EQ(box1->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box1->getSize().height(), 0.0);
    EXPECT_DOUBLE_EQ(box2->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().height(), 100.0);
}

TEST(FlexTest, SpaceEvenly) {
    auto square = BoxConstraints::tightFor(100.0, 100.0);
    auto box1 = std::make_shared<RenderConstrainedBox>(nullptr, square);
    auto box2 = std::make_shared<RenderConstrainedBox>(nullptr, square);
    auto box3 = std::make_shared<RenderConstrainedBox>(nullptr, square);

    auto flex = std::make_shared<RenderFlex>(
        std::vector<std::shared_ptr<RenderBox>>{},
        Axis::HORIZONTAL,
        MainAxisSize::MAX,
        MainAxisAlignment::SPACEEVENLY,
        CrossAxisAlignment::CENTER,
        TextDirection::LTR,
        VerticalDirection::DOWN,
        std::nullopt,
        Clip::NONE
    );

    std::vector<std::shared_ptr<RenderBox>> children = {box1, box2, box3};
    flex->addAll(children);

    auto constraints = std::make_shared<BoxConstraints>(0.0, 500.0, 0.0, 400.0);
    flex->layout(constraints, true);

    auto getOffset = [](const std::shared_ptr<RenderBox>& box) {
        auto parentData = std::static_pointer_cast<FlexParentData>(box->parentData);
        return parentData->offset;
    };

    // Horizontal layout checks
    EXPECT_DOUBLE_EQ(getOffset(box1).dx(), 50.0);
    EXPECT_DOUBLE_EQ(box1->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dx(), 200.0);
    EXPECT_DOUBLE_EQ(box2->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dx(), 350.0);
    EXPECT_DOUBLE_EQ(box3->getSize().width(), 100.0);

    // Vertical layout checks
    flex->setDirection(Axis::VERTICAL);
    flex->layout(constraints, true);
    
    EXPECT_DOUBLE_EQ(getOffset(box1).dy(), 25.0);
    EXPECT_DOUBLE_EQ(box1->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dy(), 150.0);
    EXPECT_DOUBLE_EQ(box2->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dy(), 275.0);
    EXPECT_DOUBLE_EQ(box3->getSize().height(), 100.0);
}

TEST(FlexTest, FitLoose) {
    auto square = BoxConstraints::tightFor(100.0, 100.0);
    auto box1 = std::make_shared<RenderConstrainedBox>(nullptr, square);
    auto box2 = std::make_shared<RenderConstrainedBox>(nullptr, square);
    auto box3 = std::make_shared<RenderConstrainedBox>(nullptr, square);

    auto flex = std::make_shared<RenderFlex>(
        std::vector<std::shared_ptr<RenderBox>>{},
        Axis::HORIZONTAL,
        MainAxisSize::MAX,
        MainAxisAlignment::SPACEBETWEEN,
        CrossAxisAlignment::CENTER,
        TextDirection::LTR,
        VerticalDirection::DOWN,
        std::nullopt,
        Clip::NONE
    );

    std::vector<std::shared_ptr<RenderBox>> children = {box1, box2, box3};
    flex->addAll(children);

    auto constraints = std::make_shared<BoxConstraints>(0.0, 500.0, 0.0, 400.0);
    flex->layout(constraints, true);

    auto getOffset = [](const std::shared_ptr<RenderBox>& box) {
        auto parentData = std::static_pointer_cast<FlexParentData>(box->parentData);
        return parentData->offset;
    };

    // Initial layout checks
    EXPECT_DOUBLE_EQ(getOffset(box1).dx(), 0.0);
    EXPECT_DOUBLE_EQ(box1->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dx(), 200.0);
    EXPECT_DOUBLE_EQ(box2->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dx(), 400.0);
    EXPECT_DOUBLE_EQ(box3->getSize().width(), 100.0);

    // Set loose fit
    auto parentData1 = std::static_pointer_cast<FlexParentData>(box1->parentData);
    parentData1->flex = 1;
    parentData1->fit = FlexFit::LOOSE;
    flex->markNeedsLayout();
    flex->layout(constraints, true);

    // After loose fit
    EXPECT_DOUBLE_EQ(getOffset(box1).dx(), 0.0);
    EXPECT_DOUBLE_EQ(box1->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dx(), 200.0);
    EXPECT_DOUBLE_EQ(box2->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dx(), 400.0);
    EXPECT_DOUBLE_EQ(box3->getSize().width(), 100.0);

    // Update box1 constraints
    box1->setAdditionalConstraints(BoxConstraints::tightFor(1000.0, 100.0));
    flex->markNeedsLayout();
    flex->layout(constraints, true);

    // Final check
    EXPECT_DOUBLE_EQ(getOffset(box1).dx(), 0.0);
    EXPECT_DOUBLE_EQ(box1->getSize().width(), 300.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dx(), 300.0);
    EXPECT_DOUBLE_EQ(box2->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dx(), 400.0);
    EXPECT_DOUBLE_EQ(box3->getSize().width(), 100.0);
}

TEST(FlexTest, FlexibleWithMainAxisSizeMin) {
    auto square = BoxConstraints::tightFor(100.0, 100.0);
    auto box1 = std::make_shared<RenderConstrainedBox>(nullptr, square);
    auto box2 = std::make_shared<RenderConstrainedBox>(nullptr, square);
    auto box3 = std::make_shared<RenderConstrainedBox>(nullptr, square);
    auto flex = std::make_shared<RenderFlex>(
        std::vector<std::shared_ptr<RenderBox>>{},
        Axis::HORIZONTAL,
        MainAxisSize::MIN,
        MainAxisAlignment::SPACEBETWEEN,
        CrossAxisAlignment::START,
        TextDirection::LTR,
        VerticalDirection::DOWN,
        std::nullopt,
        Clip::NONE
    );
    std::vector<std::shared_ptr<RenderBox>> children = {box1, box2, box3};
    flex->addAll(children);
    
    auto constraints = std::make_shared<BoxConstraints>(0.0, 500.0, 0.0, 400.0);
    flex->layout(constraints, true);
    
    auto getOffset = [](const std::shared_ptr<RenderBox>& box) {
        auto parentData = std::static_pointer_cast<FlexParentData>(box->parentData);
        return parentData->offset;
    };
    
    // Initial layout checks
    EXPECT_DOUBLE_EQ(getOffset(box1).dx(), 0.0);
    EXPECT_DOUBLE_EQ(box1->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dx(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dx(), 200.0);
    EXPECT_DOUBLE_EQ(box3->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(flex->getSize().width(), 300.0);

    // Set tight fit
    auto setFit = [](const std::shared_ptr<RenderBox>& box, FlexFit fit) {
        auto parentData = std::static_pointer_cast<FlexParentData>(box->parentData);
        parentData->flex = 1;
        parentData->fit = fit;
    };
    
    setFit(box1, FlexFit::TIGHT);
    flex->markNeedsLayout();
    flex->layout(constraints, true);
    
    EXPECT_DOUBLE_EQ(getOffset(box1).dx(), 0.0);
    EXPECT_DOUBLE_EQ(box1->getSize().width(), 300.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dx(), 300.0);
    EXPECT_DOUBLE_EQ(box2->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dx(), 400.0);
    EXPECT_DOUBLE_EQ(box3->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(flex->getSize().width(), 500.0);

    // Set loose fit
    setFit(box1, FlexFit::LOOSE);
    flex->markNeedsLayout();
    flex->layout(constraints, true);
    
    EXPECT_DOUBLE_EQ(getOffset(box1).dx(), 0.0);
    EXPECT_DOUBLE_EQ(box1->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dx(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dx(), 200.0);
    EXPECT_DOUBLE_EQ(box3->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(flex->getSize().width(), 300.0);
}

TEST(FlexTest, MainAxisSizeMinInsideUnconstrained) {
    auto square = BoxConstraints::tightFor(100.0, 100.0);
    auto box1 = std::make_shared<RenderConstrainedBox>(nullptr, square);
    auto box2 = std::make_shared<RenderConstrainedBox>(nullptr, square);
    auto box3 = std::make_shared<RenderConstrainedBox>(nullptr, square);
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
    // [TODO] support RenderConstrainedOverflowBox
    // auto parent = std::make_shared<RenderConstrainedOverflowBox>(
    //     BoxConstraints(0.0, INFINITY, 0.0, 400.0)
    // );
    
    flex->addAll({box1, box2, box3});
    auto parentData = std::static_pointer_cast<FlexParentData>(box2->parentData);
    parentData->flex = 1;
    
    // [TODO] support FlutterException
    // std::vector<std::shared_ptr<FlutterException>> exceptions;
    // TestRenderingFlutterBinding::getInstance().reset();

    // parent->layout(nullptr, [&]() {
    //     exceptions = TestRenderingFlutterBinding::getInstance().takeAllFlutterExceptions();
    // });

    // EXPECT_FALSE(exceptions.empty()) << "Expected non-empty exceptions";
    // EXPECT_TRUE(exceptions.front()->isError()) << "First should be FlutterError";
}

TEST(FlexTest, MainAxisSizeMinInsideUnconstrainedWithFitLoose) {
    auto square = BoxConstraints::tightFor(100.0, 100.0);
    auto box1 = std::make_shared<RenderConstrainedBox>(nullptr, square);
    auto box2 = std::make_shared<RenderConstrainedBox>(nullptr, square);
    auto box3 = std::make_shared<RenderConstrainedBox>(nullptr, square);
    auto flex = std::make_shared<RenderFlex>(
        std::vector<std::shared_ptr<RenderBox>>{},
        Axis::HORIZONTAL,
        MainAxisSize::MAX,
        MainAxisAlignment::START,
        CrossAxisAlignment::CENTER,
        TextDirection::LTR,
        VerticalDirection::DOWN,
        std::nullopt,
        Clip::NONE
    );
    // [TODO] support RenderConstrainedOverflowBox
    // auto parent = RenderConstrainedOverflowBox::create(
    //     flex,
    //     0.0, std::numeric_limits<double>::infinity(),
    //     0.0, 400.0
    // );
    
    flex->addAll({box1, box2, box3});
    auto parentData = std::static_pointer_cast<FlexParentData>(box2->parentData);
    parentData->flex = 1;
    parentData->fit = FlexFit::LOOSE;
    
    // [TODO] support FlutterException
    // std::vector<std::shared_ptr<FlutterException>> exceptions;
    // TestRenderingFlutterBinding::getInstance().reset();

    // parent->layout(nullptr, [&]() {
    //     exceptions = TestRenderingFlutterBinding::getInstance().takeAllFlutterExceptions();
    // });

    // EXPECT_FALSE(exceptions.empty()) << "Expected non-empty exceptions";
    // EXPECT_TRUE(exceptions.front()->isError()) << "First should be FlutterError";
}

TEST(FlexTest, MainAxisSizeMinInsideTightlyConstrained) {
    auto square = BoxConstraints::tightFor(100.0, 100.0);
    auto box1 = std::make_shared<RenderConstrainedBox>(nullptr, square);
    auto box2 = std::make_shared<RenderConstrainedBox>(nullptr, square);
    auto box3 = std::make_shared<RenderConstrainedBox>(nullptr, square);

    auto flex = std::make_shared<RenderFlex>(
        std::vector<std::shared_ptr<RenderBox>>{},
        Axis::HORIZONTAL,
        MainAxisSize::MIN,
        MainAxisAlignment::START,
        CrossAxisAlignment::CENTER,
        TextDirection::RTL,
        VerticalDirection::DOWN,
        std::nullopt,
        Clip::NONE
    );

    flex->addAll({box1, box2, box3});
    
    auto constraints = std::make_shared<BoxConstraints>(BoxConstraints::tight(Size(800.0, 600.0)));
    flex->layout(constraints, true);

    EXPECT_TRUE(std::static_pointer_cast<const BoxConstraints>(flex->constraints())->hasTightWidth());

    // [TODO] localToGlobal assertion failed, should check with getGlobalOffset
    // auto getGlobalOffset = [](auto box) {
    //     return box->localToGlobal(Offset(0,0)); 
    // };

    // EXPECT_DOUBLE_EQ(getGlobalOffset(box1).dx(), 700.0);
    // EXPECT_DOUBLE_EQ(getGlobalOffset(box2).dx(), 600.0);
    // EXPECT_DOUBLE_EQ(getGlobalOffset(box3).dx(), 500.0);

    // EXPECT_DOUBLE_EQ(getGlobalOffset(box1).dy(), 250.0);
    // EXPECT_DOUBLE_EQ(getGlobalOffset(box2).dy(), 250.0);
    // EXPECT_DOUBLE_EQ(getGlobalOffset(box3).dy(), 250.0);

    auto getOffset = [](const std::shared_ptr<RenderBox>& box) {
        auto parentData = std::static_pointer_cast<FlexParentData>(box->parentData);
        return parentData->offset;
    };

    EXPECT_DOUBLE_EQ(getOffset(box1).dx(), 700.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dx(), 600.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dx(), 500.0);

    EXPECT_DOUBLE_EQ(getOffset(box1).dy(), 250.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dy(), 250.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dy(), 250.0);

    EXPECT_DOUBLE_EQ(box1->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box1->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().height(), 100.0);
}

TEST(FlexTest, RTL) {
    auto square = BoxConstraints::tightFor(100.0, 100.0);
    auto box1 = std::make_shared<RenderConstrainedBox>(nullptr, square);
    auto box2 = std::make_shared<RenderConstrainedBox>(nullptr, square);
    auto box3 = std::make_shared<RenderConstrainedBox>(nullptr, square);

    auto flex = std::make_shared<RenderFlex>(
        std::vector<std::shared_ptr<RenderBox>>{box1, box2, box3},
        Axis::HORIZONTAL,
        MainAxisSize::MAX,
        MainAxisAlignment::START,
        CrossAxisAlignment::CENTER,
        TextDirection::LTR,
        VerticalDirection::DOWN,
        std::nullopt,
        Clip::NONE
    );

    auto constraints = std::make_shared<BoxConstraints>(BoxConstraints::tight(Size(800.0, 600.0)));
    flex->layout(constraints, true);

    // [TODO] localToGlobal assertion failed, should check with getGlobalOffset
    // auto getGlobalOffset = [](auto box) {
    //     return box->localToGlobal(Offset(0,0)); 
    // };

    auto getOffset = [](const std::shared_ptr<RenderBox>& box) {
        auto parentData = std::static_pointer_cast<FlexParentData>(box->parentData);
        return parentData->offset;
    };

    EXPECT_DOUBLE_EQ(getOffset(box1).dx(), 0.0);
    EXPECT_DOUBLE_EQ(getOffset(box1).dy(), 250.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dx(), 100.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dy(), 250.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dx(), 200.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dy(), 250.0);

    EXPECT_DOUBLE_EQ(box1->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box1->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().height(), 100.0);

    flex->setMainAxisAlignment(MainAxisAlignment::END);
    // [TODO] change to pumpFrame() if possible
    flex->layout(constraints, true);
    EXPECT_DOUBLE_EQ(getOffset(box1).dx(), 500.0);
    EXPECT_DOUBLE_EQ(getOffset(box1).dy(), 250.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dx(), 600.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dy(), 250.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dx(), 700.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dy(), 250.0);

    EXPECT_DOUBLE_EQ(box1->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box1->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().height(), 100.0);

    flex->setTextDirection(TextDirection::RTL);
    // [TODO] change to pumpFrame() if possible
    flex->layout(constraints, true);
    EXPECT_DOUBLE_EQ(getOffset(box1).dx(), 200.0);
    EXPECT_DOUBLE_EQ(getOffset(box1).dy(), 250.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dx(), 100.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dy(), 250.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dx(), 0.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dy(), 250.0);

    EXPECT_DOUBLE_EQ(box1->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box1->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().height(), 100.0);

    flex->setMainAxisAlignment(MainAxisAlignment::START);
    // [TODO] change to pumpFrame() if possible
    flex->layout(constraints, true);
    EXPECT_DOUBLE_EQ(getOffset(box1).dx(), 700.0);
    EXPECT_DOUBLE_EQ(getOffset(box1).dy(), 250.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dx(), 600.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dy(), 250.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dx(), 500.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dy(), 250.0);

    EXPECT_DOUBLE_EQ(box1->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box1->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().height(), 100.0);

    flex->setCrossAxisAlignment(CrossAxisAlignment::START);
    // [TODO] change to pumpFrame() if possible
    flex->layout(constraints, true);
    EXPECT_DOUBLE_EQ(getOffset(box1).dx(), 700.0);
    EXPECT_DOUBLE_EQ(getOffset(box1).dy(), 0.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dx(), 600.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dy(), 0.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dx(), 500.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dy(), 0.0);

    EXPECT_DOUBLE_EQ(box1->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box1->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().height(), 100.0);

    flex->setCrossAxisAlignment(CrossAxisAlignment::END);
    // [TODO] change to pumpFrame() if possible
    flex->layout(constraints, true);
    EXPECT_DOUBLE_EQ(getOffset(box1).dx(), 700.0);
    EXPECT_DOUBLE_EQ(getOffset(box1).dy(), 500.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dx(), 600.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dy(), 500.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dx(), 500.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dy(), 500.0);

    EXPECT_DOUBLE_EQ(box1->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box1->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().height(), 100.0);

    flex->setVerticalDirection(VerticalDirection::UP);
    // [TODO] change to pumpFrame() if possible
    flex->layout(constraints, true);
    EXPECT_DOUBLE_EQ(getOffset(box1).dx(), 700.0);
    EXPECT_DOUBLE_EQ(getOffset(box1).dy(), 0.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dx(), 600.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dy(), 0.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dx(), 500.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dy(), 0.0);

    EXPECT_DOUBLE_EQ(box1->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box1->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().height(), 100.0);

    flex->setCrossAxisAlignment(CrossAxisAlignment::START);
    // [TODO] change to pumpFrame() if possible
    flex->layout(constraints, true);
    EXPECT_DOUBLE_EQ(getOffset(box1).dx(), 700.0);
    EXPECT_DOUBLE_EQ(getOffset(box1).dy(), 500.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dx(), 600.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dy(), 500.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dx(), 500.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dy(), 500.0);

    EXPECT_DOUBLE_EQ(box1->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box1->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().height(), 100.0);

    flex->setDirection(Axis::VERTICAL);// and main=start, cross=start, up, rtl
    // [TODO] change to pumpFrame() if possible
    flex->layout(constraints, true);
    EXPECT_DOUBLE_EQ(getOffset(box1).dx(), 700.0);
    EXPECT_DOUBLE_EQ(getOffset(box1).dy(), 500.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dx(), 700.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dy(), 400.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dx(), 700.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dy(), 300.0);

    EXPECT_DOUBLE_EQ(box1->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box1->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().height(), 100.0);

    flex->setCrossAxisAlignment(CrossAxisAlignment::END);
    // [TODO] change to pumpFrame() if possible
    flex->layout(constraints, true);
    EXPECT_DOUBLE_EQ(getOffset(box1).dx(), 0.0);
    EXPECT_DOUBLE_EQ(getOffset(box1).dy(), 500.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dx(), 0.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dy(), 400.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dx(), 0.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dy(), 300.0);

    EXPECT_DOUBLE_EQ(box1->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box1->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().height(), 100.0);

    flex->setCrossAxisAlignment(CrossAxisAlignment::STRETCH);
    // [TODO] change to pumpFrame() if possible
    flex->layout(constraints, true);
    EXPECT_DOUBLE_EQ(getOffset(box1).dx(), 0.0);
    EXPECT_DOUBLE_EQ(getOffset(box1).dy(), 500.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dx(), 0.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dy(), 400.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dx(), 0.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dy(), 300.0);

    EXPECT_DOUBLE_EQ(box1->getSize().width(), 800.0);
    EXPECT_DOUBLE_EQ(box1->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().width(), 800.0);
    EXPECT_DOUBLE_EQ(box2->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().width(), 800.0);
    EXPECT_DOUBLE_EQ(box3->getSize().height(), 100.0);

    flex->setTextDirection(TextDirection::LTR);
    // [TODO] change to pumpFrame() if possible
    flex->layout(constraints, true);
    EXPECT_DOUBLE_EQ(getOffset(box1).dx(), 0.0);
    EXPECT_DOUBLE_EQ(getOffset(box1).dy(), 500.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dx(), 0.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dy(), 400.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dx(), 0.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dy(), 300.0);

    EXPECT_DOUBLE_EQ(box1->getSize().width(), 800.0);
    EXPECT_DOUBLE_EQ(box1->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().width(), 800.0);
    EXPECT_DOUBLE_EQ(box2->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().width(), 800.0);
    EXPECT_DOUBLE_EQ(box3->getSize().height(), 100.0);

    flex->setCrossAxisAlignment(CrossAxisAlignment::START);
    // [TODO] change to pumpFrame() if possible
    flex->layout(constraints, true);
    EXPECT_DOUBLE_EQ(getOffset(box1).dx(), 0.0);
    EXPECT_DOUBLE_EQ(getOffset(box1).dy(), 500.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dx(), 0.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dy(), 400.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dx(), 0.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dy(), 300.0);

    EXPECT_DOUBLE_EQ(box1->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box1->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().height(), 100.0);

    flex->setCrossAxisAlignment(CrossAxisAlignment::END);
    // [TODO] change to pumpFrame() if possible
    flex->layout(constraints, true);
    EXPECT_DOUBLE_EQ(getOffset(box1).dx(), 700.0);
    EXPECT_DOUBLE_EQ(getOffset(box1).dy(), 500.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dx(), 700.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dy(), 400.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dx(), 700.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dy(), 300.0);

    EXPECT_DOUBLE_EQ(box1->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box1->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().height(), 100.0);

    flex->setVerticalDirection(VerticalDirection::DOWN);
    // [TODO] change to pumpFrame() if possible
    flex->layout(constraints, true);
    EXPECT_DOUBLE_EQ(getOffset(box1).dx(), 700.0);
    EXPECT_DOUBLE_EQ(getOffset(box1).dy(), 0.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dx(), 700.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dy(), 100.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dx(), 700.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dy(), 200.0);

    EXPECT_DOUBLE_EQ(box1->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box1->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().height(), 100.0);

    flex->setMainAxisAlignment(MainAxisAlignment::END);
    // [TODO] change to pumpFrame() if possible
    flex->layout(constraints, true);
    EXPECT_DOUBLE_EQ(getOffset(box1).dx(), 700.0);
    EXPECT_DOUBLE_EQ(getOffset(box1).dy(), 300.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dx(), 700.0);
    EXPECT_DOUBLE_EQ(getOffset(box2).dy(), 400.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dx(), 700.0);
    EXPECT_DOUBLE_EQ(getOffset(box3).dy(), 500.0);

    EXPECT_DOUBLE_EQ(box1->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box1->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box2->getSize().height(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().width(), 100.0);
    EXPECT_DOUBLE_EQ(box3->getSize().height(), 100.0);
}

TEST(FlexTest, IntrinsicsThrowOnBaseline) {
    auto box = std::make_shared<RenderDecoratedBox>(
        std::make_shared<BoxDecoration>(),
        nullptr,
        DecorationPosition::background,
        ImageConfiguration::empty
    );
    auto flex = std::make_shared<RenderFlex>(
        std::vector<std::shared_ptr<RenderBox>>{box},
        Axis::HORIZONTAL,
        MainAxisSize::MAX,
        MainAxisAlignment::START,
        CrossAxisAlignment::BASELINE,
        TextDirection::LTR,
        VerticalDirection::DOWN,
        TextBaseline::ALPHABETIC,
        Clip::NONE
    );

    auto constraints = std::make_shared<BoxConstraints>(200.0, 200.0, 200.0, 200.0);
    flex->layout(constraints, true);

    // [TODO] support EXPECT_THROW
    // auto checkThrow = [&](auto func) {
    //     EXPECT_THROW({func();}, std::logic_error);
    // };
    
    // checkThrow([&]{ flex->getMaxIntrinsicHeight(100); });
    // checkThrow([&]{ flex->getMinIntrinsicHeight(100); });
    // checkThrow([&]{ flex->getMaxIntrinsicWidth(100); });
    // checkThrow([&]{ flex->getMinIntrinsicWidth(100); });
}

TEST(FlexTest, OverflowCheckWithoutValue) {
    auto flex = std::make_shared<RenderFlex>(
        std::vector<std::shared_ptr<RenderBox>>{},
        Axis::HORIZONTAL,
        MainAxisSize::MAX,
        MainAxisAlignment::START,
        CrossAxisAlignment::CENTER,
        TextDirection::UNSET,
        VerticalDirection::DOWN,
        std::nullopt,
        Clip::NONE
    );

    EXPECT_TRUE(flex->toStringShort().find("OVERFLOWING") == std::string::npos);

    // [TODO] support FlutterExceptionHandler
    // std::vector<std::string> exceptions;
    // auto oldHandler = FlutterExceptionHandler::Get();
    // FlutterExceptionHandler::Set([&](const auto& e) {
    //     exceptions.push_back(e.what());
    // });

    // layout(flex.get(), BoxConstraints(0,0,0,0), EnginePhase::PAINT);

    // FlutterExceptionHandler::Set(oldHandler);

    // ASSERT_EQ(exceptions.size(), 1);
    // EXPECT_TRUE(exceptions[0].find("Null check operator") == std::string::npos);
}