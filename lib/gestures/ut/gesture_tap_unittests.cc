#include "flutter/lib/gestures/arena.h"
#include "flutter/lib/gestures/monodrag.h"
#include "flutter/lib/gestures/tap.h"
#include "flutter/lib/gestures/ut/gesture_tester.h"
#include "flutter/testing/testing.h"
#include "gtest/gtest.h"

namespace keels {
namespace testing {
class TestGestureArenaMember : public GestureArenaMember {
public:
    void acceptGesture(int key) override {}

    void rejectGesture(int key) override {}
};

class TapTest : public ::testing::Test {
protected:
    void SetUp() override {
        // TestWidgetsFlutterBinding::EnsureInitialized();
    }
    void TearDown() override {}

    std::shared_ptr<PointerDownEvent> createSimulatedPointerDownEvent(
        int pointer, double x, double y,
        PointerDeviceKind kind = PointerDeviceKind::TOUCH) {
        return std::make_shared<PointerDownEvent>(0, // viewId
                                                  0, // embedderId
                                                  Duration::Zero(), // timeStamp
                                                  pointer,          // pointer
                                                  kind,             // kind
                                                  0,                // device
                                                  Offset(x, y),     // position
                                                  kPrimaryButton,   // buttons
                                                  false,            // obscured
                                                  1.0,              // pressure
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
    }

    std::shared_ptr<PointerDownEvent>
    createSimulatedPointerDownEventWithButtons(int pointer, double x, double y,
                                               int buttons = kPrimaryButton) {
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

    std::shared_ptr<PointerMoveEvent> createSimulatedPointerMoveEvent(
        int pointer, double x, double y,
        PointerDeviceKind kind = PointerDeviceKind::TOUCH) {
        return std::make_shared<PointerMoveEvent>(0, // viewId
                                                  0, // embedderId
                                                  Duration::Zero(), // timeStamp
                                                  pointer,          // pointer
                                                  kind,             // kind
                                                  0,                // device
                                                  Offset(x, y),     // position
                                                  Offset::zero,     // delta
                                                  kPrimaryButton,   // buttons
                                                  false,            // obscured
                                                  1.0,              // pressure
                                                  1.0,  // pressureMin
                                                  1.0,  // pressureMax
                                                  0.0,  // distanceMax
                                                  0.0,  // size
                                                  0.0,  // radiusMajor
                                                  0.0,  // radiusMinor
                                                  0.0,  // radiusMin
                                                  0.0,  // radiusMax
                                                  0.0,  // orientation
                                                  0.0,  // tilt
                                                  0,    // platformData
                                                  false // synthesized
        );
    }

    std::shared_ptr<PointerMoveEvent>
    createSimulatedPointerMoveEventWithButtons(int pointer, double x, double y,
                                               int buttons = kPrimaryButton) {
        return std::make_shared<PointerMoveEvent>(
            0,                        // viewId
            0,                        // embedderId
            Duration::Zero(),         // timeStamp
            pointer,                  // pointer
            PointerDeviceKind::TOUCH, // kind
            0,                        // device
            Offset(x, y),             // position
            Offset::zero,             // delta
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
            0.0,                      // tilt
            0,                        // platformData
            false                     // synthesized
        );
    }

    std::shared_ptr<PointerUpEvent> createSimulatedPointerUpEvent(
        int pointer, double x, double y,
        PointerDeviceKind kind = PointerDeviceKind::TOUCH) {
        return std::make_shared<PointerUpEvent>(0,                // viewId
                                                0,                // embedderId
                                                Duration::Zero(), // timeStamp
                                                pointer,          // pointer
                                                kind,             // kind
                                                0,                // device
                                                Offset(x, y),     // position
                                                0,                // buttons
                                                false,            // obscured
                                                0.0,              // pressure
                                                1.0,              // pressureMin
                                                1.0,              // pressureMax
                                                0.0,              // distance
                                                0.0,              // distanceMax
                                                0.0,              // size
                                                0.0,              // radiusMajor
                                                0.0,              // radiusMinor
                                                0.0,              // radiusMin
                                                0.0,              // radiusMax
                                                0.0,              // orientation
                                                0.0               // tilt
        );
    }

    std::shared_ptr<PointerCancelEvent> createSimulatedPointerCancelEvent(
        int pointer, double x, double y,
        PointerDeviceKind kind = PointerDeviceKind::TOUCH) {
        return std::make_shared<PointerCancelEvent>(
            0,                // viewId
            0,                // embedderId
            Duration::Zero(), // timeStamp
            pointer,          // pointer
            kind,             // kind
            0,                // device
            Offset(x, y),     // position
            0,                // buttons
            false,            // obscured
            1.0,              // pressureMin
            1.0,              // pressureMax
            0.0,              // distance
            0.0,              // distanceMax
            0.0,              // size
            0.0,              // radiusMajor
            0.0,              // radiusMinor
            0.0,              // radiusMin
            0.0,              // radiusMax
            0.0,              // orientation
            0.0               // tilt
        );
    }
};

TEST_F(TapTest, ShouldRecognizeTap) {
    TapGestureRecognizer tap =
        TapGestureRecognizer("", std::nullopt, std::nullopt);

    bool tapRecognized = false;
    tap.onTap = [&tapRecognized]() { tapRecognized = true; };

    std::shared_ptr<PointerDownEvent> down1 =
        createSimulatedPointerDownEvent(1, 10.0, 10.0);
    tap.addPointer(down1);
    GestureTester tester;
    tester.closeArena(1);
    EXPECT_FALSE(tapRecognized);
    tester.route(down1);
    EXPECT_FALSE(tapRecognized);

    std::shared_ptr<PointerUpEvent> up1 =
        createSimulatedPointerUpEvent(1, 11.0, 9.0);

    tester.route(up1);
    EXPECT_TRUE(tapRecognized);
    GestureBinding::getInstance().gestureArena.sweep(1);
    EXPECT_TRUE(tapRecognized);
    tap.dispose();
}

TEST_F(TapTest, ShouldRecognizeTapForSupportedDevicesOnly) {
    std::set<PointerDeviceKind> supportedDevices = {PointerDeviceKind::MOUSE,
                                                    PointerDeviceKind::STYLUS};
    TapGestureRecognizer tap =
        TapGestureRecognizer("", supportedDevices, std::nullopt);

    bool tapRecognized = false;
    tap.onTap = [&tapRecognized]() { tapRecognized = true; };

    std::shared_ptr<PointerDownEvent> touchDown =
        createSimulatedPointerDownEvent(1, 10.0, 10.0);
    std::shared_ptr<PointerUpEvent> touchUp =
        createSimulatedPointerUpEvent(1, 11.0, 9.0);

    tap.addPointer(touchDown);
    GestureTester tester;
    tester.closeArena(1);
    EXPECT_FALSE(tapRecognized);
    tester.route(touchDown);
    EXPECT_FALSE(tapRecognized);

    tester.route(touchUp);
    EXPECT_FALSE(tapRecognized);
    GestureBinding::getInstance().gestureArena.sweep(1);
    EXPECT_FALSE(tapRecognized);

    std::shared_ptr<PointerDownEvent> mouseDown =
        createSimulatedPointerDownEvent(1, 10.0, 10.0,
                                        PointerDeviceKind::MOUSE);
    std::shared_ptr<PointerUpEvent> mouseUp =
        createSimulatedPointerUpEvent(1, 11.0, 9.0, PointerDeviceKind::MOUSE);

    tap.addPointer(mouseDown);
    tester.closeArena(1);
    EXPECT_FALSE(tapRecognized);
    tester.route(mouseDown);
    EXPECT_FALSE(tapRecognized);

    tester.route(mouseUp);
    EXPECT_TRUE(tapRecognized);
    GestureBinding::getInstance().gestureArena.sweep(1);
    EXPECT_TRUE(tapRecognized);

    tapRecognized = false;

    std::shared_ptr<PointerDownEvent> stylusDown =
        createSimulatedPointerDownEvent(1, 10.0, 10.0,
                                        PointerDeviceKind::STYLUS);
    std::shared_ptr<PointerUpEvent> stylusUp =
        createSimulatedPointerUpEvent(1, 11.0, 9.0, PointerDeviceKind::STYLUS);

    tap.addPointer(stylusDown);
    tester.closeArena(1);
    EXPECT_FALSE(tapRecognized);
    tester.route(stylusDown);
    EXPECT_FALSE(tapRecognized);

    tester.route(stylusUp);
    EXPECT_TRUE(tapRecognized);
    GestureBinding::getInstance().gestureArena.sweep(1);
    EXPECT_TRUE(tapRecognized);

    tap.dispose();
}

TEST_F(TapTest, DetailsContainTheCorrectDeviceKind) {
    TapGestureRecognizer tap =
        TapGestureRecognizer("", std::nullopt, std::nullopt);

    const TapDownDetails *lastDownDetails;
    const TapUpDetails *lastUpDetails;

    tap.onTapDown = [&lastDownDetails](const TapDownDetails &details) {
        lastDownDetails = &details;
    };
    tap.onTapUp = [&lastUpDetails](const TapUpDetails &details) {
        lastUpDetails = &details;
    };

    std::shared_ptr<PointerDownEvent> mouseDown =
        createSimulatedPointerDownEvent(1, 0, 0, PointerDeviceKind::MOUSE);
    std::shared_ptr<PointerUpEvent> mouseUp =
        createSimulatedPointerUpEvent(1, 0, 0, PointerDeviceKind::MOUSE);

    tap.addPointer(mouseDown);
    GestureTester tester;
    tester.closeArena(1);
    tester.route(mouseDown);
    EXPECT_EQ(lastDownDetails->getKind() == PointerDeviceKind::MOUSE, true);

    tester.route(mouseUp);
    EXPECT_EQ(lastUpDetails->getKind() == PointerDeviceKind::MOUSE, true);

    tap.dispose();
}

TEST_F(TapTest, NoDuplicateTapEvents) {
    TapGestureRecognizer tap =
        TapGestureRecognizer("", std::nullopt, std::nullopt);

    int tapsRecognized = 0;
    tap.onTap = [&tapsRecognized]() { tapsRecognized++; };

    std::shared_ptr<PointerDownEvent> down1 =
        createSimulatedPointerDownEvent(1, 10.0, 10.0);
    std::shared_ptr<PointerUpEvent> up1 =
        createSimulatedPointerUpEvent(1, 11.0, 9.0);

    tap.addPointer(down1);
    GestureTester tester;
    tester.closeArena(1);
    EXPECT_EQ(tapsRecognized, 0);
    tester.route(down1);
    EXPECT_EQ(tapsRecognized, 0);

    tester.route(up1);
    EXPECT_EQ(tapsRecognized, 1);
    GestureBinding::getInstance().gestureArena.sweep(1);
    EXPECT_EQ(tapsRecognized, 1);

    // Attempt to add the same pointer again
    tap.addPointer(down1);
    tester.closeArena(1);
    EXPECT_EQ(tapsRecognized, 1);
    tester.route(down1);
    EXPECT_EQ(tapsRecognized, 1);

    tester.route(up1);
    EXPECT_EQ(tapsRecognized, 2);
    GestureBinding::getInstance().gestureArena.sweep(1);
    EXPECT_EQ(tapsRecognized, 2);

    tap.dispose();
}

TEST_F(TapTest, ShouldNotRecognizeTwoOverlappingTapsFIFO) {
    TapGestureRecognizer tap =
        TapGestureRecognizer("", std::nullopt, std::nullopt);
    int tapsRecognized = 0;
    tap.onTap = [&tapsRecognized]() { tapsRecognized++; };

    std::shared_ptr<PointerDownEvent> down1 =
        createSimulatedPointerDownEvent(1, 10.0, 10.0);
    std::shared_ptr<PointerDownEvent> down2 =
        createSimulatedPointerDownEvent(2, 30.0, 30.0);

    std::shared_ptr<PointerUpEvent> up1 =
        createSimulatedPointerUpEvent(1, 11.0, 9.0);
    std::shared_ptr<PointerUpEvent> up2 =
        createSimulatedPointerUpEvent(2, 31.0, 29.0);

    tap.addPointer(down1);
    GestureTester tester;
    tester.closeArena(1);
    EXPECT_EQ(tapsRecognized, 0);
    tester.route(down1);
    EXPECT_EQ(tapsRecognized, 0);

    tap.addPointer(down2);
    tester.closeArena(2);
    EXPECT_EQ(tapsRecognized, 0);
    tester.route(down1);
    EXPECT_EQ(tapsRecognized, 0);

    tester.route(up1);
    EXPECT_EQ(tapsRecognized, 1);
    GestureBinding::getInstance().gestureArena.sweep(1);
    EXPECT_EQ(tapsRecognized, 1);

    tester.route(up2);
    EXPECT_EQ(tapsRecognized, 1);
    GestureBinding::getInstance().gestureArena.sweep(2);
    EXPECT_EQ(tapsRecognized, 1);

    tap.dispose();
}

TEST_F(TapTest, ShouldNotRecognizeTwoOverlappingTapsFILO) {
    TapGestureRecognizer tap =
        TapGestureRecognizer("", std::nullopt, std::nullopt);

    int tapsRecognized = 0;
    tap.onTap = [&tapsRecognized]() { tapsRecognized++; };

    std::shared_ptr<PointerDownEvent> down1 =
        createSimulatedPointerDownEvent(1, 10.0, 10.0);
    std::shared_ptr<PointerDownEvent> down2 =
        createSimulatedPointerDownEvent(2, 30.0, 30.0);

    std::shared_ptr<PointerUpEvent> up1 =
        createSimulatedPointerUpEvent(1, 11.0, 9.0);
    std::shared_ptr<PointerUpEvent> up2 =
        createSimulatedPointerUpEvent(2, 31.0, 29.0);

    tap.addPointer(down1);
    GestureTester tester;
    tester.closeArena(1);
    EXPECT_EQ(tapsRecognized, 0);
    tester.route(down1);
    EXPECT_EQ(tapsRecognized, 0);

    tap.addPointer(down2);
    tester.closeArena(2);
    EXPECT_EQ(tapsRecognized, 0);
    tester.route(down1);
    EXPECT_EQ(tapsRecognized, 0);

    tester.route(up2);
    EXPECT_EQ(tapsRecognized, 0);
    GestureBinding::getInstance().gestureArena.sweep(2);
    EXPECT_EQ(tapsRecognized, 0);

    tester.route(up1);
    EXPECT_EQ(tapsRecognized, 1);
    GestureBinding::getInstance().gestureArena.sweep(1);
    EXPECT_EQ(tapsRecognized, 1);

    tap.dispose();
}

TEST_F(TapTest, DistanceCancelsTap) {
    TapGestureRecognizer tap =
        TapGestureRecognizer("", std::nullopt, std::nullopt);

    bool tapRecognized = false;
    tap.onTap = [&tapRecognized]() { tapRecognized = true; };

    bool tapCanceled = false;
    tap.onTapCancel = [&tapCanceled]() { tapCanceled = true; };

    std::shared_ptr<PointerDownEvent> down3 =
        createSimulatedPointerDownEvent(3, 10.0, 10.0);
    std::shared_ptr<PointerMoveEvent> move3 =
        createSimulatedPointerMoveEvent(3, 25.0, 25.0);
    std::shared_ptr<PointerUpEvent> up3 =
        createSimulatedPointerUpEvent(3, 25.0, 25.0);

    tap.addPointer(down3);
    GestureTester tester;
    tester.closeArena(3);
    EXPECT_FALSE(tapRecognized);
    EXPECT_FALSE(tapCanceled);
    tester.route(down3);
    EXPECT_FALSE(tapRecognized);
    EXPECT_FALSE(tapCanceled);

    tester.route(move3);
    EXPECT_FALSE(tapRecognized);
    EXPECT_TRUE(tapCanceled);
    tester.route(up3);
    EXPECT_FALSE(tapRecognized);
    EXPECT_TRUE(tapCanceled);
    GestureBinding::getInstance().gestureArena.sweep(3);
    EXPECT_FALSE(tapRecognized);
    EXPECT_TRUE(tapCanceled);

    tap.dispose();
}

TEST_F(TapTest, ShortDistanceDoesNotCancelTap) {
    TapGestureRecognizer tap =
        TapGestureRecognizer("", std::nullopt, std::nullopt);

    bool tapRecognized = false;
    tap.onTap = [&tapRecognized]() { tapRecognized = true; };
    bool tapCanceled = false;
    tap.onTapCancel = [&tapCanceled]() { tapCanceled = true; };

    std::shared_ptr<PointerDownEvent> down4 =
        createSimulatedPointerDownEvent(4, 10.0, 10.0);
    std::shared_ptr<PointerMoveEvent> move4 =
        createSimulatedPointerMoveEvent(4, 22.0, 22.0);
    std::shared_ptr<PointerUpEvent> up4 =
        createSimulatedPointerUpEvent(4, 22.0, 22.0);

    tap.addPointer(down4);
    GestureTester tester;
    tester.closeArena(4);
    EXPECT_FALSE(tapRecognized);
    EXPECT_FALSE(tapCanceled);
    tester.route(down4);
    EXPECT_FALSE(tapRecognized);
    EXPECT_FALSE(tapCanceled);

    tester.route(move4);
    EXPECT_FALSE(tapRecognized);
    EXPECT_FALSE(tapCanceled);
    tester.route(up4);
    EXPECT_TRUE(tapRecognized);
    EXPECT_FALSE(tapCanceled);
    GestureBinding::getInstance().gestureArena.sweep(4);
    EXPECT_TRUE(tapRecognized);
    EXPECT_FALSE(tapCanceled);

    tap.dispose();
}

TEST_F(TapTest, TimeoutDoesNotCancelTap) {
    TapGestureRecognizer tap =
        TapGestureRecognizer("", std::nullopt, std::nullopt);

    bool tapRecognized = false;
    tap.onTap = [&tapRecognized]() { tapRecognized = true; };

    std::shared_ptr<PointerDownEvent> down1 =
        createSimulatedPointerDownEvent(1, 10.0, 10.0);
    std::shared_ptr<PointerUpEvent> up1 =
        createSimulatedPointerUpEvent(1, 11.0, 9.0);
    tap.addPointer(down1);
    GestureTester tester;
    tester.closeArena(1);
    EXPECT_FALSE(tapRecognized);
    tester.route(down1);
    EXPECT_FALSE(tapRecognized);

    // std::this_thread::sleep_for((std::chrono::milliseconds(500)));
    tester.elapse(Duration(std::chrono::milliseconds(500)));
    EXPECT_FALSE(tapRecognized);
    tester.route(up1);
    EXPECT_TRUE(tapRecognized);
    GestureBinding::getInstance().gestureArena.sweep(1);
    EXPECT_TRUE(tapRecognized);

    tap.dispose();
}

TEST_F(TapTest, ShouldYieldToOtherArenaMembers) {
    TapGestureRecognizer tap =
        TapGestureRecognizer("", std::nullopt, std::nullopt);

    bool tapRecognized = false;
    tap.onTap = [&tapRecognized]() { tapRecognized = true; };

    std::shared_ptr<PointerDownEvent> down1 =
        createSimulatedPointerDownEvent(1, 10.0, 10.0);
    tap.addPointer(down1);

    TestGestureArenaMember member;
    std::shared_ptr<GestureArenaEntry> entry =
        GestureBinding::getInstance().gestureArena.add(1, &member);
    GestureBinding::getInstance().gestureArena.hold(1);

    GestureTester tester;
    tester.closeArena(1);
    EXPECT_FALSE(tapRecognized);
    tester.route(down1);
    EXPECT_FALSE(tapRecognized);

    std::shared_ptr<PointerUpEvent> up1 =
        createSimulatedPointerUpEvent(1, 11.0, 9.0);
    tester.route(up1);
    EXPECT_FALSE(tapRecognized);
    GestureBinding::getInstance().gestureArena.sweep(1);
    EXPECT_FALSE(tapRecognized);

    entry->resolve(GestureDisposition::accepted);
    EXPECT_FALSE(tapRecognized);

    tap.dispose();
}

TEST_F(TapTest, ShouldTriggerOnReleaseOfHeldArena) {
    TapGestureRecognizer tap =
        TapGestureRecognizer("", std::nullopt, std::nullopt);

    bool tapRecognized = false;
    tap.onTap = [&tapRecognized]() { tapRecognized = true; };

    std::shared_ptr<PointerDownEvent> down1 =
        createSimulatedPointerDownEvent(1, 10.0, 10.0);
    tap.addPointer(down1);

    TestGestureArenaMember member;
    std::shared_ptr<GestureArenaEntry> entry =
        GestureBinding::getInstance().gestureArena.add(1, &member);
    GestureBinding::getInstance().gestureArena.hold(1);

    GestureTester tester;
    tester.closeArena(1);
    EXPECT_FALSE(tapRecognized);
    tester.route(down1);
    EXPECT_FALSE(tapRecognized);

    std::shared_ptr<PointerUpEvent> up1 =
        createSimulatedPointerUpEvent(1, 11.0, 9.0);
    tester.route(up1);
    EXPECT_FALSE(tapRecognized);
    GestureBinding::getInstance().gestureArena.sweep(1);
    EXPECT_FALSE(tapRecognized);

    entry->resolve(GestureDisposition::rejected);
    FakeAsync::getInstance().flushMicrotasks();
    EXPECT_TRUE(tapRecognized);

    tap.dispose();
}

TEST_F(TapTest, ShouldLogExceptionsFromCallbacks) {
    GTEST_SKIP()
        << "The compilation option for try-catch has not been enabled.";
    // TapGestureRecognizer tap;

    // tap.onTap = []() { throw std::runtime_error("TEST_F"); };

    // // Save the previous error handler
    // auto previousErrorHandler = FlutterError::getErrorHandler();
    // bool gotError = false;

    // // Set a new error handler to capture exceptions
    // FlutterError::setErrorHandler(
    //     [&gotError](const FlutterErrorDetails &details) { gotError = true;
    //     });

    // std::shared_ptr<PointerDownEvent> down1 =
    //     createSimulatedPointerDownEvent(1, 10.0, 10.0);
    // std::shared_ptr<PointerUpEvent> up1 =
    //     createSimulatedPointerUpEvent(1, 11.0, 9.0);

    // tap.addPointer(down1);
    // GestureTester tester;
    // tester.closeArena(1);
    // tester.route(down1);
    // EXPECT_FALSE(gotError);

    // tester.route(up1);
    // EXPECT_TRUE(gotError);

    // // Restore the previous error handler
    // FlutterError::setErrorHandler(previousErrorHandler);
    // tap.dispose();
}

TEST_F(TapTest, OnTapCancelShouldShowReasonInTheProperFormat) {
    GTEST_SKIP()
        << "The compilation option for try-catch has not been enabled.";
    // TapGestureRecognizer tap =
    //     TapGestureRecognizer("", std::nullopt, std::nullopt);

    // bool gotError = false;
    // auto previousErrorHandler = FlutterError::getErrorHandler();
    // FlutterError::setErrorHandler([&gotError](
    //                                   const FlutterErrorDetails &details) {
    //     EXPECT_TRUE(details.toString().find("\"spontaneous onTapCancel\"") !=
    //                 std::string::npos);
    //     gotError = true;
    // });

    // const int pointer = 1;
    // std::shared_ptr<PointerDownEvent> downEvent =
    //     createSimulatedPointerDownEvent(pointer, 0, 0);
    // tap.addPointer(downEvent);
    // GestureTester tester;
    // tester.closeArena(pointer);
    // tester.async.elapse(std::chrono::milliseconds(500));
    // std::shared_ptr<PointerCancelEvent> cancelEvent =
    //     createSimulatedPointerCancelEvent(pointer);
    // tester.route(cancelEvent);

    // EXPECT_TRUE(gotError);

    // FlutterError::setErrorHandler(previousErrorHandler);
    // tap.dispose();
}

TEST_F(TapTest, NoDuplicateTapEvents2) {
    TapGestureRecognizer tapA =
        TapGestureRecognizer("", std::nullopt, std::nullopt);
    TapGestureRecognizer tapB =
        TapGestureRecognizer("", std::nullopt, std::nullopt);

    std::vector<std::string> log;
    tapA.onTapDown = [&log](const TapDownDetails &details) {
        log.push_back("tapA onTapDown");
    };
    tapA.onTapUp = [&log](const TapUpDetails &details) {
        log.push_back("tapA onTapUp");
    };
    tapA.onTap = [&log]() { log.push_back("tapA onTap"); };
    tapA.onTapCancel = [&log]() { log.push_back("tapA onTapCancel"); };
    tapB.onTapDown = [&log](const TapDownDetails &details) {
        log.push_back("tapB onTapDown");
    };
    tapB.onTapUp = [&log](const TapUpDetails &details) {
        log.push_back("tapB onTapUp");
    };
    tapB.onTap = [&log]() { log.push_back("tapB onTap"); };
    tapB.onTapCancel = [&log]() { log.push_back("tapB onTapCancel"); };

    log.push_back("start");
    std::shared_ptr<PointerDownEvent> down1 =
        createSimulatedPointerDownEvent(1, 10.0, 10.0);
    tapA.addPointer(down1);
    log.push_back("added 1 to A");
    tapB.addPointer(down1);
    log.push_back("added 1 to B");
    GestureTester tester;
    tester.closeArena(1);
    log.push_back("closed 1");
    tester.route(down1);
    log.push_back("routed 1 down");

    std::shared_ptr<PointerUpEvent> up1 =
        createSimulatedPointerUpEvent(1, 11.0, 9.0);
    tester.route(up1);
    log.push_back("routed 1 up");
    GestureBinding::getInstance().gestureArena.sweep(1);
    log.push_back("swept 1");

    std::shared_ptr<PointerDownEvent> down2 =
        createSimulatedPointerDownEvent(2, 30.0, 30.0);
    tapA.addPointer(down2);
    log.push_back("down 2 to A");
    tapB.addPointer(down2);
    log.push_back("down 2 to B");
    tester.closeArena(2);
    log.push_back("closed 2");
    tester.route(down2);
    log.push_back("routed 2 down");

    std::shared_ptr<PointerUpEvent> up2 =
        createSimulatedPointerUpEvent(2, 31.0, 29.0);
    tester.route(up2);
    log.push_back("routed 2 up");
    GestureBinding::getInstance().gestureArena.sweep(2);
    log.push_back("swept 2");

    tapA.dispose();
    log.push_back("disposed A");
    tapB.dispose();
    log.push_back("disposed B");

    std::vector<std::string> expectedLog = {
        "start",         "added 1 to A",  "added 1 to B",   "closed 1",
        "routed 1 down", "routed 1 up",   "tapA onTapDown", "tapA onTapUp",
        "tapA onTap",    "swept 1",       "down 2 to A",    "down 2 to B",
        "closed 2",      "routed 2 down", "routed 2 up",    "tapA onTapDown",
        "tapA onTapUp",  "tapA onTap",    "swept 2",        "disposed A",
        "disposed B"};

    EXPECT_EQ(log, expectedLog);
}

TEST_F(TapTest, PointerCancelEventCancelsTap) {
    std::shared_ptr<PointerDownEvent> down =
        createSimulatedPointerDownEvent(5, 10.0, 10.0);
    std::shared_ptr<PointerCancelEvent> cancel =
        createSimulatedPointerCancelEvent(5, 10.0, 10.0);

    TapGestureRecognizer tap =
        TapGestureRecognizer("", std::nullopt, std::nullopt);

    std::vector<std::string> recognized;
    tap.onTapDown = [&recognized](const TapDownDetails &details) {
        recognized.push_back("down");
    };
    tap.onTapUp = [&recognized](const TapUpDetails &details) {
        recognized.push_back("up");
    };
    tap.onTap = [&recognized]() { recognized.push_back("tap"); };
    tap.onTapCancel = [&recognized]() { recognized.push_back("cancel"); };

    tap.addPointer(down);
    GestureTester tester;
    tester.closeArena(5);

    // Simulate elapsing time
    // tester.async.elapse(std::chrono::milliseconds(5000));
    // std::this_thread::sleep_for((std::chrono::milliseconds(500)));
    tester.elapse(Duration(std::chrono::milliseconds(500)));
    EXPECT_EQ(recognized.size() == 1, true);
    EXPECT_EQ(recognized[0], "down");

    tester.route(cancel);
    EXPECT_EQ(recognized.size() == 2, true);
    EXPECT_EQ(recognized[0], "down");
    EXPECT_EQ(recognized[1], "cancel");
    tap.dispose();
}

TEST_F(TapTest, PointerCancelEventAfterExceedingDeadlineCancelsTap) {
    GTEST_SKIP()
        << "Need to fix the test after inplementing MircoTask and Timer";
    // std::shared_ptr<PointerDownEvent> down =
    //     createSimulatedPointerDownEvent(5, 10.0, 10.0);
    // std::shared_ptr<PointerCancelEvent> cancel =
    //     createSimulatedPointerCancelEvent(5, 10.0, 10.0);

    // TapGestureRecognizer tap =
    //     TapGestureRecognizer("", std::nullopt, std::nullopt);
    // HorizontalDragGestureRecognizer drag;
    // drag.onStart = [](const DragStartDetails &details) {};
    // std::vector<std::string> recognized;
    // tap.onTapDown = [&recognized](const TapDownDetails &details) {
    //     recognized.push_back("down");
    // };
    // tap.onTapUp = [&recognized](const TapUpDetails &details) {
    //     recognized.push_back("up");
    // };
    // tap.onTap = [&recognized]() { recognized.push_back("tap"); };
    // tap.onTapCancel = [&recognized]() { recognized.push_back("cancel"); };

    // drag.addPointer(down);
    // tap.addPointer(down);
    // GestureTester tester;
    // tester.closeArena(5);
    // tester.route(down);
    // EXPECT_TRUE(recognized.empty());
    // // tester.async.elapse(std::chrono::milliseconds(1000));
    // // TODO: implement mutli thread testing
    // std::this_thread::sleep_for((std::chrono::milliseconds(1000)));
    // tester.elapse(Duration(std::chrono::milliseconds(1000)));
    // EXPECT_EQ(recognized.size() == 1, true);
    // EXPECT_EQ(recognized[0], "down");
    // tester.route(cancel);
    // EXPECT_EQ(recognized.size() == 2, true);
    // EXPECT_EQ(recognized[0], "down");
    // EXPECT_EQ(recognized[1], "cancel");

    // tap.dispose();
    // drag.dispose();
}

TEST_F(TapTest, LosingTapGestureRecognizerDoesNotSendOnTapCancel) {
    TapGestureRecognizer tap =
        TapGestureRecognizer("", std::nullopt, std::nullopt);
    HorizontalDragGestureRecognizer drag = HorizontalDragGestureRecognizer();
    drag.onStart = [](const DragStartDetails &) {};

    std::vector<std::string> recognized;
    tap.onTapDown = [&recognized](const TapDownDetails &) {
        recognized.push_back("down");
    };
    tap.onTapUp = [&recognized](const TapUpDetails &) {
        recognized.push_back("up");
    };
    tap.onTap = [&recognized]() { recognized.push_back("tap"); };
    tap.onTapCancel = [&recognized]() { recognized.push_back("cancel"); };

    std::shared_ptr<PointerDownEvent> down3 =
        createSimulatedPointerDownEvent(3, 10.0, 10.0);
    std::shared_ptr<PointerMoveEvent> move3 =
        createSimulatedPointerMoveEvent(3, 25.0, 25.0);
    GestureTester tester;
    tap.addPointer(down3);
    drag.addPointer(down3);
    tester.closeArena(3);
    tester.route(move3);
    GestureBinding::getInstance().gestureArena.sweep(3);
    EXPECT_TRUE(recognized.empty());

    tap.dispose();
    drag.dispose();
}

TEST_F(TapTest, NonPrimaryPointersDoesNotTriggerTimeout) {
    GTEST_SKIP()
        << "Need to fix the test after inplementing MircoTask and Timer";
    // TapGestureRecognizer tap =
    //     TapGestureRecognizer("", std::nullopt, std::nullopt);

    // std::vector<std::string> recognized;
    // tap.onTapDown = [&recognized](const TapDownDetails &details) {
    //     recognized.push_back("down");
    // };
    // tap.onTapUp = [&recognized](const TapUpDetails &details) {
    //     recognized.push_back("up");
    // };
    // tap.onTap = [&recognized]() { recognized.push_back("tap"); };
    // tap.onTapCancel = [&recognized]() { recognized.push_back("cancel"); };

    // std::shared_ptr<PointerDownEvent> down1 =
    //     createSimulatedPointerDownEvent(1, 10.0, 10.0);
    // tap.addPointer(down1);
    // GestureTester tester;
    // tester.closeArena(1);
    // std::cout << "add down1" << std::endl;
    // std::cout << recognized.size() << std::endl;

    // std::shared_ptr<PointerDownEvent> down2 =
    //     createSimulatedPointerDownEvent(2, 30.0, 30.0);
    // tap.addPointer(down2);
    // tester.closeArena(2);

    // // EXPECT_TRUE(recognized.empty());
    // EXPECT_TRUE(recognized.size() == 1);
    // std::cout << "add down2" << std::endl;
    // std::cout << recognized.size() << std::endl;
    // std::cout << recognized[0] << std::endl;
    // // EXPECT_EQ(recognized[0], "down");

    // std::shared_ptr<PointerUpEvent> up1 =
    //     createSimulatedPointerUpEvent(1, 11.0, 9.0);
    // tester.route(up1);
    // GestureBinding::getInstance().gestureArena.sweep(1);
    // EXPECT_EQ(recognized.size() == 3, true);
    // EXPECT_EQ(recognized[0], "down");
    // EXPECT_EQ(recognized[1], "up");
    // EXPECT_EQ(recognized[2], "tap");
    // recognized.clear();

    // // tester.async.elapse(std::chrono::milliseconds(200));
    // std::this_thread::sleep_for((std::chrono::milliseconds(200)));
    // tester.elapse(Duration(std::chrono::milliseconds(200)));
    // EXPECT_TRUE(recognized.empty());

    // std::shared_ptr<PointerUpEvent> up2 =
    //     createSimulatedPointerUpEvent(2, 31.0, 29.0);
    // tester.route(up2);
    // GestureBinding::getInstance().gestureArena.sweep(2);
    // EXPECT_TRUE(recognized.empty());

    // tap.dispose();
}

TEST_F(TapTest,
       ChangingButtonsBeforeTapDownShouldCancelGestureWithoutSendingCancel) {
    std::shared_ptr<PointerMoveEvent> move1lr =
        createSimulatedPointerMoveEventWithButtons(
            1, 10.0, 10.0, kPrimaryMouseButton | kSecondaryMouseButton);
    std::shared_ptr<PointerMoveEvent> move1r =
        createSimulatedPointerMoveEventWithButtons(1, 10.0, 10.0,
                                                   kSecondaryMouseButton);
    std::vector<std::string> recognized;
    TapGestureRecognizer tap =
        TapGestureRecognizer("", std::nullopt, std::nullopt);
    tap.onTapDown = [&recognized](const TapDownDetails &details) {
        recognized.push_back("down");
    };
    tap.onTapUp = [&recognized](const TapUpDetails &details) {
        recognized.push_back("up");
    };
    tap.onTapCancel = [&recognized]() { recognized.push_back("cancel"); };
    std::shared_ptr<PointerDownEvent> down1 =
        createSimulatedPointerDownEvent(1, 10.0, 10.0);
    std::shared_ptr<PointerUpEvent> up1 =
        createSimulatedPointerUpEvent(1, 11.0, 9.0);
    tap.addPointer(down1);
    GestureTester tester;
    tester.closeArena(1);
    EXPECT_TRUE(recognized.empty());
    tester.route(move1lr);
    EXPECT_TRUE(recognized.empty());
    tester.route(move1r);
    EXPECT_TRUE(recognized.empty());
    tester.route(up1);
    EXPECT_TRUE(recognized.empty());

    tap.dispose();
    recognized.clear();
}

TEST_F(TapTest, ChangingButtonsBeforeTapDownShouldNotPreventTheNextTap) {
    std::shared_ptr<PointerMoveEvent> move1lr =
        createSimulatedPointerMoveEventWithButtons(
            1, 10.0, 10.0, kPrimaryMouseButton | kSecondaryMouseButton);
    std::shared_ptr<PointerMoveEvent> move1r =
        createSimulatedPointerMoveEventWithButtons(1, 10.0, 10.0,
                                                   kSecondaryMouseButton);
    std::vector<std::string> recognized;
    TapGestureRecognizer tap =
        TapGestureRecognizer("", std::nullopt, std::nullopt);
    tap.onTapDown = [&recognized](const TapDownDetails &details) {
        recognized.push_back("down");
    };
    tap.onTapUp = [&recognized](const TapUpDetails &details) {
        recognized.push_back("up");
    };
    tap.onTapCancel = [&recognized]() { recognized.push_back("cancel"); };

    std::shared_ptr<PointerDownEvent> down1 =
        createSimulatedPointerDownEvent(1, 10.0, 10.0);
    std::shared_ptr<PointerUpEvent> up1 =
        createSimulatedPointerUpEvent(1, 11.0, 9.0);
    tap.addPointer(down1);
    GestureTester tester;
    tester.closeArena(1);
    tester.route(move1lr);
    tester.route(move1r);
    tester.route(up1);
    EXPECT_TRUE(recognized.empty());

    std::shared_ptr<PointerDownEvent> down2 =
        createSimulatedPointerDownEvent(2, 30.0, 30.0);
    std::shared_ptr<PointerUpEvent> up2 =
        createSimulatedPointerUpEvent(2, 31.0, 29.0);
    tap.addPointer(down2);
    tester.closeArena(2);
    // std::this_thread::sleep_for((std::chrono::milliseconds(1000)));
    tester.elapse(Duration(std::chrono::milliseconds(1000)));
    tester.route(up2);
    EXPECT_EQ(recognized.size() == 2, true);
    EXPECT_EQ(recognized[0], "down");
    EXPECT_EQ(recognized[1], "up");
    tap.dispose();
    recognized.clear();
}

TEST_F(TapTest, ChangingButtonsAfterTapDownShouldCancelGestureAndSendCancel) {
    std::shared_ptr<PointerMoveEvent> move1lr =
        createSimulatedPointerMoveEventWithButtons(
            1, 10.0, 10.0, kPrimaryMouseButton | kSecondaryMouseButton);
    std::shared_ptr<PointerMoveEvent> move1r =
        createSimulatedPointerMoveEventWithButtons(1, 10.0, 10.0,
                                                   kSecondaryMouseButton);
    std::vector<std::string> recognized;
    TapGestureRecognizer tap =
        TapGestureRecognizer("", std::nullopt, std::nullopt);
    tap.onTapDown = [&recognized](const TapDownDetails &details) {
        recognized.push_back("down");
    };
    tap.onTapUp = [&recognized](const TapUpDetails &details) {
        recognized.push_back("up");
    };
    tap.onTapCancel = [&recognized]() { recognized.push_back("cancel"); };

    std::shared_ptr<PointerDownEvent> down1 =
        createSimulatedPointerDownEvent(1, 10.0, 10.0);
    std::shared_ptr<PointerUpEvent> up1 =
        createSimulatedPointerUpEvent(1, 11.0, 9.0);

    tap.addPointer(down1);
    GestureTester tester;
    tester.closeArena(1);
    EXPECT_TRUE(recognized.empty());
    // std::this_thread::sleep_for((std::chrono::milliseconds(1000)));
    tester.elapse(Duration(std::chrono::milliseconds(1000)));
    EXPECT_EQ(recognized.size() == 1, true);
    EXPECT_EQ(recognized[0], "down");
    tester.route(move1lr);
    EXPECT_EQ(recognized.size() == 2, true);
    EXPECT_EQ(recognized[0], "down");
    EXPECT_EQ(recognized[1], "cancel");
    tester.route(move1r);
    EXPECT_EQ(recognized.size() == 2, true);
    EXPECT_EQ(recognized[0], "down");
    EXPECT_EQ(recognized[1], "cancel");
    tester.route(up1);
    EXPECT_EQ(recognized.size() == 2, true);
    EXPECT_EQ(recognized[0], "down");
    EXPECT_EQ(recognized[1], "cancel");
    tap.dispose();
    recognized.clear();
}

TEST_F(TapTest, ChangingButtonsAfterTapDownShouldNotPreventTheNextTap) {
    std::shared_ptr<PointerMoveEvent> move1lr =
        createSimulatedPointerMoveEventWithButtons(
            1, 10.0, 10.0, kPrimaryMouseButton | kSecondaryMouseButton);
    std::shared_ptr<PointerMoveEvent> move1r =
        createSimulatedPointerMoveEventWithButtons(1, 10.0, 10.0,
                                                   kSecondaryMouseButton);
    std::vector<std::string> recognized;
    TapGestureRecognizer tap =
        TapGestureRecognizer("", std::nullopt, std::nullopt);
    tap.onTapDown = [&recognized](const TapDownDetails &details) {
        recognized.push_back("down");
    };
    tap.onTapUp = [&recognized](const TapUpDetails &details) {
        recognized.push_back("up");
    };
    tap.onTapCancel = [&recognized]() { recognized.push_back("cancel"); };

    std::shared_ptr<PointerDownEvent> down1 =
        createSimulatedPointerDownEvent(1, 10.0, 10.0);
    std::shared_ptr<PointerUpEvent> up1 =
        createSimulatedPointerUpEvent(1, 11.0, 9.0);
    std::shared_ptr<PointerDownEvent> down2 =
        createSimulatedPointerDownEvent(2, 30.0, 30.0);
    std::shared_ptr<PointerUpEvent> up2 =
        createSimulatedPointerUpEvent(2, 31.0, 29.0);

    tap.addPointer(down1);
    GestureTester tester;
    tester.closeArena(1);
    // std::this_thread::sleep_for((std::chrono::milliseconds(1000)));
    tester.elapse(Duration(std::chrono::milliseconds(1000)));
    tester.route(move1lr);
    tester.route(move1r);
    tester.route(up1);
    GestureBinding::getInstance().gestureArena.sweep(1);
    EXPECT_EQ(recognized.size() == 2, true);
    EXPECT_EQ(recognized[0], "down");
    EXPECT_EQ(recognized[1], "cancel");

    tap.addPointer(down2);
    tester.closeArena(2);
    // std::this_thread::sleep_for((std::chrono::milliseconds(1000)));
    tester.elapse(Duration(std::chrono::milliseconds(1000)));
    tester.route(up2);
    GestureBinding::getInstance().gestureArena.sweep(2);
    EXPECT_EQ(recognized.size() == 4, true);
    EXPECT_EQ(recognized[0], "down");
    EXPECT_EQ(recognized[1], "cancel");
    EXPECT_EQ(recognized[2], "down");
    EXPECT_EQ(recognized[3], "up");
    tap.dispose();
    recognized.clear();
}

TEST_F(TapTest,
       APrimaryTapRecognizerDoesNotFormCompetitionWithASecondaryTapRecognizer) {
    GTEST_SKIP()
        << "Need to fix the test after inplementing MircoTask and Timer";
    // std::vector<std::string> recognized;
    // TapGestureRecognizer primary =
    //     TapGestureRecognizer("", std::nullopt, std::nullopt);
    // primary.onTapDown = [&recognized](const TapDownDetails &details) {
    //     recognized.push_back("primaryDown");
    // };
    // primary.onTapUp = [&recognized](const TapUpDetails &details) {
    //     recognized.push_back("primaryUp");
    // };
    // primary.onTapCancel = [&recognized]() {
    //     recognized.push_back("primaryCancel");
    // };

    // TapGestureRecognizer primary2 =
    //     TapGestureRecognizer("", std::nullopt, std::nullopt);
    // primary2.onTapDown = [&recognized](const TapDownDetails &details) {
    //     recognized.push_back("primary2Down");
    // };
    // primary2.onTapUp = [&recognized](const TapUpDetails &details) {
    //     recognized.push_back("primary2Up");
    // };
    // primary2.onTapCancel = [&recognized]() {
    //     recognized.push_back("primary2Cancel");
    // };

    // TapGestureRecognizer secondary =
    //     TapGestureRecognizer("", std::nullopt, std::nullopt);
    // secondary.onTapDown = [&recognized](const TapDownDetails &details) {
    //     recognized.push_back("secondaryDown");
    // };
    // secondary.onTapUp = [&recognized](const TapUpDetails &details) {
    //     recognized.push_back("secondaryUp");
    // };
    // secondary.onTapCancel = [&recognized]() {
    //     recognized.push_back("secondaryCancel");
    // };

    // TapGestureRecognizer tertiary =
    //     TapGestureRecognizer("", std::nullopt, std::nullopt);
    // tertiary.onTapDown = [&recognized](const TapDownDetails &details) {
    //     recognized.push_back("tertiaryDown");
    // };
    // tertiary.onTapUp = [&recognized](const TapUpDetails &details) {
    //     recognized.push_back("tertiaryUp");
    // };
    // tertiary.onTapCancel = [&recognized]() {
    //     recognized.push_back("tertiaryCancel");
    // };

    // std::shared_ptr<PointerDownEvent> down1 =
    //     createSimulatedPointerDownEvent(1, 10.0, 10.0);
    // std::shared_ptr<PointerUpEvent> up1 =
    //     createSimulatedPointerUpEvent(1, 11.0, 9.0);

    // primary.addPointer(down1);
    // secondary.addPointer(down1);
    // GestureTester tester;
    // tester.closeArena(1);
    // tester.route(down1);
    // // TOFIX
    // EXPECT_EQ(recognized.size() == 1, true);
    // EXPECT_EQ(recognized[0], "primaryDown");
    // recognized.clear();
    // tester.route(up1);
    // EXPECT_EQ(recognized.size() == 1, true);
    // EXPECT_EQ(recognized[0], "primaryUp");

    // primary.dispose();
    // primary2.dispose();
    // secondary.dispose();
    // tertiary.dispose();
    // recognized.clear();
}

TEST_F(TapTest,
       APrimaryTapRecognizerDoesNotFormCompetitionWithATertiaryTapRecognizer) {
    GTEST_SKIP()
        << "Need to fix the test after inplementing MircoTask and Timer";
    // std::vector<std::string> recognized;
    // TapGestureRecognizer primary =
    //     TapGestureRecognizer("", std::nullopt, std::nullopt);
    // primary.onTapDown = [&recognized](const TapDownDetails &details) {
    //     recognized.push_back("primaryDown");
    // };
    // primary.onTapUp = [&recognized](const TapUpDetails &details) {
    //     recognized.push_back("primaryUp");
    // };
    // primary.onTapCancel = [&recognized]() {
    //     recognized.push_back("primaryCancel");
    // };

    // TapGestureRecognizer primary2 =
    //     TapGestureRecognizer("", std::nullopt, std::nullopt);
    // primary2.onTapDown = [&recognized](const TapDownDetails &details) {
    //     recognized.push_back("primary2Down");
    // };
    // primary2.onTapUp = [&recognized](const TapUpDetails &details) {
    //     recognized.push_back("primary2Up");
    // };
    // primary2.onTapCancel = [&recognized]() {
    //     recognized.push_back("primary2Cancel");
    // };

    // TapGestureRecognizer secondary =
    //     TapGestureRecognizer("", std::nullopt, std::nullopt);
    // secondary.onTapDown = [&recognized](const TapDownDetails &details) {
    //     recognized.push_back("secondaryDown");
    // };
    // secondary.onTapUp = [&recognized](const TapUpDetails &details) {
    //     recognized.push_back("secondaryUp");
    // };
    // secondary.onTapCancel = [&recognized]() {
    //     recognized.push_back("secondaryCancel");
    // };

    // TapGestureRecognizer tertiary =
    //     TapGestureRecognizer("", std::nullopt, std::nullopt);
    // tertiary.onTapDown = [&recognized](const TapDownDetails &details) {
    //     recognized.push_back("tertiaryDown");
    // };
    // tertiary.onTapUp = [&recognized](const TapUpDetails &details) {
    //     recognized.push_back("tertiaryUp");
    // };
    // tertiary.onTapCancel = [&recognized]() {
    //     recognized.push_back("tertiaryCancel");
    // };

    // std::shared_ptr<PointerDownEvent> down1 =
    //     createSimulatedPointerDownEvent(1, 10.0, 10.0);
    // std::shared_ptr<PointerUpEvent> up1 =
    //     createSimulatedPointerUpEvent(1, 11.0, 9.0);

    // primary.addPointer(down1);
    // tertiary.addPointer(down1);
    // GestureTester tester;
    // // TOFIX
    // tester.closeArena(1);
    // tester.route(down1);
    // EXPECT_EQ(recognized.size() == 1, true);
    // EXPECT_EQ(recognized[0], "primaryDown");
    // recognized.clear();
    // tester.route(up1);
    // EXPECT_EQ(recognized.size() == 1, true);
    // EXPECT_EQ(recognized[0], "primaryUp");

    // primary.dispose();
    // primary2.dispose();
    // secondary.dispose();
    // tertiary.dispose();
    // recognized.clear();
}

TEST_F(TapTest,
       PrimaryTapRecognizerFormsCompetitionWithAnotherPrimaryTapRecognizer) {
    GTEST_SKIP()
        << "Need to fix the test after inplementing MircoTask and Timer";
    // std::vector<std::string> recognized;
    // TapGestureRecognizer primary =
    //     TapGestureRecognizer("", std::nullopt, std::nullopt);
    // primary.onTapDown = [&recognized](const TapDownDetails &details) {
    //     recognized.push_back("primaryDown");
    // };
    // primary.onTapUp = [&recognized](const TapUpDetails &details) {
    //     recognized.push_back("primaryUp");
    // };
    // primary.onTapCancel = [&recognized]() {
    //     recognized.push_back("primaryCancel");
    // };

        // TapGestureRecognizer primary2 =
        //     TapGestureRecognizer("", std::nullopt, std::nullopt);
        // primary2.onTapDown = [&recognized](const TapDownDetails &details) {
        //     recognized.push_back("primary2Down");
        // };
        // primary2.onTapUp = [&recognized](const TapUpDetails &details) {
        //     recognized.push_back("primary2Up");
        // };
        // primary2.onTapCancel = [&recognized]() {
        //     recognized.push_back("primary2Cancel");
        // };

        // TapGestureRecognizer secondary =
        //     TapGestureRecognizer("", std::nullopt, std::nullopt);
        // secondary.onTapDown = [&recognized](const TapDownDetails &details) {
        //     recognized.push_back("secondaryDown");
        // };
        // secondary.onTapUp = [&recognized](const TapUpDetails &details) {
        //     recognized.push_back("secondaryUp");
        // };
        // secondary.onTapCancel = [&recognized]() {
        //     recognized.push_back("secondaryCancel");
        // };

        // TapGestureRecognizer tertiary =
        //     TapGestureRecognizer("", std::nullopt, std::nullopt);
        // tertiary.onTapDown = [&recognized](const TapDownDetails &details) {
        //     recognized.push_back("tertiaryDown");
        // };
        // tertiary.onTapUp = [&recognized](const TapUpDetails &details) {
        //     recognized.push_back("tertiaryUp");
        // };
        // tertiary.onTapCancel = [&recognized]() {
        //     recognized.push_back("tertiaryCancel");
        // };

        // std::shared_ptr<PointerDownEvent> down1 =
        //     createSimulatedPointerDownEvent(1, 10.0, 10.0);
        // std::shared_ptr<PointerUpEvent> up1 =
        //     createSimulatedPointerUpEvent(1, 11.0, 9.0);

    // // TOFIX
    // primary.addPointer(down1);
    // primary2.addPointer(down1);
    // GestureTester tester;
    // tester.closeArena(1);
    // tester.route(down1);
    // EXPECT_EQ(recognized.size() == 0, true);
    // std::this_thread::sleep_for((std::chrono::milliseconds(500)));
    // tester.elapse();
    // EXPECT_EQ(recognized.size() == 2, true);
    // EXPECT_EQ(recognized[0], "primaryDown");
    // EXPECT_EQ(recognized[1], "primary2Down");

    // primary.dispose();
    // primary2.dispose();
    // secondary.dispose();
    // tertiary.dispose();
    // recognized.clear();
}

TEST_F(TapTest, PrimaryTapShouldTriggerPrimaryCallbacks) {
    GTEST_SKIP()
        << "Need to fix the test after inplementing MircoTask and Timer";
    // std::vector<std::string> recognized;
    // TapGestureRecognizer tap =
    //     TapGestureRecognizer("", std::nullopt, std::nullopt);
    // tap.onTapDown = [&recognized](const TapDownDetails &details) {
    //     recognized.push_back("primaryDown");
    // };
    // tap.onTapUp = [&recognized](const TapUpDetails &details) {
    //     recognized.push_back("primaryUp");
    // };
    // tap.onTap = [&recognized]() { recognized.push_back("primary"); };
    // tap.onTapCancel = [&recognized]() {
    //     recognized.push_back("primaryCancel");
    // };
    // tap.onSecondaryTapDown = [&recognized](const TapDownDetails &details) {
    //     recognized.push_back("secondaryDown");
    // };
    // tap.onSecondaryTapUp = [&recognized](const TapUpDetails &details) {
    //     recognized.push_back("secondaryUp");
    // };
    // tap.onSecondaryTapCancel = [&recognized]() {
    //     recognized.push_back("secondaryCancel");
    // };
    // tap.onTertiaryTapDown = [&recognized](const TapDownDetails &details) {
    //     recognized.push_back("tertiaryDown");
    // };
    // tap.onTertiaryTapUp = [&recognized](const TapUpDetails &details) {
    //     recognized.push_back("tertiaryUp");
    // };
    // tap.onTertiaryTapCancel = [&recognized]() {
    //     recognized.push_back("tertiaryCancel");
    // };

    // std::shared_ptr<PointerDownEvent> down1 =
    //     createSimulatedPointerDownEvent(1, 10.0, 10.0);
    // std::shared_ptr<PointerUpEvent> up1 =
    //     createSimulatedPointerUpEvent(1, 11.0, 9.0);

    // tap.addPointer(down1);
    // GestureTester tester;
    // tester.closeArena(1);
    // EXPECT_TRUE(recognized.empty());
    // std::this_thread::sleep_for((std::chrono::milliseconds(500)));
    // tester.elapse(Duration(std::chrono::milliseconds(500)));
    // EXPECT_EQ(recognized.size() == 1, true);
    // EXPECT_EQ(recognized[0], "primaryDown");
    // recognized.clear();

    // tester.route(up1);
    // EXPECT_EQ(recognized.size() == 2, true);
    // EXPECT_EQ(recognized[0], "primaryUp");
    // EXPECT_EQ(recognized[1], "primary");
    // GestureBinding::getInstance().gestureArena.sweep(1);

    // recognized.clear();
    // tap.dispose();
}

TEST_F(TapTest, PrimaryTapCancelTriggerPrimaryCallbacks) {
    GTEST_SKIP()
        << "Need to fix the test after inplementing MircoTask and Timer";
    // std::vector<std::string> recognized;
    // TapGestureRecognizer tap =
    //     TapGestureRecognizer("", std::nullopt, std::nullopt);
    // tap.onTapDown = [&recognized](const TapDownDetails &details) {
    //     recognized.push_back("primaryDown");
    // };
    // tap.onTapUp = [&recognized](const TapUpDetails &details) {
    //     recognized.push_back("primaryUp");
    // };
    // tap.onTap = [&recognized]() { recognized.push_back("primary"); };
    // tap.onTapCancel = [&recognized]() {
    //     recognized.push_back("primaryCancel");
    // };
    // tap.onSecondaryTapDown = [&recognized](const TapDownDetails &details) {
    //     recognized.push_back("secondaryDown");
    // };
    // tap.onSecondaryTapUp = [&recognized](const TapUpDetails &details) {
    //     recognized.push_back("secondaryUp");
    // };
    // tap.onSecondaryTapCancel = [&recognized]() {
    //     recognized.push_back("secondaryCancel");
    // };
    // tap.onTertiaryTapDown = [&recognized](const TapDownDetails &details) {
    //     recognized.push_back("tertiaryDown");
    // };
    // tap.onTertiaryTapUp = [&recognized](const TapUpDetails &details) {
    //     recognized.push_back("tertiaryUp");
    // };
    // tap.onTertiaryTapCancel = [&recognized]() {
    //     recognized.push_back("tertiaryCancel");
    // };

    // std::shared_ptr<PointerDownEvent> down1 =
    //     createSimulatedPointerDownEvent(1, 10.0, 10.0);
    // std::shared_ptr<PointerUpEvent> up1 =
    //     createSimulatedPointerUpEvent(1, 11.0, 9.0);

    // tap.addPointer(down1);
    // GestureTester tester;
    // tester.closeArena(1);
    // EXPECT_TRUE(recognized.empty());
    // std::this_thread::sleep_for((std::chrono::milliseconds(500)));
    // tester.elapse(Duration(std::chrono::milliseconds(500)));
    // EXPECT_EQ(recognized.size() == 1, true);
    // EXPECT_EQ(recognized[0], "primaryDown");
    // recognized.clear();
    // std::shared_ptr<PointerCancelEvent> cancel1 =
    //     createSimulatedPointerCancelEvent(1, 0.0, 0.0);
    // tester.route(cancel1);
    // EXPECT_EQ(recognized.size() == 1, true);
    // EXPECT_EQ(recognized[0], "primaryCancel");
    // GestureBinding::getInstance().gestureArena.sweep(1);

    // recognized.clear();
    // tap.dispose();
}

TEST_F(TapTest, SecondaryTapShouldTriggerSecondaryCallbacks) {
    GTEST_SKIP()
        << "Need to fix the test after inplementing MircoTask and Timer";
    // std::vector<std::string> recognized;
    // TapGestureRecognizer tap =
    //     TapGestureRecognizer("", std::nullopt, std::nullopt);
    // tap.onTapDown = [&recognized](const TapDownDetails &details) {
    //     recognized.push_back("primaryDown");
    // };
    // tap.onTapUp = [&recognized](const TapUpDetails &details) {
    //     recognized.push_back("primaryUp");
    // };
    // tap.onTap = [&recognized]() { recognized.push_back("primary"); };
    // tap.onTapCancel = [&recognized]() {
    //     recognized.push_back("primaryCancel");
    // };
    // tap.onSecondaryTapDown = [&recognized](const TapDownDetails &details) {
    //     recognized.push_back("secondaryDown");
    // };
    // tap.onSecondaryTapUp = [&recognized](const TapUpDetails &details) {
    //     recognized.push_back("secondaryUp");
    // };
    // tap.onSecondaryTapCancel = [&recognized]() {
    //     recognized.push_back("secondaryCancel");
    // };
    // tap.onTertiaryTapDown = [&recognized](const TapDownDetails &details) {
    //     recognized.push_back("tertiaryDown");
    // };
    // tap.onTertiaryTapUp = [&recognized](const TapUpDetails &details) {
    //     recognized.push_back("tertiaryUp");
    // };
    // tap.onTertiaryTapCancel = [&recognized]() {
    //     recognized.push_back("tertiaryCancel");
    // };

    // std::shared_ptr<PointerDownEvent> down5 =
    //     createSimulatedPointerDownEventWithButtons(5, 20.0, 20.0,
    //                                                kSecondaryButton);
    // std::shared_ptr<PointerUpEvent> up5 =
    //     createSimulatedPointerUpEvent(5, 20.0, 20.0);

    // tap.addPointer(down5);
    // GestureTester tester;
    // tester.closeArena(5);
    // EXPECT_TRUE(recognized.empty());
    // std::this_thread::sleep_for((std::chrono::milliseconds(500)));
    // tester.elapse(Duration(std::chrono::milliseconds(500)));
    // EXPECT_EQ(recognized.size() == 1, true);
    // EXPECT_EQ(recognized[0], "secondaryDown");
    // recognized.clear();
    // tester.route(up5);
    // GestureBinding::getInstance().gestureArena.sweep(5);
    // EXPECT_EQ(recognized.size() == 1, true);
    // EXPECT_EQ(recognized[0], "secondaryUp");

    // recognized.clear();
    // tap.dispose();
}

TEST_F(TapTest, TertiaryTapShouldTriggerTertiaryCallbacks) {
    GTEST_SKIP()
        << "Need to fix the test after inplementing MircoTask and Timer";
    // std::vector<std::string> recognized;
    // TapGestureRecognizer tap =
    //     TapGestureRecognizer("", std::nullopt, std::nullopt);
    // tap.onTapDown = [&recognized](const TapDownDetails &details) {
    //     recognized.push_back("primaryDown");
    // };
    // tap.onTapUp = [&recognized](const TapUpDetails &details) {
    //     recognized.push_back("primaryUp");
    // };
    // tap.onTap = [&recognized]() { recognized.push_back("primary"); };
    // tap.onTapCancel = [&recognized]() {
    //     recognized.push_back("primaryCancel");
    // };
    // tap.onSecondaryTapDown = [&recognized](const TapDownDetails &details) {
    //     recognized.push_back("secondaryDown");
    // };
    // tap.onSecondaryTapUp = [&recognized](const TapUpDetails &details) {
    //     recognized.push_back("secondaryUp");
    // };
    // tap.onSecondaryTapCancel = [&recognized]() {
    //     recognized.push_back("secondaryCancel");
    // };
    // tap.onTertiaryTapDown = [&recognized](const TapDownDetails &details) {
    //     recognized.push_back("tertiaryDown");
    // };
    // tap.onTertiaryTapUp = [&recognized](const TapUpDetails &details) {
    //     recognized.push_back("tertiaryUp");
    // };
    // tap.onTertiaryTapCancel = [&recognized]() {
    //     recognized.push_back("tertiaryCancel");
    // };

    // std::shared_ptr<PointerDownEvent> down6 =
    //     createSimulatedPointerDownEventWithButtons(6, 20.0, 20.0,
    //                                                kTertiaryButton);
    // std::shared_ptr<PointerUpEvent> up6 =
    //     createSimulatedPointerUpEvent(6, 20.0, 20.0);

    // tap.addPointer(down6);
    // GestureTester tester;
    // tester.closeArena(6);
    // EXPECT_TRUE(recognized.empty());
    // std::this_thread::sleep_for((std::chrono::milliseconds(500)));
    // tester.elapse(Duration(std::chrono::milliseconds(500)));
    // EXPECT_EQ(recognized.size() == 1, true);
    // EXPECT_EQ(recognized[0], "tertiaryDown");
    // recognized.clear();
    // tester.route(up6);
    // GestureBinding::getInstance().gestureArena.sweep(6);
    // EXPECT_EQ(recognized.size() == 1, true);
    // EXPECT_EQ(recognized[0], "tertiaryUp");

    // recognized.clear();
    // tap.dispose();
}

TEST_F(TapTest, ASecondaryTapCancelShouldTriggerSecondaryCallbacks) {
    GTEST_SKIP()
        << "Need to fix the test after inplementing MircoTask and Timer";
    // std::vector<std::string> recognized;
    // TapGestureRecognizer tap =
    //     TapGestureRecognizer("", std::nullopt, std::nullopt);
    // tap.onTapDown = [&recognized](const TapDownDetails &details) {
    //     recognized.push_back("primaryDown");
    // };
    // tap.onTapUp = [&recognized](const TapUpDetails &details) {
    //     recognized.push_back("primaryUp");
    // };
    // tap.onTap = [&recognized]() { recognized.push_back("primary"); };
    // tap.onTapCancel = [&recognized]() {
    //     recognized.push_back("primaryCancel");
    // };
    // tap.onSecondaryTapDown = [&recognized](const TapDownDetails &details) {
    //     recognized.push_back("secondaryDown");
    // };
    // tap.onSecondaryTapUp = [&recognized](const TapUpDetails &details) {
    //     recognized.push_back("secondaryUp");
    // };
    // tap.onSecondaryTapCancel = [&recognized]() {
    //     recognized.push_back("secondaryCancel");
    // };
    // tap.onTertiaryTapDown = [&recognized](const TapDownDetails &details) {
    //     recognized.push_back("tertiaryDown");
    // };
    // tap.onTertiaryTapUp = [&recognized](const TapUpDetails &details) {
    //     recognized.push_back("tertiaryUp");
    // };
    // tap.onTertiaryTapCancel = [&recognized]() {
    //     recognized.push_back("tertiaryCancel");
    // };

    // std::shared_ptr<PointerDownEvent> down5 =
    //     createSimulatedPointerDownEventWithButtons(5, 20.0, 20.0,
    //                                                kSecondaryButton);
    // std::shared_ptr<PointerCancelEvent> cancel5 =
    //     createSimulatedPointerCancelEvent(5, 0.0, 0.0);

    // tap.addPointer(down5);
    // GestureTester tester;
    // tester.closeArena(5);
    // EXPECT_TRUE(recognized.empty());
    // std::this_thread::sleep_for((std::chrono::milliseconds(500)));
    // tester.elapse(Duration(std::chrono::milliseconds(500)));
    // EXPECT_EQ(recognized.size() == 1, true);
    // EXPECT_EQ(recognized[0], "secondaryDown");
    // recognized.clear();
    // tester.route(cancel5);
    // GestureBinding::getInstance().gestureArena.sweep(5);
    // EXPECT_EQ(recognized.size() == 1, true);
    // EXPECT_EQ(recognized[0], "secondaryCancel");

    // recognized.clear();
    // tap.dispose();
}

TEST_F(TapTest, ATertiaryTapCancelShouldTriggerTertiaryCallbacks) {
    GTEST_SKIP()
        << "Need to fix the test after inplementing MircoTask and Timer";
    // std::vector<std::string> recognized;
    // TapGestureRecognizer tap =
    //     TapGestureRecognizer("", std::nullopt, std::nullopt);
    // tap.onTapDown = [&recognized](const TapDownDetails &details) {
    //     recognized.push_back("primaryDown");
    // };
    // tap.onTapUp = [&recognized](const TapUpDetails &details) {
    //     recognized.push_back("primaryUp");
    // };
    // tap.onTap = [&recognized]() { recognized.push_back("primary"); };
    // tap.onTapCancel = [&recognized]() {
    //     recognized.push_back("primaryCancel");
    // };
    // tap.onSecondaryTapDown = [&recognized](const TapDownDetails &details) {
    //     recognized.push_back("secondaryDown");
    // };
    // tap.onSecondaryTapUp = [&recognized](const TapUpDetails &details) {
    //     recognized.push_back("secondaryUp");
    // };
    // tap.onSecondaryTapCancel = [&recognized]() {
    //     recognized.push_back("secondaryCancel");
    // };
    // tap.onTertiaryTapDown = [&recognized](const TapDownDetails &details) {
    //     recognized.push_back("tertiaryDown");
    // };
    // tap.onTertiaryTapUp = [&recognized](const TapUpDetails &details) {
    //     recognized.push_back("tertiaryUp");
    // };
    // tap.onTertiaryTapCancel = [&recognized]() {
    //     recognized.push_back("tertiaryCancel");
    // };

    // std::shared_ptr<PointerDownEvent> down6 =
    //     createSimulatedPointerDownEventWithButtons(5, 20.0, 20.0,
    //                                                kTertiaryButton);
    // std::shared_ptr<PointerCancelEvent> cancel6 =
    //     createSimulatedPointerCancelEvent(6, 0.0, 0.0);

    // tap.addPointer(down6);
    // GestureTester tester;
    // tester.closeArena(6);
    // EXPECT_TRUE(recognized.empty());
    // std::this_thread::sleep_for((std::chrono::milliseconds(500)));
    // tester.elapse(Duration(std::chrono::milliseconds(500)));
    // EXPECT_EQ(recognized.size() == 1, true);
    // EXPECT_EQ(recognized[0], "tertiaryDown");
    // recognized.clear();
    // tester.route(cancel6);
    // GestureBinding::getInstance().gestureArena.sweep(6);
    // EXPECT_EQ(recognized.size() == 1, true);
    // EXPECT_EQ(recognized[0], "tertiaryCancel");

    // recognized.clear();
    // tap.dispose();
}
} // namespace testing
} // namespace keels