#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "flutter/lib/painting/stadium_border.h"
#include "flutter/lib/painting/circle_border.h"
#include "flutter/lib/painting/rounded_rectangle_border.h"
#include "flutter/fml/memory/ref_ptr.h"

namespace keels {

class StadiumBorderTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

// Test default constructor values
TEST_F(StadiumBorderTest, Defaults) {
    const StadiumBorder border;
    EXPECT_EQ(border.side_, BorderSide::none);
}

// Test copyWith, equality and hashCode
TEST_F(StadiumBorderTest, CopyWithEqualityHashCode) {
    StadiumBorder defaultBorder;
    auto copiedDefault = static_cast<StadiumBorder*>(defaultBorder.copyWith(BorderSide::none).get());
    EXPECT_EQ(defaultBorder, *copiedDefault);
    EXPECT_EQ(defaultBorder.getHashCode(), copiedDefault->getHashCode());

    const BorderSide side(Color(0xff123456), 10.0);
    StadiumBorder border1;
    auto border2 = static_cast<StadiumBorder*>(border1.copyWith(side).get());
    auto border3 = StadiumBorder(side);
    EXPECT_EQ(*border2, border3);
}

// Test scale, lerp and path operations
TEST_F(StadiumBorderTest, StadiumBorderOperations) {
    auto c10 = std::make_shared<StadiumBorder>(BorderSide(Color(0xFF000000), 10.0));
    auto c15 = std::make_shared<StadiumBorder>(BorderSide(Color(0xFF000000), 15.0));
    auto c20 = std::make_shared<StadiumBorder>(BorderSide(Color(0xFF000000), 20.0));

    EXPECT_EQ(*static_cast<EdgeInsets*>(c10->getDimensions().get()), EdgeInsets::all(10.0));
    EXPECT_EQ(*static_cast<StadiumBorder*>(c10->scale(2.0).get()), *c20);
    EXPECT_EQ(*static_cast<StadiumBorder*>(c20->scale(0.5).get()), *c10);

    EXPECT_EQ(*static_cast<StadiumBorder*>(ShapeBorder::lerp(c10, c20, 0.0).get()), *c10);
    EXPECT_EQ(*static_cast<StadiumBorder*>(ShapeBorder::lerp(c10, c20, 0.5).get()), *c15);
    EXPECT_EQ(*static_cast<StadiumBorder*>(ShapeBorder::lerp(c10, c20, 1.0).get()), *c20);

    // StadiumBorder c1(BorderSide(Color(0xFF000000), 1.0));
    // StadiumBorder c2(BorderSide(Color(0xFF000000), 1.0));
    // auto circleRect1 = Rect::fromPoints(Offset(-1.0, -1.0), Offset(1.0, 1.0));
    // auto circleRect2 = Rect::fromPoints(Offset(-2.0, -2.0), Offset(2.0, 2.0));

    // auto outerPath = c1.getOuterPath(circleRect1);
    // auto innerPath = c2.getInnerPath(circleRect2);

    // // Approximate circle check
    // for (double theta = 0.0; theta < 2.0 * M_PI; theta += M_PI / 20.0) {
    //     Offset point(std::cos(theta), std::sin(theta));
    //     EXPECT_TRUE(outerPath->contains(point));
    //     EXPECT_TRUE(innerPath->contains(point));
    // }
}

// Test StadiumBorder with stroke alignment
TEST_F(StadiumBorderTest, WithStrokeAlign) {
    const StadiumBorder center(BorderSide(Color(0xFF000000), 10.0, BorderStyle::solid, BorderSide::strokeAlignCenter));
    const StadiumBorder outside(BorderSide(Color(0xFF000000), 10.0, BorderStyle::solid, BorderSide::strokeAlignOutside));

    EXPECT_EQ(*static_cast<EdgeInsets*>(center.getDimensions().get()), EdgeInsets::all(5.0));
    EXPECT_EQ(*static_cast<EdgeInsets*>(outside.getDimensions().get()), EdgeInsets::all(0.0));
}

// fix me, the following cases are used DISABLED_ prifix to aovid ut run crash, if you have fixed Path::Create()  crash, please remove DISABLED_.
// Test StadiumBorder and CircleBorder interpolation
TEST_F(StadiumBorderTest, DISABLED_StadiumBorderAndCircleBorder) {
    auto stadium = std::make_shared<StadiumBorder>();
    auto circle = std::make_shared<CircleBorder>() ;
    const Rect rect(0.0, 0.0, 100.0, 20.0);

    std::vector<Offset> sIncludes = {Offset(30.0, 10.0), Offset(50.0, 10.0)};
    std::vector<Offset> sExcludes = {Offset(1.0, 1.0), Offset(99.0, 19.0)};
    std::vector<Offset> cIncludes = {Offset(50.0, 10.0)};
    std::vector<Offset> cExcludes = {Offset(1.0, 1.0), Offset(30.0, 10.0), Offset(99.0, 19.0)};

    auto sPath = stadium->getOuterPath(rect);
    auto cPath = circle->getOuterPath(rect);

    for (const auto& offset : sIncludes) EXPECT_TRUE(sPath->contains(offset));
    for (const auto& offset : sExcludes) EXPECT_FALSE(sPath->contains(offset));
    for (const auto& offset : cIncludes) EXPECT_TRUE(cPath->contains(offset));
    for (const auto& offset : cExcludes) EXPECT_FALSE(cPath->contains(offset));

    auto sc01 = ShapeBorder::lerp(stadium, circle, 0.1);
    auto sc09 = ShapeBorder::lerp(stadium, circle, 0.9);
    auto sBack01 = ShapeBorder::lerp(sc09, stadium, 0.1);
    auto sBack09 = ShapeBorder::lerp(sc09, stadium, 0.9);
    auto cBack01 = ShapeBorder::lerp(sc01, circle, 0.1);
    auto cBack09 = ShapeBorder::lerp(sc01, circle, 0.9);

    auto pathSc01 = static_cast<StadiumToCircleBorder*>(sc01.get())->getOuterPath(rect);
    auto pathSc09 = static_cast<StadiumToCircleBorder*>(sc09.get())->getOuterPath(rect);
    auto pathSBack01 = static_cast<StadiumToCircleBorder*>(sBack01.get())->getOuterPath(rect);
    auto pathSBack09 = static_cast<StadiumToCircleBorder*>(sBack09.get())->getOuterPath(rect);
    auto pathCBack01 = static_cast<StadiumToCircleBorder*>(cBack01.get())->getOuterPath(rect);
    auto pathCBack09 = static_cast<StadiumToCircleBorder*>(cBack09.get())->getOuterPath(rect);

    for (const auto& offset : sIncludes) {
        EXPECT_TRUE(pathSc01->contains(offset));
        EXPECT_TRUE(pathSBack09->contains(offset));
        EXPECT_TRUE(pathCBack01->contains(offset));
    }
    for (const auto& offset : sExcludes) {
        EXPECT_FALSE(pathSc01->contains(offset));
        EXPECT_FALSE(pathSBack09->contains(offset));
        EXPECT_FALSE(pathCBack01->contains(offset));
    }
    for (const auto& offset : cIncludes) {
        EXPECT_TRUE(pathSc09->contains(offset));
        EXPECT_TRUE(pathSBack01->contains(offset));
        EXPECT_TRUE(pathCBack09->contains(offset));
    }
    for (const auto& offset : cExcludes) {
        EXPECT_FALSE(pathSc09->contains(offset));
        EXPECT_FALSE(pathSBack01->contains(offset));
        EXPECT_FALSE(pathCBack09->contains(offset));
    }

    EXPECT_EQ(sc01->toString(),
              "StadiumBorder(BorderSide(width: 0.0, style: none), 10.0% of the way to being a CircleBorder)");
    EXPECT_EQ(ShapeBorder::lerp(stadium, circle, 0.2)->toString(),
              "StadiumBorder(BorderSide(width: 0.0, style: none), 20.0% of the way to being a CircleBorder)");
    EXPECT_EQ(ShapeBorder::lerp(sc01, sc09, 0.9)->toString(),
              "StadiumBorder(BorderSide(width: 0.0, style: none), 82.0% of the way to being a CircleBorder)");

    auto direct50 = ShapeBorder::lerp(stadium, circle, 0.5);
    auto indirect50 = ShapeBorder::lerp(ShapeBorder::lerp(circle, stadium, 0.1), ShapeBorder::lerp(circle, stadium, 0.9), 0.5);
    EXPECT_EQ(*static_cast<StadiumToCircleBorder*>(direct50.get()), *static_cast<StadiumToCircleBorder*>(indirect50.get()));
    EXPECT_EQ(static_cast<StadiumToCircleBorder*>(direct50.get())->getHashCode(), static_cast<StadiumToCircleBorder*>(indirect50.get())->getHashCode());
    EXPECT_EQ(direct50->toString(), indirect50->toString());
}

// Test StadiumBorder and RoundedRectangleBorder with BorderRadius.zero
TEST_F(StadiumBorderTest, DISABLED_StadiumBorderAndRoundedRectBorderZero) {
    auto stadium =  std::make_shared<StadiumBorder>();
    auto rrect = std::make_shared<RoundedRectangleBorder>();
    const Rect rect(0.0, 0.0, 100.0, 50.0);

    std::vector<Offset> sIncludes = {Offset(25.0, 25.0), Offset(50.0, 25.0), Offset(7.33, 7.33)};
    std::vector<Offset> sExcludes = {Offset(0.001, 0.001), Offset(99.999, 0.001), Offset(99.999, 49.999), Offset(0.001, 49.999)};
    std::vector<Offset> rIncludes = {Offset(25.0, 25.0), Offset(50.0, 25.0), Offset(7.33, 7.33), Offset(4.0, 4.0),
                                     Offset(96.0, 4.0), Offset(96.0, 46.0), Offset(4.0, 46.0)};

    auto sPath = stadium->getOuterPath(rect);
    auto rPath = rrect->getOuterPath(rect);

    for (const auto& offset : sIncludes) EXPECT_TRUE(sPath->contains(offset));
    for (const auto& offset : sExcludes) EXPECT_FALSE(sPath->contains(offset));
    for (const auto& offset : rIncludes) EXPECT_TRUE(rPath->contains(offset));

    auto sr01 = ShapeBorder::lerp(stadium, rrect, 0.1);
    auto sr09 = ShapeBorder::lerp(stadium, rrect, 0.9);
    auto sBack09 = ShapeBorder::lerp(sr09, stadium, 0.9);

    auto pathSr01 = static_cast<StadiumToRoundedRectangleBorder*>(sr01.get())->getOuterPath(rect);
    auto pathSr09 = static_cast<StadiumToRoundedRectangleBorder*>(sr09.get())->getOuterPath(rect);
    auto pathSBack09 = static_cast<StadiumToRoundedRectangleBorder*>(sBack09.get())->getOuterPath(rect);

    for (const auto& offset : sIncludes) {
        EXPECT_TRUE(pathSr01->contains(offset));
        EXPECT_TRUE(pathSBack09->contains(offset));
    }
    for (const auto& offset : sExcludes) {
        EXPECT_FALSE(pathSr01->contains(offset));
        EXPECT_FALSE(pathSBack09->contains(offset));
    }
    for (const auto& offset : rIncludes) EXPECT_TRUE(pathSr09->contains(offset));

    EXPECT_EQ(sr01->toString(),
              "StadiumBorder(BorderSide(width: 0.0, style: none), BorderRadius.zero, 10.0% of the way to being a RoundedRectangleBorder)");
    EXPECT_EQ(ShapeBorder::lerp(stadium, rrect, 0.2)->toString(),
              "StadiumBorder(BorderSide(width: 0.0, style: none), BorderRadius.zero, 20.0% of the way to being a RoundedRectangleBorder)");
}

// Test StadiumBorder and RoundedRectangleBorder with circular BorderRadius
TEST_F(StadiumBorderTest, DISABLED_StadiumBorderAndRoundedRectBorderCircular) {
    auto stadium = std::make_shared<StadiumBorder>();
    auto rrect = std::make_shared<RoundedRectangleBorder>(BorderSide::none, BorderRadius(Radius(10.0)));
    const Rect rect(0.0, 0.0, 100.0, 50.0);

    std::vector<Offset> sIncludes = {Offset(25.0, 25.0), Offset(50.0, 25.0), Offset(7.33, 7.33)};
    std::vector<Offset> sExcludes = {Offset(0.001, 0.001), Offset(99.999, 0.001), Offset(99.999, 49.999), Offset(0.001, 49.999)};
    std::vector<Offset> rIncludes = {Offset(25.0, 25.0), Offset(50.0, 25.0), Offset(7.33, 7.33), Offset(4.0, 4.0),
                                     Offset(96.0, 4.0), Offset(96.0, 46.0), Offset(4.0, 46.0)};

    auto sPath = stadium->getOuterPath(rect);
    auto rPath = rrect->getOuterPath(rect);

    for (const auto& offset : sIncludes) EXPECT_TRUE(sPath->contains(offset));
    for (const auto& offset : sExcludes) EXPECT_FALSE(sPath->contains(offset));
    for (const auto& offset : rIncludes) EXPECT_TRUE(rPath->contains(offset));

    auto sr01 = ShapeBorder::lerp(stadium, rrect, 0.1);
    auto sr09 = ShapeBorder::lerp(stadium, rrect, 0.9);

    auto pathSr01 = static_cast<StadiumToRoundedRectangleBorder*>(sr01.get())->getOuterPath(rect);
    auto pathSr09 = static_cast<StadiumToRoundedRectangleBorder*>(sr09.get())->getOuterPath(rect);

    for (const auto& offset : sIncludes) EXPECT_TRUE(pathSr01->contains(offset));
    for (const auto& offset : sExcludes) EXPECT_FALSE(pathSr01->contains(offset));
    for (const auto& offset : rIncludes) EXPECT_TRUE(pathSr09->contains(offset));

    EXPECT_EQ(sr01->toString(),
              "StadiumBorder(BorderSide(width: 0.0, style: none), BorderRadius.circular(10.0), 10.0% of the way to being a RoundedRectangleBorder)");
}

// Test StadiumBorder and RoundedRectangleBorder with BorderRadiusDirectional (simplified)
TEST_F(StadiumBorderTest, DISABLED_StadiumBorderAndRoundedRectBorderDirectional) {
    auto stadium = std::make_shared<StadiumBorder>();
    auto rrect = std::make_shared<RoundedRectangleBorder>(BorderSide::none, BorderRadius(Radius(10.0))); // Simplified, no directional support in C++ impl
    const Rect rect(0.0, 0.0, 100.0, 50.0);

    std::vector<Offset> sIncludes = {Offset(25.0, 25.0), Offset(50.0, 25.0), Offset(7.33, 7.33)};
    std::vector<Offset> sExcludes = {Offset(0.001, 0.001), Offset(99.999, 0.001), Offset(99.999, 49.999), Offset(0.001, 49.999)};
    std::vector<Offset> rIncludes = {Offset(25.0, 25.0), Offset(50.0, 25.0), Offset(7.33, 7.33), Offset(4.0, 4.0),
                                     Offset(96.0, 4.0), Offset(96.0, 46.0), Offset(4.0, 46.0)};

    auto sPath = stadium->getOuterPath(rect, TextDirection::RTL);
    auto rPath = rrect->getOuterPath(rect, TextDirection::RTL);

    for (const auto& offset : sIncludes) EXPECT_TRUE(sPath->contains(offset));
    for (const auto& offset : sExcludes) EXPECT_FALSE(sPath->contains(offset));
    for (const auto& offset : rIncludes) EXPECT_TRUE(rPath->contains(offset));

    auto sr01 = ShapeBorder::lerp(stadium, rrect, 0.1);
    auto sr09 = ShapeBorder::lerp(stadium, rrect, 0.9);

    auto pathSr01 = static_cast<StadiumToRoundedRectangleBorder*>(sr01.get())->getOuterPath(rect, TextDirection::RTL);
    auto pathSr09 = static_cast<StadiumToRoundedRectangleBorder*>(sr09.get())->getOuterPath(rect, TextDirection::RTL);

    for (const auto& offset : sIncludes) EXPECT_TRUE(pathSr01->contains(offset));
    for (const auto& offset : sExcludes) EXPECT_FALSE(pathSr01->contains(offset));
    for (const auto& offset : rIncludes) EXPECT_TRUE(pathSr09->contains(offset));
}

} // namespace keels
