#include <gtest/gtest.h>
#include <string>
#include <limits>
#include "box.h"

using namespace keels;

TEST(BoxConstraintsTest, ToString) {
    EXPECT_NE(BoxConstraints::expand(std::nullopt, std::nullopt).toString().find("biggest"), std::string::npos);
    EXPECT_NE(BoxConstraints().toString().find("unconstrained"), std::string::npos);
    double w = 50.0;
    EXPECT_NE(BoxConstraints::tightFor(w).toString().find("minWidth=50"), std::string::npos);
}

TEST(BoxConstraintsTest, CopyWith) {
    const BoxConstraints constraints(3.0, 7.0, 11.0, 17.0);
    BoxConstraints copy = constraints.copyWith(std::nullopt, std::nullopt, std::nullopt, std::nullopt);
    EXPECT_EQ(copy, constraints);

    copy = constraints.copyWith(13.0, 17.0, 111.0, 117.0);
    EXPECT_EQ(copy.minWidth, 13.0);
    EXPECT_EQ(copy.maxWidth, 17.0);
    EXPECT_EQ(copy.minHeight, 111.0);
    EXPECT_EQ(copy.maxHeight, 117.0);
    // [TODO] rely on hashCode method
    // EXPECT_NE(copy.hashCode(), constraints.hashCode());
}

TEST(BoxConstraintsTest, Operators) {
    const BoxConstraints constraints(3.0, 7.0, 11.0, 17.0);
    BoxConstraints copy = constraints * 2.0;
    EXPECT_EQ(copy.minWidth, 6.0);
    EXPECT_EQ(copy.maxWidth, 14.0);
    EXPECT_EQ(copy.minHeight, 22.0);
    EXPECT_EQ(copy.maxHeight, 34.0);
    EXPECT_EQ(copy / 2.0, constraints);

    copy = constraints.integerDivide(2.0);
    EXPECT_EQ(copy.minWidth, 1.0);
    EXPECT_EQ(copy.maxWidth, 3.0);
    EXPECT_EQ(copy.minHeight, 5.0);
    EXPECT_EQ(copy.maxHeight, 8.0);

    copy = constraints % 3.0;
    EXPECT_EQ(copy.minWidth, 0.0);
    EXPECT_EQ(copy.maxWidth, 1.0);
    EXPECT_EQ(copy.minHeight, 2.0);
    EXPECT_EQ(copy.maxHeight, 2.0);
}

TEST(BoxConstraintsTest, Lerp) {
    EXPECT_EQ(BoxConstraints::lerp(nullptr, nullptr, 0.5), nullptr);

    auto constraints = std::make_shared<BoxConstraints>(3.0, 7.0, 11.0, 17.0);
    auto copy = BoxConstraints::lerp(nullptr, constraints, 0.5);
    EXPECT_NEAR(copy->minWidth, 1.5, 1e-5);
    EXPECT_NEAR(copy->maxWidth, 3.5, 1e-5);
    EXPECT_NEAR(copy->minHeight, 5.5, 1e-5);
    EXPECT_NEAR(copy->maxHeight, 8.5, 1e-5);

    copy = BoxConstraints::lerp(constraints, nullptr, 0.5);
    EXPECT_NEAR(copy->minWidth, 1.5, 1e-5);
    EXPECT_NEAR(copy->maxWidth, 3.5, 1e-5);
    EXPECT_NEAR(copy->minHeight, 5.5, 1e-5);
    EXPECT_NEAR(copy->maxHeight, 8.5, 1e-5);

    auto initInst = std::make_shared<BoxConstraints>(13.0, 17.0, 111.0, 117.0);
    copy = BoxConstraints::lerp(initInst, constraints, 0.2);
    EXPECT_NEAR(copy->minWidth, 11.0, 1e-5);
    EXPECT_NEAR(copy->maxWidth, 15.0, 1e-5);
    EXPECT_NEAR(copy->minHeight, 91.0, 1e-5);
    EXPECT_NEAR(copy->maxHeight, 97.0, 1e-5);
}

