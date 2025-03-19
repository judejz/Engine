#include <gtest/gtest.h>
#include <cmath>
#include <vector>
#include "curves.h"

namespace keels {

constexpr double kEpsilon = 1e-5;

// TODO: toString override
// TEST(CurvesTest, ToStringDescriptions) {
//     EXPECT_EQ(Linear().toString(), "Linear");
//     EXPECT_EQ(SawTooth(3).toString(), "SawTooth(3)");
//     EXPECT_EQ(Interval(0.25, 0.75).toString(), "Interval(0.25->0.75)");
//     EXPECT_EQ(Interval(0.25, 0.75, Cubic(0.42, 0.0, 0.58, 1.0)).toString(), 
//              "Interval(0.25->0.75) with Cubic(0.42, 0.0, 0.58, 1.0)");
// }

TEST(CurvesTest, FlippedCurveBehavior) {
    Cubic original(0.3, 0.0, 0.7, 1.0);
    FlippedCurve flipped(original);

    EXPECT_NEAR(flipped.transform(0.0), 0.0, kEpsilon);
    EXPECT_EQ(flipped.transform(0.5), original.transform(0.5));
    EXPECT_NEAR(flipped.transform(1.0), 1.0, kEpsilon);
}

// TEST(CurvesTest, IntervalBehavior) {
//     Interval step(0, 1);
//     EXPECT_DOUBLE_EQ(step.transform(0.0), 0);
//     EXPECT_DOUBLE_EQ(step.transform(0.5), 0.5);
//     EXPECT_DOUBLE_EQ(step.transform(1.0), 1);
//     EXPECT_DOUBLE_EQ(step.transform(1.5), 1);
// }

TEST(CurvesTest, ThresholdBehavior) {
    Threshold step(0.25);
    EXPECT_DOUBLE_EQ(step.transform(0.0), 0.0);
    EXPECT_DOUBLE_EQ(step.transform(0.24), 0.0);
    EXPECT_DOUBLE_EQ(step.transform(0.25), 1.0);
    EXPECT_DOUBLE_EQ(step.transform(1.0), 1.0);
}

TEST(CurvesTest, SawToothBehavior) {
    SawTooth step(5);
    EXPECT_DOUBLE_EQ(step.transform(0.0), 0.0);
    EXPECT_DOUBLE_EQ(step.transform(0.25), 0.25);
    EXPECT_DOUBLE_EQ(step.transform(1.0), 0.0);
}

void AssertMaximumSlope(const Curve& curve, double maxSlope) {
    const double delta = 0.005;
    for (double t = 0.0; t < 1.0 - delta; t += delta) {
        const double y1 = curve.transform(t);
        const double y2 = curve.transform(t + delta);
        ASSERT_LT(std::abs(y2 - y1), delta * maxSlope)
            << "Discontinuity detected at t=" << t 
            << " in " << curve.toString();
    }
}

TEST(CurvesTest, ContinuityValidation) {
    AssertMaximumSlope(Linear(), 1.01);
    AssertMaximumSlope(Cubic(0.0, 0.0, 1.0, 1.0), 1.5);
    AssertMaximumSlope(BounceOutCurve(), 20.0);
    AssertMaximumSlope(ElasticOutCurve(), 20.0);
}

TEST(CurvesTest, BounceBounds) {
    auto CheckBounds = [](const Curve& curve) {
        for (double t = 0.0; t <= 1.0; t += 0.1) {
            const double value = curve.transform(t);
            ASSERT_GE(value, 0.0 - kEpsilon);
            ASSERT_LE(value, 1.0 + kEpsilon);
        }
    };

    CheckBounds(BounceInCurve());
    CheckBounds(BounceOutCurve());
    CheckBounds(BounceInOutCurve());
}

TEST(CurvesTest, ElasticOvershoot) {
    auto CheckElastic = [](const Curve& curve, bool expectUnder, bool expectOver) {
        double minVal = 1.0;
        double maxVal = 0.0;
        for (double t = 0.0; t <= 1.0; t += 0.01) {
            const double value = curve.transform(t);
            minVal = std::min(minVal, value);
            maxVal = std::max(maxVal, value);
        }
        if (expectUnder) EXPECT_LT(minVal, 0.0 - kEpsilon);
        if (expectOver) EXPECT_GT(maxVal, 1.0 + kEpsilon);
    };

    CheckElastic(ElasticInCurve(), true, false);
    CheckElastic(ElasticOutCurve(), false, true);
    CheckElastic(ElasticInOutCurve(), true, true);
}

TEST(CurvesTest, EdgeCasesHandling) {
    // edge value
    EXPECT_DOUBLE_EQ(Linear().transform(0.0), 0.0);
    EXPECT_DOUBLE_EQ(Linear().transform(1.0), 1.0);

    // TODO: exception input verification
    // EXPECT_THROW(Linear().transform(-0.1), std::invalid_argument);
    // EXPECT_THROW(Linear().transform(1.1), std::invalid_argument);
}


// TODO: CatmullRomCurve::transformIntelval not correct
// TEST(CurvesTest, CatmullRomValidation) {
//     // basical Catmull-Rom curve test
//     const std::vector<Offset> points = {
//         {0.2, 0.25}, {0.33, 0.25}, {0.5, 1.0}, {0.8, 0.75}
//     };
    
//     CatmullRomCurve2D curve2D(points);
//     EXPECT_NEAR(curve2D.transform(0.5).dx(), 0.5, 0.01);
//     EXPECT_NEAR(curve2D.transform(0.5).dy(), 1.0, 0.01);

//     // TODO: illegal input test
//     // EXPECT_THROW(CatmullRomCurve2D({}), std::invalid_argument);
//     // EXPECT_THROW(CatmullRomCurve2D({{0.5, 0.5}, {0.4, 0.5}}), std::invalid_argument);
// }

}   // namespace keels