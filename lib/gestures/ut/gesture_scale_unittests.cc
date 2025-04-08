/*
 * Copyright 2014 The Flutter Authors. All rights reserved.
 * Use of this source code is governed by a BSD-style license that can be
 * found in the LICENSE file.
 */

#include "gtest/gtest.h"
#include <math.h>
#include "flutter/lib/gestures/scale.h"
#include "flutter/lib/gestures/test_pointer.h"
#include "flutter/lib/gestures/ut/gesture_tester.h"
#include "flutter/lib/gestures/tap.h"
#include "flutter/lib/gestures/monodrag.h"

namespace keels {

class GestureScaleTest : public ::testing::Test {
protected:
  void SetUp() override {}
  void TearDown() override {}
  const double PI = 3.1415926535897932;
};

TEST_F(GestureScaleTest, ShouldRecognizeScaleGestures) {
    testing::GestureTester tester;
    auto scale = std::make_shared<ScaleGestureRecognizer>();
    TapGestureRecognizer tap = TapGestureRecognizer();

    bool didStartScale = false;
    std::shared_ptr<Offset> updatedFocalPoint = nullptr;
    std::optional<int> updatedPointerCount = std::nullopt;

    scale->onStart = [&](const ScaleStartDetails& details) {
        didStartScale = true;
        updatedFocalPoint = std::make_shared<Offset>(details.focalPoint);
        updatedPointerCount = details.pointerCount;
    };

    std::optional<double> updatedScale = std::nullopt;
    std::optional<double> updatedHorizontalScale = std::nullopt;
    std::optional<double> updatedVerticalScale = std::nullopt;
    std::shared_ptr<Offset> updatedDelta = nullptr;
    
    scale->onUpdate = [&](const ScaleUpdateDetails& details) {
        updatedScale = details.scale;
        updatedHorizontalScale = details.horizontalScale;
        updatedVerticalScale = details.verticalScale;
        updatedFocalPoint = std::make_shared<Offset>(details.focalPoint);
        updatedDelta = std::make_shared<Offset>(details.focalPointDelta);
        updatedPointerCount = details.pointerCount;
    };

    bool didEndScale = false;
    scale->onEnd = [&](const ScaleEndDetails& details) {
        didEndScale = true;
    };

    bool didTap = false;
    tap.onTap = [&]() {
        didTap = true;
    };

    TestPointer pointer1 = TestPointer(1);
    auto down1 = std::make_shared<PointerDownEvent>(pointer1.down(std::make_shared<Offset>(Offset::zero)));
    scale->addPointer(down1);
    tap.addPointer(down1);

    tester.closeArena(1);
    EXPECT_FALSE(didStartScale);
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_FALSE(updatedPointerCount.has_value());
    EXPECT_FALSE(didEndScale);
    EXPECT_FALSE(didTap);

    // One-finger panning
    tester.route(down1);
    EXPECT_FALSE(didStartScale);
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_FALSE(updatedPointerCount.has_value());
    EXPECT_FALSE(didEndScale);
    EXPECT_FALSE(didTap);

    auto move1 = std::make_shared<PointerMoveEvent>(pointer1.move(std::make_shared<Offset>(Offset(20.0f, 30.0f))));
    tester.route(move1);
    EXPECT_TRUE(didStartScale);
    didStartScale = false;
    EXPECT_EQ(*updatedFocalPoint, Offset(20.0f, 30.0f));
    updatedFocalPoint.reset();
    EXPECT_DOUBLE_EQ(updatedScale.value(), 1.0);
    updatedScale.reset();
    EXPECT_EQ(*updatedDelta, Offset(20.0f, 30.0f));
    updatedDelta.reset();
    EXPECT_EQ(updatedPointerCount.value(), 1);
    updatedPointerCount.reset();
    EXPECT_FALSE(didEndScale);
    EXPECT_FALSE(didTap);

    // Two-finger scaling
    TestPointer pointer2 = TestPointer(2);
    auto down2 = std::make_shared<PointerDownEvent>(pointer2.down(std::make_shared<Offset>(Offset(10.0f, 20.0f))));
    scale->addPointer(down2);
    tap.addPointer(down2);
    tester.closeArena(2);
    tester.route(down2);

    EXPECT_TRUE(didEndScale);
    didEndScale = false;
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_FALSE(updatedPointerCount.has_value());
    EXPECT_FALSE(didStartScale);

    // Zoom in
    auto move2 = std::make_shared<PointerMoveEvent>(pointer2.move(std::make_shared<Offset>(Offset(0.0f, 10.0f))));
    tester.route(move2);
    EXPECT_TRUE(didStartScale);
    didStartScale = false;
    EXPECT_EQ(*updatedFocalPoint, Offset(10.0f, 20.0f));
    updatedFocalPoint.reset();
    EXPECT_DOUBLE_EQ(updatedScale.value(), 2.0);
    EXPECT_DOUBLE_EQ(updatedHorizontalScale.value(), 2.0);
    EXPECT_DOUBLE_EQ(updatedVerticalScale.value(), 2.0);
    EXPECT_EQ(*updatedDelta, Offset(-5.0f, -5.0f));
    EXPECT_EQ(updatedPointerCount.value(), 2);
    updatedScale.reset();
    updatedHorizontalScale.reset();
    updatedVerticalScale.reset();
    updatedDelta.reset();
    updatedPointerCount.reset();
    EXPECT_FALSE(didEndScale);
    EXPECT_FALSE(didTap);

    // Zoom out
    auto move3 = std::make_shared<PointerMoveEvent>(pointer2.move(std::make_shared<Offset>(Offset(15.0f, 25.0f))));
    tester.route(move3);
    EXPECT_EQ(*updatedFocalPoint, Offset(17.5f, 27.5f));
    EXPECT_DOUBLE_EQ(updatedScale.value(), 0.5);
    EXPECT_DOUBLE_EQ(updatedHorizontalScale.value(), 0.5);
    EXPECT_DOUBLE_EQ(updatedVerticalScale.value(), 0.5);
    EXPECT_EQ(*updatedDelta, Offset(7.5f, 7.5f));
    EXPECT_EQ(updatedPointerCount.value(), 2);
    EXPECT_FALSE(didTap);

    // Horizontal scaling
    auto move4 = std::make_shared<PointerMoveEvent>(pointer2.move(std::make_shared<Offset>(Offset(0.0f, 20.0f))));
    tester.route(move4);
    EXPECT_DOUBLE_EQ(updatedHorizontalScale.value(), 2.0);
    EXPECT_DOUBLE_EQ(updatedVerticalScale.value(), 1.0);
    EXPECT_EQ(updatedPointerCount.value(), 2);

    // Vertical scaling
    auto move5 = std::make_shared<PointerMoveEvent>(pointer2.move(std::make_shared<Offset>(Offset(10.0f, 10.0f))));
    tester.route(move5);
    EXPECT_DOUBLE_EQ(updatedHorizontalScale.value(), 1.0);
    EXPECT_DOUBLE_EQ(updatedVerticalScale.value(), 2.0);
    EXPECT_EQ(*updatedDelta, Offset(5.0f, -5.0f));
    EXPECT_EQ(updatedPointerCount.value(), 2);
    
    auto move6 = std::make_shared<PointerMoveEvent>(pointer2.move(std::make_shared<Offset>(Offset(15.0f, 25.0f))));
    tester.route(move6);
    updatedFocalPoint.reset();
    updatedScale.reset();
    updatedDelta.reset();
    updatedPointerCount.reset();

    // Three-finger scaling
    TestPointer pointer3 = TestPointer(3);
    auto down3 = std::make_shared<PointerDownEvent>(pointer3.down(std::make_shared<Offset>(Offset(25.0f, 35.0f))));
    scale->addPointer(down3);
    tap.addPointer(down3);
    tester.closeArena(3);
    tester.route(down3);

    EXPECT_TRUE(didEndScale);
    didEndScale = false;
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_FALSE(updatedPointerCount.has_value());
    EXPECT_FALSE(didStartScale);

    // Zoom in
    auto move7 = std::make_shared<PointerMoveEvent>(pointer3.move(std::make_shared<Offset>(Offset(55.0f, 65.0f))));
    tester.route(move7);
    EXPECT_TRUE(didStartScale);
    didStartScale = false;
    EXPECT_EQ(*updatedFocalPoint, Offset(30.0f, 40.0f));
    updatedFocalPoint.reset();
    EXPECT_DOUBLE_EQ(updatedScale.value(), 5.0);
    updatedScale.reset();
    EXPECT_EQ(*updatedDelta, Offset(10.0f, 10.0f));
    updatedDelta.reset();
    EXPECT_EQ(updatedPointerCount.value(), 3);
    updatedPointerCount.reset();
    EXPECT_FALSE(didEndScale);
    EXPECT_FALSE(didTap);

    // Return to original positions
    auto move8 = std::make_shared<PointerMoveEvent>(pointer1.move(std::make_shared<Offset>(Offset(25.0f, 35.0f))));
    tester.route(move8);
    auto move9 = std::make_shared<PointerMoveEvent>(pointer2.move(std::make_shared<Offset>(Offset(20.0f, 30.0f))));
    tester.route(move9);
    auto move10 = std::make_shared<PointerMoveEvent>(pointer3.move(std::make_shared<Offset>(Offset(15.0f, 25.0f))));
    tester.route(move10);
    
    EXPECT_FALSE(didStartScale);
    EXPECT_EQ(*updatedFocalPoint, Offset(20.0f, 30.0f));
    updatedFocalPoint.reset();
    EXPECT_DOUBLE_EQ(updatedScale.value(), 1.0);
    updatedScale.reset();
    EXPECT_NEAR(updatedDelta->dx(), -13.3f, 0.1f);
    EXPECT_NEAR(updatedDelta->dy(), -13.3f, 0.1f);
    updatedDelta.reset();
    EXPECT_EQ(updatedPointerCount.value(), 3);
    updatedPointerCount.reset();
    EXPECT_FALSE(didEndScale);
    EXPECT_FALSE(didTap);

    auto up1 = std::make_shared<PointerUpEvent>(pointer1.up());
    tester.route(up1);
    EXPECT_FALSE(didStartScale);
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_TRUE(didEndScale);
    didEndScale = false;
    EXPECT_FALSE(didTap);

    // Continue scaling with two fingers
    auto move11 = std::make_shared<PointerMoveEvent>(pointer3.move(std::make_shared<Offset>(Offset(10.0f, 20.0f))));
    tester.route(move11);
    EXPECT_TRUE(didStartScale);
    didStartScale = false;
    EXPECT_EQ(*updatedFocalPoint, Offset(15.0f, 25.0f));
    updatedFocalPoint.reset();
    EXPECT_DOUBLE_EQ(updatedScale.value(), 2.0);
    updatedScale.reset();
    EXPECT_EQ(*updatedDelta, Offset(-2.5f, -2.5f));
    updatedDelta.reset();
    EXPECT_EQ(updatedPointerCount.value(), 2);
    updatedPointerCount.reset();

    // Continue rotating
    auto move12 = std::make_shared<PointerMoveEvent>(pointer3.move(std::make_shared<Offset>(Offset(30.0f, 40.0f))));
    tester.route(move12);
    EXPECT_EQ(*updatedFocalPoint, Offset(25.0f, 35.0f));
    updatedFocalPoint.reset();
    EXPECT_DOUBLE_EQ(updatedScale.value(), 2.0);
    updatedScale.reset();
    EXPECT_EQ(*updatedDelta, Offset(10.0f, 10.0f));
    updatedDelta.reset();

    auto move13 = std::make_shared<PointerMoveEvent>(pointer3.move(std::make_shared<Offset>(Offset(10.0f, 20.0f))));
    tester.route(move13);
    EXPECT_EQ(*updatedFocalPoint, Offset(15.0f, 25.0f));
    updatedFocalPoint.reset();
    EXPECT_DOUBLE_EQ(updatedScale.value(), 2.0);
    updatedScale.reset();
    EXPECT_EQ(*updatedDelta, Offset(-10.0f, -10.0f));
    updatedDelta.reset();
    EXPECT_EQ(updatedPointerCount.value(), 2);
    updatedPointerCount.reset();

    auto up2 = std::make_shared<PointerUpEvent>(pointer2.up());
    tester.route(up2);
    EXPECT_FALSE(didStartScale);
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_TRUE(didEndScale);
    didEndScale = false;
    EXPECT_FALSE(didTap);

    // Continue panning with one finger
    auto move14 = std::make_shared<PointerMoveEvent>(pointer3.move(std::make_shared<Offset>(Offset::zero)));
    tester.route(move14);
    EXPECT_TRUE(didStartScale);
    didStartScale = false;
    EXPECT_EQ(*updatedFocalPoint, Offset::zero);
    updatedFocalPoint.reset();
    EXPECT_DOUBLE_EQ(updatedScale.value(), 1.0);
    updatedScale.reset();
    EXPECT_EQ(*updatedDelta, Offset(-10.0f, -20.0f));
    updatedDelta.reset();
    EXPECT_EQ(updatedPointerCount.value(), 1);
    updatedPointerCount.reset();

    // Final up
    auto up3 = std::make_shared<PointerUpEvent>(pointer3.up());
    tester.route(up3);
    EXPECT_FALSE(didStartScale);
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_FALSE(updatedPointerCount.has_value());
    EXPECT_TRUE(didEndScale);
    didEndScale = false;
    EXPECT_FALSE(didTap);

    scale->dispose();
    tap.dispose();
}

TEST_F(GestureScaleTest, RejectsScaleGesturesFromUnallowedDeviceKinds) {
    testing::GestureTester tester;
    std::set<PointerDeviceKind> supportDeviceKind = {PointerDeviceKind::TOUCH};
    auto scale = std::make_shared<ScaleGestureRecognizer>("", supportDeviceKind);
    bool didStartScaling = false;
    scale->onStart = [&didStartScaling](const ScaleStartDetails& details) {
        didStartScaling = true;
    };

    double updatedScale = -10000.0f; // invalid scale value
    scale->onUpdate = [&updatedScale](const ScaleUpdateDetails& details) {
        updatedScale = details.scale;
    };

    TestPointer mousePointer = TestPointer(1, PointerDeviceKind::MOUSE);
    auto down = std::make_shared<PointerDownEvent>(mousePointer.down(std::make_shared<Offset>(Offset::zero)));
    scale->addPointer(down);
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
    scale->dispose();
}

TEST_F(GestureScaleTest, ScaleGesturesFromAllowedCannotEndFromUnallowed) {
    // GTEST_SKIP() << "same as dart behavior, need to discuss with team";
  testing::GestureTester tester;
  std::set<PointerDeviceKind> supportDeviceKind = {PointerDeviceKind::TOUCH};
  auto scale = std::make_shared<ScaleGestureRecognizer>("", supportDeviceKind);

  bool didStartScale = false;
  Offset updatedFocalPoint = Offset(-1.0f, -1.0f); // 初始无效值

  scale->onStart = [&didStartScale, &updatedFocalPoint](const ScaleStartDetails& details) {
      didStartScale = true;
      updatedFocalPoint = details.focalPoint;
  };

  double updatedScale = -10000.0f;
  scale->onUpdate = [&updatedScale, &updatedFocalPoint](const ScaleUpdateDetails& details) {
      updatedScale = details.scale;
      updatedFocalPoint = details.focalPoint;
  };

  bool didEndScale = false;
  scale->onEnd = [&didEndScale](const ScaleEndDetails& details) {
      didEndScale = true;
  };

  TestPointer touchPointer = TestPointer();
  auto down = std::make_shared<PointerDownEvent>(touchPointer.down(std::make_shared<Offset>(Offset::zero)));
  scale->addPointer(down);
  tester.closeArena(1);

  // One-finger panning
  tester.route(down);
  EXPECT_TRUE(didStartScale);
  didStartScale = false; // Reset flag
  EXPECT_EQ(updatedScale, -10000.0f); // onUpdate not triggered
  EXPECT_EQ(updatedFocalPoint, Offset::zero); // Focal poin0t updated to down position
  EXPECT_FALSE(didEndScale);

  // The gesture can start using one touch finger.
  auto touchMove = std::make_shared<PointerMoveEvent>(touchPointer.move(std::make_shared<Offset>(20.0f, 30.0f)));
  tester.route(touchMove);
  EXPECT_EQ(updatedFocalPoint, Offset(20.0f, 30.0f));
  updatedFocalPoint = Offset(-1.0f, -1.0f); // Reset
  EXPECT_EQ(updatedScale, 1.0f); // Single finger movement, scale remains 1.0
  updatedScale = -10000.0f; // Reset
  EXPECT_FALSE(didEndScale);

  // Add mouse pointer (unallowed device)
  TestPointer mousePointer = TestPointer(2, PointerDeviceKind::MOUSE);
  auto down2 = std::make_shared<PointerDownEvent>(mousePointer.down(std::make_shared<Offset>(10.0f, 20.0f)));
  scale->addPointer(down2);
  tester.closeArena(2);
  tester.route(down2);

  // Verify mouse interaction doesn't affect gesture
  EXPECT_FALSE(didEndScale);
  EXPECT_EQ(updatedScale, -10000.0f); // onUpdate not triggered by mouse
  EXPECT_FALSE(didStartScale); // No new gesture start

  // Mouse movement ignored
  auto mouseMove = std::make_shared<PointerMoveEvent>(mousePointer.move(std::make_shared<Offset>(0.0f, 10.0f)));
  tester.route(mouseMove);
  EXPECT_EQ(updatedScale, -10000.0f); // Scale remains unchanged
  EXPECT_FALSE(didEndScale);

  scale->dispose();
}

TEST_F(GestureScaleTest, ScaleGestureCompetesWithDrag) {
    testing::GestureTester tester;
    auto scale = std::make_shared<ScaleGestureRecognizer>();
    HorizontalDragGestureRecognizer drag;

    std::vector<std::string> log;

    scale->onStart = [&log](const ScaleStartDetails&) { log.push_back("scale-start"); };
    scale->onUpdate = [&log](const ScaleUpdateDetails&) { log.push_back("scale-update"); };
    scale->onEnd = [&log](const ScaleEndDetails&) { log.push_back("scale-end"); };

    drag.onStart = [&log](const DragStartDetails&) { log.push_back("drag-start"); };
    drag.onEnd = [&log](const DragEndDetails&) { log.push_back("drag-end"); };

    TestPointer pointer1(1);
    auto down1 = std::make_shared<PointerDownEvent>(
        pointer1.down(std::make_shared<Offset>(10.0f, 10.0f))
    );
    scale->addPointer(down1);
    drag.addPointer(down1);

    tester.closeArena(1);
    EXPECT_TRUE(log.empty());

    // Initial routing
    tester.route(down1);
    EXPECT_TRUE(log.empty());

    // Vertical movement (scale wins)
    auto move1 = std::make_shared<PointerMoveEvent>(
        pointer1.move(std::make_shared<Offset>(10.0f, 50.0f))
    );
    tester.route(move1);
    EXPECT_EQ(log, (std::vector<std::string>{"scale-start", "scale-update"}));
    log.clear();

    // Second pointer
    TestPointer pointer2(2);
    auto down2 = std::make_shared<PointerDownEvent>(
        pointer2.down(std::make_shared<Offset>(10.0f, 20.0f))
    );
    scale->addPointer(down2);
    drag.addPointer(down2);
    tester.closeArena(2);
    EXPECT_TRUE(log.empty());

    // Second pointer joins
    tester.route(down2);
    EXPECT_EQ(log, (std::vector<std::string>{"scale-end"}));
    log.clear();

    // Horizontal movement with two pointers
    auto move2 = std::make_shared<PointerMoveEvent>(
        pointer2.move(std::make_shared<Offset>(30.0f, 20.0f))
    );
    tester.route(move2);
    EXPECT_EQ(log, (std::vector<std::string>{"scale-start", "scale-update"}));
    log.clear();

    // Release first pointer
    auto up1 = std::make_shared<PointerUpEvent>(pointer1.up());
    tester.route(up1);
    EXPECT_EQ(log, (std::vector<std::string>{"scale-end"}));
    log.clear();

    // Release second pointer
    auto up2 = std::make_shared<PointerUpEvent>(pointer2.up());
    tester.route(up2);
    EXPECT_TRUE(log.empty());
    log.clear();

    // Fast horizontal movement (scale wins)
    TestPointer pointer3(3);
    auto down3 = std::make_shared<PointerDownEvent>(
        pointer3.down(std::make_shared<Offset>(30.0f, 30.0f))
    );
    scale->addPointer(down3);
    drag.addPointer(down3);
    tester.closeArena(3);
    tester.route(down3);
    EXPECT_TRUE(log.empty());

    auto move3 = std::make_shared<PointerMoveEvent>(
        pointer3.move(std::make_shared<Offset>(100.0f, 30.0f))
    );
    tester.route(move3);
    EXPECT_EQ(log, (std::vector<std::string>{"scale-start", "scale-update"}));
    log.clear();

    // Final release
    auto up3 = std::make_shared<PointerUpEvent>(pointer3.up());
    tester.route(up3);
    EXPECT_EQ(log, (std::vector<std::string>{"scale-end"}));
    log.clear();

    scale->dispose();
    drag.dispose();
}

TEST_F(GestureScaleTest, ShouldRecognizeRotationGestures) {
    testing::GestureTester tester;
    auto scale = std::make_shared<ScaleGestureRecognizer>();
    TapGestureRecognizer tap = TapGestureRecognizer();

    bool didStartScale = false;
    std::shared_ptr<Offset> updatedFocalPoint = nullptr;
    std::optional<int> updatedPointerCount = std::nullopt;

    scale->onStart = [&](const ScaleStartDetails& details) {
        didStartScale = true;
        updatedFocalPoint = std::make_shared<Offset>(details.focalPoint);
        updatedPointerCount = details.pointerCount;
    };

    std::optional<double> updatedRotation = std::nullopt;
    std::shared_ptr<Offset> updatedDelta = nullptr;

    scale->onUpdate = [&](const ScaleUpdateDetails& details) {
        updatedRotation = details.rotation;
        updatedFocalPoint = std::make_shared<Offset>(details.focalPoint);
        updatedDelta = std::make_shared<Offset>(details.focalPointDelta);
        updatedPointerCount = details.pointerCount;
    };

    bool didEndScale = false;
    scale->onEnd = [&](const ScaleEndDetails& details) {
        didEndScale = true;
    };

    bool didTap = false;
    tap.onTap = [&]() {
        didTap = true;
    };

    TestPointer pointer1 = TestPointer(1);
    auto down1 = std::make_shared<PointerDownEvent>(pointer1.down(std::make_shared<Offset>(Offset::zero)));
    scale->addPointer(down1);
    tap.addPointer(down1);

    tester.closeArena(1);
    EXPECT_FALSE(didStartScale);
    EXPECT_FALSE(updatedRotation.has_value());
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_FALSE(didEndScale);
    EXPECT_FALSE(didTap);

    tester.route(down1);
    auto move1 = std::make_shared<PointerMoveEvent>(pointer1.move(std::make_shared<Offset>(Offset(20.0f, 30.0f))));
    tester.route(move1);
    
    EXPECT_TRUE(didStartScale);
    didStartScale = false;
    EXPECT_EQ(*updatedFocalPoint, Offset(20.0f, 30.0f));
    updatedFocalPoint.reset();
    EXPECT_EQ(*updatedDelta, Offset(20.0f, 30.0f));
    updatedDelta.reset();
    EXPECT_DOUBLE_EQ(updatedRotation.value(), 0.0);
    updatedRotation.reset();
    EXPECT_EQ(updatedPointerCount.value(), 1);
    updatedPointerCount.reset();
    EXPECT_FALSE(didEndScale);
    EXPECT_FALSE(didTap);

    // Two-finger scaling
    TestPointer pointer2 = TestPointer(2);
    auto down2 = std::make_shared<PointerDownEvent>(pointer2.down(std::make_shared<Offset>(Offset(30.0f, 40.0f))));
    scale->addPointer(down2);
    tap.addPointer(down2);
    tester.closeArena(2);
    tester.route(down2);

    EXPECT_TRUE(didEndScale);
    didEndScale = false;
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_FALSE(updatedRotation.has_value());
    EXPECT_FALSE(updatedPointerCount.has_value());
    EXPECT_FALSE(didStartScale);

    // Zoom in
    auto move2 = std::make_shared<PointerMoveEvent>(pointer2.move(std::make_shared<Offset>(Offset(40.0f, 50.0f))));
    tester.route(move2);
    EXPECT_TRUE(didStartScale);
    didStartScale = false;
    EXPECT_EQ(*updatedFocalPoint, Offset(30.0f, 40.0f));
    updatedFocalPoint.reset();
    EXPECT_EQ(*updatedDelta, Offset(5.0f, 5.0f));
    updatedDelta.reset();
    EXPECT_DOUBLE_EQ(updatedRotation.value(), 0.0);
    updatedRotation.reset();
    EXPECT_EQ(updatedPointerCount.value(), 2);
    updatedPointerCount.reset();
    EXPECT_FALSE(didEndScale);
    EXPECT_FALSE(didTap);

    // Rotation
    auto move3 = std::make_shared<PointerMoveEvent>(pointer2.move(std::make_shared<Offset>(Offset(0.0f, 10.0f))));
    tester.route(move3);
    EXPECT_EQ(*updatedFocalPoint, Offset(10.0f, 20.0f));
    updatedFocalPoint.reset();
    EXPECT_EQ(*updatedDelta, Offset(-20.0f, -20.0f));
    updatedDelta.reset();
    EXPECT_NEAR(updatedRotation.value(), PI, 0.001);
    updatedRotation.reset();
    EXPECT_EQ(updatedPointerCount.value(), 2);
    updatedPointerCount.reset();
    EXPECT_FALSE(didEndScale);
    EXPECT_FALSE(didTap);

    // Three-finger scaling
    TestPointer pointer3 = TestPointer(3);
    auto down3 = std::make_shared<PointerDownEvent>(pointer3.down(std::make_shared<Offset>(Offset(25.0f, 35.0f))));
    scale->addPointer(down3);
    tap.addPointer(down3);
    tester.closeArena(3);
    tester.route(down3);

    EXPECT_TRUE(didEndScale);
    didEndScale = false;
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_FALSE(updatedRotation.has_value());
    EXPECT_FALSE(updatedPointerCount.has_value());
    EXPECT_FALSE(didStartScale);

    // Zoom in
    auto move4 = std::make_shared<PointerMoveEvent>(pointer3.move(std::make_shared<Offset>(Offset(55.0f, 65.0f))));
    tester.route(move4);
    EXPECT_TRUE(didStartScale);
    didStartScale = false;
    EXPECT_EQ(*updatedFocalPoint, Offset(25.0f, 35.0f));
    updatedFocalPoint.reset();
    EXPECT_EQ(*updatedDelta, Offset(10.0f, 10.0f));
    updatedDelta.reset();
    EXPECT_DOUBLE_EQ(updatedRotation.value(), 0.0);
    updatedRotation.reset();
    EXPECT_EQ(updatedPointerCount.value(), 3);
    updatedPointerCount.reset();
    EXPECT_FALSE(didEndScale);
    EXPECT_FALSE(didTap);

    // Return to original positions
    auto move5 = std::make_shared<PointerMoveEvent>(pointer1.move(std::make_shared<Offset>(Offset(25.0f, 35.0f))));
    tester.route(move5);
    auto move6 = std::make_shared<PointerMoveEvent>(pointer2.move(std::make_shared<Offset>(Offset(20.0f, 30.0f))));
    tester.route(move6);
    auto move7 = std::make_shared<PointerMoveEvent>(pointer3.move(std::make_shared<Offset>(Offset(15.0f, 25.0f))));
    tester.route(move7);
    
    EXPECT_FALSE(didStartScale);
    EXPECT_EQ(*updatedFocalPoint, Offset(20.0f, 30.0f));
    updatedFocalPoint.reset();
    EXPECT_NEAR(updatedDelta->dx(), -13.3f, 0.1f);
    EXPECT_NEAR(updatedDelta->dy(), -13.3f, 0.1f);
    updatedDelta.reset();
    EXPECT_DOUBLE_EQ(updatedRotation.value(), 0.0);
    updatedRotation.reset();
    EXPECT_EQ(updatedPointerCount.value(), 3);
    updatedPointerCount.reset();
    EXPECT_FALSE(didEndScale);
    EXPECT_FALSE(didTap);

    auto up1 = std::make_shared<PointerUpEvent>(pointer1.up());
    tester.route(up1);
    EXPECT_FALSE(didStartScale);
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_FALSE(updatedRotation.has_value());
    EXPECT_TRUE(didEndScale);
    didEndScale = false;
    EXPECT_FALSE(didTap);

    // Continue scaling with two fingers
    auto move8 = std::make_shared<PointerMoveEvent>(pointer3.move(std::make_shared<Offset>(Offset(10.0f, 20.0f))));
    tester.route(move8);
    EXPECT_TRUE(didStartScale);
    didStartScale = false;
    EXPECT_EQ(*updatedFocalPoint, Offset(15.0f, 25.0f));
    updatedFocalPoint.reset();
    EXPECT_EQ(*updatedDelta, Offset(-2.5f, -2.5f));
    updatedDelta.reset();
    EXPECT_DOUBLE_EQ(updatedRotation.value(), 0.0);
    updatedRotation.reset();
    EXPECT_EQ(updatedPointerCount.value(), 2);
    updatedPointerCount.reset();

    // Continue rotating
    auto move9 = std::make_shared<PointerMoveEvent>(pointer3.move(std::make_shared<Offset>(Offset(30.0f, 40.0f))));
    tester.route(move9);
    EXPECT_EQ(*updatedFocalPoint, Offset(25.0f, 35.0f));
    updatedFocalPoint.reset();
    EXPECT_EQ(*updatedDelta, Offset(10.0f, 10.0f));
    updatedDelta.reset();
    EXPECT_NEAR(updatedRotation.value(), -PI, 0.001);
    updatedRotation.reset();
    EXPECT_EQ(updatedPointerCount.value(), 2);
    updatedPointerCount.reset();

    auto move10 = std::make_shared<PointerMoveEvent>(pointer3.move(std::make_shared<Offset>(Offset(10.0f, 20.0f))));
    tester.route(move10);
    EXPECT_EQ(*updatedFocalPoint, Offset(15.0f, 25.0f));
    updatedFocalPoint.reset();
    EXPECT_EQ(*updatedDelta, Offset(-10.0f, -10.0f));
    updatedDelta.reset();
    EXPECT_DOUBLE_EQ(updatedRotation.value(), 0.0);
    updatedRotation.reset();
    EXPECT_EQ(updatedPointerCount.value(), 2);
    updatedPointerCount.reset();

    auto up2 = std::make_shared<PointerUpEvent>(pointer2.up());
    tester.route(up2);
    EXPECT_FALSE(didStartScale);
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_FALSE(updatedRotation.has_value());
    EXPECT_FALSE(updatedPointerCount.has_value());
    EXPECT_TRUE(didEndScale);
    didEndScale = false;
    EXPECT_FALSE(didTap);

    // Final up
    auto up3 = std::make_shared<PointerUpEvent>(pointer3.up());
    tester.route(up3);
    EXPECT_FALSE(didStartScale);
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_FALSE(updatedRotation.has_value());
    EXPECT_FALSE(updatedPointerCount.has_value());
    EXPECT_FALSE(didEndScale);
    didEndScale = false;
    EXPECT_FALSE(didTap);

    scale->dispose();
    tap.dispose();
}

TEST_F(GestureScaleTest, FirstRotationTest) {
    testing::GestureTester tester;
    auto scale = std::make_shared<ScaleGestureRecognizer>();

    std::optional<double> updatedRotation = std::nullopt;

    scale->onUpdate = [&](const ScaleUpdateDetails& details) {
        updatedRotation = details.rotation;
    };

    TestPointer pointer1(1);
    auto down1 = std::make_shared<PointerDownEvent>(
        pointer1.down(std::make_shared<Offset>(Offset::zero))
    );
    scale->addPointer(down1);
    tester.closeArena(1);
    tester.route(down1);

    TestPointer pointer2(2);
    auto down2 = std::make_shared<PointerDownEvent>(
        pointer2.down(std::make_shared<Offset>(Offset(10.0f, 10.0f)))
    );
    scale->addPointer(down2);
    tester.closeArena(2);
    tester.route(down2);

    EXPECT_FALSE(updatedRotation.has_value());

    auto rotateMove = std::make_shared<PointerMoveEvent>(
        pointer2.move(std::make_shared<Offset>(Offset(0.0f, 10.0f)))
    );
    tester.route(rotateMove);

    EXPECT_NEAR(updatedRotation.value(), PI / 4.0, 0.001);

    scale->dispose();
}

TEST_F(GestureScaleTest, ScaleGesturesPointerCountTest) {
    testing::GestureTester tester;
    auto scale = std::make_shared<ScaleGestureRecognizer>();

    int pointerCountOfStart = 0;
    int pointerCountOfUpdate = 0;
    int pointerCountOfEnd = 0;

    scale->onStart = [&](const ScaleStartDetails& details) {
        pointerCountOfStart = details.pointerCount;
    };

    scale->onUpdate = [&](const ScaleUpdateDetails& details) {
        pointerCountOfUpdate = details.pointerCount;
    };

    scale->onEnd = [&](const ScaleEndDetails& details) {
        pointerCountOfEnd = details.pointerCount;
    };

    TestPointer pointer1(1);
    auto down1 = std::make_shared<PointerDownEvent>(
        pointer1.down(std::make_shared<Offset>(Offset::zero))
    );
    scale->addPointer(down1);
    tester.closeArena(1);

    tester.route(down1);
    EXPECT_EQ(pointerCountOfStart, 1);

    auto move1 = std::make_shared<PointerMoveEvent>(
        pointer1.move(std::make_shared<Offset>(20.0f, 30.0f))
    );
    tester.route(move1);
    EXPECT_EQ(pointerCountOfUpdate, 1);

    TestPointer pointer2(2);
    auto down2 = std::make_shared<PointerDownEvent>(
        pointer2.down(std::make_shared<Offset>(10.0f, 20.0f))
    );
    scale->addPointer(down2);
    tester.closeArena(2);
    tester.route(down2);
    EXPECT_EQ(pointerCountOfEnd, 2);

    auto move2 = std::make_shared<PointerMoveEvent>(
        pointer2.move(std::make_shared<Offset>(0.0f, 10.0f))
    );
    tester.route(move2);
    EXPECT_EQ(pointerCountOfStart, 2);
    EXPECT_EQ(pointerCountOfUpdate, 2);

    auto up1 = std::make_shared<PointerUpEvent>(pointer1.up());
    tester.route(up1);
    EXPECT_EQ(pointerCountOfEnd, 1);

    auto move3 = std::make_shared<PointerMoveEvent>(
        pointer2.move(std::make_shared<Offset>(0.0f, 10.0f))
    );
    tester.route(move3);
    EXPECT_EQ(pointerCountOfStart, 1);
    EXPECT_EQ(pointerCountOfUpdate, 1);

    auto up2 = std::make_shared<PointerUpEvent>(pointer2.up());
    tester.route(up2);
    EXPECT_EQ(pointerCountOfEnd, 0);

    scale->dispose();
}

TEST_F(GestureScaleTest, ShouldRecognizeScaleGesturesFromPointerPanZoomEvents) {
    testing::GestureTester tester;
    auto scale = std::make_shared<ScaleGestureRecognizer>();
    HorizontalDragGestureRecognizer drag;

    bool didStartScale = false;
    std::shared_ptr<Offset> updatedFocalPoint = nullptr;
    std::optional<int> updatedPointerCount = std::nullopt;

    std::optional<double> updatedScale = std::nullopt;
    std::optional<double> updatedHorizontalScale = std::nullopt;
    std::optional<double> updatedVerticalScale = std::nullopt;
    std::shared_ptr<Offset> updatedDelta = nullptr;

    bool didEndScale = false;

    scale->onStart = [&](const ScaleStartDetails& details) {
        didStartScale = true;
        updatedFocalPoint = std::make_shared<Offset>(details.focalPoint);
        updatedPointerCount = details.pointerCount;
    };

    scale->onUpdate = [&](const ScaleUpdateDetails& details) {
        updatedScale = details.scale;
        updatedHorizontalScale = details.horizontalScale;
        updatedVerticalScale = details.verticalScale;
        updatedFocalPoint = std::make_shared<Offset>(details.focalPoint);
        updatedDelta = std::make_shared<Offset>(details.focalPointDelta);
        updatedPointerCount = details.pointerCount;
    };

    scale->onEnd = [&](const ScaleEndDetails& details) {
        didEndScale = true;
    };

    TestPointer pointer1(2, PointerDeviceKind::TRACKPAD);

    auto start = std::make_shared<PointerPanZoomStartEvent>(
        pointer1.panZoomStart(std::make_shared<Offset>(Offset::zero))
    );
    scale->addPointerPanZoom(start);
    drag.addPointerPanZoom(start);

    tester.closeArena(2);
    EXPECT_FALSE(didStartScale);
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_FALSE(updatedPointerCount.has_value());
    EXPECT_FALSE(didEndScale);

    // Panning.
    tester.route(start);
    EXPECT_FALSE(didStartScale);
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_FALSE(updatedPointerCount.has_value());
    EXPECT_FALSE(didEndScale);

    auto panZoomUpdate = pointer1.panZoomUpdate(
        std::make_shared<Offset>(Offset::zero),
        std::make_shared<Offset>(20.0f, 30.0f)
    );

    auto panUpdate = std::make_shared<PointerPanZoomUpdateEvent>(panZoomUpdate);
    tester.route(panUpdate);
    EXPECT_TRUE(didStartScale);
    didStartScale = false;
    EXPECT_EQ(*updatedFocalPoint, Offset(20.0f, 30.0f));
    updatedFocalPoint.reset();
    EXPECT_DOUBLE_EQ(updatedScale.value(), 1.0);
    updatedScale.reset();
    EXPECT_EQ(*updatedDelta, Offset(20.0f, 30.0f));
    updatedDelta.reset();
    EXPECT_EQ(updatedPointerCount.value(), 2);
    updatedPointerCount.reset();
    EXPECT_FALSE(didEndScale);

    // Zoom in.
    auto zoomInUpdate = std::make_shared<PointerPanZoomUpdateEvent>(
        pointer1.panZoomUpdate(
            std::make_shared<Offset>(Offset::zero),
            std::make_shared<Offset>(20.0f, 30.0f),
            2.0
        )
    );
    tester.route(zoomInUpdate);
    EXPECT_EQ(*updatedFocalPoint, Offset(20.0f, 30.0f));
    updatedFocalPoint.reset();
    EXPECT_DOUBLE_EQ(updatedScale.value(), 2.0);
    EXPECT_DOUBLE_EQ(updatedHorizontalScale.value(), 2.0);
    EXPECT_DOUBLE_EQ(updatedVerticalScale.value(), 2.0);
    EXPECT_EQ(*updatedDelta, Offset::zero);
    EXPECT_EQ(updatedPointerCount.value(), 2);
    updatedScale.reset();
    updatedHorizontalScale.reset();
    updatedVerticalScale.reset();
    updatedDelta.reset();
    updatedPointerCount.reset();
    EXPECT_FALSE(didEndScale);

    // Zoom out.
    auto zoomOutUpdate = std::make_shared<PointerPanZoomUpdateEvent>(
        pointer1.panZoomUpdate(
            std::make_shared<Offset>(Offset::zero),
            std::make_shared<Offset>(20.0f, 30.0f)
        )
    );
    tester.route(zoomOutUpdate);
    EXPECT_EQ(*updatedFocalPoint, Offset(20.0f, 30.0f));
    updatedFocalPoint.reset();
    EXPECT_DOUBLE_EQ(updatedScale.value(), 1.0);
    EXPECT_DOUBLE_EQ(updatedHorizontalScale.value(), 1.0);
    EXPECT_DOUBLE_EQ(updatedVerticalScale.value(), 1.0);
    EXPECT_EQ(*updatedDelta, Offset::zero);
    EXPECT_EQ(updatedPointerCount.value(), 2);
    updatedScale.reset();
    updatedHorizontalScale.reset();
    updatedVerticalScale.reset();
    updatedDelta.reset();
    updatedPointerCount.reset();
    EXPECT_FALSE(didEndScale);

    // We are done.
    auto end = std::make_shared<PointerPanZoomEndEvent>(pointer1.panZoomEnd());
    tester.route(end);
    EXPECT_FALSE(didStartScale);
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_FALSE(updatedPointerCount.has_value());
    EXPECT_TRUE(didEndScale);
    didEndScale = false;

    scale->dispose();
    drag.dispose();
}

TEST_F(GestureScaleTest, PointerPanZoomsShouldWorkAlongsideTouches) {
    testing::GestureTester tester;
    auto scale = std::make_shared<ScaleGestureRecognizer>();
    HorizontalDragGestureRecognizer drag;

    // Initialize state variables
    bool didStartScale = false;
    std::shared_ptr<Offset> updatedFocalPoint = nullptr;
    std::optional<int> updatedPointerCount = std::nullopt;

    std::optional<double> updatedScale = std::nullopt;
    std::optional<double> updatedHorizontalScale = std::nullopt;
    std::optional<double> updatedVerticalScale = std::nullopt;
    std::shared_ptr<Offset> updatedDelta = nullptr;
    std::optional<double> updatedRotation = std::nullopt;

    bool didEndScale = false;

    // Configure scale gesture callbacks
    scale->onStart = [&](const ScaleStartDetails& details) {
        didStartScale = true;
        updatedFocalPoint = std::make_shared<Offset>(details.focalPoint);
        updatedPointerCount = details.pointerCount;
    };

    scale->onUpdate = [&](const ScaleUpdateDetails& details) {
        updatedScale = details.scale;
        updatedHorizontalScale = details.horizontalScale;
        updatedVerticalScale = details.verticalScale;
        updatedFocalPoint = std::make_shared<Offset>(details.focalPoint);
        updatedDelta = std::make_shared<Offset>(details.focalPointDelta);
        updatedRotation = details.rotation;
        updatedPointerCount = details.pointerCount;
    };

    scale->onEnd = [&](const ScaleEndDetails& details) {
        didEndScale = true;
    };

    // Create test pointers (2 touch pointers + 1 trackpad pointer)
    TestPointer touchPointer1(2); // Touch pointer 1
    TestPointer touchPointer2(3); // Touch pointer 2
    TestPointer panZoomPointer(4, PointerDeviceKind::TRACKPAD); // Trackpad pointer

    // Initialize trackpad pan/zoom event
    auto panZoomStart = std::make_shared<PointerPanZoomStartEvent>(
        panZoomPointer.panZoomStart(std::make_shared<Offset>(Offset::zero))
    );
    scale->addPointerPanZoom(panZoomStart);
    drag.addPointerPanZoom(panZoomStart);

    tester.closeArena(4);
    EXPECT_FALSE(didStartScale);
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_FALSE(updatedPointerCount.has_value());
    EXPECT_FALSE(didEndScale);

    // Phase 1: Trackpad pan starts
    tester.route(panZoomStart);
    EXPECT_FALSE(didStartScale);
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_FALSE(updatedPointerCount.has_value());
    EXPECT_FALSE(didEndScale);

    // Phase 2: Trackpad pan update
    auto panZoomUpdate1 = std::make_shared<PointerPanZoomUpdateEvent>(
        panZoomPointer.panZoomUpdate(
            std::make_shared<Offset>(Offset::zero),
            std::make_shared<Offset>(40.0f, 40.0f)
        )
    );
    tester.route(panZoomUpdate1);
    EXPECT_TRUE(didStartScale);
    didStartScale = false;
    EXPECT_EQ(*updatedFocalPoint, Offset(40.0f, 40.0f));
    updatedFocalPoint.reset();
    EXPECT_NEAR(updatedScale.value(), 1.0, 0.001);
    updatedScale.reset();
    EXPECT_EQ(*updatedDelta, Offset(40.0f, 40.0f));
    updatedDelta.reset();
    EXPECT_EQ(updatedPointerCount.value(), 2);
    updatedPointerCount.reset();
    EXPECT_FALSE(didEndScale);

    // Phase 3: Add first touch pointer
    auto touchStart1 = std::make_shared<PointerDownEvent>(
        touchPointer1.down(std::make_shared<Offset>(Offset(40.0f, 40.0f)))
    );
    scale->addPointer(touchStart1);
    drag.addPointer(touchStart1);
    tester.closeArena(2);
    tester.route(touchStart1);
    EXPECT_TRUE(didEndScale); // Expected to trigger end event
    didEndScale = false;

    // Phase 4: Move first touch pointer
    auto touchMove1 = std::make_shared<PointerMoveEvent>(
        touchPointer1.move(std::make_shared<Offset>(Offset(10.0f, 10.0f)))
    );
    tester.route(touchMove1);
    EXPECT_TRUE(didStartScale);
    didStartScale = false;
    EXPECT_EQ(*updatedFocalPoint, Offset(25.0f, 25.0f)); // (40+10)/2
    updatedFocalPoint.reset();
    EXPECT_NEAR(updatedScale.value(), 1.0, 0.001);
    updatedScale.reset();
    EXPECT_EQ(*updatedDelta, Offset(-15.0f, -15.0f)); // 40-25=15
    updatedDelta.reset();
    EXPECT_EQ(updatedPointerCount.value(), 3); // 2 device pointers + 1 touch
    updatedPointerCount.reset();
    EXPECT_FALSE(didEndScale);

    // Phase 5: Add second touch pointer
    auto touchStart2 = std::make_shared<PointerDownEvent>(
        touchPointer2.down(std::make_shared<Offset>(Offset(10.0f, 40.0f)))
    );
    scale->addPointer(touchStart2);
    drag.addPointer(touchStart2);
    tester.closeArena(3);
    tester.route(touchStart2);
    EXPECT_TRUE(didEndScale);
    didEndScale = false;

    // Phase 6: Move second touch pointer (trigger composite gesture)
    auto touchMove2 = std::make_shared<PointerMoveEvent>(
        touchPointer2.move(std::make_shared<Offset>(Offset(40.0f, 40.0f)))
    );
    tester.route(touchMove2);
    EXPECT_TRUE(didStartScale);
    didStartScale = false;
    EXPECT_EQ(*updatedFocalPoint, Offset(30.0f, 30.0f)); // (10+40+40)/3
    updatedFocalPoint.reset();
    EXPECT_NEAR(updatedScale.value(), sqrt(2), 0.001); // Diagonal distance change
    updatedScale.reset();
    EXPECT_NEAR(updatedHorizontalScale.value(), 1.0, 0.001);
    updatedHorizontalScale.reset();
    EXPECT_NEAR(updatedVerticalScale.value(), 1.0, 0.001);
    updatedVerticalScale.reset();
    EXPECT_EQ(*updatedDelta, Offset(10.0f, 0.0f)); // New position - old position
    updatedDelta.reset();
    EXPECT_NEAR(updatedRotation.value(), -PI/4, 0.001); // Rotate -45 degrees
    updatedRotation.reset();
    EXPECT_EQ(updatedPointerCount.value(), 4); // All pointers active
    updatedPointerCount.reset();
    EXPECT_FALSE(didEndScale);

    // Phase 7: Composite trackpad operation (scale + rotate)
    auto panZoomUpdate2 = std::make_shared<PointerPanZoomUpdateEvent>(
        panZoomPointer.panZoomUpdate(
            std::make_shared<Offset>(Offset::zero),
            std::make_shared<Offset>(40.0f, 40.0f),
            sqrt(2),
            PI / 3.0
        )
    );
    tester.route(panZoomUpdate2);
    EXPECT_FALSE(didStartScale);
    EXPECT_EQ(*updatedFocalPoint, Offset(30.0f, 30.0f)); // Focal point remains unchanged
    updatedFocalPoint.reset();
    EXPECT_NEAR(updatedScale.value(), 2.0, 0.0001); // sqrt(2)*sqrt(2)
    updatedScale.reset();
    EXPECT_NEAR(updatedHorizontalScale.value(), sqrt(2), 0.001);
    updatedHorizontalScale.reset();
    EXPECT_NEAR(updatedVerticalScale.value(), sqrt(2), 0.001);
    updatedVerticalScale.reset();
    EXPECT_EQ(*updatedDelta, Offset::zero);
    updatedDelta.reset();
    EXPECT_NEAR(updatedRotation.value(), PI/12, 0.0001); // -45° + 60° = 15°
    updatedRotation.reset();
    EXPECT_EQ(updatedPointerCount.value(), 4);
    updatedPointerCount.reset();
    EXPECT_FALSE(didEndScale);

    // Phase 8: Change trackpad operation origin
    auto panZoomUpdate3 = std::make_shared<PointerPanZoomUpdateEvent>(
        panZoomPointer.panZoomUpdate(
            std::make_shared<Offset>(Offset(15.0f, 15.0f)),
            std::make_shared<Offset>(Offset(55.0f, 55.0f)),
            sqrt(2),
            PI / 3.0
        )
    );
    tester.route(panZoomUpdate3);
    EXPECT_FALSE(didStartScale);
    EXPECT_EQ(*updatedFocalPoint, Offset(40.0f, 40.0f)); // New focal point calculation
    updatedFocalPoint.reset();
    EXPECT_NEAR(updatedScale.value(), 2.0, 0.0001);
    updatedScale.reset();
    EXPECT_EQ(*updatedDelta, Offset(10.0f, 10.0f)); // 55-15=40, 40-30=10
    updatedDelta.reset();
    EXPECT_NEAR(updatedRotation.value(), PI/12, 0.0001);
    updatedRotation.reset();
    EXPECT_EQ(updatedPointerCount.value(), 4);
    updatedPointerCount.reset();
    EXPECT_FALSE(didEndScale);

    // Phase 9: End trackpad operation
    auto panZoomEnd = std::make_shared<PointerPanZoomEndEvent>(panZoomPointer.panZoomEnd());
    tester.route(panZoomEnd);
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_TRUE(didEndScale);
    didEndScale = false;
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_FALSE(updatedPointerCount.has_value());
    EXPECT_FALSE(didStartScale);

    // Phase 10: Release first touch pointer
    auto touchUp1 = std::make_shared<PointerUpEvent>(touchPointer1.up());
    tester.route(touchUp1);
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_FALSE(didEndScale);
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_FALSE(updatedPointerCount.has_value());
    EXPECT_FALSE(didStartScale);

    // Phase 11: Release second touch pointer
    auto touchUp2 = std::make_shared<PointerUpEvent>(touchPointer2.up());
    tester.route(touchUp2);
    EXPECT_FALSE(didEndScale);
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_FALSE(updatedPointerCount.has_value());
    EXPECT_FALSE(didStartScale);

    // Clean up resources
    scale->dispose();
    drag.dispose();
}

TEST_F(GestureScaleTest, ScaleGestureCompetesWithDragForTrackpadGesture) {
    testing::GestureTester tester;
    auto scale = std::make_shared<ScaleGestureRecognizer>();
    HorizontalDragGestureRecognizer drag;

    std::vector<std::string> log;

    // Configure scale gesture callbacks
    scale->onStart = [&](const ScaleStartDetails&) { log.emplace_back("scale-start"); };
    scale->onUpdate = [&](const ScaleUpdateDetails&) { log.emplace_back("scale-update"); };
    scale->onEnd = [&](const ScaleEndDetails&) { log.emplace_back("scale-end"); };

    // Configure drag gesture callbacks
    drag.onStart = [&](const DragStartDetails&) { log.emplace_back("drag-start"); };
    drag.onEnd = [&](const DragEndDetails&) { log.emplace_back("drag-end"); };

    // Phase 1: First trackpad pointer
    TestPointer pointer1(2, PointerDeviceKind::TRACKPAD);
    auto down1 = std::make_shared<PointerPanZoomStartEvent>(
        pointer1.panZoomStart(std::make_shared<Offset>(10.0f, 10.0f))
    );
    scale->addPointerPanZoom(down1);
    drag.addPointerPanZoom(down1);

    tester.closeArena(2);
    EXPECT_TRUE(log.empty());

    // Initial event routing
    tester.route(down1);
    EXPECT_TRUE(log.empty());

    // Vertical movement exceeding threshold (40 > 18 * 2)
    auto update1 = std::make_shared<PointerPanZoomUpdateEvent>(
        pointer1.panZoomUpdate(
            std::make_shared<Offset>(10.0f, 10.0f),
            std::make_shared<Offset>(10.0f, 40.0f)
        )
    );
    tester.route(update1);
    EXPECT_EQ(log, std::vector<std::string>({"scale-start", "scale-update"}));
    log.clear();

    // Phase 2: Second trackpad pointer
    TestPointer pointer2(3, PointerDeviceKind::TRACKPAD);
    auto down2 = std::make_shared<PointerPanZoomStartEvent>(
        pointer2.panZoomStart(std::make_shared<Offset>(10.0f, 20.0f))
    );
    scale->addPointerPanZoom(down2);
    drag.addPointerPanZoom(down2);

    tester.closeArena(3);
    EXPECT_TRUE(log.empty());

    // Second pointer joining (triggers scale-end for first gesture)
    tester.route(down2);
    EXPECT_EQ(log, std::vector<std::string>({"scale-end"}));
    log.clear();

    // Horizontal movement with second pointer
    auto update2 = std::make_shared<PointerPanZoomUpdateEvent>(
        pointer2.panZoomUpdate(
            std::make_shared<Offset>(10.0f, 20.0f),
            std::make_shared<Offset>(20.0f, 0.0f)
        )
    );
    tester.route(update2);
    EXPECT_EQ(log, std::vector<std::string>({"scale-start", "scale-update"}));
    log.clear();

    // Phase 3: Pointer release sequence
    auto end1 = std::make_shared<PointerPanZoomEndEvent>(pointer1.panZoomEnd());
    tester.route(end1);
    EXPECT_EQ(log, std::vector<std::string>({"scale-end"}));
    log.clear();

    auto end2 = std::make_shared<PointerPanZoomEndEvent>(pointer2.panZoomEnd());
    tester.route(end2);
    EXPECT_TRUE(log.empty());
    log.clear();

    // Phase 4: Fast horizontal movement test
    TestPointer pointer3(4, PointerDeviceKind::TRACKPAD);
    auto down3 = std::make_shared<PointerPanZoomStartEvent>(
        pointer3.panZoomStart(std::make_shared<Offset>(30.0f, 30.0f))
    );
    scale->addPointerPanZoom(down3);
    drag.addPointerPanZoom(down3);
    tester.closeArena(4);
    tester.route(down3);
    EXPECT_TRUE(log.empty());

    // Fast horizontal movement (70 > threshold)
    auto update3 = std::make_shared<PointerPanZoomUpdateEvent>(
        pointer3.panZoomUpdate(
            std::make_shared<Offset>(30.0f, 30.0f),
            std::make_shared<Offset>(70.0f, 0.0f)
        )
    );
    tester.route(update3);
    EXPECT_EQ(log, std::vector<std::string>({"scale-start", "scale-update"}));
    log.clear();

    auto end3 = std::make_shared<PointerPanZoomEndEvent>(pointer3.panZoomEnd());
    tester.route(end3);
    EXPECT_EQ(log, std::vector<std::string>({"scale-end"}));
    log.clear();

    // Cleanup
    scale->dispose();
    drag.dispose();
}

TEST_F(GestureScaleTest, ScaleGestureHandlesDragStartBehaviorStart) {
    testing::GestureTester tester;
    
    // Initialize gesture recognizer with DragStartBehavior::Start
    auto scale = std::make_shared<ScaleGestureRecognizer>(std::nullopt, std::nullopt, std::nullopt, DragStartBehavior::start);
    HorizontalDragGestureRecognizer drag;

    // State tracking variables
    bool didStartScale = false;
    std::shared_ptr<Offset> updatedFocalPoint = nullptr;
    std::optional<double> updatedScale = std::nullopt;
    std::optional<double> updatedHorizontalScale = std::nullopt;
    std::optional<double> updatedVerticalScale = std::nullopt;
    std::optional<double> updatedRotation = std::nullopt;
    std::shared_ptr<Offset> updatedDelta = nullptr;
    bool didEndScale = false;

    // Configure scale gesture callbacks
    scale->onStart = [&](const ScaleStartDetails& details) {
        didStartScale = true;
        updatedFocalPoint = std::make_shared<Offset>(details.focalPoint);
    };

    scale->onUpdate = [&](const ScaleUpdateDetails& details) {
        updatedScale = details.scale;
        updatedHorizontalScale = details.horizontalScale;
        updatedVerticalScale = details.verticalScale;
        updatedFocalPoint = std::make_shared<Offset>(details.focalPoint);
        updatedRotation = details.rotation;
        updatedDelta = std::make_shared<Offset>(details.focalPointDelta);
    };

    scale->onEnd = [&](const ScaleEndDetails& details) {
        didEndScale = true;
    };

    // Create trackpad pointer
    TestPointer pointer1(2, PointerDeviceKind::TRACKPAD);

    // Phase 1: Initialization
    auto start = std::make_shared<PointerPanZoomStartEvent>(
        pointer1.panZoomStart(std::make_shared<Offset>(Offset::zero))
    );
    scale->addPointerPanZoom(start);
    drag.addPointerPanZoom(start);

    tester.closeArena(2);
    EXPECT_FALSE(didStartScale);
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_FALSE(didEndScale);

    // Phase 2: Route initial event
    tester.route(start);
    EXPECT_FALSE(didStartScale);
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_FALSE(didEndScale);

    // Phase 3: Trigger scale threshold (1.1x)
    auto zoomIn1 = std::make_shared<PointerPanZoomUpdateEvent>(
        pointer1.panZoomUpdate(
            std::make_shared<Offset>(Offset::zero),
            std::make_shared<Offset>(Offset::zero),
            1.1f,
            1.0f
        )
    );
    tester.route(zoomIn1);
    EXPECT_TRUE(didStartScale);
    didStartScale = false;
    EXPECT_EQ(*updatedFocalPoint, Offset::zero);
    updatedFocalPoint.reset();
    EXPECT_NEAR(updatedScale.value(), 1.0, 0.0001);  // Initial baseline
    updatedScale.reset();
    EXPECT_EQ(*updatedDelta, Offset::zero);
    updatedDelta.reset();
    EXPECT_FALSE(didEndScale);

    // Phase 4: Relative scaling (1.21 = 1.1^2)
    auto zoomIn2 = std::make_shared<PointerPanZoomUpdateEvent>(
        pointer1.panZoomUpdate(
            std::make_shared<Offset>(Offset::zero),
            std::make_shared<Offset>(Offset::zero),
            1.21f,
            1.5f
        )
    );
    tester.route(zoomIn2);
    EXPECT_EQ(*updatedFocalPoint, Offset::zero);
    updatedFocalPoint.reset();
    EXPECT_NEAR(updatedScale.value(), 1.1, 0.0001);
    EXPECT_NEAR(updatedHorizontalScale.value(), 1.1, 0.0001);
    EXPECT_NEAR(updatedVerticalScale.value(), 1.1, 0.0001);
    EXPECT_NEAR(updatedRotation.value(), 0.5, 0.0001);  // 1.5 - 1.0 = 0.5
    EXPECT_EQ(*updatedDelta, Offset::zero);
    updatedScale.reset();
    updatedHorizontalScale.reset();
    updatedVerticalScale.reset();
    updatedRotation.reset();
    updatedDelta.reset();
    EXPECT_FALSE(didEndScale);

    // Phase 5: Zoom out (0.99 / 1.1 = 0.9)
    auto zoomOut = std::make_shared<PointerPanZoomUpdateEvent>(
        pointer1.panZoomUpdate(
            std::make_shared<Offset>(Offset::zero),
            std::make_shared<Offset>(Offset::zero),
            0.99f,
            1.0f
        )
    );
    tester.route(zoomOut);
    EXPECT_EQ(*updatedFocalPoint, Offset::zero);
    updatedFocalPoint.reset();
    EXPECT_NEAR(updatedScale.value(), 0.9, 0.0001);
    EXPECT_NEAR(updatedHorizontalScale.value(), 0.9, 0.0001);
    EXPECT_NEAR(updatedVerticalScale.value(), 0.9, 0.0001);
    EXPECT_NEAR(updatedRotation.value(), 0.0, 0.0001);  // 1.0 - 1.0 = 0.0
    EXPECT_EQ(*updatedDelta, Offset::zero);
    updatedScale.reset();
    updatedHorizontalScale.reset();
    updatedVerticalScale.reset();
    updatedDelta.reset();
    EXPECT_FALSE(didEndScale);

    // Phase 6: End gesture
    auto end = std::make_shared<PointerPanZoomEndEvent>(pointer1.panZoomEnd());
    tester.route(end);
    EXPECT_FALSE(didStartScale);
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_TRUE(didEndScale);
    didEndScale = false;

    // Cleanup
    scale->dispose();
    drag.dispose();
}

TEST_F(GestureScaleTest, TrackpadScrollCausesScale) {
    testing::GestureTester tester;
    
    // Initialize scale recognizer with trackpadScrollCausesScale enabled
    auto scale = std::make_shared<ScaleGestureRecognizer>(
        std::nullopt, 
        std::nullopt, 
        std::nullopt, 
        DragStartBehavior::start,
        true  // trackpadScrollCausesScale
    );

    // State tracking variables
    bool didStartScale = false;
    std::shared_ptr<Offset> updatedFocalPoint = nullptr;
    std::optional<int> updatedPointerCount = std::nullopt;
    std::optional<double> updatedScale = std::nullopt;
    std::shared_ptr<Offset> updatedDelta = nullptr;
    bool didEndScale = false;

    // Configure gesture callbacks
    scale->onStart = [&](const ScaleStartDetails& details) {
        didStartScale = true;
        updatedFocalPoint = std::make_shared<Offset>(details.focalPoint);
        updatedPointerCount = details.pointerCount;
    };

    scale->onUpdate = [&](const ScaleUpdateDetails& details) {
        updatedScale = details.scale;
        updatedFocalPoint = std::make_shared<Offset>(details.focalPoint);
        updatedDelta = std::make_shared<Offset>(details.focalPointDelta);
        updatedPointerCount = details.pointerCount;
    };

    scale->onEnd = [&](const ScaleEndDetails& details) {
        didEndScale = true;
    };

    TestPointer pointer1(2, PointerDeviceKind::TRACKPAD);

    // Phase 1: Initial vertical scroll test
    auto start1 = std::make_shared<PointerPanZoomStartEvent>(
        pointer1.panZoomStart(std::make_shared<Offset>(Offset::zero))
    );
    scale->addPointerPanZoom(start1);

    tester.closeArena(2);
    EXPECT_FALSE(didStartScale);
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedFocalPoint, nullptr);

    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_FALSE(updatedPointerCount.has_value());
    EXPECT_FALSE(didEndScale);

