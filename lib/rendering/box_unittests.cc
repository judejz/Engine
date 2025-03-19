#include "box.h"
#include <gtest/gtest.h>
#include <cstdint>
#include <string>
#include <vector>
#include <memory>
#include <stdexcept>
#include <cmath>
#include "flutter/lib/rendering/proxy_box.h"
#include "flutter/lib/rendering/flex.h"
#include "flutter/lib/painting/gradient.h"
#include "flutter/lib/painting/box_decoration.h"
#include "flutter/lib/painting/matrix_utils.h"
#include "flutter/lib/rendering/rendering_tester.h"
#include "flutter/lib/gestures/hit_test.h"


using namespace keels;

class MissingPerformLayoutRenderBox : public RenderBox {
public:
    void triggerExceptionSettingSizeOutsideOfLayout() {
        // There is a discrepancy between the Linux and macOS platforms where macOS
        // has a same-named 'size' causing compilation failure.
        //  The current modification specifies the 'size' in the Keel namespace.
        setSize(keels::Size(200, 200));
    }

    // performLayout is left unimplemented to test the error reported if it is missing.
};

class FakeMissingSizeRenderBox : public RenderBox {
public:
    void performLayout() override {
        auto curConstraint = std::static_pointer_cast<const BoxConstraints>(constraints());
        setSize(curConstraint->biggest());
    }

    bool hasSize() {
        return !fakeMissingSize && RenderBox::hasSize();
    }

private:
    bool fakeMissingSize = false;
};

class MissingSetSizeRenderBox : public RenderBox {
public:
    void performLayout() override {
        // Intentionally left empty to test error handling
    }
};

class BadBaselineRenderBox : public RenderBox {
public:
    void performLayout() override {
        auto curConstraint = std::static_pointer_cast<const BoxConstraints>(constraints());
        setSize(curConstraint->biggest());
    }

    std::optional<double> computeDistanceToActualBaseline(TextBaseline baseline) {
        // [TODO] throw exception
        return std::nullopt;
    }
};

class MyHitTestResult : public HitTestResult {
public:
    void publicPushTransform(const Matrix4& transform) {
        pushTransform(transform);
    }
};

BoxConstraints unconstrainedTransform(const BoxConstraints& constraints) {
    return BoxConstraints(); // return unconstraint BoxConstraints
}

bool areEqual(const BaselineOffset& a, const BaselineOffset& b) {
    // both are noBaseline
    if (!a.offset_.has_value() && !b.offset_.has_value()) return true;

    // one is noBaseline，the other not
    if (!a.offset_.has_value() || !b.offset_.has_value()) return false;

    return a.offset_.value() == b.offset_.value();
}

// should size to render view
// [TODO]
TEST(BoxTest, SizeToRenderViewBoxTest) {
    // TestRenderingFlutterBinding& binding = TestRenderingFlutterBinding::ensureInitialized();
    // std::shared_ptr<_ViewConfiguration> viewConfiguration = std::make_shared<_ViewConfiguration>();
    // // MOCK
    // binding.getPlatformDispatcher()._addView(0, viewConfiguration);
    // auto greenColor = std::make_shared<Color>(0xFF00FF00);
    // std::vector<Color> gradientColors = {
    //     Color(0xFFFFD700), // yellow
    //     Color(0xFF0000FF) // blue
    // };
    // std::optional<std::vector<double>> stops = std::nullopt;
    // auto center = std::make_shared<Alignment>(Alignment::topLeft);
    // auto gradient = std::make_shared<RadialGradient>(
    //     center, 1.8, gradientColors
    // );
    // std::vector<BoxShadow> boxShadows = {
    //     BoxShadow(
    //         Color(0x33000000), // _kKeyUmbraOpacity
    //         Offset(0.0, 3.0),
    //         3.0,
    //         -2.0
    //     ),
    //     BoxShadow(
    //         Color(0x24000000), // _kKeyPenumbraOpacity
    //         Offset(0.0, 3.0),
    //         4.0
    //     ),
    //     BoxShadow(
    //         Color(0x1F000000), // _kAmbientShadowOpacity
    //         Offset(0.0, 1.0),
    //         8.0
    //     )
    // };

    // auto decoration = std::make_shared<BoxDecoration> (
    //     greenColor, nullptr, nullptr, nullptr, boxShadows
    // );

    // auto root = std::make_shared<RenderDecoratedBox>(decoration);

    // layout(root);
    // EXPECT_EQ(root->getSize().width(), 800);
    // EXPECT_EQ(root->getSize().height(), 600);
}

