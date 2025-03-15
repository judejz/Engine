#include "flutter/testing/testing.h"
#include "gesture_tester.h"
#include "monodrag.h"
#include "gtest/gtest.h"
#include <chrono>
#include <thread>

namespace keels {
namespace testing {
class MonoDragTest : public ::testing::Test {
protected:
    void SetUp() override {
        // TestWidgetsFlutterBinding::EnsureInitialized();
    }

    void TearDown() override {}

    std::shared_ptr<PointerDownEvent>
    createSimulatedPointerDownEvent(int pointer, double x, double y) {
        return std::make_shared<PointerDownEvent>(
            0,                        // viewId
            0,                        // embedderId
            Duration::Zero(),         // timeStamp
            pointer,                  // pointer
            PointerDeviceKind::TOUCH, // kind
            0,                        // device
            Offset(x, y),             // position
            kPrimaryButton,           // buttons
            false,                    // obscured
            1.0,                      // pressure
            1.0,                      // pressureMin
            1.0,                      // pressureMax
            0.0,                      // distanceMax
            0.0,                      // size
            0.0,                      // radiusMajor
            0.0,                      // radiusMinor
            0.0,                      // radiusMin
            0.0,                      // radiusMax
            0.0,                      // orientation
            0.0                       // tilt
        );
    }

