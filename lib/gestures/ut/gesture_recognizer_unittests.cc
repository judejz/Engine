#include "events.h"
#include "flutter/testing/testing.h"
#include "gesture_binding.h"
#include "gesture_tester.h"
#include "recognizer.h"
#include "gtest/gtest.h"

namespace keels {
namespace testing {
class RecognizerTest : public ::testing::Test {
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

    std::shared_ptr<PointerMoveEvent>
    createSimulatedPointerMoveEvent(int pointer, double x, double y) {
        return std::make_shared<PointerMoveEvent>(
            0,                        // viewId
            0,                        // embedderId
            Duration::Zero(),         // timeStamp
            pointer,                  // pointer
            PointerDeviceKind::TOUCH, // kind
            0,                        // device
            Offset(x, y),             // position
            Offset::zero,             // delta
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
            0.0,                      // tilt
            0,                        // platformData
            false                     // synthesized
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

class TestGestureRecognizer : public GestureRecognizer {
public:
    TestGestureRecognizer() : GestureRecognizer() {}

    std::string debugDescription() const override {
        return "debugDescription content";
    }

    void addPointer(std::shared_ptr<PointerDownEvent> &event) override {}

    void acceptGesture(int pointer) override {}

    void rejectGesture(int pointer) override {}
};

class IndefiniteGestureRecognizer : public GestureRecognizer {
public:
    void addAllowedPointer(std::shared_ptr<PointerDownEvent> &event) override {
        GestureBinding::getInstance().gestureArena.add(event->getPointer(),
                                                       this);
    }

    void acceptGesture(int pointer) override {}

    void rejectGesture(int pointer) override {}

    std::string debugDescription() const override { return "Unresolving"; }
};

// template <typename T>
class TestPrimaryPointerGestureRecognizer
    : public PrimaryPointerGestureRecognizer {
public:
    TestPrimaryPointerGestureRecognizer(GestureDisposition resolution,
                                        std::function<void()> onAcceptGesture,
                                        std::function<void()> onRejectGesture,
                                        float preAcceptSlopTolerance = 18.0f,
                                        float postAcceptSlopTolerance = 1000.0f)
        : PrimaryPointerGestureRecognizer(std::nullopt, preAcceptSlopTolerance,
                                          postAcceptSlopTolerance),
          resolution_(resolution), onAcceptGesture_(onAcceptGesture),
          onRejectGesture_(onRejectGesture) {}

    void acceptGesture(int pointer) override {
        PrimaryPointerGestureRecognizer::acceptGesture(pointer);
        if (onAcceptGesture_) {
            onAcceptGesture_();
        }
    }

    void rejectGesture(int pointer) override {
        PrimaryPointerGestureRecognizer::rejectGesture(pointer);
        if (onRejectGesture_) {
            onRejectGesture_();
        }
    }

    void handlePrimaryPointer(std::shared_ptr<PointerEvent> event) override {
        if (event->getType() == eventType_ || event->getType() == transType_) {
            resolve(resolution_);
        }
    }

    std::string debugDescription() const override {
        return "TestPrimaryPointer";
    }

    void setEventType(PointerEventType type) { eventType_ = type; }

    void setTransType(PointerEventType type) { transType_ = type; }

private:
    GestureDisposition resolution_;
    PointerEventType eventType_ = PointerEventType::kUnknown;
    PointerEventType transType_ = PointerEventType::kUnknown;
    std::function<void()> onAcceptGesture_;
    std::function<void()> onRejectGesture_;
};

TEST_F(RecognizerTest, GestureRecognizerSmoketest) {
    TestGestureRecognizer recognizer;
    EXPECT_EQ(recognizer.debugDescription() == "debugDescription content",
              true);
}

TEST_F(RecognizerTest, OffsetPair) {
    const OffsetPair offset1(Offset(10, 20), Offset(30, 40));

    EXPECT_EQ(offset1.local, Offset(10, 20));
    EXPECT_EQ(offset1.global, Offset(30, 40));

    const OffsetPair offset2(Offset(50, 60), Offset(70, 80));

    const OffsetPair sum = offset2 + offset1;
    EXPECT_EQ(sum.local, Offset(60, 80));
    EXPECT_EQ(sum.global, Offset(100, 120));

    const OffsetPair difference = offset2 - offset1;
    EXPECT_EQ(difference.local, Offset(40, 40));
    EXPECT_EQ(difference.global, Offset(40, 40));
}

TEST_F(RecognizerTest, CleansUpStateAfterWinningArena) {
    std::vector<std::string> resolutions;
    IndefiniteGestureRecognizer indefinite;
    TestPrimaryPointerGestureRecognizer accepting(
        GestureDisposition::accepted,
        [&resolutions]() { resolutions.push_back("accepted"); },
        [&resolutions]() { resolutions.push_back("rejected"); });
    accepting.setEventType(PointerEventType::kPointerUp);
    accepting.setTransType(PointerEventType::kTransPointerUp);

    EXPECT_EQ(accepting.getState(), GestureRecognizerState::ready);
    EXPECT_EQ(accepting.getPrimaryPointer().has_value(), false);
    EXPECT_EQ(accepting.getInitialPosition().has_value(), false);
    EXPECT_EQ(resolutions.size() == 0, true);

    std::shared_ptr<PointerDownEvent> down =
        createSimulatedPointerDownEvent(5, 10.0, 10.0);
    std::shared_ptr<PointerUpEvent> up =
        createSimulatedPointerUpEvent(5, 15, 15);
    indefinite.addPointer(down);
    accepting.addPointer(down);
    EXPECT_EQ(accepting.getState(), GestureRecognizerState::possible);
    EXPECT_EQ(accepting.getPrimaryPointer().value(), 5);
    EXPECT_EQ(accepting.getInitialPosition()->global == down->getPosition(),
              true);
    EXPECT_EQ(accepting.getInitialPosition()->local == down->getLocalPosition(),
              true);
    EXPECT_EQ(resolutions.size() == 0, true);
    GestureTester tester;
    tester.closeArena(5);
    // tester.asyncFlushMicrotasks();
    tester.route(down);
    tester.route(up);
    EXPECT_EQ(accepting.getState(), GestureRecognizerState::ready);
    EXPECT_EQ(accepting.getPrimaryPointer().value(), 5);
    EXPECT_EQ(accepting.getInitialPosition().has_value(), false);
    EXPECT_EQ(resolutions.size() == 1, true);
    EXPECT_STREQ(resolutions[0].c_str(), "accepted");
}

TEST_F(RecognizerTest, CleansUpStateAfterLosingArena) {
    std::vector<std::string> resolutions;
    IndefiniteGestureRecognizer indefinite;
    TestPrimaryPointerGestureRecognizer rejecting(
        GestureDisposition::rejected,
        [&resolutions]() { resolutions.push_back("accepted"); },
        [&resolutions]() { resolutions.push_back("rejected"); });
    rejecting.setEventType(PointerEventType::kPointerMove);
    rejecting.setTransType(PointerEventType::kTransPointerMove);

    EXPECT_EQ(rejecting.getState(), GestureRecognizerState::ready);
    EXPECT_EQ(rejecting.getPrimaryPointer().has_value(), false);
    EXPECT_EQ(rejecting.getInitialPosition().has_value(), false);
    EXPECT_EQ(resolutions.empty(), true);

    std::shared_ptr<PointerDownEvent> down =
        createSimulatedPointerDownEvent(5, 10.0, 10.0);
    std::shared_ptr<PointerMoveEvent> move =
        createSimulatedPointerMoveEvent(5, 15.0, 15.0);
    std::shared_ptr<PointerUpEvent> up =
        createSimulatedPointerUpEvent(5, 15.0, 15.0);
    indefinite.addPointer(down);
    rejecting.addPointer(down);
    EXPECT_EQ(rejecting.getState(), GestureRecognizerState::possible);
    EXPECT_EQ(rejecting.getPrimaryPointer().value(), 5);
    EXPECT_EQ(rejecting.getInitialPosition()->global == down->getPosition(),
              true);
    EXPECT_EQ(rejecting.getInitialPosition()->local == down->getLocalPosition(),
              true);
    EXPECT_EQ(resolutions.empty(), true);

    GestureTester tester;
    tester.closeArena(5);
    // tester.asyncFlushMicrotasks();
    tester.route(down);
    tester.route(move);
    EXPECT_EQ(rejecting.getState(), GestureRecognizerState::defunct);
    EXPECT_EQ(rejecting.getPrimaryPointer().value(), 5);
    EXPECT_EQ(rejecting.getInitialPosition()->global == down->getPosition(),
              true);
    EXPECT_EQ(rejecting.getInitialPosition()->local == down->getLocalPosition(),
              true);
    EXPECT_EQ(resolutions.size() == 1, true);
    EXPECT_STREQ(resolutions[0].c_str(), "rejected");

    tester.route(up);
    EXPECT_EQ(rejecting.getState(), GestureRecognizerState::ready);
    EXPECT_EQ(rejecting.getPrimaryPointer().value(), 5);
    EXPECT_EQ(rejecting.getInitialPosition().has_value(), false);
    EXPECT_EQ(resolutions.size() == 1, true);
    EXPECT_STREQ(resolutions[0].c_str(), "rejected");
}

TEST_F(RecognizerTest, WorksProperlyWhenRecycled) {
    std::vector<std::string> resolutions;
    IndefiniteGestureRecognizer indefinite;
    TestPrimaryPointerGestureRecognizer accepting(
        GestureDisposition::accepted,
        [&resolutions]() { resolutions.push_back("accepted"); },
        [&resolutions]() { resolutions.push_back("rejected"); },
        15,  // preAcceptSlopTolerance
        1000 // postAcceptSlopTolerance
    );
    accepting.setEventType(PointerEventType::kPointerUp);
    accepting.setTransType(PointerEventType::kTransPointerUp);

    std::shared_ptr<PointerDownEvent> down =
        createSimulatedPointerDownEvent(5, 10.0, 10.0);
    std::shared_ptr<PointerUpEvent> up =
        createSimulatedPointerUpEvent(5, 15.0, 15.0);
    indefinite.addPointer(down);
    accepting.addPointer(down);
    GestureTester tester;
    tester.closeArena(5);
    // tester.asyncFlushMicrotasks();
    tester.route(down);
    tester.route(up);
    EXPECT_EQ(resolutions.size() == 1, true);
    EXPECT_STREQ(resolutions[0].c_str(), "accepted");
    resolutions.clear();
    EXPECT_EQ(resolutions.size() == 0, true);

    std::shared_ptr<PointerDownEvent> down2 =
        createSimulatedPointerDownEvent(6, 10.0, 10.0);
    std::shared_ptr<PointerMoveEvent> move2 =
        createSimulatedPointerMoveEvent(6, 100.0, 200.0);
    std::shared_ptr<PointerUpEvent> up2 =
        createSimulatedPointerUpEvent(6, 100.0, 200.0);
    indefinite.addPointer(down2);
    accepting.addPointer(down2);
    tester.closeArena(6);
    // tester.asyncFlushMicrotasks();
    tester.route(down2);
    tester.route(move2);
    EXPECT_EQ(resolutions.size() == 1, true);
    EXPECT_STREQ(resolutions[0].c_str(), "rejected");
    tester.route(up2);
    EXPECT_EQ(resolutions.size() == 1, true);
    EXPECT_STREQ(resolutions[0].c_str(), "rejected");
}
} // namespace testing
} // namespace keels