// Flex and padding
TEST(BoxTest, FlexAndPaddingTest) {
    auto size = std::make_shared<RenderConstrainedBox>(
        nullptr,
        BoxConstraints().tighten(std::nullopt, 100.0)
    );

    auto inner = std::make_shared<RenderDecoratedBox>(
        std::make_shared<BoxDecoration>(std::make_shared<Color>(0xFF00FF00)),
        size
    );

    auto padding = std::make_shared<RenderPadding>(
        EdgeInsets::all(50.0),
        inner
    );

    auto flex = std::make_shared<RenderFlex>(
        std::vector<std::shared_ptr<RenderBox>>{padding},
        Axis::VERTICAL,
        MainAxisSize::MAX,
        MainAxisAlignment::START,
        CrossAxisAlignment::STRETCH
    );

    auto outer = std::make_shared<RenderDecoratedBox>(
        std::make_shared<BoxDecoration>(std::make_shared<Color>(0xFF0000FF)),
        flex
    );

    // layout(outer);
    // EXPECT_EQ(size->getSize().width(), 700.0);
    // EXPECT_EQ(size->getSize().height(), 100.0);
    // EXPECT_EQ(inner->getSize().width(), 700.0);
    // EXPECT_EQ(inner->getSize().height(), 100.0);
    // EXPECT_EQ(padding->getSize().width(), 800.0);
    // EXPECT_EQ(padding->getSize().height(), 200.0);
    // EXPECT_EQ(flex->getSize().width(), 800.0);
    // EXPECT_EQ(flex->getSize().height(), 600.0);
    // EXPECT_EQ(outer->getSize().width(), 800.0);
    // EXPECT_EQ(outer->getSize().height(), 600.0);

}

// should not have a 0 sized colored Box
TEST(BoxTest, SizedColoredBoxTest) {
    auto coloredBox = std::make_shared<RenderDecoratedBox>(
        std::make_shared<BoxDecoration>()
    );

    auto paddingBox = std::make_shared<RenderPadding>(
        EdgeInsets(10.0),
        coloredBox
    );

    auto root = std::make_shared<RenderDecoratedBox>(
        std::make_shared<BoxDecoration>(),
        paddingBox
    );

    // layout(root);

    // EXPECT_EQ(coloredBox->getSize().width(), 780.0);
    // EXPECT_EQ(coloredBox->getSize().height(), 580.0);
}

// reparenting should clear position
TEST(BoxTest, ReparentingTest) {
    auto coloredBox = std::make_shared<RenderDecoratedBox>(
        std::make_shared<BoxDecoration>()
    );

    auto paddedBox = std::make_shared<RenderPadding>(
        EdgeInsets(10.0),
        coloredBox
    );

    // layout(paddedBox);

    // auto parentData = std::static_pointer_cast<BoxParentData>(coloredBox->parentData);
    // EXPECT_NE(parentData->offset.dx(), 0.0);
    // paddedBox->setChild(nullptr);

    // auto constrainedBox = std::make_shared<RenderConstrainedBox>(
    //     coloredBox,
    //     BoxConstraints()
    // );

    // layout(constrainedBox);
    // EXPECT_EQ(coloredBox->parentData, nullptr);
    // EXPECT_EQ(coloredBox->parentData->getParentDataKind(), ParentDataKind::OBJECT);
}

