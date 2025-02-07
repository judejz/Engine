#include "borders.h"
#include <gtest/gtest.h>

namespace keels {

    // TEST(BorderSideTest, ConstructionAssertions) {
    //     BorderSide defaultSide;
    //     BorderSide negativeWidthSide(Color(0xFF000000), -1.0, BorderStyle::solid, -1.0);
    //     BorderSide zeroWidthSide(Color(0xFF000000), -0.0, BorderStyle::solid, -1.0);

    //     EXPECT_EQ(defaultSide, BorderSide());
    //     // EXPECT_THROW(BorderSide(Color(0xFF000000), -1.0, BorderStyle::solid, -1.0), std::invalid_argument);
    //     EXPECT_EQ(zeroWidthSide, BorderSide(Color(0xFF000000), 0.0, BorderStyle::solid, -1.0));
    // }

    TEST(BorderSideTest, MergeFunctionality) {
        BorderSide blue(Color(0xFF0000FF), 1.0, BorderStyle::solid, -1.0);
        BorderSide blue2(Color(0xFF0000FF), 2.0, BorderStyle::solid, -1.0);
        BorderSide green(Color(0xFF00FF00), 1.0, BorderStyle::solid, -1.0);
        BorderSide green2(Color(0xFF00FF00), 2.0, BorderStyle::solid, -1.0);
        BorderSide green3(Color(0xFF00FF00), 3.0, BorderStyle::solid, -1.0);
        BorderSide green5(Color(0xFF00FF00), 5.0, BorderStyle::solid, -1.0);
        BorderSide none(Color(0xFF000000), 0.0, BorderStyle::none, -1.0);
        BorderSide none2(Color(0xFF0000FF), 2.0, BorderStyle::none, -1.0);
        BorderSide none3(Color(0xFF000000), 3.0, BorderStyle::none, -1.0);
        BorderSide side2(Color(0xFF000000), 2.0, BorderStyle::solid, -1.0);
        BorderSide side3(Color(0xFF000000), 3.0, BorderStyle::solid, -1.0);
        BorderSide side5(Color(0xFF000000), 5.0, BorderStyle::solid, -1.0);
        BorderSide solid(Color(0xFF000000), 1.0, BorderStyle::solid, -1.0);
        BorderSide yellowNone(Color(0xFFFFFF00), 0.0, BorderStyle::none, -1.0);

        // canMerge
        EXPECT_TRUE(BorderSide::canMerge(BorderSide::none, BorderSide::none));
        EXPECT_TRUE(BorderSide::canMerge(BorderSide::none, side2));
        EXPECT_TRUE(BorderSide::canMerge(BorderSide::none, yellowNone));
        EXPECT_FALSE(BorderSide::canMerge(green, blue));
        EXPECT_FALSE(BorderSide::canMerge(green2, blue2));
        EXPECT_TRUE(BorderSide::canMerge(green2, green3));
        EXPECT_FALSE(BorderSide::canMerge(green2, none2));
        EXPECT_TRUE(BorderSide::canMerge(none3, BorderSide::none));
        EXPECT_FALSE(BorderSide::canMerge(none3, side2));
        EXPECT_TRUE(BorderSide::canMerge(none3, yellowNone));
        EXPECT_TRUE(BorderSide::canMerge(side2, BorderSide::none));
        EXPECT_FALSE(BorderSide::canMerge(side2, none3));
        EXPECT_TRUE(BorderSide::canMerge(side2, side3));
        EXPECT_TRUE(BorderSide::canMerge(side2, yellowNone));
        EXPECT_TRUE(BorderSide::canMerge(side3, side2));
        // need check b is none border style and width == 0, so it should be true.
        EXPECT_TRUE(BorderSide::canMerge(solid, none));
        EXPECT_TRUE(BorderSide::canMerge(yellowNone, side2));
        EXPECT_TRUE(BorderSide::canMerge(yellowNone, yellowNone));

        // merge
        EXPECT_EQ(BorderSide::merge(BorderSide::none, BorderSide::none), BorderSide::none);
        EXPECT_EQ(BorderSide::merge(BorderSide::none, side2), side2);
        EXPECT_EQ(BorderSide::merge(BorderSide::none, yellowNone), BorderSide::none);
        // EXPECT_THROW(BorderSide::merge(green, blue), std::invalid_argument);
        // EXPECT_THROW(BorderSide::merge(green2, blue2), std::invalid_argument);
        EXPECT_EQ(BorderSide::merge(green2, green3), green5);
        // EXPECT_THROW(BorderSide::merge(green2, none2), std::invalid_argument);
        EXPECT_EQ(BorderSide::merge(none3, BorderSide::none), none3);
        // EXPECT_THROW(BorderSide::merge(none3, side2), std::invalid_argument);
        EXPECT_EQ(BorderSide::merge(none3, yellowNone), none3);
        EXPECT_EQ(BorderSide::merge(side2, BorderSide::none), side2);
        // EXPECT_THROW(BorderSide::merge(side2, none3), std::invalid_argument);
        EXPECT_EQ(BorderSide::merge(side2, side3), side5);
        EXPECT_EQ(BorderSide::merge(side2, yellowNone), side2);
        EXPECT_EQ(BorderSide::merge(side3, side2), side5);
        // EXPECT_THROW(BorderSide::merge(solid, none), std::invalid_argument);
        EXPECT_EQ(BorderSide::merge(yellowNone, side2), side2);
        EXPECT_EQ(BorderSide::merge(yellowNone, yellowNone), BorderSide::none);
    }

