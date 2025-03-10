#include "flutter/testing/testing.h"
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

    std::shared_ptr<PointerEvent>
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

    std::shared_ptr<PointerEvent>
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

    std::shared_ptr<PointerEvent>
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
    TestGestureRecognizer(int debugOwner) : GestureRecognizer(debugOwner) {}

    std::string DebugDescription() override {
        return "debugDescription content";
    }

    void AddPointer(const PointerDownEvent &event) override {}

    void AcceptGesture(int pointer) override {}

    void RejectGesture(int pointer) override {}
};

class IndefiniteGestureRecognizer : public GestureRecognizer {
public:
    void AddAllowedPointer(const PointerDownEvent &event) override {
        GestureBinding::GetInstance().gesture_arena.Add(event.getPointer(),
                                                        this);
    }

    void AcceptGesture(int pointer) override {}

    void RejectGesture(int pointer) override {}

    std::string DebugDescription() override { return "Unresolving"; }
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
        : PrimaryPointerGestureRecognizer(preAcceptSlopTolerance,
                                          postAcceptSlopTolerance),
          resolution_(resolution), onAcceptGesture_(onAcceptGesture),
          onRejectGesture_(onRejectGesture) {}

    void AcceptGesture(int pointer) override {
        PrimaryPointerGestureRecognizer::AcceptGesture(pointer);
        if (onAcceptGesture_) {
            onAcceptGesture_();
        }
    }

    void RejectGesture(int pointer) override {
        PrimaryPointerGestureRecognizer::RejectGesture(pointer);
        if (onRejectGesture_) {
            onRejectGesture_();
        }
    }

    // void HandlePrimaryPointer(const PointerEvent& event) override {
    //     if (dynamic_cast<const T*>(&event)) {
    //         Resolve(resolution_);
    //     }
    // }

    std::string DebugDescription() override { return "TestPrimaryPointer"; }

private:
    GestureDisposition resolution_;
    std::function<void()> onAcceptGesture_;
    std::function<void()> onRejectGesture_;
};

TEST_F(RecognizerTest, CleansUpStateAfterWinningArena) {
    std::vector<std::string> resolutions;
    flutter::IndefiniteGestureRecognizer indefinite;
    flutter::TestPrimaryPointerGestureRecognizer<flutter::PointerUpEvent>
        accepting(
            flutter::GestureDisposition::kAccepted,
            [&resolutions]() { resolutions.push_back("accepted"); },
            [&resolutions]() { resolutions.push_back("rejected"); });

    EXPECT_EQ(accepting.GetState(), flutter::GestureRecognizerState::kReady);
    EXPECT_EQ(accepting.GetPrimaryPointer(), 0);
    EXPECT_EQ(accepting.GetInitialPosition().has_value(), false);
    EXPECT_EQ(resolutions.size(), 0);

    indefinite.AddPointer(down);
    accepting.AddPointer(down);
    EXPECT_EQ(accepting.GetState(), flutter::GestureRecognizerState::kPossible);
    EXPECT_EQ(accepting.GetPrimaryPointer(), 5);
    EXPECT_EQ(accepting.GetInitialPosition()->global, down.position);
    EXPECT_EQ(accepting.GetInitialPosition()->local, down.localPosition);
    EXPECT_EQ(resolutions.size(), 0);

    flutter::GestureTester::CloseArena(5);
    flutter::GestureTester::AsyncFlushMicrotasks();
    flutter::GestureTester::Route(down);
    flutter::GestureTester::Route(up);
    EXPECT_EQ(accepting.GetState(), flutter::GestureRecognizerState::kDefunct);
    EXPECT_EQ(accepting.GetPrimaryPointer(), 0);
    EXPECT_EQ(accepting.GetInitialPosition().has_value(), false);
    EXPECT_EQ(resolutions.size(), 1);
    EXPECT_STREQ(resolutions[0].c_str(), "accepted");
}