// addWithOutOfBandPosition
TEST(BoxTest, AddWithOutOfBandPositionTest) {
    BoxHitTestResult result;
    bool ran = false;

    bool isHit = result.addWithOutOfBandPosition(
        std::make_shared<Offset>(20, 30), // paintOffset
        nullptr, // paintTransform
        nullptr, // rawTransform
        [&ran](BoxHitTestResult& result) {
            EXPECT_NE(&result, nullptr);
            ran = true;
            return true;
        }
    );

    EXPECT_TRUE(isHit);
    EXPECT_TRUE(ran);
    ran = false;

    auto transform = std::make_shared<Matrix4>(Matrix4::translationValues(20, 30, 0));
    isHit = result.addWithOutOfBandPosition(
        nullptr,
        transform,
        nullptr, // rawTransform
        [&ran](BoxHitTestResult& result) {
            EXPECT_NE(&result, nullptr);
            ran = true;
            return true;
        }
    );

    EXPECT_TRUE(isHit);
    EXPECT_TRUE(ran);
    ran = false;

    isHit = result.addWithOutOfBandPosition(
        nullptr,
        nullptr, // rawTransform
        transform,
        [&ran](BoxHitTestResult& result) {
            EXPECT_NE(&result, nullptr);
            ran = true;
            return true;
        }
    );

    EXPECT_TRUE(isHit);
    EXPECT_TRUE(ran);
    ran = false;

    isHit = result.addWithOutOfBandPosition(
        nullptr, // paintOffset
        nullptr, // paintTransform
        std::make_shared<Matrix4>(MatrixUtils::forceToPoint(Offset(0, 0))), // rawTransform
        [&ran](BoxHitTestResult& result) {
            EXPECT_NE(&result, nullptr);
            ran = true;
            return true;
        }
    );

    EXPECT_TRUE(isHit);
    EXPECT_TRUE(ran);
}

// addWithRawTransform
TEST(BoxTest, AddWithRawTransformTest) {
    BoxHitTestResult result;
    std::vector<Offset> positions;

    // Test null transform
    bool isHit = result.addWithRawTransform(
        nullptr,
        Offset(0, 0),
        [&](BoxHitTestResult& result, const Offset& pos) {
            EXPECT_NE(&result, nullptr);
            positions.push_back(pos);
            return true;
        }
    );
    EXPECT_TRUE(isHit);
    EXPECT_TRUE(positions.size() == 1);
    EXPECT_EQ(positions[0], Offset(0, 0));
    positions.clear();

     // Test with translation transform
    auto transform = std::make_shared<Matrix4>(Matrix4::translationValues(20, 30, 0));
    isHit = result.addWithRawTransform(
        transform,
        Offset(0, 0),
        [&](BoxHitTestResult& result, const Offset& pos) {
            EXPECT_NE(&result, nullptr);
            positions.push_back(pos);
            return true;
        }
    );
    EXPECT_TRUE(isHit);
    EXPECT_TRUE(positions.size() == 1);
    EXPECT_EQ(positions[0], Offset(20, 30));
    positions.clear();

    const Offset position = Offset(3, 4);
    // Test null transform with false return
    isHit = result.addWithRawTransform(
        nullptr,
        position,
        [&](BoxHitTestResult& result, const Offset& pos) {
            EXPECT_NE(&result, nullptr);
            positions.push_back(pos);
            return false;
        }
    );
    EXPECT_FALSE(isHit);
    EXPECT_TRUE(positions.size() == 1);
    EXPECT_EQ(positions[0], position);
    positions.clear();

    // Test identity matrix
    auto identityTransform = std::make_shared<Matrix4>();
    isHit = result.addWithRawTransform(
        identityTransform,
        position,
        [&](BoxHitTestResult& result, const Offset& pos) {
            EXPECT_NE(&result, nullptr);
            positions.push_back(pos);
            return true;
        }
    );
    EXPECT_TRUE(isHit);
    EXPECT_TRUE(positions.size() == 1);
    EXPECT_EQ(positions[0], position);
    positions.clear();

    // Test translation transform
    auto translationTransform = std::make_shared<Matrix4>(Matrix4::translationValues(20, 30, 0));
    isHit = result.addWithRawTransform(
        translationTransform,
        position,
        [&](BoxHitTestResult& result, const Offset& pos) {
            EXPECT_NE(&result, nullptr);
            positions.push_back(pos);
            return true;
        }
    );
    EXPECT_TRUE(isHit);
    EXPECT_TRUE(positions.size() == 1);
    EXPECT_EQ(positions[0], Offset(23, 34)); // 3+20=23, 4+30=34
    positions.clear();
}

