
#include <gtest/gtest.h>
#include "flutter/lib/painting/circle_border.h"
#include "flutter/fml/memory/ref_ptr.h"

namespace keels {

class CircleBorderTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

// Test default constructor values
TEST_F(CircleBorderTest, Defaults) {
    const CircleBorder border;
    EXPECT_EQ(border.side_, BorderSide::none);
    EXPECT_EQ(border.eccentricity(), 0.0);
}

// fix me, the following cases are used DISABLED_ prifix to aovid ut run crash, if you have fixed Path::Create()  crash, please remove DISABLED_.
// Canvas has some issues with the path creation, so this test will be skipped
// Test getInnerPath and getOuterPath
TEST_F(CircleBorderTest, DISABLED_GetInnerAndOuterPath) {
    const Rect circleRect(50.0, 0.0, 150.0, 100.0);  // LTRB: 50,0,150,100
    const Rect rect(0.0, 0.0, 200.0, 100.0);

    CircleBorder defaultBorder;
    EXPECT_EQ(defaultBorder.getInnerPath(rect)->getBounds(), circleRect);
    EXPECT_EQ(defaultBorder.getOuterPath(rect)->getBounds(), circleRect);

    const CircleBorder oval(BorderSide::none, 1.0);
    EXPECT_EQ(oval.getOuterPath(rect)->getBounds(), rect);
    EXPECT_EQ(oval.getInnerPath(rect)->getBounds(), rect);

    const CircleBorder o10(BorderSide(10.0), 1.0);
    EXPECT_EQ(o10.getOuterPath(rect)->getBounds(), Rect(0.0, 0.0, 200.0, 100.0));
    EXPECT_EQ(o10.getInnerPath(rect)->getBounds(), Rect(10.0, 10.0, 190.0, 90.0));
}

// Test copyWith, equality and hashCode
TEST_F(CircleBorderTest, CopyWithEqualityHashCode) {
    CircleBorder defaultBorder;
    auto copiedDefault = static_cast<CircleBorder*>(defaultBorder.copyWith(BorderSide::none).get());
    EXPECT_EQ(defaultBorder, *copiedDefault);
    EXPECT_EQ(defaultBorder.getHashCode(), copiedDefault->getHashCode());

    CircleBorder borderWithEccentricity(BorderSide::none, 0.5);
    auto copiedWithEccentricity = static_cast<CircleBorder*>(defaultBorder.copyWith(BorderSide::none, 0.5).get());
    EXPECT_EQ(borderWithEccentricity.getHashCode(), copiedWithEccentricity->getHashCode());

    const BorderSide side(Color(0xff123456), 10.0);
    CircleBorder border;
    auto copiedWithSide = border.copyWith(side);
    EXPECT_EQ(*copiedWithSide, CircleBorder(side));
}

// Test scaling, lerp and path operations
TEST_F(CircleBorderTest, CircleBorderOperations) {
    auto c10 = std::make_shared<CircleBorder>(BorderSide(Color(0xFF000000), 10.0));
    auto c15 = std::make_shared<CircleBorder>(BorderSide(Color(0xFF000000), 15.0));
    auto c20 = std::make_shared<CircleBorder>(BorderSide(Color(0xFF000000), 20.0));

    EXPECT_EQ(*static_cast<EdgeInsets*>(c10->getDimensions().get()), EdgeInsets::all(10.0));
    EXPECT_EQ(*static_cast<CircleBorder*>(c10->scale(2.0).get()), *c20);
    EXPECT_EQ(*static_cast<CircleBorder*>(c20->scale(0.5).get()), *c10);
    
    auto lerp0 =  *static_cast<CircleBorder*>(ShapeBorder::lerp(c10, c20, 0.0).get());
    auto lerp05 = *static_cast<CircleBorder*>(ShapeBorder::lerp(c10, c20, 0.5).get());
    auto lerp1 = *static_cast<CircleBorder*>(ShapeBorder::lerp(c10, c20, 1.0).get());
    
    EXPECT_EQ(lerp0, *c10);
    EXPECT_EQ(lerp05, *c15);
    EXPECT_EQ(lerp1, *c20);

    GTEST_SKIP() << "Skipping the following tests in this fixture because of Path::Create() crash";
    // Test unit circle paths
    // Rect unitCircleRect = Rect::fromCircle(Offset(0.0, 0.0), 1.0);
    // auto inflatedRect = unitCircleRect.inflate(10.0);
    
    // auto innerPath = c10->getInnerPath(inflatedRect);
    // auto outerPath = c10->getOuterPath(unitCircleRect);
    
    // // Check if paths approximate a unit circle
    // EXPECT_TRUE(innerPath->contains(Offset(0.0, 0.0)));  // Center
    // EXPECT_TRUE(innerPath->contains(Offset(1.0, 0.0)));  // Right edge
    // EXPECT_FALSE(innerPath->contains(Offset(2.0, 0.0))); // Outside
    
    // EXPECT_TRUE(outerPath->contains(Offset(0.0, 0.0)));  // Center
    // EXPECT_TRUE(outerPath->contains(Offset(1.0, 0.0)));  // Right edge
    // EXPECT_FALSE(outerPath->contains(Offset(2.0, 0.0))); // Outside
}
}  // namespace keels