    // Phase 2: Trigger initial scroll
    tester.route(start1);
    EXPECT_TRUE(didStartScale);
    didStartScale = false;
    EXPECT_EQ(*updatedFocalPoint, Offset::zero);  // Initial focal point not updated
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_EQ(updatedPointerCount.value(), 2);
    updatedPointerCount.reset();
    EXPECT_FALSE(didEndScale);

    // Phase 3: Vertical scroll (should trigger scale)
    auto scrollUp = std::make_shared<PointerPanZoomUpdateEvent>(
        pointer1.panZoomUpdate(
            std::make_shared<Offset>(Offset::zero),
            std::make_shared<Offset>(0.0f, -200.0f)
        )
    );
    tester.route(scrollUp);
    EXPECT_FALSE(didStartScale);
    EXPECT_EQ(*updatedFocalPoint, Offset::zero);
    updatedFocalPoint.reset();
    EXPECT_NEAR(updatedScale.value(), std::exp(1.0), 0.001);  // e ≈ 2.71828
    updatedScale.reset();
    EXPECT_EQ(*updatedDelta, Offset::zero);
    updatedDelta.reset();
    EXPECT_EQ(updatedPointerCount.value(), 2);
    updatedPointerCount.reset();
    EXPECT_FALSE(didEndScale);

