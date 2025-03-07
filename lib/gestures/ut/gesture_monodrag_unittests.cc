#include <chrono>
#include <thread>
#include "flutter/testing/testing.h"
#include "gesture_tester.h"
#include "monodrag.h"
#include "gtest/gtest.h"

namespace keels {
namespace testing {
class MonoDragTest : public ::testing::Test {
protected:
    void SetUp() override {
        // TestWidgetsFlutterBinding::EnsureInitialized();
    }

    void TearDown() override {}

    std::shared_ptr<PointerDownEvent> createSimulatedPointerDownEvent(int pointer,
                                                                double x,
                                                                double y) {
    return std::make_shared<PointerDownEvent>(
        0,                         // viewId
        0,                         // embedderId
        Duration::Zero(),     // timeStamp
        pointer,                         // pointer
        PointerDeviceKind::TOUCH,  // kind
        0,                         // device
        Offset(x, y),              // position
        kPrimaryButton,            // buttons
        false,                     // obscured
        1.0,                       // pressure
        1.0,                       // pressureMin
        1.0,                       // pressureMax
        0.0,                       // distanceMax
        0.0,                       // size
        0.0,                       // radiusMajor
        0.0,                       // radiusMinor
        0.0,                       // radiusMin
        0.0,                       // radiusMax
        0.0,                       // orientation
        0.0                        // tilt
    );
  }

