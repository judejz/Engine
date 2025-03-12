#include "flutter/lib/foundation/basic_types.h"
#include <gtest/gtest.h>

using namespace keels;

TEST(LerpDurationTest, LinearlyInterpolatesBetweenPositiveDurations) {
    auto result = lerpDuration(
        Duration(std::chrono::seconds(1)),
        Duration(std::chrono::seconds(2)),
        0.5
    );
    EXPECT_EQ(result, Duration(std::chrono::milliseconds(1500)));
}

TEST(LerpDurationTest, LinearlyInterpolatesBetweenNegativeDurations) {
    auto result = lerpDuration(
        Duration(std::chrono::seconds(-1)),
        Duration(std::chrono::seconds(-2)),
        0.5
    );
    EXPECT_EQ(result, Duration(std::chrono::milliseconds(-1500)));
}

TEST(LerpDurationTest, LinearlyInterpolatesBetweenPositiveAndNegativeDurations) {
    auto result = lerpDuration(
        Duration(std::chrono::seconds(-1)),
        Duration(std::chrono::seconds(2)),
        0.5
    );
    EXPECT_EQ(result, Duration(std::chrono::milliseconds(500)));
}

TEST(LerpDurationTest, StartsAtFirstDuration) {
    auto result = lerpDuration(
        Duration(std::chrono::seconds(1)),
        Duration(std::chrono::seconds(2)),
        0
    );
    EXPECT_EQ(result, Duration(std::chrono::seconds(1)));
}

TEST(LerpDurationTest, EndsAtSecondDuration) {
    auto result = lerpDuration(
        Duration(std::chrono::seconds(1)),
        Duration(std::chrono::seconds(2)),
        1
    );
    EXPECT_EQ(result, Duration(std::chrono::seconds(2)));
}

TEST(LerpDurationTest, TimeValuesBeyondOneHaveAMultiplierEffect) {
    auto result = lerpDuration(
        Duration(std::chrono::seconds(1)),
        Duration(std::chrono::seconds(2)),
        5
    );
    EXPECT_EQ(result, Duration(std::chrono::seconds(6)));

    result = lerpDuration(
        Duration(std::chrono::seconds(-1)),
        Duration(std::chrono::seconds(-2)),
        5
    );
    EXPECT_EQ(result, Duration(std::chrono::seconds(-6)));
}