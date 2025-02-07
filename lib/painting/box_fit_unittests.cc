#include <gtest/gtest.h>
#include "box_fit.h"

namespace keels {
namespace {

void TestZeroAndNegativeSizes(BoxFit fit) {
    FittedSizes result(Size(0, 0), Size(0, 0));

    result = applyBoxFit(fit, Size(-400.0, 2000.0), Size(100.0, 1000.0));
    EXPECT_EQ(result.source, Size(0, 0));
    EXPECT_EQ(result.destination, Size(0, 0));

    result = applyBoxFit(fit, Size(400.0, -2000.0), Size(100.0, 1000.0));
    EXPECT_EQ(result.source, Size(0, 0));
    EXPECT_EQ(result.destination, Size(0, 0));

    result = applyBoxFit(fit, Size(400.0, 2000.0), Size(-100.0, 1000.0));
    EXPECT_EQ(result.source, Size(0, 0));
    EXPECT_EQ(result.destination, Size(0, 0));

    result = applyBoxFit(fit, Size(400.0, 2000.0), Size(100.0, -1000.0));
    EXPECT_EQ(result.source, Size(0, 0));
    EXPECT_EQ(result.destination, Size(0, 0));

    result = applyBoxFit(fit, Size(0.0, 2000.0), Size(100.0, 1000.0));
    EXPECT_EQ(result.source, Size(0, 0));
    EXPECT_EQ(result.destination, Size(0, 0));

    result = applyBoxFit(fit, Size(400.0, 0.0), Size(100.0, 1000.0));
    EXPECT_EQ(result.source, Size(0, 0));
    EXPECT_EQ(result.destination, Size(0, 0));

    result = applyBoxFit(fit, Size(400.0, 2000.0), Size(0.0, 1000.0));
    EXPECT_EQ(result.source, Size(0, 0));
    EXPECT_EQ(result.destination, Size(0, 0));

    result = applyBoxFit(fit, Size(400.0, 2000.0), Size(100.0, 0.0));
    EXPECT_EQ(result.source, Size(0, 0));
    EXPECT_EQ(result.destination, Size(0, 0));
}

TEST(BoxFitTest, ApplyBoxFit) {
    FittedSizes result(Size(0, 0), Size(0, 0));

    result = applyBoxFit(BoxFit::scaleDown, Size(100.0, 1000.0), Size(200.0, 2000.0));
    EXPECT_EQ(result.source, Size(100.0, 1000.0));
    EXPECT_EQ(result.destination, Size(100.0, 1000.0));

    result = applyBoxFit(BoxFit::scaleDown, Size(300.0, 3000.0), Size(200.0, 2000.0));
    EXPECT_EQ(result.source, Size(300.0, 3000.0));
    EXPECT_EQ(result.destination, Size(200.0, 2000.0));

    result = applyBoxFit(BoxFit::fitWidth, Size(2000.0, 400.0), Size(1000.0, 100.0));
    EXPECT_EQ(result.source, Size(2000.0, 200.0));
    EXPECT_EQ(result.destination, Size(1000.0, 100.0));

    result = applyBoxFit(BoxFit::fitWidth, Size(2000.0, 400.0), Size(1000.0, 300.0));
    EXPECT_EQ(result.source, Size(2000.0, 400.0));
    EXPECT_EQ(result.destination, Size(1000.0, 200.0));

    result = applyBoxFit(BoxFit::fitHeight, Size(400.0, 2000.0), Size(100.0, 1000.0));
    EXPECT_EQ(result.source, Size(200.0, 2000.0));
    EXPECT_EQ(result.destination, Size(100.0, 1000.0));

    result = applyBoxFit(BoxFit::fitHeight, Size(400.0, 2000.0), Size(300.0, 1000.0));
    EXPECT_EQ(result.source, Size(400.0, 2000.0));
    EXPECT_EQ(result.destination, Size(200.0, 1000.0));

    TestZeroAndNegativeSizes(BoxFit::fill);
    TestZeroAndNegativeSizes(BoxFit::contain);
    TestZeroAndNegativeSizes(BoxFit::cover);
    TestZeroAndNegativeSizes(BoxFit::fitWidth);
    TestZeroAndNegativeSizes(BoxFit::fitHeight);
    TestZeroAndNegativeSizes(BoxFit::none);
    TestZeroAndNegativeSizes(BoxFit::scaleDown);
}

} // namespace
} // namespace keels