    // Phase 4: Horizontal scroll (should be ignored)
    auto scrollRight = std::make_shared<PointerPanZoomUpdateEvent>(
        pointer1.panZoomUpdate(
            std::make_shared<Offset>(Offset::zero),
            std::make_shared<Offset>(200.0f, -200.0f)
        )
    );
    tester.route(scrollRight);
    EXPECT_FALSE(didStartScale);
    EXPECT_EQ(*updatedFocalPoint, Offset::zero);
    updatedFocalPoint.reset();
    EXPECT_NEAR(updatedScale.value(), std::exp(1.0), 0.001);
    updatedScale.reset();
    EXPECT_EQ(*updatedDelta, Offset::zero);
    updatedDelta.reset();
    EXPECT_EQ(updatedPointerCount.value(), 2);
    updatedPointerCount.reset();
    EXPECT_FALSE(didEndScale);

    // Phase 5: End first gesture
    auto end1 = std::make_shared<PointerPanZoomEndEvent>(pointer1.panZoomEnd());
    tester.route(end1);
    EXPECT_FALSE(didStartScale);
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_FALSE(updatedPointerCount.has_value());
    EXPECT_TRUE(didEndScale);
    didEndScale = false;

    // Phase 6: Configure horizontal scaling
    scale->trackpadScrollToScaleFactor = Offset(1.0f/125.0f, 0.0f);

