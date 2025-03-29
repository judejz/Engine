#include <gtest/gtest.h>
#include "flutter/lib/painting/oval_border.h"
#include "flutter/fml/memory/ref_ptr.h"

namespace keels {

class OvalBorderTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

// Test default constructor values
TEST_F(OvalBorderTest, Defaults) {
    const OvalBorder border;
    EXPECT_EQ(border.side_, BorderSide::none);  // Using side() accessor from CircleBorder
    EXPECT_EQ(border.eccentricity(), 1.0);       // Default eccentricity from OvalBorder
}

// Test copyWith, equality and hashCode
TEST_F(OvalBorderTest, CopyWithEqualityHashCode) {
    OvalBorder defaultBorder;
    auto copiedDefault = static_cast<OvalBorder*>(defaultBorder.copyWith(BorderSide::none).get());
    EXPECT_EQ(defaultBorder, *copiedDefault);
    EXPECT_EQ(defaultBorder.getHashCode(), copiedDefault->getHashCode());

    const BorderSide side(Color(0xff123456), 10.0);
    OvalBorder border1;
    auto border2 = static_cast<OvalBorder*>(border1.copyWith(side).get());
    auto border3 = OvalBorder(side);
    EXPECT_EQ(*border2, border3);
}

// Test scale and lerp operations
TEST_F(OvalBorderTest, ScaleAndLerp) {
    auto c10 = std::make_shared<OvalBorder>(
        BorderSide(Color(0xFF000000), 10.0)
    );
    auto c15 = std::make_shared<OvalBorder>(
        BorderSide(Color(0xFF000000), 15.0)
    );
    auto c20 = std::make_shared<OvalBorder>(
        BorderSide(Color(0xFF000000), 20.0)
    );

    EXPECT_EQ(*static_cast<EdgeInsets*>(c10->getDimensions().get()), EdgeInsets::all(10.0));
    EXPECT_EQ(*static_cast<OvalBorder*>(c10->scale(2.0).get()), *c20);
    EXPECT_EQ(*static_cast<OvalBorder*>(c20->scale(0.5).get()), *c10);

    EXPECT_EQ(*static_cast<OvalBorder*>(ShapeBorder::lerp(c10, c20, 0.0).get()), *c10);
    EXPECT_EQ(*static_cast<OvalBorder*>(ShapeBorder::lerp(c10, c20, 0.5).get()), *c15);
    EXPECT_EQ(*static_cast<OvalBorder*>(ShapeBorder::lerp(c10, c20, 1.0).get()), *c20);
}

// fix me, the following cases are used DISABLED_ prifix to aovid ut run crash, if you have fixed Path::Create()  crash, please remove DISABLED_.
// Test with default eccentricity (circle)
TEST_F(OvalBorderTest, DISABLED_ZeroEccentricity) {
    const Rect rect1(10.0, 20.0, 30.0, 40.0);
    
    OvalBorder border;  // Default eccentricity = 1.0
    auto outerPath = border.getOuterPath(rect1);
    auto innerPath = border.getInnerPath(rect1);
    
    EXPECT_TRUE(outerPath->contains(Offset(15.0, 25.0)));
    EXPECT_TRUE(outerPath->contains(Offset(20.0, 30.0)));
    EXPECT_FALSE(outerPath->contains(Offset(9.0, 19.0)));
    EXPECT_FALSE(outerPath->contains(Offset(31.0, 41.0)));
    
    EXPECT_TRUE(innerPath->contains(Offset(15.0, 25.0)));
    EXPECT_TRUE(innerPath->contains(Offset(20.0, 30.0)));
    EXPECT_FALSE(innerPath->contains(Offset(9.0, 19.0)));
    EXPECT_FALSE(innerPath->contains(Offset(31.0, 41.0)));

    const BorderSide side(4.0);
    OvalBorder borderWithSide(side);
    auto innerPathWithSide = borderWithSide.getInnerPath(rect1);
    
    EXPECT_TRUE(innerPathWithSide->contains(Offset(14.0, 24.0)));
    EXPECT_TRUE(innerPathWithSide->contains(Offset(16.0, 26.0)));
    EXPECT_FALSE(innerPathWithSide->contains(Offset(9.0, 23.0)));
    EXPECT_FALSE(innerPathWithSide->contains(Offset(27.0, 37.0)));
}

// Test with non-default eccentricity
TEST_F(OvalBorderTest, DISABLED_NonZeroEccentricity) {
    const Rect rect(10.0, 20.0, 30.0, 40.0);
    const OvalBorder border(BorderSide::none, 0.5);  // Eccentricity = 0.5
    
    auto outerPath = border.getOuterPath(rect);
    auto innerPath = border.getInnerPath(rect);
    
    EXPECT_TRUE(outerPath->contains(Offset(15.0, 25.0)));
    EXPECT_TRUE(outerPath->contains(Offset(20.0, 30.0)));
    EXPECT_FALSE(outerPath->contains(Offset(10.0, 20.0)));
    EXPECT_FALSE(outerPath->contains(Offset(30.0, 40.0)));
    
    EXPECT_TRUE(innerPath->contains(Offset(15.0, 25.0)));
    EXPECT_TRUE(innerPath->contains(Offset(20.0, 30.0)));
    EXPECT_FALSE(innerPath->contains(Offset(10.0, 20.0)));
    EXPECT_FALSE(innerPath->contains(Offset(30.0, 40.0)));
}

}  // namespace keels
