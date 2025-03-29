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

    result = applyBoxFit(BoxFit::SCALE_DOWN, Size(100.0, 1000.0), Size(200.0, 2000.0));
    EXPECT_EQ(result.source, Size(100.0, 1000.0));
    EXPECT_EQ(result.destination, Size(100.0, 1000.0));

    result = applyBoxFit(BoxFit::SCALE_DOWN, Size(300.0, 3000.0), Size(200.0, 2000.0));
    EXPECT_EQ(result.source, Size(300.0, 3000.0));
    EXPECT_EQ(result.destination, Size(200.0, 2000.0));

    result = applyBoxFit(BoxFit::FIT_WIDTH, Size(2000.0, 400.0), Size(1000.0, 100.0));
    EXPECT_EQ(result.source, Size(2000.0, 200.0));
    EXPECT_EQ(result.destination, Size(1000.0, 100.0));

    result = applyBoxFit(BoxFit::FIT_WIDTH, Size(2000.0, 400.0), Size(1000.0, 300.0));
    EXPECT_EQ(result.source, Size(2000.0, 400.0));
    EXPECT_EQ(result.destination, Size(1000.0, 200.0));

    result = applyBoxFit(BoxFit::FIT_HEIGHT, Size(400.0, 2000.0), Size(100.0, 1000.0));
    EXPECT_EQ(result.source, Size(200.0, 2000.0));
    EXPECT_EQ(result.destination, Size(100.0, 1000.0));

    result = applyBoxFit(BoxFit::FIT_HEIGHT, Size(400.0, 2000.0), Size(300.0, 1000.0));
    EXPECT_EQ(result.source, Size(400.0, 2000.0));
    EXPECT_EQ(result.destination, Size(200.0, 1000.0));

    TestZeroAndNegativeSizes(BoxFit::FILL);
    TestZeroAndNegativeSizes(BoxFit::CONTAIN);
    TestZeroAndNegativeSizes(BoxFit::COVER);
    TestZeroAndNegativeSizes(BoxFit::FIT_WIDTH);
    TestZeroAndNegativeSizes(BoxFit::FIT_HEIGHT);
    TestZeroAndNegativeSizes(BoxFit::NONE);
    TestZeroAndNegativeSizes(BoxFit::SCALE_DOWN);
}

} // namespace
} // namespace keels