TEST(BoxConstraintsTest, LerpIdenticalAB) {
    EXPECT_EQ(BoxConstraints::lerp(nullptr, nullptr, 0), nullptr);

    auto constraints = std::make_shared<BoxConstraints>();
    EXPECT_EQ(BoxConstraints::lerp(constraints, constraints, 0.5), constraints);
}

TEST(BoxConstraintsTest, LerpWithUnboundedWidth) {
    auto constraints1 = std::make_shared<BoxConstraints>(std::numeric_limits<double>::infinity(), std::numeric_limits<double>::infinity(), 10.0, 20.0);
    auto constraints2 = std::make_shared<BoxConstraints>(std::numeric_limits<double>::infinity(), std::numeric_limits<double>::infinity(), 20.0, 30.0);
    auto constraints3 = std::make_shared<BoxConstraints>(std::numeric_limits<double>::infinity(), std::numeric_limits<double>::infinity(), 15.0, 25.0);
    EXPECT_EQ(*BoxConstraints::lerp(constraints1, constraints2, 0.5), *constraints3);
}

TEST(BoxConstraintsTest, LerpWithUnboundedHeight) {
    auto constraints1 = std::make_shared<BoxConstraints>(10.0, 20.0, std::numeric_limits<double>::infinity(), std::numeric_limits<double>::infinity());
    auto constraints2 = std::make_shared<BoxConstraints>(20.0, 30.0, std::numeric_limits<double>::infinity(), std::numeric_limits<double>::infinity());
    auto constraints3 = std::make_shared<BoxConstraints>(15.0, 25.0, std::numeric_limits<double>::infinity(), std::numeric_limits<double>::infinity());
    EXPECT_EQ(*BoxConstraints::lerp(constraints1, constraints2, 0.5), *constraints3);
}

// [TODO] throw exception in debug
// TEST(BoxConstraintsTest, LerpFromBoundedToUnbounded) {
//     const BoxConstraints constraints1(std::numeric_limits<double>::infinity(), std::numeric_limits<double>::infinity(),
//                                       std::numeric_limits<double>::infinity(), std::numeric_limits<double>::infinity());
//     const BoxConstraints constraints2(20.0, 30.0, std::numeric_limits<double>::infinity(), std::numeric_limits<double>::infinity());
//     const BoxConstraints constraints3(std::numeric_limits<double>::infinity(), std::numeric_limits<double>::infinity(), 20.0, 30.0);
//     EXPECT_THROW(BoxConstraints::lerp(&constraints1, &constraints2, 0.5), std::invalid_argument);
//     EXPECT_THROW(BoxConstraints::lerp(&constraints1, &constraints3, 0.5), std::invalid_argument);
//     EXPECT_THROW(BoxConstraints::lerp(&constraints2, &constraints3, 0.5), std::invalid_argument);
// }

TEST(BoxConstraintsTest, Normalize) {
    const BoxConstraints constraints(3.0, 2.0, 11.0, 18.0);
    const BoxConstraints copy = constraints.normalize();
    EXPECT_EQ(copy.minWidth, 3.0);
    EXPECT_EQ(copy.maxWidth, 3.0);
    EXPECT_EQ(copy.minHeight, 11.0);
    EXPECT_EQ(copy.maxHeight, 18.0);
}

// [TODO]: ViewConstraints
// TEST(BoxConstraintsTest, FromViewConstraints) {
//     const BoxConstraints unconstrained = BoxConstraints::fromViewConstraints(ViewConstraints());
//     EXPECT_EQ(unconstrained, BoxConstraints());
// 
//     const BoxConstraints constraints = BoxConstraints::fromViewConstraints(ViewConstraints(1, 2, 3, 4));
//     EXPECT_EQ(constraints, BoxConstraints(1, 2, 3, 4));
// }