    // Phase 7: Second initialization
    auto start2 = std::make_shared<PointerPanZoomStartEvent>(
        pointer1.panZoomStart(std::make_shared<Offset>(Offset::zero))
    );
    scale->addPointerPanZoom(start2);
    
    tester.closeArena(2);
    EXPECT_FALSE(didStartScale);
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_FALSE(updatedPointerCount.has_value());
    EXPECT_FALSE(didEndScale);

    // Phase 8: Trigger horizontal scroll
    tester.route(start2);
    EXPECT_TRUE(didStartScale);
    didStartScale = false;
    EXPECT_EQ(*updatedFocalPoint, Offset::zero);  // Focal point remains unchanged
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_EQ(updatedPointerCount.value(), 2);
    updatedPointerCount.reset();
    EXPECT_FALSE(didEndScale);

    // Phase 9: Horizontal scroll (should trigger scale)
    auto scrollLeft = std::make_shared<PointerPanZoomUpdateEvent>(
        pointer1.panZoomUpdate(
            std::make_shared<Offset>(Offset::zero),
            std::make_shared<Offset>(125.0f, 0.0f)
        )
    );
    tester.route(scrollLeft);
    EXPECT_FALSE(didStartScale);
    EXPECT_EQ(*updatedFocalPoint, Offset::zero);
    updatedFocalPoint.reset();
    EXPECT_NEAR(updatedScale.value(), std::exp(1.0), 0.001);
    updatedScale.reset();
    EXPECT_EQ(*updatedDelta, Offset::zero);
    updatedDelta.reset();
    EXPECT_EQ(updatedPointerCount.value(), 2);
    updatedPointerCount.reset();
    EXPECT_FALSE(didEndScale);

