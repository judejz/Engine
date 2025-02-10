#include <gtest/gtest.h>
#include "circle_border.h"
#include "borders.h"
#include "rect.h"
#include "text_direction.h"
#include "common_matchers.h"

using namespace keels;

TEST(CircleBorderTest, Defaults) {
    CircleBorder border(BorderSide(), 0.0);
    EXPECT_EQ(border.side_, BorderSide());
    EXPECT_EQ(border.eccentricity, 0.0);
}

TEST(CircleBorderTest, GetInnerPathAndGetOuterPath) {
    Rect circleRect(50, 0, 100, 100);
    Rect rect(0, 0, 200, 100);
    TextDirection textDirection;

    CircleBorder border(BorderSide(), 0.0);
    EXPECT_EQ(border.getInnerPath(rect, textDirection), circleRect);
    EXPECT_EQ(border.getOuterPath(rect, textDirection), circleRect);

    CircleBorder oval(BorderSide(), 1.0);
    EXPECT_EQ(oval.getOuterPath(rect, textDirection), rect);
    EXPECT_EQ(oval.getInnerPath(rect, textDirection), rect);

    CircleBorder o10(BorderSide(10.0), 1.0);
    EXPECT_EQ(o10.getOuterPath(rect, textDirection), rect);
    EXPECT_EQ(o10.getInnerPath(rect, textDirection), Rect(10, 10, 180, 80));
}

TEST(CircleBorderTest, CopyWithEqualsHashCode) {
    CircleBorder border(BorderSide(), 0.0);
    EXPECT_EQ(border, border.copyWith(BorderSide(), 0.0));
    EXPECT_EQ(border.hashCode(), border.copyWith(BorderSide(), 0.0).hashCode());

    CircleBorder borderWithEccentricity(BorderSide(), 0.5);
    EXPECT_EQ(borderWithEccentricity.hashCode(), border.copyWith(BorderSide(), 0.5).hashCode());

    BorderSide side(10.0, Color(0xff123456));
    EXPECT_EQ(border.copyWith(side, 0.0), CircleBorder(side, 0.0));
}

TEST(CircleBorderTest, ScaleLerp) {
    CircleBorder c10(BorderSide(10.0), 0.0);
    CircleBorder c15(BorderSide(15.0), 0.0);
    CircleBorder c20(BorderSide(20.0), 0.0);

    EXPECT_EQ(c10.dimensions(), EdgeInsets(10.0, 10.0, 10.0, 10.0));
    EXPECT_EQ(*c10.scale(2.0), c20);
    EXPECT_EQ(*c20.scale(0.5), c10);

    EXPECT_EQ(*ShapeBorder::lerp(&c10, &c20, 0.0), c10);
    EXPECT_EQ(*ShapeBorder::lerp(&c10, &c20, 0.5), c15);
    EXPECT_EQ(*ShapeBorder::lerp(&c10, &c20, 1.0), c20);

    EXPECT_EQ(c10.getInnerPath(Rect(0, 0, 2, 2).inflate(10.0), TextDirection()), isUnitCircle);
    EXPECT_EQ(c10.getOuterPath(Rect(0, 0, 2, 2), TextDirection()), isUnitCircle);

    // Note: The paint method in C++ is more complex to test directly.
    // You might need to mock the Canvas and Paint objects.
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}