// addWithPaintOffset
TEST(BoxTest, AddWithPaintOffsetTest) {
    BoxHitTestResult result;
    std::vector<Offset> positions;

    // Test with null offset
    bool isHit = result.addWithPaintOffset(
        nullptr,
        Offset(0.0, 0.0),
        [&](BoxHitTestResult& result, const Offset position) {
            EXPECT_NE(&result, nullptr);
            positions.push_back(position);
            return true;
        }
    );
    EXPECT_TRUE(isHit);
    EXPECT_TRUE(positions.size() == 1);
    EXPECT_EQ(positions[0], Offset(0.0, 0.0));
    positions.clear();

    // Test with valid offset
    isHit = result.addWithPaintOffset(
        std::make_shared<Offset>(55, 32),
        Offset(0, 0),
        [&](BoxHitTestResult& result, const Offset& position) {
            EXPECT_NE(&result, nullptr);
            positions.push_back(position);
            return true;
        }
    );
    EXPECT_TRUE(isHit);
    EXPECT_TRUE(positions.size() == 1);
    EXPECT_EQ(positions[0], Offset(-55, -32));
    positions.clear();

    // Test null offset with return false
    const Offset position = Offset(3, 4);
    isHit = result.addWithPaintOffset(
        nullptr,
        position,
        [&](BoxHitTestResult& result, const Offset& pos) {
            EXPECT_NE(&result, nullptr);
            positions.push_back(pos);
            return false;
        }
    );
    EXPECT_FALSE(isHit);
    EXPECT_TRUE(positions.size() == 1);
    EXPECT_EQ(positions[0], position);
    positions.clear();

    // Test zero offset
    isHit = result.addWithPaintOffset(
        std::make_shared<Offset>(0, 0),
        position,
        [&](BoxHitTestResult& result, const Offset& pos) {
            EXPECT_NE(&result, nullptr);
            positions.push_back(pos);
            return true;
        }
    );
    EXPECT_TRUE(isHit);
    EXPECT_EQ(positions[0], position);
    positions.clear();

    // Test non-zero offset
    isHit = result.addWithPaintOffset(
        std::make_shared<Offset>(20, 30),
        position,
        [&](BoxHitTestResult& result, const Offset& pos) {
            EXPECT_NE(&result, nullptr);
            positions.push_back(pos);
            return true;
        }
    );
    EXPECT_TRUE(isHit);
    EXPECT_EQ(positions[0], Offset(3-20, 4-30));
    positions.clear();
}

