#include <gtest/gtest.h>
#include "flutter/lib/painting/rounded_rectangle_border.h"
#include "flutter/lib/painting/circle_border.h"
#include "flutter/fml/memory/ref_ptr.h"
#include <gmock/gmock.h>

namespace keels {

class RoundedRectangleBorderTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

// Test default constructor values
TEST_F(RoundedRectangleBorderTest, Defaults) {
    const RoundedRectangleBorder border;
    EXPECT_EQ(border.side_, BorderSide::none);
    EXPECT_EQ(border.borderRadius(), BorderRadius::zero);
}

// Test copyWith, equality and hashCode
TEST_F(RoundedRectangleBorderTest, CopyWithEqualityHashCode) {
    RoundedRectangleBorder defaultBorder;
    auto copiedDefault = static_cast<RoundedRectangleBorder*>(defaultBorder.copyWith(BorderSide::none).get());
    EXPECT_EQ(defaultBorder, *copiedDefault);
    EXPECT_EQ(defaultBorder.getHashCode(), copiedDefault->getHashCode());

    const BorderSide side(Color(0xff123456), 10.0);
    const BorderRadius radius(Radius(16.0));
    
    RoundedRectangleBorder border1;
    auto border3 = RoundedRectangleBorder(side, radius);
    auto border4 = static_cast<RoundedRectangleBorder*>(border1.copyWith(side, radius).get());
    EXPECT_EQ(border3, *border4);
}

// Test scale, lerp and path operations
TEST_F(RoundedRectangleBorderTest, RoundedRectangleBorderOperations) {
    auto c10 = std::make_shared<RoundedRectangleBorder>(
        BorderSide(Color(0xFF000000), 10.0), BorderRadius(Radius(100.0))
    );
    auto c15 = std::make_shared<RoundedRectangleBorder>(
        BorderSide(Color(0xFF000000), 15.0), BorderRadius(Radius(150.0))
    );
    auto c20 = std::make_shared<RoundedRectangleBorder>(
        BorderSide(Color(0xFF000000), 20.0), BorderRadius(Radius(200.0))
    );

    EXPECT_EQ(*static_cast<EdgeInsets*> (c10->getDimensions().get()), EdgeInsets::all(10.0));
    EXPECT_EQ(*static_cast<RoundedRectangleBorder*>(c10->scale(2.0).get()), *c20);
    EXPECT_EQ(*static_cast<RoundedRectangleBorder*>(c20->scale(0.5).get()), *c10);

    EXPECT_EQ(*static_cast<RoundedRectangleBorder*>(ShapeBorder::lerp(c10, c20, 0.0).get()), *c10);
    EXPECT_EQ(*static_cast<RoundedRectangleBorder*>(ShapeBorder::lerp(c10, c20, 0.5).get()), *c15);
    EXPECT_EQ(*static_cast<RoundedRectangleBorder*>(ShapeBorder::lerp(c10, c20, 1.0).get()), *c20);

    // // Test unit circle paths
    // RoundedRectangleBorder c1(BorderSide(Color(0xFF000000), 1.0), BorderRadius(Radius(1.0)));
    // RoundedRectangleBorder c2(BorderSide(Color(0xFF000000), 1.0), BorderRadius(Radius(2.0)));
    // auto circleRect1 = Rect::fromPoints(Offset(-1.0, -1.0), Offset(1.0, 1.0));
    // auto circleRect2 = Rect::fromPoints(Offset(-2.0, -2.0), Offset(2.0, 2.0));
    
    // auto innerPath = c2.getInnerPath(circleRect2);
    // auto outerPath = c1.getOuterPath(circleRect1);
    
    // // Approximate circle check
    // for (double theta = 0.0; theta < 2.0 * M_PI; theta += M_PI / 20.0) {
    //     Offset point(std::cos(theta), std::sin(theta));
    //     EXPECT_TRUE(innerPath->contains(point));
    //     EXPECT_TRUE(outerPath->contains(point));
    // }
}

// fix me, the following cases are used DISABLED_ prifix to aovid ut run crash, if you have fixed Path::Create()  crash, please remove DISABLED_.
// Test RoundedRectangleBorder and CircleBorder interpolation
TEST_F(RoundedRectangleBorderTest, DISABLED_RoundedRectangleBorderAndCircleBorder) {
    auto  r = std::make_shared<RoundedRectangleBorder>(BorderSide::none, BorderRadius(Radius(10.0)));
    auto c = std::make_shared<CircleBorder>();
    const Rect rect(0.0, 0.0, 100.0, 20.0);

    std::vector<Offset> rIncludes = {Offset(30.0, 10.0), Offset(50.0, 10.0)};
    std::vector<Offset> rExcludes = {Offset(1.0, 1.0), Offset(99.0, 19.0)};
    std::vector<Offset> cIncludes = {Offset(50.0, 10.0)};
    std::vector<Offset> cExcludes = {Offset(1.0, 1.0), Offset(30.0, 10.0), Offset(99.0, 19.0)};

    auto rPath = r->getOuterPath(rect);
    auto cPath = c->getOuterPath(rect);

    for (const auto& offset : rIncludes) {
        EXPECT_TRUE(rPath->contains(offset));
    }
    for (const auto& offset : rExcludes) {
        EXPECT_FALSE(rPath->contains(offset));
    }
    for (const auto& offset : cIncludes) {
        EXPECT_TRUE(cPath->contains(offset));
    }
    for (const auto& offset : cExcludes) {
        EXPECT_FALSE(cPath->contains(offset));
    }

    // Test various lerp combinations
    auto rc01 = ShapeBorder::lerp(r, c, 0.1);
    auto rc09 = ShapeBorder::lerp(r, c, 0.9);
    auto rBack01 = ShapeBorder::lerp(rc09, r, 0.1);
    auto rBack09 = ShapeBorder::lerp(rc09, r, 0.9);
    auto cBack01 = ShapeBorder::lerp(rc01, c, 0.1);
    auto cBack09 = ShapeBorder::lerp(rc01, c, 0.9);

    auto pathRc01 = static_cast<RoundedRectangleToCircleBorder*>(rc01.get())->getOuterPath(rect);
    auto pathRc09 = static_cast<RoundedRectangleToCircleBorder*>(rc09.get())->getOuterPath(rect);
    auto pathRBack01 = static_cast<RoundedRectangleToCircleBorder*>(rBack01.get())->getOuterPath(rect);
    auto pathRBack09 = static_cast<RoundedRectangleToCircleBorder*>(rBack09.get())->getOuterPath(rect);
    auto pathCBack01 = static_cast<RoundedRectangleToCircleBorder*>(cBack01.get())->getOuterPath(rect);
    auto pathCBack09 = static_cast<RoundedRectangleToCircleBorder*>(cBack09.get())->getOuterPath(rect);

    for (const auto& offset : rIncludes) {
        EXPECT_TRUE(pathRc01->contains(offset));
        EXPECT_TRUE(pathRBack09->contains(offset));
        EXPECT_TRUE(pathCBack01->contains(offset));
    }
    for (const auto& offset : rExcludes) {
        EXPECT_FALSE(pathRc01->contains(offset));
        EXPECT_FALSE(pathRBack09->contains(offset));
        EXPECT_FALSE(pathCBack01->contains(offset));
    }
    for (const auto& offset : cIncludes) {
        EXPECT_TRUE(pathRc09->contains(offset));
        EXPECT_TRUE(pathRBack01->contains(offset));
        EXPECT_TRUE(pathCBack09->contains(offset));
    }
    for (const auto& offset : cExcludes) {
        EXPECT_FALSE(pathRc09->contains(offset));
        EXPECT_FALSE(pathRBack01->contains(offset));
        EXPECT_FALSE(pathCBack09->contains(offset));
    }

    // Test toString
    EXPECT_EQ(ShapeBorder::lerp(r, c, 0.1)->toString(),
              "RoundedRectangleBorder(BorderSide(width: 0.0, style: none), BorderRadius.circular(10.0), 10.0% of the way to being a CircleBorder)");
    EXPECT_EQ(ShapeBorder::lerp(r, c, 0.2)->toString(),
              "RoundedRectangleBorder(BorderSide(width: 0.0, style: none), BorderRadius.circular(10.0), 20.0% of the way to being a CircleBorder)");
}

// Test dimensions with different stroke alignments
TEST_F(RoundedRectangleBorderTest, Dimensions) {
    const RoundedRectangleBorder inside(BorderSide(Color(0xFF000000), 10.0));
    const RoundedRectangleBorder center(BorderSide(Color(0xFF000000), 10.0, BorderStyle::solid, BorderSide::strokeAlignCenter));
    const RoundedRectangleBorder outside(BorderSide(Color(0xFF000000), 10.0, BorderStyle::solid, BorderSide::strokeAlignOutside));

    EXPECT_EQ(*static_cast<EdgeInsets*>(inside.getDimensions().get()), EdgeInsets::all(10.0));
    EXPECT_EQ(*static_cast<EdgeInsets*>(center.getDimensions().get()), EdgeInsets::all(5.0));
    EXPECT_EQ(*static_cast<EdgeInsets*>(outside.getDimensions().get()), EdgeInsets::all(0.0));

    const CircleBorder insideCircle(BorderSide(Color(0xFF000000), 10.0));
    const CircleBorder centerCircle(BorderSide(Color(0xFF000000), 10.0, BorderStyle::solid, BorderSide::strokeAlignCenter));
    const CircleBorder outsideCircle(BorderSide(Color(0xFF000000), 10.0, BorderStyle::solid, BorderSide::strokeAlignOutside));

    EXPECT_EQ(*static_cast<EdgeInsets*>(insideCircle.getDimensions().get()), EdgeInsets::all(10.0));
    EXPECT_EQ(*static_cast<EdgeInsets*>(centerCircle.getDimensions().get()), EdgeInsets::all(5.0));
    EXPECT_EQ(*static_cast<EdgeInsets*>(outsideCircle.getDimensions().get()), EdgeInsets::all(0.0));
}

// Test lerp with different stroke alignments
TEST_F(RoundedRectangleBorderTest, LerpWithDifferentStrokeAlign) {
    auto  rInside = std::make_shared<RoundedRectangleBorder>(BorderSide(Color(0xFF000000), 10.0));
    auto  rOutside = std::make_shared<RoundedRectangleBorder>(BorderSide(Color(0xFF000000), 20.0, BorderStyle::solid, BorderSide::strokeAlignOutside));
    auto rCenter = std::make_shared<RoundedRectangleBorder>(BorderSide(Color(0xFF000000), 15.0, BorderStyle::solid, BorderSide::strokeAlignCenter));

    auto lerped = ShapeBorder::lerp(rInside, rOutside, 0.5);
    EXPECT_EQ(*static_cast<RoundedRectangleBorder*>(lerped.get()), *rCenter);
}

} // namespace keels