    TEST(BorderSideTest, CopyWithFunctionality) {
        BorderSide green2(Color(0xFF00FF00), 2.0);
        BorderSide blue3(Color(0xFF0000FF), 3.0);
        BorderSide blue2(Color(0xFF0000FF), 2.0);
        BorderSide green3(Color(0xFF00FF00), 3.0);
        BorderSide none2(Color(0xFF00FF00), 2.0, BorderStyle::none);

        EXPECT_EQ(green2.copyWith(Color(0xFF0000FF), 3.0), blue3);
        EXPECT_EQ(green2.copyWith(Color(0xFF00FF00), 3.0), green3);
        EXPECT_EQ(green2.copyWith(Color(0xFF0000FF), 2.0 ), blue2);
        EXPECT_EQ(green2.copyWith(Color(0xFF00FF00), 2.0, BorderStyle::none), none2);
    }

    TEST(BorderSideTest, ScaleFunctionality) {
        BorderSide side3(Color(0xFF0000FF), 3.0);
        BorderSide side6(Color(0xFF0000FF), 6.0);
        BorderSide none(Color(0xFF0000FF), 0.0, BorderStyle::none);

        EXPECT_EQ(side3.scale(2.0), side6);
        EXPECT_EQ(side6.scale(0.5), side3);
        EXPECT_EQ(side6.scale(0.0), none);
        EXPECT_EQ(side6.scale(-1.0), none);
        EXPECT_EQ(none.scale(2.0), none);
    }

    TEST(BorderSideTest, ToStringFunctionality) {
        BorderSide side(Color(0xFFAABBCC), 1.2345);
        EXPECT_EQ(side.toString(), "BorderSide(color: Color(0xffaabbcc), width: 1.2)");
    }

    TEST(BorderSideTest, LerpFunctionality) {
        BorderSide side0(Color(0xFF000000), 2.0);
        BorderSide side1(Color(0xFF000000), 2.0, BorderStyle::solid, BorderSide::strokeAlignOutside);
        BorderSide side2(Color(0xFF000000), 2.0);
        BorderSide side3(Color(0xFF000000), 2.0, BorderStyle::solid, BorderSide::strokeAlignCenter);

        EXPECT_EQ(BorderSide::lerp(side0, side1, 0), BorderSide(Color(0xFF000000), 2.0));
        EXPECT_EQ(BorderSide::lerp(side0, side1, 0.5),
                  BorderSide(Color(0xFF000000), 2.0, BorderStyle::solid, BorderSide::strokeAlignCenter));
        EXPECT_EQ(BorderSide::lerp(side0, side1, 1),
                  BorderSide(Color(0xFF000000), 2.0, BorderStyle::solid, BorderSide::strokeAlignOutside));

        EXPECT_EQ(BorderSide::lerp(side2, side3, 0), BorderSide(Color(0xFF000000), 2.0));
        // EXPECT_EQ(BorderSide::lerp(side2, side3, 0.5), BorderSide(2.0, -0.5));
        EXPECT_EQ(BorderSide::lerp(side2, side3, 1),
                  BorderSide(Color(0xFF000000), 2.0, BorderStyle::solid, BorderSide::strokeAlignCenter));
    }

} // namespace keels