// addWithPaintTransform
TEST(BoxTest, AddWithPaintTransformTest) {
    BoxHitTestResult result;
    std::vector<Offset> positions;

    // test 1: transform is nullptr
    bool isHit = result.addWithPaintTransform(
        nullptr,
        Offset(0.0, 0.0),
        [&](BoxHitTestResult& result, const Offset& position) {
            EXPECT_NE(&result, nullptr);
            positions.push_back(position);
            return true;
        }
    );
    EXPECT_TRUE(isHit);
    EXPECT_TRUE(positions.size() == 1);
    EXPECT_EQ(positions[0], Offset(0.0, 0.0));
    positions.clear();

    // test 2: transform (20, 30, 0)
    auto translationTransform = std::make_shared<Matrix4>(Matrix4::translationValues(20.0, 30.0, 0.0));
    isHit = result.addWithPaintTransform(
        translationTransform,
        Offset(0.0, 0.0),
        [&](BoxHitTestResult& result, const Offset& position) {
            EXPECT_NE(&result, nullptr);
            positions.push_back(position);
            return true;
        }
    );
    EXPECT_TRUE(isHit);
    EXPECT_TRUE(positions.size() == 1);
    EXPECT_EQ(positions[0], Offset(-20.0, -30.0));
    positions.clear();

    // test 3: transform is nullptr, position is (3, 4), return false
    const Offset position(3.0, 4.0);
    isHit = result.addWithPaintTransform(
        nullptr,
        position,
        [&](BoxHitTestResult& result, const Offset& position) {
            EXPECT_NE(&result, nullptr);
            positions.push_back(position);
            return false;
        }
    );
    ASSERT_FALSE(isHit);
    EXPECT_TRUE(positions.size() == 1);
    EXPECT_EQ(positions[0], position);
    positions.clear();

    // test 4: transform identity, position is (3, 4)
    auto identityMatrix = std::make_shared<Matrix4>(Matrix4::identity());
    
    isHit = result.addWithPaintTransform(
        identityMatrix,
        position,
        [&](BoxHitTestResult& result, const Offset& position) {
            EXPECT_NE(&result, nullptr);
            positions.push_back(position);
            return true;
        }
    );
    EXPECT_TRUE(isHit); 
    EXPECT_TRUE(positions.size() == 1);
    EXPECT_EQ(positions[0], position);
    positions.clear();

    // test 5: transform (20, 30, 0), position is (3, 4)
    isHit = result.addWithPaintTransform(
        translationTransform,
        position,
        [&](BoxHitTestResult& result, const Offset& position) {
            EXPECT_NE(&result, nullptr);
            positions.push_back(position);
            return true;
        }
    );
    EXPECT_TRUE(isHit);
    EXPECT_TRUE(positions.size() == 1);
    EXPECT_EQ(positions[0], position - Offset(20.0, 30.0));
    positions.clear();

    // test 6: transform invert, position is (3, 4)
    isHit = result.addWithPaintTransform(
        std::make_shared<Matrix4>(MatrixUtils::forceToPoint(position)), 
        position,
        [&](BoxHitTestResult& result, const Offset& position) {
            EXPECT_NE(&result, nullptr);
            positions.push_back(position);
            return true;
        }
    );
    ASSERT_FALSE(isHit);
    EXPECT_TRUE(positions.empty());
    positions.clear();
}

// BoxHitTestResult wrapping HitTestResult
TEST(BoxTest, BoxHitTestResultTest) {
    auto dummy = std::make_shared<_DummyHitTestTarget>();
    
    auto entry1 = std::make_shared<HitTestEntry<HitTestTarget>>(dummy);
    auto entry2 = std::make_shared<HitTestEntry<HitTestTarget>>(dummy);
    auto entry3 = std::make_shared<HitTestEntry<HitTestTarget>>(dummy);
    auto transform = std::make_shared<Matrix4>(Matrix4::translationValues(40, 150, 0));
    
    auto wrapped = std::make_shared<MyHitTestResult>();
    wrapped->publicPushTransform(*transform);
    wrapped->add(*entry1);
    
    EXPECT_TRUE(wrapped->path().size() == 1);
    EXPECT_EQ(wrapped->path()[0], *entry1);
    EXPECT_EQ(entry1->transform(), *transform);

    auto wrapping = BoxHitTestResult::wrap(*wrapped);
    
    EXPECT_TRUE(wrapping.path().size() == 1);
    EXPECT_EQ(&wrapping.path(), &wrapped->path());

    wrapping.add(*entry2);
    
    EXPECT_TRUE(wrapping.path().size() == 2);
    EXPECT_TRUE(wrapped->path().size() == 2);
    EXPECT_EQ(entry2->transform(), *transform);

    wrapped->add(*entry3);
    
    EXPECT_TRUE(wrapping.path().size() == 3);
    EXPECT_EQ(wrapped->path().back(), *entry3);
    EXPECT_EQ(entry3->transform(), *transform);
}

