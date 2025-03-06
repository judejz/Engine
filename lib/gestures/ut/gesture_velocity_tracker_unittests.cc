/*
 * Copyright 2014 The Flutter Authors. All rights reserved.
 * Use of this source code is governed by a BSD-style license that can be
 * found in the LICENSE file.
 */

 #include "gtest/gtest.h"
 #include "velocity_tracker.h"
 #include "ut/gesture_velocity_tracker_data.h"
namespace keels {
namespace {

constexpr double kTolerance = 0.001; // Within 0.1% of expected value

bool WithinTolerance(double actual, double expected) {
    double diff = (actual - expected) / expected;
    return std::abs(diff) < kTolerance;
}

bool CheckVelocity(const Velocity& actual, const Offset& expected) {
    return WithinTolerance(actual.pixelsPerSecond.dx(), expected.dx()) &&
           WithinTolerance(actual.pixelsPerSecond.dy(), expected.dy());
}

class VelocityTrackerTest : public testing::Test {
protected:
    void SetUp() override {
        tracker_ = std::make_unique<VelocityTracker>(PointerDeviceKind::TOUCH);
    }

    std::unique_ptr<VelocityTracker> tracker_;
    size_t index_ = 0;
    const std::vector<Offset> expected_ = {
        {219.59280094228163, 1304.701682306001},
        {355.71046950050845, 967.2112857054104},
        {12.657970884022308, -36.90447839251946},
        {714.1399654786744, -2561.534447931869},
        {-19.668121066218564, -2910.105747052462},
        {646.8690114934209, 2976.977762577527},
        {396.6988447819592, 2106.225572911095},
        {298.31594440044495, -3660.8315955215294},
        {-1.7334232785165882, -3288.13174127454},
        {384.6361280392334, -2645.6612524779835},
        {176.37900397918557, 2711.2542876273264},
        {396.9328560260098, 4280.651578291764},
        {-71.51939428321249, 3716.7385187526947}
    };
};

TEST_F(VelocityTrackerTest, ExpectedResults) {
    for (const auto& event : velocityEventData) {
        if (event->getType() == PointerEventType::kPointerDown || event->getType() == PointerEventType::kTransPointerDown || 
            event->getType() == PointerEventType::kPointerMove || event->getType() == PointerEventType::kTransPointerMove) {
            tracker_->addPosition(event->getTimeStamp(), event->getPosition());
        }
        if (event->getType() == PointerEventType::kPointerUp || event->getType() == PointerEventType::kTransPointerUp) {
            EXPECT_TRUE(CheckVelocity(tracker_->getVelocity(), expected_[index_]));
            index_++;
        }
    }
}

TEST_F(VelocityTrackerTest, VelocityControl) {
   const Velocity velocity1(Offset(7.0, 0.0));
   const Velocity velocity2(Offset(12.0, 0.0));
   EXPECT_EQ(velocity1, Velocity(Offset(7.0, 0.0)));
   EXPECT_FALSE(velocity1 == velocity2);
   EXPECT_EQ(velocity2 - velocity1, Velocity(Offset(5.0, 0.0)));
   EXPECT_EQ((-velocity1).pixelsPerSecond, Offset(-7.0, 0.0));
   EXPECT_EQ(velocity1 + velocity2, Velocity(Offset(19.0, 0.0)));
   EXPECT_NE(velocity1.getHashCode(), velocity2.getHashCode());
   std::string desp = velocity1.toString();
   EXPECT_TRUE(desp.find('\n') == std::string::npos);
}

// TODO CheckVelocity failed
TEST_F(VelocityTrackerTest, InterruptedVelocityEstimation) {
    VelocityTracker tracker(PointerDeviceKind::TOUCH);
    for (const auto& event : interruptedVelocityEventData) {
        if (event->getType() == PointerEventType::kPointerDown || event->getType() == PointerEventType::kTransPointerDown || 
            event->getType() == PointerEventType::kPointerMove || event->getType() == PointerEventType::kTransPointerMove) {
            tracker.addPosition(event->getTimeStamp(), event->getPosition());
        }
        if (event->getType() == PointerEventType::kPointerUp || event->getType() == PointerEventType::kTransPointerUp) {
            EXPECT_TRUE(CheckVelocity(tracker.getVelocity(), Offset(649.5, 3890.3)));
        }
    }
}
 
TEST_F(VelocityTrackerTest, NoDataVelocityEstimation) {
    VelocityTracker tracker(PointerDeviceKind::TOUCH);
    EXPECT_EQ(tracker.getVelocity(), Velocity::zero);
}

// TODO depends on try-catch block
TEST_F(VelocityTrackerTest, ThrowWhenNoPoints) {
    IOSScrollViewFlingVelocityTracker tracker(PointerDeviceKind::TOUCH);
    // EXPECT_THROW(tracker.GetVelocity(), std::logic_error);
    // expect(exception?.toString(), contains('at least 1 point'));
}

// TODO depends on try-catch block
TEST_F(VelocityTrackerTest, ThrowWhenTimeGoesBackward) {
    IOSScrollViewFlingVelocityTracker tracker(PointerDeviceKind::TOUCH);
    tracker.addPosition(Duration(3600 * 1000000LL), Offset::zero);
    // tracker.getVelocity();
    // expect(exception?.toString(), contains('has a smaller timestamp'));
}

TEST_F(VelocityTrackerTest, NoThrowWhenMoreThanOnePoint) {
    IOSScrollViewFlingVelocityTracker tracker(PointerDeviceKind::TOUCH);
    Offset position = Offset::zero;
    Duration time = Duration::Zero();
    const Offset delta(0, -1);
    const Duration duration(10000000LL); // microseconds

    for (int i = 0; i < 5; ++i) {
        position = position + delta;
        time = time + duration;
        tracker.addPosition(time, position);
        // TODO expect no exception
        // tracker.getVelocity();
    }
}

TEST_F(VelocityTrackerTest, ConsistentVelocityEstimate) {
    IOSScrollViewFlingVelocityTracker tracker(PointerDeviceKind::TOUCH);
    Offset position = Offset::zero;
    Duration time = Duration::Zero();
    const Offset delta(0, -1);
    const Duration duration(1000000LL); // 1 second

    for (int i = 0; i < 10; ++i) {
        position = position + delta;
        time = time + duration;
        tracker.addPosition(time, position); 
        if (i >= 3) {
            EXPECT_EQ(tracker.getVelocity().pixelsPerSecond, delta);
        }
    }
}

TEST_F(VelocityTrackerTest, ZeroVelocityAfterSettleBase) {
    VelocityTracker tracker(PointerDeviceKind::TOUCH);
    Offset position = Offset::zero;
    Duration time = Duration::Zero();
    const Offset delta(0, -1);
    const Duration duration(1000000LL); // 1 second

    for (int i = 0; i < 10; ++i) {
        position = position + delta;
        time = time + duration;
        tracker.addPosition(time, position);
    }

    // Simulate settle delay
    std::this_thread::sleep_for(std::chrono::seconds(1));
    EXPECT_EQ(tracker.getVelocity().pixelsPerSecond, Offset::zero);
}

TEST_F(VelocityTrackerTest, ZeroVelocityAfterSettleIOS) {
    IOSScrollViewFlingVelocityTracker tracker(PointerDeviceKind::TOUCH);
    Offset position = Offset::zero;
    Duration time = Duration::Zero();
    const Offset delta(0, -1);
    const Duration duration(1000000LL); // 1 second

    for (int i = 0; i < 10; ++i) {
        position = position + delta;
        time = time + duration;
        tracker.addPosition(time, position);
    }

    // Simulate settle delay
    std::this_thread::sleep_for(std::chrono::seconds(1));
    EXPECT_EQ(tracker.getVelocity().pixelsPerSecond, Offset::zero);
}

TEST_F(VelocityTrackerTest, ZeroVelocityAfterSettleMacOS) {
    MacOSScrollViewFlingVelocityTracker tracker(PointerDeviceKind::TOUCH);
    Offset position = Offset::zero;
    Duration time = Duration::Zero();
    const Offset delta(0, -1);
    const Duration duration(1000000LL); // 1 second

    for (int i = 0; i < 10; ++i) {
        position = position + delta;
        time = time + duration;
        tracker.addPosition(time, position);
    }

    // Simulate settle delay
    std::this_thread::sleep_for(std::chrono::seconds(1));
    EXPECT_EQ(tracker.getVelocity().pixelsPerSecond, Offset::zero);
}

} // namespace
} // namespace keels