    // Phase 10: Vertical scroll (should be ignored)
    auto scrollDown = std::make_shared<PointerPanZoomUpdateEvent>(
        pointer1.panZoomUpdate(
            std::make_shared<Offset>(Offset::zero),
            std::make_shared<Offset>(125.0f, 125.0f)
        )
    );
    tester.route(scrollDown);
    EXPECT_FALSE(didStartScale);
    EXPECT_EQ(*updatedFocalPoint, Offset::zero);
    updatedFocalPoint.reset();
    EXPECT_NEAR(updatedScale.value(), std::exp(1.0), 0.001);
    updatedScale.reset();
    EXPECT_EQ(*updatedDelta, Offset::zero);
    updatedDelta.reset();
    EXPECT_EQ(updatedPointerCount.value(), 2);
    updatedPointerCount.reset();
    EXPECT_FALSE(didEndScale);

    // Phase 11: Final end
    auto end2 = std::make_shared<PointerPanZoomEndEvent>(pointer1.panZoomEnd());
    tester.route(end2);
    EXPECT_FALSE(didStartScale);
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_FALSE(updatedPointerCount.has_value());
    EXPECT_TRUE(didEndScale);
    didEndScale = false;

    scale->dispose();
}

TEST_F(GestureScaleTest, ScaleEndingVelocity) {
    testing::GestureTester tester;
    
    // Initialize scale recognizer with trackpad scroll behavior
    auto scale = std::make_shared<ScaleGestureRecognizer>(
        std::nullopt,
        std::nullopt,
        std::nullopt,
        DragStartBehavior::start,
        true  // trackpadScrollCausesScale
    );

    // State tracking variables
    bool didStartScale = false;
    std::shared_ptr<Offset> updatedFocalPoint = nullptr;
    bool didEndScale = false;
    std::optional<double> scaleEndVelocity = std::nullopt;

    // Configure gesture callbacks
    scale->onStart = [&](const ScaleStartDetails& details) {
        didStartScale = true;
        updatedFocalPoint = std::make_shared<Offset>(details.focalPoint);
    };

    scale->onEnd = [&](const ScaleEndDetails& details) {
        didEndScale = true;
        scaleEndVelocity = details.scaleVelocity;
    };

    TestPointer pointer1(2, PointerDeviceKind::TRACKPAD);

    // Phase 1: Initialization
    auto start = std::make_shared<PointerPanZoomStartEvent>(
        pointer1.panZoomStart(std::make_shared<Offset>(Offset::zero))
    );
    scale->addPointerPanZoom(start);

    tester.closeArena(2);
    EXPECT_FALSE(didStartScale);
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_FALSE(didEndScale);

    // Phase 2: Trigger initial gesture
    tester.route(start);
    EXPECT_TRUE(didStartScale);
    didStartScale = false;
    EXPECT_EQ(*updatedFocalPoint, Offset::zero);
    updatedFocalPoint.reset();
    EXPECT_FALSE(didEndScale);

    // Phase 3: Simulate continuous scrolling (100 steps)
    for (int i = 0; i < 100; ++i) {
        auto update = std::make_shared<PointerPanZoomUpdateEvent>(
            pointer1.panZoomUpdate(
                std::make_shared<Offset>(Offset::zero),
                std::make_shared<Offset>(0.0f, -10.0f * i),
                1,
                0,
                Duration(i * 25 * 1000)  // Time progression
            )
        );
        tester.route(update);
    }

    // Phase 4: End gesture with final timestamp
    auto end = std::make_shared<PointerPanZoomEndEvent>(
        pointer1.panZoomEnd(Duration(2500 * 1000))
    );
    tester.route(end);
    EXPECT_FALSE(didStartScale);
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_TRUE(didEndScale);
    didEndScale = false;
    EXPECT_NEAR(scaleEndVelocity.value(), 281.41454098027765, 0.0001);

    scale->dispose();
}

