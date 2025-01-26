#include <gtest/gtest.h>
#include "box_fit.h"

namespace keels {
namespace {

void TestZeroAndNegativeSizes(BoxFit fit) {
    FittedSizes result(flutter::Size(0, 0), flutter::Size(0, 0));

    result = applyBoxFit(fit, flutter::Size(-400.0, 2000.0), flutter::Size(100.0, 1000.0));
    EXPECT_EQ(result.source, flutter::Size(0, 0));
    EXPECT_EQ(result.destination, flutter::Size(0, 0));

    result = applyBoxFit(fit, flutter::Size(400.0, -2000.0), flutter::Size(100.0, 1000.0));
    EXPECT_EQ(result.source, flutter::Size(0, 0));
    EXPECT_EQ(result.destination, flutter::Size(0, 0));

    result = applyBoxFit(fit, flutter::Size(400.0, 2000.0), flutter::Size(-100.0, 1000.0));
    EXPECT_EQ(result.source, flutter::Size(0, 0));
    EXPECT_EQ(result.destination, flutter::Size(0, 0));

    result = applyBoxFit(fit, flutter::Size(400.0, 2000.0), flutter::Size(100.0, -1000.0));
    EXPECT_EQ(result.source, flutter::Size(0, 0));
    EXPECT_EQ(result.destination, flutter::Size(0, 0));

    result = applyBoxFit(fit, flutter::Size(0.0, 2000.0), flutter::Size(100.0, 1000.0));
    EXPECT_EQ(result.source, flutter::Size(0, 0));
    EXPECT_EQ(result.destination, flutter::Size(0, 0));

    result = applyBoxFit(fit, flutter::Size(400.0, 0.0), flutter::Size(100.0, 1000.0));
    EXPECT_EQ(result.source, flutter::Size(0, 0));
    EXPECT_EQ(result.destination, flutter::Size(0, 0));

    result = applyBoxFit(fit, flutter::Size(400.0, 2000.0), flutter::Size(0.0, 1000.0));
    EXPECT_EQ(result.source, flutter::Size(0, 0));
    EXPECT_EQ(result.destination, flutter::Size(0, 0));

    result = applyBoxFit(fit, flutter::Size(400.0, 2000.0), flutter::Size(100.0, 0.0));
    EXPECT_EQ(result.source, flutter::Size(0, 0));
    EXPECT_EQ(result.destination, flutter::Size(0, 0));
}

TEST(BoxFitTest, ApplyBoxFit) {
    FittedSizes result(flutter::Size(0, 0), flutter::Size(0, 0));

    result = applyBoxFit(BoxFit::scaleDown, flutter::Size(100.0, 1000.0), flutter::Size(200.0, 2000.0));
    EXPECT_EQ(result.source, flutter::Size(100.0, 1000.0));
    EXPECT_EQ(result.destination, flutter::Size(100.0, 1000.0));

    result = applyBoxFit(BoxFit::scaleDown, flutter::Size(300.0, 3000.0), flutter::Size(200.0, 2000.0));
    EXPECT_EQ(result.source, flutter::Size(300.0, 3000.0));
    EXPECT_EQ(result.destination, flutter::Size(200.0, 2000.0));

    result = applyBoxFit(BoxFit::fitWidth, flutter::Size(2000.0, 400.0), flutter::Size(1000.0, 100.0));
    EXPECT_EQ(result.source, flutter::Size(2000.0, 200.0));
    EXPECT_EQ(result.destination, flutter::Size(1000.0, 100.0));

    result = applyBoxFit(BoxFit::fitWidth, flutter::Size(2000.0, 400.0), flutter::Size(1000.0, 300.0));
    EXPECT_EQ(result.source, flutter::Size(2000.0, 400.0));
    EXPECT_EQ(result.destination, flutter::Size(1000.0, 200.0));

    result = applyBoxFit(BoxFit::fitHeight, flutter::Size(400.0, 2000.0), flutter::Size(100.0, 1000.0));
    EXPECT_EQ(result.source, flutter::Size(200.0, 2000.0));
    EXPECT_EQ(result.destination, flutter::Size(100.0, 1000.0));

    result = applyBoxFit(BoxFit::fitHeight, flutter::Size(400.0, 2000.0), flutter::Size(300.0, 1000.0));
    EXPECT_EQ(result.source, flutter::Size(400.0, 2000.0));
    EXPECT_EQ(result.destination, flutter::Size(200.0, 1000.0));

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