    std::shared_ptr<PointerUpEvent>
    createSimulatedPointerUpEvent(int pointer, double x, double y) {
        return std::make_shared<PointerUpEvent>(
            0,                        // viewId
            0,                        // embedderId
            Duration::Zero(),         // timeStamp
            pointer,                  // pointer
            PointerDeviceKind::TOUCH, // kind
            0,                        // device
            Offset(x, y),             // position
            0,                        // buttons
            false,                    // obscured
            0.0,                      // pressure
            1.0,                      // pressureMin
            1.0,                      // pressureMax
            0.0,                      // distance
            0.0,                      // distanceMax
            0.0,                      // size
            0.0,                      // radiusMajor
            0.0,                      // radiusMinor
            0.0,                      // radiusMin
            0.0,                      // radiusMax
            0.0,                      // orientation
            0.0                       // tilt
        );
    }
};

TEST_F(MonoDragTest, acceptGestureToleratesANullLastPendingEventTimestamp) {
    VerticalDragGestureRecognizer recognizer;
    auto hours = std::chrono::hours(24 * 10); // 10 day
    auto tenDay =
        std::chrono::duration_cast<std::chrono::milliseconds>(hours).count();
    PointerDownEvent event = PointerDownEvent(0,                // viewId
                                              0,                // embedderId
                                              Duration(tenDay), // timeStamp
                                              0,                // pointer
                                              PointerDeviceKind::TOUCH, // kind
                                              0,              // device
                                              Offset::zero,   // position
                                              kPrimaryButton, // buttons
                                              true,           // obscured
                                              1.0,            // pressure
                                              1.0,            // pressureMin
                                              1.0,            // pressureMax
                                              0.0,            // distanceMax
                                              0.0,            // size
                                              0.0,            // radiusMajor
                                              0.0,            // radiusMinor
                                              0.0,            // radiusMin
                                              0.0,            // radiusMax
                                              0.0,            // orientation
                                              0.0             // tilt
    );

    EXPECT_EQ(recognizer.debugLastPendingEventTimestamp(), std::nullopt);
    recognizer.addAllowedPointer(event);

#ifndef NDEBUG
    EXPECT_EQ(
        recognizer.debugLastPendingEventTimestamp().value().inMicroseconds(),
        event.getTimeStamp().inMicroseconds());
#endif

    recognizer.acceptGesture(event.getPointer());
    EXPECT_EQ(recognizer.debugLastPendingEventTimestamp(), std::nullopt);

    recognizer.rejectGesture(event.getPointer());
    EXPECT_EQ(recognizer.debugLastPendingEventTimestamp(), std::nullopt);

    recognizer.acceptGesture(event.getPointer());
    EXPECT_EQ(recognizer.debugLastPendingEventTimestamp(), std::nullopt);
}

TEST_F(
    MonoDragTest,
    doNotCrashOnUpEventForAPendingPointerAfterWinningArenaForAnotherPointer) {
    VerticalDragGestureRecognizer v;
    v.onStart = [](const DragStartDetails &details) {};
    HorizontalDragGestureRecognizer h;
    h.onStart = [](const DragStartDetails &details) {};

    std::shared_ptr<PointerDownEvent> down90 =
        createSimulatedPointerDownEvent(90, 10.0, 10.0);
    std::shared_ptr<PointerUpEvent> up90 =
        createSimulatedPointerUpEvent(90, 10.0, 10.0);
    std::shared_ptr<PointerDownEvent> down91 =
        createSimulatedPointerDownEvent(91, 20.0, 20.0);
    std::shared_ptr<PointerUpEvent> up91 =
        createSimulatedPointerUpEvent(91, 20.0, 20.0);

    v.addPointer(*down90);
    GestureBinding::getInstance().gestureArena.close(down90->getPointer());
    h.addPointer(*down91);
    v.addPointer(*down91);
    GestureBinding::getInstance().gestureArena.close(down91->getPointer());
    GestureTester tester;
    tester.async_flushMicrotasks();

    GestureBinding::getInstance().handleEvent(
        up90,
        HitTestEntry<HitTestTarget>(std::make_unique<MockHitTestTarget>()));
    GestureBinding::getInstance().handleEvent(
        up91,
        HitTestEntry<HitTestTarget>(std::make_unique<MockHitTestTarget>()));
}

TEST_F(
    MonoDragTest,
    DragGestureRecognizerShouldNotDispatchDragCallbacksWhenWinsArenaAndThresholdNotMet) {
    GTEST_SKIP() << "need to be fixed!";
    // VerticalDragGestureRecognizer verticalDrag;
    // std::vector<std::string> dragCallbacks;

    // verticalDrag.onlyAcceptDragOnThreshold = true;
    // verticalDrag.onStart = [&dragCallbacks](const DragStartDetails &details)
    // {
    //     dragCallbacks.push_back("onStart");
    // };
    // verticalDrag.onUpdate = [&dragCallbacks](const DragUpdateDetails
    // &details) {
    //     dragCallbacks.push_back("onUpdate");
    // };
    // verticalDrag.onEnd = [&dragCallbacks](const DragEndDetails &details) {
    //     dragCallbacks.push_back("onEnd");
    // };

    // auto down1 = createSimulatedPointerDownEvent(6, 10.0f, 10.0f);
    // auto up1 = createSimulatedPointerUpEvent(6, 10.0f, 10.0f);

    // verticalDrag.addPointer(*down1);
    // GestureBinding::getInstance().gestureArena.close(down1->getPointer());
    // GestureBinding::getInstance().handleEvent(
    //     down1,
    //     HitTestEntry<HitTestTarget>(std::make_unique<MockHitTestTarget>()));
    // GestureBinding::getInstance().handleEvent(
    //     up1,
    //     HitTestEntry<HitTestTarget>(std::make_unique<MockHitTestTarget>()));

    // std::cout << "Drag callbacks: " << dragCallbacks.size() <<
    // dragCallbacks[0]
    //           << std::endl;
    // EXPECT_TRUE(dragCallbacks.empty());

    // verticalDrag.dispose();
    // dragCallbacks.clear();
}

TEST_F(
    MonoDragTest,
    DragGestureRecognizerShouldDispatchDragCallbacksWhenItWinsTheArenaIfOnlyAcceptDragOnThresholdIsFalseAndTheThresholdHasNotBeenMet) {
    VerticalDragGestureRecognizer verticalDrag;
    std::vector<std::string> dragCallbacks;

    verticalDrag.onlyAcceptDragOnThreshold = false;
    verticalDrag.onStart = [&dragCallbacks](const DragStartDetails &details) {
        dragCallbacks.push_back("onStart");
    };
    verticalDrag.onUpdate = [&dragCallbacks](const DragUpdateDetails &details) {
        dragCallbacks.push_back("onUpdate");
    };
    verticalDrag.onEnd = [&dragCallbacks](const DragEndDetails &details) {
        dragCallbacks.push_back("onEnd");
    };

    const std::shared_ptr<PointerDownEvent> down1 =
        createSimulatedPointerDownEvent(6, 10.0, 10.0);
    const std::shared_ptr<PointerUpEvent> up1 =
        createSimulatedPointerUpEvent(6, 10.0, 10.0);

    verticalDrag.addPointer(*down1);
    GestureTester tester;
    tester.closeArena(down1->getPointer());
    tester.route(down1);
    tester.route(up1);

    EXPECT_FALSE(dragCallbacks.empty());
    // EXPECT_EQ(dragCallbacks, std::vector<std::string>{"onStart", "onEnd"});
    EXPECT_EQ(dragCallbacks[0] == "onStart", true);
    EXPECT_EQ(dragCallbacks[1] == "onEnd", true);

    verticalDrag.dispose();
    dragCallbacks.clear();
}

class MonoDragTest_2 : public ::testing::Test {
protected:
    void SetUp() override {
        primaryRecognizer = HorizontalDragGestureRecognizer(
            DragStartBehavior::start, MultitouchDragStrategy::latestPointer,
            DragGestureRecognizer::defaultBuilder, false, std::nullopt,
            std::nullopt,
            [](int buttons) { return buttons == kPrimaryButton; });
        primaryRecognizer.onStart = [&](const DragStartDetails &details) {
            recognized.push_back("onStartPrimary");
        };

        secondaryRecognizer = HorizontalDragGestureRecognizer(
            DragStartBehavior::start, MultitouchDragStrategy::latestPointer,
            DragGestureRecognizer::defaultBuilder, false, std::nullopt,
            std::nullopt,
            [](int buttons) { return buttons == kPrimaryButton; });
        secondaryRecognizer.onStart = [&](const DragStartDetails &details) {
            recognized.push_back("onStartSecondary");
        };
    }