// localToGlobal with ancestor
TEST(BoxTest, LocalToGlobalTest) {
    auto innerConstrained = std::make_shared<RenderConstrainedBox>(nullptr, BoxConstraints::tightFor(50, 50));
    auto innerCenter = std::make_shared<RenderPositionedBox>(innerConstrained);
    auto outerConstrained = std::make_shared<RenderConstrainedBox>(innerCenter, BoxConstraints::tightFor(100, 100));
    auto outerCentered = std::make_shared<RenderPositionedBox>(outerConstrained);

    // layout(outerCentered);

    // Offset result = innerConstrained->localToGlobal(Offset::zero, outerConstrained.get());
    // EXPECT_EQ(result.dy(), 25.0);
}

// UnconstrainedBox expands to fit children
TEST(BoxTest, UnconstrainedBoxTest) {
    // auto unconstrained = std::make_shared<RenderConstraintsTransformBox>(
    //     Alignment::center,
    //     TextDirection::LTR,
    //     // [TODO] add ConstraintsTransformBox
    //     BoxConstraints::constrainHeight(),
    //     std::make_shared<RenderConstrainedBox>(
    //         nullptr,
    //         BoxConstraints::tightFor(200.0, 200.0)
    //     ),
        
    // );

    // layout(
    //     unconstrained,
    //     BoxConstraints(200.0, 200.0, 200.0, 200.0)
    // );

    // // update constraintsTransform
    // unconstrained->setConstraintsTransform(ConstraintsTransformBox::unconstrained);
    // TestRenderingFlutterBinding::instance().reassembleApplication();

}

// UnconstrainedBox handles vertical overflow
TEST(BoxTest, HandleVerticalOverflowTest) {
    auto unconstrained = std::make_shared<RenderConstraintsTransformBox>(
        Alignment::center,
        TextDirection::LTR,
        // [TODO] add ConstraintsTransformBox
        unconstrainedTransform,
        std::make_shared<RenderConstrainedBox>(
            nullptr,
            BoxConstraints::tightFor(std::nullopt, 200.0)
        )
    );

    const BoxConstraints viewport = BoxConstraints(0.0, 100.0, 0.0, 100.0);
    // layout(unconstrained, viewport);
    // EXPECT_EQ(unconstrained->getMinIntrinsicHeight(100.0), 0.0);
    // EXPECT_EQ(unconstrained->getMaxIntrinsicHeight(100.0), 0.0);
    // EXPECT_EQ(unconstrained->getMinIntrinsicWidth(100.0), 200.0);
    // EXPECT_EQ(unconstrained->getMaxIntrinsicWidth(100.0), 200.0);
}

// UnconstrainedBox handles horizontal overflow
TEST(BoxTest, HandleHorizontalOverflowTest) {
    auto unconstrained = std::make_shared<RenderConstraintsTransformBox>(
        Alignment::center,
        TextDirection::LTR,
        // [TODO] add ConstraintsTransformBox
        unconstrainedTransform,
        std::make_shared<RenderConstrainedBox>(
            nullptr,
            BoxConstraints::tightFor(200.0)
        )
    );

    const BoxConstraints viewport = BoxConstraints(0.0, 100.0, 0.0, 100.0);
    // layout(unconstrained, viewport);
    // EXPECT_EQ(unconstrained->getMinIntrinsicHeight(100.0), 0.0);
    // EXPECT_EQ(unconstrained->getMaxIntrinsicHeight(100.0), 0.0);
    // EXPECT_EQ(unconstrained->getMinIntrinsicWidth(100.0), 200.0);
    // EXPECT_EQ(unconstrained->getMaxIntrinsicWidth(100.0), 200.0);
}

