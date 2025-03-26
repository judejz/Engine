/*
 * Copyright 2014 The Flutter Authors. All rights reserved.
 * Use of this source code is governed by a BSD-style license that can be
 * found in the LICENSE file.
 */

#include "gtest/gtest.h"
#include <math.h>
#include "flutter/lib/gestures/test_pointer.h"
#include "flutter/lib/gestures/ut/gesture_tester.h"
#include "flutter/lib/gestures/drag.h"
#include "flutter/lib/gestures/multidrag.h"
 

namespace keels {

class TestDrag : public Drag {
    void update(const DragUpdateDetails& details) {}
    void end(const DragEndDetails& details) {}
    void cancel() {}
};

class GestureMultiDragTest : public ::testing::Test {
protected:
    testing::GestureTester tester;
};

TEST_F(GestureMultiDragTest, MovingBeforeDelayRejects) {
    auto drag = std::make_shared<DelayedMultiDragGestureRecognizer>();
    bool didStartDrag = false;

    drag->onStart = [&didStartDrag](const Offset& position) {
        didStartDrag = true;
        return std::make_unique<TestDrag>();
    };

    TestPointer pointer(5);
    auto down = std::make_shared<PointerDownEvent>(
        pointer.down(std::make_shared<Offset>(10.0, 10.0))
    );
    drag->addPointer(down);
    tester.closeArena(5);
    EXPECT_FALSE(didStartDrag);

    FakeAsync::getInstance().flushMicrotasks();
    EXPECT_FALSE(didStartDrag);

    auto move1 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(20.0, 60.0))
    );
    tester.route(move1);
    EXPECT_FALSE(didStartDrag);

    // FIX ME
    // tester.async_elapse(kLongPressTimeout * 2);
    // EXPECT_FALSE(didStartDrag);

    auto move2 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(30.0, 120.0))
    );
    tester.route(move2);
    EXPECT_FALSE(didStartDrag);

    drag->dispose();
}

TEST_F(GestureMultiDragTest, DelayTriggers) {
    auto drag = std::make_shared<DelayedMultiDragGestureRecognizer>();
    bool didStartDrag = false;

    drag->onStart = [&didStartDrag](const Offset& position) {
        didStartDrag = true;
        return std::make_unique<TestDrag>();
    };

    TestPointer pointer(5);
    auto down = std::make_shared<PointerDownEvent>(
        pointer.down(std::make_shared<Offset>(10.0, 10.0))
    );
    drag->addPointer(down);
    tester.closeArena(5);
    EXPECT_FALSE(didStartDrag);

    FakeAsync::getInstance().flushMicrotasks();
    EXPECT_FALSE(didStartDrag);

    auto move1 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(20.0, 20.0))
    );
    tester.route(move1);
    EXPECT_FALSE(didStartDrag);

    // FIX ME
    // tester.async_elapse(kLongPressTimeout * 2);
    // EXPECT_TRUE(didStartDrag);

    auto move2 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(30.0, 70.0))
    );
    tester.route(move2);
    // EXPECT_TRUE(didStartDrag);

    drag->dispose();
}

TEST_F(GestureMultiDragTest, CanFilterBasedOnDeviceKind) {
    auto drag = std::make_shared<DelayedMultiDragGestureRecognizer>(
        Duration::Zero(),
        "DelayedMultiDragGestureRecognizer",
        std::set<PointerDeviceKind>{PointerDeviceKind::TOUCH}
    );
    bool didStartDrag = false;

    drag->onStart = [&didStartDrag](const Offset& position) {
        didStartDrag = true;
        return std::make_unique<TestDrag>();
    };

    TestPointer mousePointer(5, PointerDeviceKind::MOUSE);
    auto down = std::make_shared<PointerDownEvent>(
        mousePointer.down(std::make_shared<Offset>(10.0, 10.0))
    );
    drag->addPointer(down);
    tester.closeArena(5);
    EXPECT_FALSE(didStartDrag);

    FakeAsync::getInstance().flushMicrotasks();
    EXPECT_FALSE(didStartDrag);

    auto move1 = std::make_shared<PointerMoveEvent>(
        mousePointer.move(std::make_shared<Offset>(20.0, 20.0))
    );
    tester.route(move1);
    EXPECT_FALSE(didStartDrag);

    // FIX ME
    // tester.async_elapse(kLongPressTimeout * 2); // expire delay
    // Still false because it shouldn't recognize mouse events.
    EXPECT_FALSE(didStartDrag);

    auto move2 = std::make_shared<PointerMoveEvent>(
        mousePointer.move(std::make_shared<Offset>(30.0, 70.0))
    );
    tester.route(move2);
    EXPECT_FALSE(didStartDrag);

    drag->dispose();
}

// FIX ME
// TEST_F(GestureMultiDragTest, AllowedButtonsFilterBehavior) {
//     auto recognizer1 = std::make_shared<ImmediateMultiDragGestureRecognizer>();
//     auto recognizer2 = std::make_shared<ImmediateMultiDragGestureRecognizer>(
//         std::nullopt,
//         std::nullopt,
//         std::nullopt    // allowedButtonsFilter is set to null
//     );

//     // We want to test _allowedButtonsFilter, which is called in this method.
//     auto allowedEvent = std::make_shared<PointerDownEvent>(
//         0, 0, Duration(10)
//     );
//     EXPECT_TRUE(recognizer1->isPointerAllowed(allowedEvent));
//     EXPECT_TRUE(recognizer2->isPointerAllowed(allowedEvent));

//     // We want to test _allowedButtonsFilter, which is called in this method.
//     auto rejectedEvent = std::make_shared<PointerDownEvent>(
//         0, 0, Duration(10), 0, PointerDeviceKind::TOUCH, 0, Offset::zero, kMiddleMouseButton
//     );
//     EXPECT_FALSE(recognizer1->isPointerAllowed(rejectedEvent));
//     EXPECT_FALSE(recognizer2->isPointerAllowed(rejectedEvent));
// }

/* FIX ME
test('$MultiDragPointerState dispatches memory events', () async {
    await expectLater(
      await memoryEvents(
        () => _MultiDragPointerState(
          Offset.zero,
          PointerDeviceKind.touch,
          null,
        ).dispose(),
        _MultiDragPointerState,
      ),
      areCreateAndDispose,
    );
  });
}

class _MultiDragPointerState extends MultiDragPointerState {
  _MultiDragPointerState(
    super.initialPosition,
    super.kind,
    super.gestureSettings,
  );

  @override
  void accepted(GestureMultiDragStartCallback starter) {}

  @override
  void dispose() {
    super.dispose();
  }
}
*/ 

 } // namespace keels