TEST_F(GestureScaleTest, ScaleDetailsContainEventTimestamp) {
    testing::GestureTester tester;
    
    auto scale = std::make_shared<ScaleGestureRecognizer>();
    TapGestureRecognizer tap;

    bool didStartScale = false;
    std::shared_ptr<Offset> updatedFocalPoint = nullptr;
    std::optional<Duration> initialSourceTimestamp = std::nullopt;
    
    std::optional<double> updatedScale = std::nullopt;
    std::optional<double> updatedHorizontalScale = std::nullopt;
    std::optional<double> updatedVerticalScale = std::nullopt;
    std::shared_ptr<Offset> updatedDelta = nullptr;
    std::optional<Duration> updatedSourceTimestamp = std::nullopt;
    bool didEndScale = false;
    bool didTap = false;

    scale->onStart = [&](const ScaleStartDetails& details) {
        didStartScale = true;
        updatedFocalPoint = std::make_shared<Offset>(details.focalPoint);
        initialSourceTimestamp = *details.sourceTimeStamp;
    };

    scale->onUpdate = [&](const ScaleUpdateDetails& details) {
        updatedScale = details.scale;
        updatedHorizontalScale = details.horizontalScale;
        updatedVerticalScale = details.verticalScale;
        updatedFocalPoint = std::make_shared<Offset>(details.focalPoint);
        updatedDelta = std::make_shared<Offset>(details.focalPointDelta);
        updatedSourceTimestamp = *details.sourceTimeStamp;
    };

    scale->onEnd = [&](const ScaleEndDetails& details) {
        didEndScale = true;
    };

    tap.onTap = [&]() {
        didTap = true;
    };

    TestPointer pointer1(1, PointerDeviceKind::TOUCH);

    auto down = std::make_shared<PointerDownEvent>(
        pointer1.down(std::make_shared<Offset>(Offset::zero), Duration(10 * 1000)) // 10ms → 10 * 1000μs
    );
    scale->addPointer(down);
    tap.addPointer(down);

    tester.closeArena(1);
    EXPECT_FALSE(didStartScale);
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_FALSE(updatedSourceTimestamp.has_value());
    EXPECT_FALSE(didEndScale);
    EXPECT_FALSE(didTap);
    EXPECT_FALSE(initialSourceTimestamp.has_value());

    // One-finger panning.
    tester.route(down);
    EXPECT_FALSE(didStartScale);
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_FALSE(didEndScale);
    EXPECT_FALSE(didTap);
    EXPECT_FALSE(initialSourceTimestamp.has_value());

    auto move1 = std::make_shared<PointerMoveEvent>(
        pointer1.move(std::make_shared<Offset>(20.0, 30.0), Duration(20 * 1000))
    );
    tester.route(move1);
    EXPECT_TRUE(didStartScale);
    didStartScale = false;
    EXPECT_EQ(*updatedFocalPoint, Offset(20.0, 30.0));
    updatedFocalPoint.reset();
    EXPECT_EQ(updatedScale.value(), 1.0);
    updatedScale.reset();
    EXPECT_EQ(*updatedDelta, Offset(20.0, 30.0));
    updatedDelta.reset();
    EXPECT_EQ(updatedSourceTimestamp.value(), Duration(20 * 1000));
    updatedSourceTimestamp.reset();
    EXPECT_EQ(initialSourceTimestamp.value(), Duration(10 * 1000));
    initialSourceTimestamp.reset();
    EXPECT_FALSE(didEndScale);
    EXPECT_FALSE(didTap);
    EXPECT_EQ(scale->pointerCount(), 1);

    // Two-finger scaling.
    TestPointer pointer2(2, PointerDeviceKind::TOUCH);
    auto down2 = std::make_shared<PointerDownEvent>(
        pointer2.down(std::make_shared<Offset>(10.0, 20.0), Duration(30 * 1000))
    );
    scale->addPointer(down2);
    tap.addPointer(down2);
    
    tester.closeArena(2);
    tester.route(down2);
    EXPECT_EQ(scale->pointerCount(), 2);

    EXPECT_TRUE(didEndScale);
    didEndScale = false;
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_FALSE(updatedSourceTimestamp.has_value());
    EXPECT_FALSE(didStartScale);
    EXPECT_FALSE(initialSourceTimestamp.has_value());

    // Zoom in.
    auto move2 = std::make_shared<PointerMoveEvent>(
        pointer2.move(std::make_shared<Offset>(0.0, 10.0), Duration(40 * 1000))
    );
    tester.route(move2);
    EXPECT_TRUE(didStartScale);
    didStartScale = false;
    EXPECT_EQ(*updatedFocalPoint, Offset(10.0, 20.0));
    updatedFocalPoint.reset();
    EXPECT_EQ(updatedScale.value(), 2.0);
    EXPECT_EQ(updatedHorizontalScale.value(), 2.0);
    EXPECT_EQ(updatedVerticalScale.value(), 2.0);
    EXPECT_EQ(*updatedDelta, Offset(-5.0, -5.0));
    EXPECT_EQ(updatedSourceTimestamp.value(), Duration(40 * 1000));
    EXPECT_EQ(initialSourceTimestamp.value(), Duration(40 * 1000));
    updatedScale.reset();
    updatedHorizontalScale.reset();
    updatedVerticalScale.reset();
    updatedDelta.reset();
    updatedSourceTimestamp.reset();
    initialSourceTimestamp.reset();
    EXPECT_FALSE(didEndScale);
    EXPECT_FALSE(didTap);

    // Zoom out.
    auto move3 = std::make_shared<PointerMoveEvent>(
        pointer2.move(std::make_shared<Offset>(15.0, 25.0), Duration(50 * 1000))
    );
    tester.route(move3);
    EXPECT_EQ(*updatedFocalPoint, Offset(17.5, 27.5));
    EXPECT_EQ(updatedScale.value(), 0.5);
    EXPECT_EQ(updatedHorizontalScale.value(), 0.5);
    EXPECT_EQ(updatedVerticalScale.value(), 0.5);
    EXPECT_EQ(*updatedDelta, Offset(7.5, 7.5));
    EXPECT_EQ(updatedSourceTimestamp.value(), Duration(50 * 1000));
    EXPECT_FALSE(didTap);
    EXPECT_FALSE(initialSourceTimestamp.has_value());

    // Horizontal scaling.
    auto move4 = std::make_shared<PointerMoveEvent>(
        pointer2.move(std::make_shared<Offset>(0.0, 20.0), Duration(60 * 1000))
    );
    tester.route(move4);
    EXPECT_EQ(updatedHorizontalScale.value(), 2.0);
    EXPECT_EQ(updatedVerticalScale.value(), 1.0);
    EXPECT_EQ(updatedSourceTimestamp.value(), Duration(60 * 1000));
    EXPECT_FALSE(initialSourceTimestamp.has_value());

    // Vertical scaling.
    auto move5 = std::make_shared<PointerMoveEvent>(
        pointer2.move(std::make_shared<Offset>(10.0, 10.0), Duration(70 * 1000))
    );
    tester.route(move5);
    EXPECT_EQ(updatedHorizontalScale.value(), 1.0);
    EXPECT_EQ(updatedVerticalScale.value(), 2.0);
    EXPECT_EQ(*updatedDelta, Offset(5.0, -5.0));
    EXPECT_EQ(updatedSourceTimestamp.value(), Duration(70 * 1000));
    EXPECT_FALSE(initialSourceTimestamp.has_value());
    auto move6 = std::make_shared<PointerMoveEvent>(
        pointer2.move(std::make_shared<Offset>(15.0, 25.0))
    );
    tester.route(move6);
    updatedFocalPoint.reset();
    updatedScale.reset();
    updatedDelta.reset();
    updatedSourceTimestamp.reset();

    // three-finger scaling.
    TestPointer pointer3(3, PointerDeviceKind::TOUCH);
    auto down3 = std::make_shared<PointerDownEvent>(
        pointer3.down(std::make_shared<Offset>(25.0, 35.0), Duration(80 * 1000))
    );
    scale->addPointer(down3);
    tap.addPointer(down3);
    tester.closeArena(3);
    tester.route(down3);
    EXPECT_TRUE(didEndScale);
    didEndScale = false;
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_FALSE(didStartScale);
    EXPECT_FALSE(initialSourceTimestamp.has_value());

    // Zoom in
    auto move7 = std::make_shared<PointerMoveEvent>(
        pointer3.move(std::make_shared<Offset>(55.0, 65.0), Duration(90 * 1000))
    );
    tester.route(move7);
    EXPECT_TRUE(didStartScale);
    didStartScale = false;
    EXPECT_EQ(*updatedFocalPoint, Offset(30.0, 40.0));
    updatedFocalPoint.reset();
    EXPECT_EQ(updatedScale.value(), 5.0);
    updatedScale.reset();
    EXPECT_EQ(*updatedDelta, Offset(10.0, 10.0));
    updatedDelta.reset();
    EXPECT_EQ(updatedSourceTimestamp.value(), Duration(90 * 1000));
    updatedSourceTimestamp.reset();
    EXPECT_TRUE(initialSourceTimestamp.has_value());
    EXPECT_EQ(initialSourceTimestamp.value(), Duration(90 * 1000));
    initialSourceTimestamp.reset();
    EXPECT_FALSE(didEndScale);
    EXPECT_FALSE(didTap);

    // Return to original positions but with different fingers.
    auto returnMove1 = std::make_shared<PointerMoveEvent>(
        pointer1.move(std::make_shared<Offset>(25.0, 35.0), Duration(100 * 1000))
    );
    tester.route(returnMove1);

    auto returnMove2 = std::make_shared<PointerMoveEvent>(
        pointer2.move(std::make_shared<Offset>(20.0, 30.0), Duration(110 * 1000))
    );
    tester.route(returnMove2);

    auto returnMove3 = std::make_shared<PointerMoveEvent>(
        pointer3.move(std::make_shared<Offset>(15.0, 25.0), Duration(120 * 1000))
    );
    tester.route(returnMove3);

    EXPECT_FALSE(didStartScale);
    EXPECT_EQ(*updatedFocalPoint, Offset(20.0, 30.0));
    updatedFocalPoint.reset();
    EXPECT_DOUBLE_EQ(updatedScale.value(), 1.0);
    updatedScale.reset();
    EXPECT_NEAR(updatedDelta->dx(), -13.3, 0.1);
    EXPECT_NEAR(updatedDelta->dy(), -13.3, 0.1);
    updatedDelta.reset();
    EXPECT_FALSE(didEndScale);
    EXPECT_FALSE(didTap);
    EXPECT_EQ(updatedSourceTimestamp.value(), Duration(120 * 1000));
    updatedSourceTimestamp.reset();
    EXPECT_FALSE(initialSourceTimestamp.has_value());

    auto up1 = std::make_shared<PointerUpEvent>(pointer1.up());
    tester.route(up1);
    EXPECT_FALSE(didStartScale);
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_TRUE(didEndScale);
    EXPECT_FALSE(updatedSourceTimestamp.has_value());
    EXPECT_FALSE(initialSourceTimestamp.has_value());
    didEndScale = false;
    EXPECT_FALSE(didTap);

    // Continue scaling with two fingers.
    auto continueMove1 = std::make_shared<PointerMoveEvent>(
        pointer3.move(std::make_shared<Offset>(10.0, 20.0), Duration(130 * 1000))
    );
    tester.route(continueMove1);
    EXPECT_TRUE(didStartScale);
    didStartScale = false;
    EXPECT_EQ(*updatedFocalPoint, Offset(15.0, 25.0));
    updatedFocalPoint.reset();
    EXPECT_DOUBLE_EQ(updatedScale.value(), 2.0);
    updatedScale.reset();
    EXPECT_EQ(*updatedDelta, Offset(-2.5, -2.5));
    updatedDelta.reset();
    EXPECT_EQ(updatedSourceTimestamp.value(), Duration(130 * 1000));
    updatedSourceTimestamp.reset();
    EXPECT_EQ(initialSourceTimestamp.value(), Duration(130 * 1000));
    initialSourceTimestamp.reset();

    // Continue rotating with two fingers.
    auto rotateMove1 = std::make_shared<PointerMoveEvent>(
        pointer3.move(std::make_shared<Offset>(30.0, 40.0), Duration(140 * 1000))
    );
    tester.route(rotateMove1);
    EXPECT_EQ(*updatedFocalPoint, Offset(25.0, 35.0));
    updatedFocalPoint.reset();
    EXPECT_DOUBLE_EQ(updatedScale.value(), 2.0);
    updatedScale.reset();
    EXPECT_EQ(*updatedDelta, Offset(10.0, 10.0));
    updatedDelta.reset();
    EXPECT_EQ(updatedSourceTimestamp.value(), Duration(140 * 1000));
    updatedSourceTimestamp.reset();
    EXPECT_FALSE(initialSourceTimestamp.has_value());

    auto rotateMove2 = std::make_shared<PointerMoveEvent>(
        pointer3.move(std::make_shared<Offset>(10.0, 20.0), Duration(140 * 1000))
    );
    tester.route(rotateMove2);
    EXPECT_EQ(*updatedFocalPoint, Offset(15.0, 25.0));
    updatedFocalPoint.reset();
    EXPECT_DOUBLE_EQ(updatedScale.value(), 2.0);
    updatedScale.reset();
    EXPECT_EQ(*updatedDelta, Offset(-10.0, -10.0));
    updatedDelta.reset();
    EXPECT_EQ(updatedSourceTimestamp.value(), Duration(140 * 1000));
    updatedSourceTimestamp.reset();
    EXPECT_FALSE(initialSourceTimestamp.has_value());

    auto up2 = std::make_shared<PointerUpEvent>(pointer2.up());
    tester.route(up2);
    EXPECT_FALSE(didStartScale);
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_FALSE(updatedSourceTimestamp.has_value());
    EXPECT_FALSE(initialSourceTimestamp.has_value());
    EXPECT_TRUE(didEndScale);
    didEndScale = false;
    EXPECT_FALSE(didTap);

    // Continue panning with one finger.
    auto panMove = std::make_shared<PointerMoveEvent>(
        pointer3.move(std::make_shared<Offset>(0.0, 0.0), Duration(150 * 1000))
    );
    tester.route(panMove);
    EXPECT_TRUE(didStartScale);
    didStartScale = false;
    EXPECT_EQ(*updatedFocalPoint, Offset(0.0, 0.0));
    updatedFocalPoint.reset();
    EXPECT_DOUBLE_EQ(updatedScale.value(), 1.0);
    updatedScale.reset();
    EXPECT_EQ(*updatedDelta, Offset(-10.0, -20.0));
    updatedDelta.reset();
    EXPECT_EQ(updatedSourceTimestamp.value(), Duration(150 * 1000));
    updatedSourceTimestamp.reset();
    EXPECT_EQ(initialSourceTimestamp.value(), Duration(150 * 1000));
    initialSourceTimestamp.reset();

    // We are done.
    auto up3 = std::make_shared<PointerUpEvent>(pointer3.up());
    tester.route(up3);
    EXPECT_FALSE(didStartScale);
    EXPECT_EQ(updatedFocalPoint, nullptr);
    EXPECT_FALSE(updatedScale.has_value());
    EXPECT_EQ(updatedDelta, nullptr);
    EXPECT_TRUE(didEndScale);
    EXPECT_FALSE(updatedSourceTimestamp.has_value());
    EXPECT_FALSE(initialSourceTimestamp.has_value());
    didEndScale = false;
    EXPECT_FALSE(didTap);

    scale->dispose();
    tap.dispose();
}

}  // namespace keels