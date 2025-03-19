/*
 * Copyright 2014 The Flutter Authors. All rights reserved.
 * Use of this source code is governed by a BSD-style license that can be
 * found in the LICENSE file.
 */

#include "gtest/gtest.h"
#include "flutter/lib/gestures/scale.h"
#include "flutter/lib/gestures/test_pointer.h"
#include "flutter/lib/gestures/ut/gesture_tester.h"

namespace keels {

class GestureScaleTest : public ::testing::Test {
protected:
  void SetUp() override {}
  void TearDown() override {}
};

TEST_F(GestureScaleTest, RejectsScaleGesturesFromUnallowedDeviceKinds) {
    testing::GestureTester tester;
    std::set<PointerDeviceKind> supportDeviceKind = {PointerDeviceKind::TOUCH};
    ScaleGestureRecognizer scale = ScaleGestureRecognizer("", supportDeviceKind);
    bool didStartScaling = false;
    scale.onStart = [&didStartScaling](const ScaleStartDetails& details) {
        didStartScaling = true;
    };

    double updatedScale = -10000.0f; // invalid scale value
    scale.onUpdate = [&updatedScale](const ScaleUpdateDetails& details) {
        updatedScale = details.scale;
    };

    TestPointer mousePointer = TestPointer(1, PointerDeviceKind::MOUSE);
    auto down = std::make_shared<PointerDownEvent>(mousePointer.down(std::make_shared<Offset>(Offset::zero)));
    scale.addPointer(down);
    tester.closeArena(1);

    // One-finger panning
    tester.route(down);
    EXPECT_FALSE(didStartScaling);
    EXPECT_EQ(updatedScale, -10000.0f);

    // Using a mouse, the scale gesture shouldn't even start.
    auto move = std::make_shared<PointerMoveEvent>(mousePointer.move(std::make_shared<Offset>(Offset(20.0f, 30.0f))));
    tester.route(move);
    EXPECT_FALSE(didStartScaling);
    EXPECT_EQ(updatedScale, -10000.0f);
    scale.dispose();
}

TEST_F(GestureScaleTest, ScaleGesturesFromAllowedCannotEndFromUnallowed) {
    GTEST_SKIP() << "This test is currently disabled due to a bug in the gesture detection logic.";
//   testing::GestureTester tester;
//   std::set<PointerDeviceKind> supportDeviceKind = {PointerDeviceKind::TOUCH};
//   ScaleGestureRecognizer scale = ScaleGestureRecognizer("", supportDeviceKind);

//   bool didStartScale = false;
//   Offset updatedFocalPoint = Offset(-1.0f, -1.0f); // 初始无效值
//   scale.onStart = [&didStartScale, &updatedFocalPoint](const ScaleStartDetails& details) {
//       didStartScale = true;
//       updatedFocalPoint = details.focalPoint;
//   };

//   double updatedScale = -10000.0f;
//   scale.onUpdate = [&updatedScale, &updatedFocalPoint](const ScaleUpdateDetails& details) {
//       updatedScale = details.scale;
//       updatedFocalPoint = details.focalPoint;
//   };

//   bool didEndScale = false;
//   scale.onEnd = [&didEndScale](const ScaleEndDetails& details) {
//       didEndScale = true;
//   };

    //   TestPointer touchPointer = TestPointer();
    //   auto down =
    //   std::make_shared<PointerDownEvent>(touchPointer.down(std::make_shared<Offset>(Offset::zero)));
    //   scale.addPointer(down);
    //   tester.closeArena(1);

    //   // One-finger panning
    //   tester.route(down);
    //   EXPECT_TRUE(didStartScale);
    //   didStartScale = false; // Reset flag
    //   EXPECT_EQ(updatedScale, -10000.0f); // onUpdate not triggered
    //   EXPECT_EQ(updatedFocalPoint, Offset::zero); // Focal poin0t updated to
    //   down position EXPECT_FALSE(didEndScale);

    //   // The gesture can start using one touch finger.
    //   auto touchMove =
    //   std::make_shared<PointerMoveEvent>(touchPointer.move(std::make_shared<Offset>(20.0f,
    //   30.0f))); tester.route(touchMove); EXPECT_EQ(updatedFocalPoint,
    //   Offset(20.0f, 30.0f)); updatedFocalPoint = Offset(-1.0f, -1.0f); //
    //   Reset EXPECT_EQ(updatedScale, 1.0f); // Single finger movement, scale
    //   remains 1.0 updatedScale = -10000.0f; // Reset
    //   EXPECT_FALSE(didEndScale);

    //   // Add mouse pointer (unallowed device)
    //   TestPointer mousePointer = TestPointer(2, PointerDeviceKind::MOUSE);
    //   auto down2 =
    //   std::make_shared<PointerDownEvent>(mousePointer.down(std::make_shared<Offset>(10.0f,
    //   20.0f))); scale.addPointer(down2); tester.closeArena(2);
    //   tester.route(down2);

    //   // Verify mouse interaction doesn't affect gesture
    //   EXPECT_FALSE(didEndScale);
    //   EXPECT_EQ(updatedScale, -10000.0f); // onUpdate not triggered by mouse
    //   EXPECT_FALSE(didStartScale); // No new gesture start

    //   // Mouse movement ignored
    //   auto mouseMove =
    //   std::make_shared<PointerMoveEvent>(mousePointer.move(std::make_shared<Offset>(0.0f,
    //   10.0f))); tester.route(mouseMove); EXPECT_EQ(updatedScale, -10000.0f);
    //   // Scale remains unchanged EXPECT_FALSE(didEndScale);

    //   scale.dispose();
}

}  // namespace keels