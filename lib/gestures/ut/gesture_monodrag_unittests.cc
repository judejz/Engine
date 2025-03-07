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
};

TEST_F(MonoDragTest, acceptGestureToleratesANullLastPendingEventTimestamp) {
    VerticalDragGestureRecognizer recognizer;
    auto hours = std::chrono::hours(24 * 10); // 10 day
    auto tenDay =
        std::chrono::duration_cast<std::chrono::milliseconds>(hours).count();
    std::shared_ptr<PointerDownEvent> event =
        std::make_shared<PointerDownEvent>(0,                // viewId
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
    PointerDownEvent *ptr = event.get();
    recognizer.addAllowedPointer(*ptr);
    EXPECT_EQ(recognizer.debugLastPendingEventTimestamp()->inMicroseconds(),
              event->getTimeStamp().inMicroseconds());

    recognizer.acceptGesture(event->getPointer());
    EXPECT_EQ(recognizer.debugLastPendingEventTimestamp(), std::nullopt);

    recognizer.rejectGesture(event->getPointer());
    EXPECT_EQ(recognizer.debugLastPendingEventTimestamp(), std::nullopt);

    recognizer.acceptGesture(event->getPointer());
    EXPECT_EQ(recognizer.debugLastPendingEventTimestamp(), std::nullopt);
}

// TEST_F(
//     MonoDragTest,
//     doNotCrashOnUpEventForAPendingPointerAfterWinningArenaForAnotherPointer)
//     {
//     // 回归测试 https://github.com/flutter/flutter/issues/75061。

//     GestureTester tester;
//     VerticalDragGestureRecognizer v;
//     v.set_on_start([](const DragStartDetails &details) {});
//     HorizontalDragGestureRecognizer h;
//     h.set_on_start([](const DragStartDetails &details) {});

//     const PointerDownEvent down90(90, Offset(10.0, 10.0));
//     const PointerUpEvent up90(90, Offset(10.0, 10.0));
//     const PointerDownEvent down91(91, Offset(20.0, 20.0));
//     const PointerUpEvent up91(91, Offset(20.0, 20.0));

//     v.add_pointer(down90);
//     GestureBinding::GetInstance()->gesture_arena().Close(down90.pointer());
//     h.add_pointer(down91);
//     v.add_pointer(down91);
//     GestureBinding::GetInstance()->gesture_arena().Close(down91.pointer());
//     tester.async_flushMicrotasks();

//     GestureBinding::GetInstance()->handle_event(
//         up90, HitTestEntry(std::make_unique<MockHitTestTarget>()));
//     GestureBinding::GetInstance()->handle_event(
//         up91, HitTestEntry(std::make_unique<MockHitTestTarget>()));
// }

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