// UnconstrainedBox.toStringDeep returns useful information
TEST(BoxTest, UnconstrainedBoxToStringDeepTest) {
    auto unconstrained = std::make_shared<RenderConstraintsTransformBox>(
        Alignment::center,
        TextDirection::LTR,
        // [TODO] add ConstraintsTransformBox
        unconstrainedTransform
    );
    EXPECT_EQ(unconstrained->getAlignment(), Alignment::center);
    EXPECT_EQ(unconstrained->getTextDirection(), TextDirection::LTR);
    // [TODO] hasAGoodToStringDeep
    // expect(unconstrained, hasAGoodToStringDeep);
}

// clipBehavior is respected
TEST(BoxTest, ClipBehaviorTest) {
    const BoxConstraints viewport(0.0, 100.0, 0.0, 100.0);
    TestClipPaintingContext context;

    bool hadErrors = false;
    auto expectOverflowedErrors = [&hadErrors]() {
        absorbOverflowedErrors();
        hadErrors = true;
    };

    std::vector<std::optional<Clip>> clips = {
        std::nullopt,
        Clip::NONE,
        Clip::HARD_EDGE,
        Clip::ANTI_ALIAS,
        Clip::ANTI_ALIAS_WITH_SAVE_LAYER
    };

    for (const auto& clip : clips) {
        std::shared_ptr<RenderConstraintsTransformBox> box;
        if (clip.has_value()) {
            box = std::make_shared<RenderConstraintsTransformBox>(
                Alignment::center,
                TextDirection::LTR,
                // [TODO] add ConstraintsTransformBox
                unconstrainedTransform,
                std::make_shared<RenderConstrainedBox>(
                    nullptr,
                    BoxConstraints::tightFor(200.0, 200.0)
                ),
                clip.value()
            );
        } else {
            box = std::make_shared<RenderConstraintsTransformBox>(
                Alignment::center,
                TextDirection::LTR,
                // [TODO] add ConstraintsTransformBox
                unconstrainedTransform,
                std::make_shared<RenderConstrainedBox>(
                    nullptr,
                    BoxConstraints::tightFor(200.0, 200.0)
                )
            );
        }

        // layout(box, viewport, Alignment::center, EnginePhase::composite, expectOverflowedErrors);

        // if (!clip.has_value() || clip.value() == Clip::NONE) {
        //     EXPECT_TRUE(hadErrors);
        // } else {
        //     EXPECT_FALSE(hadErrors);
        // }
        // hadErrors = false;
        // context.paintChild(box, Offset::zero);

        // EXPECT_EQ(context.clipBehavior, clip.value_or(Clip::NONE));
    }
}

// minOf test
TEST(BoxTest, MinofTest) {
    // Test noBaseline.minOf(noBaseline)
    EXPECT_TRUE(areEqual(BaselineOffset::noBaseline.minOf(BaselineOffset::noBaseline), BaselineOffset::noBaseline));

    // Test noBaseline.minOf(BaselineOffset(1))
    EXPECT_TRUE(areEqual(BaselineOffset::noBaseline.minOf(BaselineOffset(1)), BaselineOffset(1)));

    // Test BaselineOffset(1).minOf(noBaseline)
    EXPECT_TRUE(areEqual(BaselineOffset(1).minOf(BaselineOffset::noBaseline), BaselineOffset(1)));

    // Test BaselineOffset(2).minOf(BaselineOffset(1))
    EXPECT_TRUE(areEqual(BaselineOffset(2).minOf(BaselineOffset(1)), BaselineOffset(1)));

    // Test BaselineOffset(1).minOf(BaselineOffset(2))
    EXPECT_TRUE(areEqual(BaselineOffset(1).minOf(BaselineOffset(2)), BaselineOffset(1)));
}

// '+' test
TEST(BoxTest, AdditionTest) {
    // Test noBaseline + 2
    EXPECT_TRUE(areEqual(BaselineOffset::noBaseline + 2, BaselineOffset::noBaseline));

    // Test BaselineOffset(1) + 2
    EXPECT_TRUE(areEqual(BaselineOffset(1) + 2, BaselineOffset(3)));
}