    void TearDown() override {
        recognized.clear();
        primaryRecognizer.dispose();
        secondaryRecognizer.dispose();
    }

    std::shared_ptr<PointerDownEvent>
    createSimulatedPointerDownEvent(int pointer, double x, double y) {
        return std::make_shared<PointerDownEvent>(
            0,                        // viewId
            0,                        // embedderId
            Duration::Zero(),         // timeStamp
            pointer,                  // pointer
            PointerDeviceKind::TOUCH, // kind
            0,                        // device
            Offset(x, y),             // position
            kPrimaryButton,           // buttons
            false,                    // obscured
            1.0,                      // pressure
            1.0,                      // pressureMin
            1.0,                      // pressureMax
            0.0,                      // distanceMax
            0.0,                      // size
            0.0,                      // radiusMajor
            0.0,                      // radiusMinor
            0.0,                      // radiusMin
            0.0,                      // radiusMax
            0.0,                      // orientation
            0.0                       // tilt
        );
    }

    std::shared_ptr<PointerDownEvent>
    createSimulatedPointerDownEventWithButtons(int pointer, double x, double y,
                                               int buttons) {
        return std::make_shared<PointerDownEvent>(
            0,                        // viewId
            0,                        // embedderId
            Duration::Zero(),         // timeStamp
            pointer,                  // pointer
            PointerDeviceKind::TOUCH, // kind
            0,                        // device
            Offset(x, y),             // position
            buttons,                  // buttons
            false,                    // obscured
            1.0,                      // pressure
            1.0,                      // pressureMin
            1.0,                      // pressureMax
            0.0,                      // distanceMax
            0.0,                      // size
            0.0,                      // radiusMajor
            0.0,                      // radiusMinor
            0.0,                      // radiusMin
            0.0,                      // radiusMax
            0.0,                      // orientation
            0.0                       // tilt
        );
    }
    std::vector<std::string> recognized;
    HorizontalDragGestureRecognizer primaryRecognizer;
    HorizontalDragGestureRecognizer secondaryRecognizer;
};

TEST_F(MonoDragTest_2, PrimaryButtonWorks) {
    // GTEST_SKIP() << "need to be fixed!";
    const std::shared_ptr<PointerDownEvent> down1 =
        createSimulatedPointerDownEvent(6, 10.0, 10.0);
    primaryRecognizer.addPointer(*down1);
    secondaryRecognizer.addPointer(*down1);
    GestureTester tester;
    tester.closeArena(down1->getPointer());
    tester.route(down1);
    std::cout << "Drag callbacks: " << recognized.size() << std::endl;
    ASSERT_EQ(recognized.size() == 1, true);
    ASSERT_EQ(recognized[0], "onStartPrimary");
}

TEST_F(MonoDragTest_2, SecondaryButtonWorks) {
    // GTEST_SKIP() << "need to be fixed!";
    const std::shared_ptr<PointerDownEvent> down1 =
        createSimulatedPointerDownEventWithButtons(6, 10.0, 10.0,
                                                   kSecondaryMouseButton);

    primaryRecognizer.addPointer(*down1);
    secondaryRecognizer.addPointer(*down1);
    GestureTester tester;
    tester.closeArena(down1->getPointer());
    tester.route(down1);
    std::cout << "Drag callbacks: " << recognized.size() << std::endl;
    ASSERT_EQ(recognized.size() == 1, true);
    ASSERT_EQ(recognized[0], "onStartSecondary");
}
} // namespace testing
} // namespace keels