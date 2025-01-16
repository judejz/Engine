#include <vector>
#include <chrono>
#include <thread>
#include <gtest/gtest.h>
#include "velocity_tracker.h"
#include "pointer_event.h"

namespace flutter {

// Simulated pointer event data
std::vector<std::shared_ptr<PointerEvent>> velocityEventData = {
    std::make_shared<ConcretePointerEvent>(0),  // Down event
    std::make_shared<ConcretePointerEvent>(1),  // Move event
    std::make_shared<ConcretePointerEvent>(2),  // Move event
    std::make_shared<ConcretePointerEvent>(3),  // Up event
};

// Initialize event data
void initializeEventData() {
    velocityEventData[0]->timeStamp = std::chrono::milliseconds(0);
    velocityEventData[0]->position = Offset(0, 0);
    velocityEventData[0]->kind = PointerDeviceKind::Touch;

    velocityEventData[1]->timeStamp = std::chrono::milliseconds(10);
    velocityEventData[1]->position = Offset(10, 10);
    velocityEventData[1]->kind = PointerDeviceKind::Touch;

    velocityEventData[2]->timeStamp = std::chrono::milliseconds(20);
    velocityEventData[2]->position = Offset(20, 20);
    velocityEventData[2]->kind = PointerDeviceKind::Touch;

    velocityEventData[3]->timeStamp = std::chrono::milliseconds(30);
    velocityEventData[3]->position = Offset(30, 30);
    velocityEventData[3]->kind = PointerDeviceKind::Touch;
}

// Simulated expected velocities
std::vector<Offset> expectedVelocities = {
    Offset(1000, 1000),  // Expected velocity (1000, 1000) pixels/second
    Offset(1000, 1000),  // Expected velocity (1000, 1000) pixels/second
    Offset(1000, 1000),  // Expected velocity (1000, 1000) pixels/second
};

// Function to check if velocity is within tolerance
bool withinTolerance(double actual, double expected) {
    const double kTolerance = 0.01; // Tolerance of 1%
    double diff = (actual - expected) / expected;
    return std::abs(diff) < kTolerance;
}

bool checkVelocity(const Velocity& actual, const Offset& expected) {
    return withinTolerance(actual.pixelsPerSecond.GetX(), expected.GetX()) &&
           withinTolerance(actual.pixelsPerSecond.GetY(), expected.GetY());
}

TEST(VelocityTrackerTest, GivesExpectedResults) {
    initializeEventData();
    VelocityTracker tracker(PointerDeviceKind::Touch);
    int i = 0;
    for (const auto& event : velocityEventData) {
        if (event->timeStamp.count() == 0 || event->timeStamp.count() == 10 || event->timeStamp.count() == 20) {
            tracker.addPosition(Duration(event->timeStamp), event->position);
        }
        if (event->timeStamp.count() == 30) {
            EXPECT_TRUE(checkVelocity(tracker.getVelocity(), expectedVelocities[i]));
            i++;
        }
    }
}

TEST(VelocityTrackerTest, InterruptedVelocityEstimation) {
    initializeEventData();
    VelocityTracker tracker(PointerDeviceKind::Touch);
    std::vector<std::shared_ptr<PointerEvent>> interruptedVelocityEventData = {
        std::make_shared<ConcretePointerEvent>(0),  // Down event
        std::make_shared<ConcretePointerEvent>(1),  // Move event
        std::make_shared<ConcretePointerEvent>(2),  // Move event
        std::make_shared<ConcretePointerEvent>(3),  // Up event
    };

    for (const auto& event : interruptedVelocityEventData) {
        if (event->timeStamp.count() == 0 || event->timeStamp.count() == 10 || event->timeStamp.count() == 20) {
            tracker.addPosition(Duration(event->timeStamp), event->position);
        }
        if (event->timeStamp.count() == 30) {
            EXPECT_TRUE(checkVelocity(tracker.getVelocity(), Offset(1000, 1000)));
        }
    }
}

TEST(VelocityTrackerTest, NoDataVelocityEstimation) {
    VelocityTracker tracker(PointerDeviceKind::Touch);
    EXPECT_EQ(tracker.getVelocity(), Velocity::zero);
}

TEST(VelocityTrackerTest, AssumeZeroVelocityWhenNoRecentSamples) {
    VelocityTracker tracker(PointerDeviceKind::Touch);
    Offset position = Offset::Zero();
    auto time = std::chrono::milliseconds(0);
    const Offset positionDelta = Offset(0, -1);
    const auto durationDelta = std::chrono::seconds(1);

    for (int i = 0; i < 10; i++) {
        position += positionDelta;
        time += durationDelta;
        tracker.addPosition(Duration(time), position);
    }

    // Simulate time passing
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    EXPECT_EQ(tracker.getVelocity().pixelsPerSecond, Offset::Zero());
}

} // namespace flutter