TEST_F(RecognizerTest, CleansUpStateAfterLosingArena) {
    std::vector<std::string> resolutions;
    flutter::IndefiniteGestureRecognizer indefinite;
    flutter::TestPrimaryPointerGestureRecognizer<flutter::PointerMoveEvent>
        rejecting(
            flutter::GestureDisposition::kRejected,
            [&resolutions]() { resolutions.push_back("accepted"); },
            [&resolutions]() { resolutions.push_back("rejected"); });

    EXPECT_EQ(rejecting.GetState(), flutter::GestureRecognizerState::kReady);
    EXPECT_EQ(rejecting.GetPrimaryPointer(), 0);
    EXPECT_EQ(rejecting.GetInitialPosition().has_value(), false);
    EXPECT_EQ(resolutions.size(), 0);

    indefinite.AddPointer(down);
    rejecting.AddPointer(down);
    EXPECT_EQ(rejecting.GetState(), flutter::GestureRecognizerState::kPossible);
    EXPECT_EQ(rejecting.GetPrimaryPointer(), 5);
    EXPECT_EQ(rejecting.GetInitialPosition()->global, down.position);
    EXPECT_EQ(rejecting.GetInitialPosition()->local, down.localPosition);
    EXPECT_EQ(resolutions.size(), 0);

    flutter::GestureTester::CloseArena(5);
    flutter::GestureTester::AsyncFlushMicrotasks();
    flutter::GestureTester::Route(down);
    flutter::GestureTester::Route(move);
    EXPECT_EQ(rejecting.GetState(), flutter::GestureRecognizerState::kDefunct);
    EXPECT_EQ(rejecting.GetPrimaryPointer(), 5);
    EXPECT_EQ(rejecting.GetInitialPosition()->global, down.position);
    EXPECT_EQ(rejecting.GetInitialPosition()->local, down.localPosition);
    EXPECT_EQ(resolutions.size(), 1);
    EXPECT_STREQ(resolutions[0].c_str(), "rejected");

    flutter::GestureTester::Route(up);
    EXPECT_EQ(rejecting.GetState(), flutter::GestureRecognizerState::kReady);
    EXPECT_EQ(rejecting.GetPrimaryPointer(), 0);
    EXPECT_EQ(rejecting.GetInitialPosition().has_value(), false);
    EXPECT_EQ(resolutions.size(), 1);
    EXPECT_STREQ(resolutions[0].c_str(), "rejected");
}

TEST_F(RecognizerTest, WorksProperlyWhenRecycled) {
    std::vector<std::string> resolutions;
    flutter::IndefiniteGestureRecognizer indefinite;
    flutter::TestPrimaryPointerGestureRecognizer<flutter::PointerUpEvent>
        accepting(
            flutter::GestureDisposition::kAccepted,
            [&resolutions]() { resolutions.push_back("accepted"); },
            [&resolutions]() { resolutions.push_back("rejected"); }, 15, 1000);

    // Send one complete pointer sequence
    indefinite.AddPointer(down);
    accepting.AddPointer(down);
    flutter::GestureTester::CloseArena(5);
    flutter::GestureTester::AsyncFlushMicrotasks();
    flutter::GestureTester::Route(down);
    flutter::GestureTester::Route(up);
    EXPECT_EQ(resolutions.size(), 1);
    EXPECT_STREQ(resolutions[0].c_str(), "accepted");
    resolutions.clear();

    // Send a follow-on sequence that breaks preAcceptSlopTolerance
    indefinite.AddPointer(down2);
    accepting.AddPointer(down2);
    flutter::GestureTester::CloseArena(6);
    flutter::GestureTester::AsyncFlushMicrotasks();
    flutter::GestureTester::Route(down2);
    flutter::GestureTester::Route(move2);
    EXPECT_EQ(resolutions.size(), 1);
    EXPECT_STREQ(resolutions[0].c_str(), "rejected");
    flutter::GestureTester::Route(up2);
    EXPECT_EQ(resolutions.size(), 2);
    EXPECT_STREQ(resolutions[1].c_str(), "rejected");
}

} // namespace testing
} // namespace keels