    std::shared_ptr<PointerUpEvent> createSimulatedPointerUpEvent(int pointer,
                                                              double x,
                                                              double y) {
    return std::make_shared<PointerUpEvent>(0,  // viewId
                                            0,  // embedderId
                                            Duration::Zero(),  // timeStamp
                                            pointer,                      // pointer
                                            PointerDeviceKind::TOUCH,  // kind
                                            0,                         // device
                                            Offset(x, y),  // position
                                            0,             // buttons
                                            false,         // obscured
                                            0.0,           // pressure
                                            1.0,           // pressureMin
                                            1.0,           // pressureMax
                                            0.0,           // distance
                                            0.0,           // distanceMax
                                            0.0,           // size
                                            0.0,           // radiusMajor
                                            0.0,           // radiusMinor
                                            0.0,           // radiusMin
                                            0.0,           // radiusMax
                                            0.0,           // orientation
                                            0.0            // tilt
    );
  }
};

TEST_F(MonoDragTest, acceptGestureToleratesANullLastPendingEventTimestamp) {
    VerticalDragGestureRecognizer recognizer;
    auto hours = std::chrono::hours(24 * 10); // 10 day
    auto tenDay =
        std::chrono::duration_cast<std::chrono::milliseconds>(hours).count();
    PointerDownEvent event =
        PointerDownEvent(0,                // viewId
                                           0,                // embedderId
                                           Duration(tenDay), // timeStamp
                                           0,                // pointer
                                           PointerDeviceKind::TOUCH, // kind
                                           0,                        // device
                                           Offset::zero,             // position
                                           kPrimaryButton,           // buttons
                                           true,                     // obscured
                                           1.0,                      // pressure
                                           1.0, // pressureMin
                                           1.0, // pressureMax
                                           0.0, // distanceMax
                                           0.0, // size
                                           0.0, // radiusMajor
                                           0.0, // radiusMinor
                                           0.0, // radiusMin
                                           0.0, // radiusMax
                                           0.0, // orientation
                                           0.0  // tilt
        );

    EXPECT_EQ(recognizer.debugLastPendingEventTimestamp(), std::nullopt);
    recognizer.addAllowedPointer(event);
    EXPECT_EQ(recognizer.debugLastPendingEventTimestamp().value().inMicroseconds(),
              event.getTimeStamp().inMicroseconds());

    recognizer.acceptGesture(event.getPointer());
    EXPECT_EQ(recognizer.debugLastPendingEventTimestamp(), std::nullopt);

    recognizer.rejectGesture(event.getPointer());
    EXPECT_EQ(recognizer.debugLastPendingEventTimestamp(), std::nullopt);

    recognizer.acceptGesture(event.getPointer());
    EXPECT_EQ(recognizer.debugLastPendingEventTimestamp(), std::nullopt);
}

TEST_F(
    MonoDragTest,
    doNotCrashOnUpEventForAPendingPointerAfterWinningArenaForAnotherPointer)
    {
    VerticalDragGestureRecognizer v;
    v.onStart = [](const DragStartDetails &details) {};
    HorizontalDragGestureRecognizer h;
    h.onStart = [](const DragStartDetails &details) {};

    std::shared_ptr<PointerDownEvent>  down90 =createSimulatedPointerDownEvent(90, 10.0, 10.0);
    std::shared_ptr<PointerUpEvent>  up90 = createSimulatedPointerUpEvent(90, 10.0, 10.0);
    std::shared_ptr<PointerDownEvent>  down91 = createSimulatedPointerDownEvent(91, 20.0, 20.0);
    std::shared_ptr<PointerUpEvent>  up91= createSimulatedPointerUpEvent(91, 20.0, 20.0);

    v.addPointer(*down90);
    GestureBinding::getInstance()->gestureArena.close(down90->getPointer());
    h.addPointer(*down91);
    v.addPointer(*down91);
    GestureBinding::getInstance()->gestureArena.close(down91->getPointer());

    GestureBinding::getInstance()->handleEvent(
        up90, HitTestEntry(std::make_unique<MockHitTestTarget>()));
    GestureBinding::getInstance()->handleEvent(
        up91, HitTestEntry(std::make_unique<MockHitTestTarget>()));
}

// TEST_F(
//     MonoDragTest,
//     DragGestureRecognizerShouldNotDispatchDragCallbacksWhenItWinsTheArenaIfOnlyAcceptDragOnThresholdIsTrueAndTheThresholdHasNotBeenMet)
//     { VerticalDragGestureRecognizer verticalDrag; std::vector<std::string>
//     dragCallbacks; verticalDrag.set_only_accept_drag_on_threshold(true);
//     verticalDrag.set_on_start(
//         [&dragCallbacks](const DragStartDetails &details) {
//             dragCallbacks.push_back("onStart");
//         });
//     verticalDrag.set_on_update(
//         [&dragCallbacks](const DragUpdateDetails &details) {
//             dragCallbacks.push_back("onUpdate");
//         });
//     verticalDrag.set_on_end([&dragCallbacks](const DragEndDetails &details) {
//         dragCallbacks.push_back("onEnd");
//     });

//     const PointerDownEvent down1(6, Offset(10.0, 10.0));
//     const PointerUpEvent up1(6, Offset(10.0, 10.0));

//     GestureTester tester;
//     verticalDrag.add_pointer(down1);
//     tester.closeArena(down1.pointer());
//     tester.route(down1);
//     tester.route(up1);
//     EXPECT_TRUE(dragCallbacks.empty());
//     verticalDrag.dispose();
//     dragCallbacks.clear();
// }

// TEST_F(
//     MonoDragTest,
//     DragGestureRecognizerShouldDispatchDragCallbacksWhenItWinsTheArenaIfOnlyAcceptDragOnThresholdIsFalseAndTheThresholdHasNotBeenMet)
//     { VerticalDragGestureRecognizer verticalDrag; std::vector<std::string>
//     dragCallbacks; verticalDrag.set_only_accept_drag_on_threshold(false);
//     verticalDrag.set_on_start(
//         [&dragCallbacks](const DragStartDetails &details) {
//             dragCallbacks.push_back("onStart");
//         });
//     verticalDrag.set_on_update(
//         [&dragCallbacks](const DragUpdateDetails &details) {
//             dragCallbacks.push_back("onUpdate");
//         });
//     verticalDrag.set_on_end([&dragCallbacks](const DragEndDetails &details) {
//         dragCallbacks.push_back("onEnd");
//     });

//     const PointerDownEvent down1(6, Offset(10.0, 10.0));
//     const PointerUpEvent up1(6, Offset(10.0, 10.0));

//     GestureTester tester;
//     verticalDrag.add_pointer(down1);
//     tester.closeArena(down1.pointer());
//     tester.route(down1);
//     tester.route(up1);
//     EXPECT_FALSE(dragCallbacks.empty());
//     EXPECT_EQ(dragCallbacks, std::vector<std::string>{"onStart", "onEnd"});
//     verticalDrag.dispose();
//     dragCallbacks.clear();
// }

// class MonoDragTest : public ::testing::Test {
// protected:
//     void SetUp() override {
//         primaryRecognizer =
//         std::make_unique<HorizontalDragGestureRecognizer>(
//             [this](int buttons) { return kPrimaryButton == buttons; });
//         primaryRecognizer->set_on_start(
//             [&recognized](const DragStartDetails &details) {
//                 recognized.push_back("onStartPrimary");
//             });

//         secondaryRecognizer =
//         std::make_unique<HorizontalDragGestureRecognizer>(
//             [this](int buttons) { return kSecondaryButton == buttons; });
//         secondaryRecognizer->set_on_start(
//             [&recognized](const DragStartDetails &details) {
//                 recognized.push_back("onStartSecondary");
//             });
//     }

//     void TearDown() override {
//         recognized.clear();
//         primaryRecognizer.reset();
//         secondaryRecognizer.reset();
//     }

//     std::vector<std::string> recognized;
//     std::unique_ptr<HorizontalDragGestureRecognizer> primaryRecognizer;
//     std::unique_ptr<HorizontalDragGestureRecognizer> secondaryRecognizer;
// };

// TEST_F(MonoDragTest, PrimaryButtonWorks) {
//     const PointerDownEvent down1(6, Offset(10.0, 10.0));

//     primaryRecognizer->add_pointer(down1);
//     secondaryRecognizer->add_pointer(down1);
//     GestureTester tester;
//     tester.closeArena(down1.pointer());
//     tester.route(down1);
//     EXPECT_EQ(recognized, std::vector<std::string>{"onStartPrimary"});
// }

// TEST_F(MonoDragTest, SecondaryButtonWorks) {
//     const PointerDownEvent down1(6, Offset(10.0, 10.0),
//     kSecondaryMouseButton);

//     primaryRecognizer->add_pointer(down1);
//     secondaryRecognizer->add_pointer(down1);
//     GestureTester tester;
//     tester.closeArena(down1.pointer());
//     tester.route(down1);
//     EXPECT_EQ(recognized, std::vector<std::string>{"onStartSecondary"});
// }
} // namespace testing
} // namespace keels