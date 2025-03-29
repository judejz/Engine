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
#include "flutter/lib/gestures/tap.h"
#include "flutter/lib/gestures/monodrag.h"
#include "flutter/lib/scheduler/binding.h"

namespace keels {

class GestureDragTest : public ::testing::Test {
protected:
    testing::GestureTester tester;
};

TEST_F(GestureDragTest, ShouldRecognizePan) {
    testing::GestureTester tester;
    auto pan = std::make_shared<PanGestureRecognizer>();
    auto tap = std::make_shared<TapGestureRecognizer>();
    tap->onTap = [&]() {};
    
    bool didStartPan = false;
    pan->onStart = [&didStartPan](const DragStartDetails&) {
        didStartPan = true;
    };

    std::optional<Offset> updatedScrollDelta;
    pan->onUpdate = [&updatedScrollDelta](const DragUpdateDetails& details) {
        updatedScrollDelta = details.getDelta();
    };

    bool didEndPan = false;
    pan->onEnd = [&didEndPan](const DragEndDetails&) {
        didEndPan = true;
    };

    bool didTap = false;
    tap->onTap = [&didTap]() {
        didTap = true;
    };

    TestPointer pointer(5);
    auto down = std::make_shared<PointerDownEvent>(
        pointer.down(std::make_shared<Offset>(10.0, 10.0))
    );
    
    pan->addPointer(down);
    tap->addPointer(down);
    tester.closeArena(5);
    EXPECT_FALSE(didStartPan);
    EXPECT_FALSE(updatedScrollDelta.has_value());
    EXPECT_FALSE(didEndPan);
    EXPECT_FALSE(didTap);

    tester.route(down);
    EXPECT_FALSE(didStartPan);
    EXPECT_FALSE(updatedScrollDelta.has_value());
    EXPECT_FALSE(didEndPan);
    EXPECT_FALSE(didTap);

    // touch should give up when it hits kTouchSlop, which was 18.0 when this test was last updated.

    auto move1 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(20.0, 20.0))
    );
    tester.route(move1);
    EXPECT_FALSE(didStartPan);  // 14 < 18
    
    auto move2 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(20.0, 30.0))
    );
    tester.route(move2);
    EXPECT_TRUE(didStartPan);  // 22 > 18
    didStartPan = false;
    EXPECT_FALSE(didEndPan);
    EXPECT_FALSE(didTap);
    
    auto move3 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(20.0, 25.0))
    );
    tester.route(move3);
    EXPECT_FALSE(didStartPan);
    EXPECT_EQ(updatedScrollDelta.value(), Offset(0.0, -5.0));
    updatedScrollDelta.reset();
    EXPECT_FALSE(didEndPan);
    EXPECT_FALSE(didTap);


    auto up = std::make_shared<PointerUpEvent>(pointer.up());
    tester.route(up);
    EXPECT_FALSE(didStartPan);
    EXPECT_FALSE(updatedScrollDelta.has_value());
    EXPECT_TRUE(didEndPan);
    didEndPan = false;
    EXPECT_FALSE(didTap);

    pan->dispose();
    tap->dispose();
}

TEST_F(GestureDragTest, ShouldReportMostRecentPointToOnStartByDefault) {
    testing::GestureTester tester;
    auto drag = std::make_shared<HorizontalDragGestureRecognizer>();
    auto competingDrag = std::make_shared<VerticalDragGestureRecognizer>();
    competingDrag->onStart = [](const DragStartDetails&) {};

    Offset positionAtOnStart;
    drag->onStart = [&positionAtOnStart](const DragStartDetails& details) {
        positionAtOnStart = details.getGlobalPosition();
    };

    TestPointer pointer(5);
    auto down = std::make_shared<PointerDownEvent>(
        pointer.down(std::make_shared<Offset>(10.0, 10.0))
    );

    drag->addPointer(down);
    competingDrag->addPointer(down);
    tester.closeArena(5);
    tester.route(down);

    auto move = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(30.0, 0.0))
    );
    tester.route(move);

    EXPECT_EQ(positionAtOnStart, Offset(30.0, 0.0));

    drag->dispose();
    competingDrag->dispose();
}

TEST_F(GestureDragTest, ShouldReportMostRecentPointToOnStartWithAStartConfiguration) {
    testing::GestureTester tester;
    auto drag = std::make_shared<HorizontalDragGestureRecognizer>();
    auto competingDrag = std::make_shared<VerticalDragGestureRecognizer>();
    competingDrag->onStart = [](const DragStartDetails&) {};

    std::optional<Offset> positionAtOnStart;
    drag->onStart = [&positionAtOnStart](const DragStartDetails& details) {
        positionAtOnStart = details.getGlobalPosition();
    };

    std::optional<Offset> updateOffset;
    drag->onUpdate = [&updateOffset](const DragUpdateDetails& details) {
        updateOffset = details.getGlobalPosition();
    };

    TestPointer pointer(5);
    auto down = std::make_shared<PointerDownEvent>(
        pointer.down(std::make_shared<Offset>(10.0, 10.0))
    );

    drag->addPointer(down);
    competingDrag->addPointer(down);
    tester.closeArena(5);
    tester.route(down);

    auto move = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(30.0, 0.0))
    );
    tester.route(move);

    EXPECT_EQ(positionAtOnStart.value(), Offset(30.0, 0.0));
    EXPECT_FALSE(updateOffset.has_value());

    drag->dispose();
    competingDrag->dispose();
}

TEST_F(GestureDragTest, ShouldRecognizeDrag) {
    testing::GestureTester tester;
    auto drag = std::make_shared<HorizontalDragGestureRecognizer>();
    drag->dragStartBehavior = DragStartBehavior::down;

    bool didStartDrag = false;
    drag->onStart = [&didStartDrag](const DragStartDetails&) {
        didStartDrag = true;
    };

    std::optional<double> updatedDelta;
    drag->onUpdate = [&updatedDelta](const DragUpdateDetails& details) {
        updatedDelta = details.getPrimaryDelta();
    };

    bool didEndDrag = false;
    drag->onEnd = [&didEndDrag](const DragEndDetails&) {
        didEndDrag = true;
    };

    TestPointer pointer(5);
    auto down = std::make_shared<PointerDownEvent>(
        pointer.down(std::make_shared<Offset>(10.0, 10.0))
    );

    drag->addPointer(down);
    tester.closeArena(5);
    EXPECT_FALSE(didStartDrag);
    EXPECT_FALSE(updatedDelta.has_value());
    EXPECT_FALSE(didEndDrag);

    tester.route(down);
    EXPECT_TRUE(didStartDrag);
    EXPECT_FALSE(updatedDelta.has_value());
    EXPECT_FALSE(didEndDrag);

    auto move1 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(20.0, 25.0))
    );
    tester.route(move1);
    EXPECT_TRUE(didStartDrag);
    didStartDrag = false;
    EXPECT_EQ(updatedDelta.value(), 10.0);
    updatedDelta.reset();
    EXPECT_FALSE(didEndDrag);

    auto move2 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(20.0, 25.0))
    );
    tester.route(move2);
    EXPECT_FALSE(didStartDrag);
    EXPECT_EQ(updatedDelta.value(), 0.0);
    updatedDelta.reset();
    EXPECT_FALSE(didEndDrag);

    auto up = std::make_shared<PointerUpEvent>(pointer.up());
    tester.route(up);
    EXPECT_FALSE(didStartDrag);
    EXPECT_FALSE(updatedDelta.has_value());
    EXPECT_TRUE(didEndDrag);
    didEndDrag = false;

    drag->dispose();
}

TEST_F(GestureDragTest, ShouldRejectMouseDragWhenConfiguredToIgnoreMousePointersHorizontal) {
    testing::GestureTester tester;
    auto supportedDevices = std::set<PointerDeviceKind>{PointerDeviceKind::TOUCH};
    auto drag = std::make_shared<HorizontalDragGestureRecognizer>(
        DragStartBehavior::start,
        MultitouchDragStrategy::latestPointer,
        DragGestureRecognizer::defaultBuilder,
        false,
        std::nullopt,
        supportedDevices
    );
    drag->dragStartBehavior = DragStartBehavior::down;

    bool didStartDrag = false;
    drag->onStart = [&didStartDrag](const DragStartDetails&) {
        didStartDrag = true;
    };

    std::optional<double> updatedDelta;
    drag->onUpdate = [&updatedDelta](const DragUpdateDetails& details) {
        updatedDelta = details.getPrimaryDelta();
    };

    bool didEndDrag = false;
    drag->onEnd = [&didEndDrag](const DragEndDetails&) {
        didEndDrag = true;
    };

    TestPointer pointer(5, PointerDeviceKind::MOUSE);
    auto down = std::make_shared<PointerDownEvent>(
        pointer.down(std::make_shared<Offset>(10.0, 10.0))
    );

    drag->addPointer(down);
    tester.closeArena(5);
    EXPECT_FALSE(didStartDrag);
    EXPECT_FALSE(updatedDelta.has_value());
    EXPECT_FALSE(didEndDrag);

    tester.route(down);
    EXPECT_FALSE(didStartDrag);
    EXPECT_FALSE(updatedDelta.has_value());
    EXPECT_FALSE(didEndDrag);

    auto move1 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(20.0, 25.0))
    );
    tester.route(move1);
    EXPECT_FALSE(didStartDrag);
    EXPECT_FALSE(updatedDelta.has_value());
    EXPECT_FALSE(didEndDrag);

    auto move2 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(20.0, 25.0))
    );
    tester.route(move2);
    EXPECT_FALSE(didStartDrag);
    EXPECT_FALSE(updatedDelta.has_value());
    EXPECT_FALSE(didEndDrag);

    auto up = std::make_shared<PointerUpEvent>(pointer.up());
    tester.route(up);
    EXPECT_FALSE(didStartDrag);
    EXPECT_FALSE(updatedDelta.has_value());
    EXPECT_FALSE(didEndDrag);

    drag->dispose();
}

TEST_F(GestureDragTest, ShouldRejectMouseDragWhenConfiguredToIgnoreMousePointersVertical) {
    testing::GestureTester tester;
    auto supportedDevices = std::set<PointerDeviceKind>{PointerDeviceKind::TOUCH};
    auto drag = std::make_shared<VerticalDragGestureRecognizer>(
        DragStartBehavior::start,
        MultitouchDragStrategy::latestPointer,
        DragGestureRecognizer::defaultBuilder,
        false,
        std::nullopt,
        supportedDevices
    );
    drag->dragStartBehavior = DragStartBehavior::down;

    bool didStartDrag = false;
    drag->onStart = [&didStartDrag](const DragStartDetails&) {
        didStartDrag = true;
    };

    std::optional<double> updatedDelta;
    drag->onUpdate = [&updatedDelta](const DragUpdateDetails& details) {
        updatedDelta = details.getPrimaryDelta(); 
    };

    bool didEndDrag = false;
    drag->onEnd = [&didEndDrag](const DragEndDetails&) {
        didEndDrag = true;
    };

    TestPointer pointer(5, PointerDeviceKind::MOUSE);
    auto down = std::make_shared<PointerDownEvent>(
        pointer.down(std::make_shared<Offset>(10.0, 10.0))
    );

    drag->addPointer(down);
    tester.closeArena(5);
    
    EXPECT_FALSE(didStartDrag);
    EXPECT_FALSE(updatedDelta.has_value());
    EXPECT_FALSE(didEndDrag);

    tester.route(down);
    EXPECT_FALSE(didStartDrag);
    EXPECT_FALSE(updatedDelta.has_value());
    EXPECT_FALSE(didEndDrag);

    auto move1 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(25.0, 20.0))  // 从(10,10)到(25,20)，deltaY=10
    );
    tester.route(move1);
    EXPECT_FALSE(didStartDrag);
    EXPECT_FALSE(updatedDelta.has_value());
    EXPECT_FALSE(didEndDrag);

    auto move2 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(25.0, 20.0))
    );
    tester.route(move2);
    EXPECT_FALSE(didStartDrag);
    EXPECT_FALSE(updatedDelta.has_value());
    EXPECT_FALSE(didEndDrag);

    auto up = std::make_shared<PointerUpEvent>(pointer.up());
    tester.route(up);
    EXPECT_FALSE(didStartDrag);
    EXPECT_FALSE(updatedDelta.has_value());
    EXPECT_FALSE(didEndDrag);

    drag->dispose();
}

TEST_F(GestureDragTest, DragGestureRecognizerOnStartBehaviorTest) {
    testing::GestureTester tester;
    auto drag = std::make_shared<HorizontalDragGestureRecognizer>();
    drag->dragStartBehavior = DragStartBehavior::down;

    std::optional<Duration> startTimestamp;
    std::optional<Offset> positionAtOnStart;
    drag->onStart = [&](const DragStartDetails& details) {
        startTimestamp = details.getSourceTimeStamp();
        positionAtOnStart = details.getGlobalPosition();
    };

    std::optional<Duration> updatedTimestamp;
    std::optional<Offset> updateDelta;
    drag->onUpdate = [&](const DragUpdateDetails& details) {
        updatedTimestamp = details.getSourceTimeStamp();
        updateDelta = details.getDelta();
    };

    // No competing, dragStartBehavior == DragStartBehavior.down
    TestPointer pointer(5);
    auto down = std::make_shared<PointerDownEvent>(
        pointer.down(std::make_shared<Offset>(10.0, 10.0), Duration(100 * 1000))
    );
    drag->addPointer(down);
    tester.closeArena(5);
    EXPECT_FALSE(startTimestamp.has_value());
    EXPECT_FALSE(positionAtOnStart.has_value());
    EXPECT_FALSE(updatedTimestamp.has_value());

    tester.route(down);
    // The only horizontal drag gesture win the arena when the pointer down.
    EXPECT_EQ(startTimestamp.value(), Duration(100 * 1000));
    EXPECT_EQ(positionAtOnStart.value(), Offset(10.0, 10.0));
    EXPECT_FALSE(updatedTimestamp.has_value());

    auto move1 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(20.0, 25.0), Duration(200 * 1000))
    );
    tester.route(move1);
    EXPECT_EQ(updatedTimestamp.value(), Duration(200 * 1000));
    EXPECT_EQ(updateDelta.value(), Offset(10.0, 0.0));

    auto move2 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(20.0, 25.0), Duration(300 * 1000))
    );
    tester.route(move2);
    EXPECT_EQ(updatedTimestamp.value(), Duration(300 * 1000));
    EXPECT_EQ(updateDelta.value(), Offset(0.0, 0.0));
    auto up1 = std::make_shared<PointerUpEvent>(pointer.up());
    tester.route(up1);

    // No competing, dragStartBehavior == DragStartBehavior.start
    // When there are no other gestures competing with this gesture in the arena,
    // there's no difference in behavior between the two settings.
    drag->dragStartBehavior = DragStartBehavior::start;
    startTimestamp.reset();
    positionAtOnStart.reset();
    updatedTimestamp.reset();
    updateDelta.reset();

    down = std::make_shared<PointerDownEvent>(
        pointer.down(std::make_shared<Offset>(10.0, 10.0), Duration(400 * 1000))
    );
    drag->addPointer(down);
    tester.closeArena(5);
    tester.route(down);

    ASSERT_TRUE(startTimestamp.has_value());
    ASSERT_TRUE(positionAtOnStart.has_value());
    EXPECT_EQ(startTimestamp.value(), Duration(400 * 1000));
    EXPECT_EQ(positionAtOnStart.value(), Offset(10.0, 10.0));
    EXPECT_FALSE(updatedTimestamp.has_value());

    auto move3 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(20.0, 25.0), Duration(500 * 1000))
    );
    tester.route(move3);
    EXPECT_EQ(updatedTimestamp.value(), Duration(500 * 1000));
    auto up2 = std::make_shared<PointerUpEvent>(pointer.up());
    tester.route(up2);

    // With competing, dragStartBehavior == DragStartBehavior.start
    startTimestamp.reset();
    positionAtOnStart.reset();
    updatedTimestamp.reset();
    updateDelta.reset();

    auto competingDrag = std::make_shared<VerticalDragGestureRecognizer>();
    competingDrag->onStart = [](const DragStartDetails&) {};

    down = std::make_shared<PointerDownEvent>(
        pointer.down(std::make_shared<Offset>(10.0, 10.0), Duration(600 * 1000))
    );
    drag->addPointer(down);
    competingDrag->addPointer(down);
    tester.closeArena(5);
    tester.route(down);

    // The pointer down event do not trigger anything.
    EXPECT_FALSE(startTimestamp.has_value());
    EXPECT_FALSE(positionAtOnStart.has_value());
    EXPECT_FALSE(updatedTimestamp.has_value());

    auto move4 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(30.0, 10.0), Duration(700 * 1000))
    );
    tester.route(move4);
    EXPECT_TRUE(startTimestamp.has_value());
    EXPECT_EQ(startTimestamp.value(), Duration(700 * 1000));
    // Using the position of the pointer at the time this gesture recognizer won the arena.
    EXPECT_TRUE(positionAtOnStart.has_value());
    EXPECT_EQ(positionAtOnStart.value(), Offset(30.0, 10.0));
    EXPECT_FALSE(updatedTimestamp.has_value()); // Do not trigger an update event.
    auto up3 = std::make_shared<PointerUpEvent>(pointer.up());
    tester.route(up3);

    // With competing, dragStartBehavior == DragStartBehavior.down
    drag->dragStartBehavior = DragStartBehavior::down;
    startTimestamp.reset();
    positionAtOnStart.reset();
    updatedTimestamp.reset();
    updateDelta.reset();

    down = std::make_shared<PointerDownEvent>(
        pointer.down(std::make_shared<Offset>(10.0, 10.0), Duration(800 * 1000))
    );
    drag->addPointer(down);
    competingDrag->addPointer(down);
    tester.closeArena(5);
    tester.route(down);

    EXPECT_FALSE(startTimestamp.has_value());
    EXPECT_FALSE(positionAtOnStart.has_value());
    EXPECT_FALSE(updatedTimestamp.has_value());

    auto move5 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(30.0, 10.0), Duration(900 * 1000))
    );
    tester.route(move5);
    EXPECT_TRUE(startTimestamp.has_value());
    EXPECT_EQ(startTimestamp.value(), Duration(900 * 1000));
    // Using the position of the first detected down event for the pointer.
    EXPECT_TRUE(positionAtOnStart.has_value());
    std::cout << positionAtOnStart.value().toString() << std::endl;
    EXPECT_EQ(positionAtOnStart.value(), Offset(10.0, 10.0));
    EXPECT_TRUE(updatedTimestamp.has_value());
    EXPECT_EQ(updatedTimestamp.value(), Duration(900 * 1000)); // Also, trigger an update event.
    EXPECT_EQ(updateDelta.value(), Offset(20.0, 0.0));
    auto up4 = std::make_shared<PointerUpEvent>(pointer.up());
    tester.route(up4);

    drag->dispose();
    competingDrag->dispose();
}

TEST_F(GestureDragTest, ShouldReportOriginalTimestamps) {
    testing::GestureTester tester;
    auto drag = std::make_shared<HorizontalDragGestureRecognizer>();
    drag->dragStartBehavior = DragStartBehavior::down;

    std::optional<Duration> startTimestamp;
    drag->onStart = [&](const DragStartDetails& details) {
        startTimestamp = details.getSourceTimeStamp();
    };

    std::optional<Duration> updatedTimestamp;
    drag->onUpdate = [&](const DragUpdateDetails& details) {
        updatedTimestamp = details.getSourceTimeStamp();
    };

    TestPointer pointer(5);
    auto down = std::make_shared<PointerDownEvent>(
        pointer.down(std::make_shared<Offset>(10.0, 10.0), Duration(100 * 1000))  // 100ms 转换为微秒（假设）
    );
    drag->addPointer(down);
    tester.closeArena(5);
    EXPECT_FALSE(startTimestamp.has_value());

    tester.route(down);
    EXPECT_EQ(startTimestamp.value(), Duration(100 * 1000));

    auto move1 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(20.0, 25.0), Duration(200 * 1000))
    );
    tester.route(move1);
    EXPECT_EQ(updatedTimestamp.value(), Duration(200 * 1000));

    auto move2 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(20.0, 25.0), Duration(300 * 1000))
    );
    tester.route(move2);
    EXPECT_EQ(updatedTimestamp.value(), Duration(300 * 1000));

    drag->dispose();
}

TEST_F(GestureDragTest, ShouldReportInitialDownPointToOnStartWithDownConfiguration) {
    testing::GestureTester tester;
    
    auto drag = std::make_shared<HorizontalDragGestureRecognizer>();
    drag->dragStartBehavior = DragStartBehavior::down;
    
    auto competingDrag = std::make_shared<VerticalDragGestureRecognizer>();
    competingDrag->dragStartBehavior = DragStartBehavior::down;
    competingDrag->onStart = [](const DragStartDetails&) {};
    
    std::optional<Offset> positionAtOnStart;
    drag->onStart = [&](const DragStartDetails& details) {
        positionAtOnStart = details.getGlobalPosition();
    };
    
    std::optional<Offset> updateOffset;
    std::optional<Offset> updateDelta;
    drag->onUpdate = [&](const DragUpdateDetails& details) {
        updateOffset = details.getGlobalPosition();
        updateDelta = details.getDelta();
    };

    TestPointer pointer(5);
    
    auto downEvent = std::make_shared<PointerDownEvent>(
        pointer.down(std::make_shared<Offset>(10.0, 10.0))
    );
    drag->addPointer(downEvent);
    competingDrag->addPointer(downEvent);
    tester.closeArena(5);
    tester.route(downEvent);

    auto moveEvent = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(30.0, 0.0))
    );
    tester.route(moveEvent);
    
    EXPECT_EQ(positionAtOnStart.value(), Offset(10.0, 10.0));
    
    // The drag is horizontal so we're going to ignore the vertical delta position
    // when calculating the new global position.
    EXPECT_EQ(updateOffset.value(), Offset(30.0, 10.0));
    EXPECT_EQ(updateDelta.value(), Offset(20.0, 0.0));

    drag->dispose();
    competingDrag->dispose();
}

TEST_F(GestureDragTest, DragWithMultiplePointersInDownBehaviorSumAllPointers) {
    testing::GestureTester tester;
    auto drag1 = std::make_shared<HorizontalDragGestureRecognizer>();
    drag1->dragStartBehavior = DragStartBehavior::down;
    drag1->multitouchDragStrategy = MultitouchDragStrategy::sumAllPointers;

    auto drag2 = std::make_shared<VerticalDragGestureRecognizer>();
    drag2->dragStartBehavior = DragStartBehavior::down;
    drag2->multitouchDragStrategy = MultitouchDragStrategy::sumAllPointers;

    std::vector<std::string> log;

    drag1->onDown = [&](const DragDownDetails&) { 
        log.push_back("drag1-down"); 
    };
    drag1->onStart = [&](const DragStartDetails&) { 
        log.push_back("drag1-start"); 
    };
    drag1->onUpdate = [&](const DragUpdateDetails&) { 
        log.push_back("drag1-update"); 
    };
    drag1->onEnd = [&](const DragEndDetails&) { 
        log.push_back("drag1-end"); 
    };
    drag1->onCancel = [&]() { 
        log.push_back("drag1-cancel"); 
    };

    drag2->onDown = [&](const DragDownDetails&) { 
        log.push_back("drag2-down"); 
    };
    drag2->onStart = [&](const DragStartDetails&) { 
        log.push_back("drag2-start"); 
    };
    drag2->onUpdate = [&](const DragUpdateDetails&) { 
        log.push_back("drag2-update"); 
    };
    drag2->onEnd = [&](const DragEndDetails&) { 
        log.push_back("drag2-end"); 
    };
    drag2->onCancel = [&]() { 
        log.push_back("drag2-cancel"); 
    };

    TestPointer pointer5(5);
    auto down5 = std::make_shared<PointerDownEvent>(
        pointer5.down(std::make_shared<Offset>(10.0, 10.0))
    );
    drag1->addPointer(down5);
    drag2->addPointer(down5);
    tester.closeArena(5);
    tester.route(down5);
    log.push_back("-a");

    auto move1 = std::make_shared<PointerMoveEvent>(
        pointer5.move(std::make_shared<Offset>(100.0, 0.0))
    );
    tester.route(move1);
    log.push_back("-b");

    auto move2 = std::make_shared<PointerMoveEvent>(
        pointer5.move(std::make_shared<Offset>(50.0, 50.0))
    );
    tester.route(move2);
    log.push_back("-c");

    TestPointer pointer6(6);
    auto down6 = std::make_shared<PointerDownEvent>(
        pointer6.down(std::make_shared<Offset>(20.0, 20.0))
    );
    drag1->addPointer(down6);
    drag2->addPointer(down6);
    tester.closeArena(6);
    tester.route(down6);
    log.push_back("-d");

     // Check all active pointers can trigger 'drag1-update'.
    auto move3 = std::make_shared<PointerMoveEvent>(
        pointer5.move(std::make_shared<Offset>(0.0, 100.0))
    );
    tester.route(move3);
    log.push_back("-e");

    auto move4 = std::make_shared<PointerMoveEvent>(
        pointer5.move(std::make_shared<Offset>(70.0, 70.0))
    );
    tester.route(move4);
    log.push_back("-f");

    auto move5 = std::make_shared<PointerMoveEvent>(
        pointer6.move(std::make_shared<Offset>(0.0, 100.0))
    );
    tester.route(move5);
    log.push_back("-g");

    auto move6 = std::make_shared<PointerMoveEvent>(
        pointer6.move(std::make_shared<Offset>(70.0, 70.0))
    );
    tester.route(move6);
    log.push_back("-h");

    auto up1 = std::make_shared<PointerUpEvent>(
        pointer5.up()
    );
    tester.route(up1);
    auto up2 = std::make_shared<PointerUpEvent>(
        pointer6.up()
    );
    tester.route(up2);

    std::vector<std::string> expectedLog = {
        "drag1-down",
        "drag2-down",
        "-a",
        "drag2-cancel",
        "drag1-start",
        "drag1-update",
        "-b",
        "drag1-update",
        "-c",
        "drag2-down",
        "drag2-cancel",
        "-d",
        "drag1-update",
        "-e",
        "drag1-update",
        "-f",
        "drag1-update",
        "-g",
        "drag1-update",
        "-h",
        "drag1-end"
    };
    EXPECT_EQ(log, expectedLog);
    drag1->dispose();
    drag2->dispose();
}

TEST_F(GestureDragTest, DragWithMultiplePointersInDownBehaviorDefault) {
    testing::GestureTester tester;
    auto drag1 = std::make_shared<HorizontalDragGestureRecognizer>();
    drag1->dragStartBehavior = DragStartBehavior::down;

    auto drag2 = std::make_shared<VerticalDragGestureRecognizer>();
    drag2->dragStartBehavior = DragStartBehavior::down;

    std::vector<std::string> log;

    drag1->onDown = [&](const DragDownDetails&) {
        log.push_back("drag1-down");
    };
    drag1->onStart = [&](const DragStartDetails&) {
        log.push_back("drag1-start");
    };
    drag1->onUpdate = [&](const DragUpdateDetails&) {
        log.push_back("drag1-update");
    };
    drag1->onEnd = [&](const DragEndDetails&) {
        log.push_back("drag1-end");
    };
    drag1->onCancel = [&]() {
        log.push_back("drag1-cancel");
    };

    drag2->onDown = [&](const DragDownDetails&) {
        log.push_back("drag2-down");
    };
    drag2->onStart = [&](const DragStartDetails&) {
        log.push_back("drag2-start");
    };
    drag2->onUpdate = [&](const DragUpdateDetails&) {
        log.push_back("drag2-update");
    };
    drag2->onEnd = [&](const DragEndDetails&) {
        log.push_back("drag2-end");
    };
    drag2->onCancel = [&]() {
        log.push_back("drag2-cancel");
    };

    TestPointer pointer5(5);
    auto down5 = std::make_shared<PointerDownEvent>(
        pointer5.down(std::make_shared<Offset>(10.0, 10.0))
    );
    drag1->addPointer(down5);
    drag2->addPointer(down5);
    tester.closeArena(5);
    tester.route(down5);
    log.push_back("-a");

    auto move1 = std::make_shared<PointerMoveEvent>(
        pointer5.move(std::make_shared<Offset>(100.0, 0.0))
    );
    tester.route(move1);
    log.push_back("-b");

    auto move2 = std::make_shared<PointerMoveEvent>(
        pointer5.move(std::make_shared<Offset>(50.0, 50.0))
    );
    tester.route(move2);
    log.push_back("-c");

    TestPointer pointer6(6);
    auto down6 = std::make_shared<PointerDownEvent>(
        pointer6.down(std::make_shared<Offset>(20.0, 20.0))
    );
    drag1->addPointer(down6);
    drag2->addPointer(down6);
    tester.closeArena(6);
    tester.route(down6);
    log.push_back("-d");

    // Current active pointer is pointer6.
    // Should not trigger the drag1-update.
    auto move3 = std::make_shared<PointerMoveEvent>(
        pointer5.move(std::make_shared<Offset>(0.0, 100.0))
    );
    tester.route(move3);
    log.push_back("-e");

    auto move4 = std::make_shared<PointerMoveEvent>(
        pointer5.move(std::make_shared<Offset>(70.0, 70.0))
    );
    tester.route(move4);
    log.push_back("-f");

    // The active pointer can trigger the drag1-update.
    auto move5 = std::make_shared<PointerMoveEvent>(
        pointer6.move(std::make_shared<Offset>(0.0, 100.0))
    );
    tester.route(move5);
    log.push_back("-g");

    auto move6 = std::make_shared<PointerMoveEvent>(
        pointer6.move(std::make_shared<Offset>(70.0, 70.0))
    );
    tester.route(move6);
    log.push_back("-h");

    // Release the active pointer.
    auto up1 = std::make_shared<PointerUpEvent>(
        pointer6.up()
    );
    tester.route(up1);
    log.push_back("-i");

    // Current active pointer should be pointer5.
    // The active pointer can trigger the drag1-update.
    auto move7 = std::make_shared<PointerMoveEvent>(
        pointer5.move(std::make_shared<Offset>(0.0, 100.0))
    );
    tester.route(move7);
    log.push_back("-j");

    auto move8 = std::make_shared<PointerMoveEvent>(
        pointer5.move(std::make_shared<Offset>(70.0, 70.0))
    );
    tester.route(move8);
    log.push_back("-k");

    auto up2 = std::make_shared<PointerUpEvent>(
        pointer5.up()
    );
    tester.route(up2);

    std::vector<std::string> expectedLog = {
        "drag1-down",
        "drag2-down",
        "-a",
        "drag2-cancel",
        "drag1-start",
        "drag1-update",
        "-b",
        "drag1-update",
        "-c",
        "drag2-down",
        "drag2-cancel",
        "-d",
        "-e",
        "-f",
        "drag1-update",
        "-g",
        "drag1-update",
        "-h",
        "-i",
        "drag1-update",
        "-j",
        "drag1-update",
        "-k",
        "drag1-end"
    };
    EXPECT_EQ(log, expectedLog);
    drag1->dispose();
    drag2->dispose();
}

TEST_F(GestureDragTest, DragWithMultiplePointersInDownBehaviorLatestPointer) {
    testing::GestureTester tester;
    auto drag1 = std::make_shared<HorizontalDragGestureRecognizer>();
    drag1->multitouchDragStrategy = MultitouchDragStrategy::latestPointer;
    drag1->dragStartBehavior = DragStartBehavior::down;

    auto drag2 = std::make_shared<VerticalDragGestureRecognizer>();
    drag2->multitouchDragStrategy = MultitouchDragStrategy::latestPointer;
    drag2->dragStartBehavior = DragStartBehavior::down;

    std::vector<std::string> log;

    drag1->onDown = [&](const DragDownDetails&) {
        log.push_back("drag1-down");
    };
    drag1->onStart = [&](const DragStartDetails&) {
        log.push_back("drag1-start");
    };
    drag1->onUpdate = [&](const DragUpdateDetails&) {
        log.push_back("drag1-update");
    };
    drag1->onEnd = [&](const DragEndDetails&) {
        log.push_back("drag1-end");
    };
    drag1->onCancel = [&]() {
        log.push_back("drag1-cancel");
    };

    drag2->onDown = [&](const DragDownDetails&) {
        log.push_back("drag2-down");
    };
    drag2->onStart = [&](const DragStartDetails&) {
        log.push_back("drag2-start");
    };
    drag2->onUpdate = [&](const DragUpdateDetails&) {
        log.push_back("drag2-update");
    };
    drag2->onEnd = [&](const DragEndDetails&) {
        log.push_back("drag2-end");
    };
    drag2->onCancel = [&]() {
        log.push_back("drag2-cancel");
    };

    TestPointer pointer5(5);
    auto down5 = std::make_shared<PointerDownEvent>(
        pointer5.down(std::make_shared<Offset>(10.0, 10.0))
    );
    drag1->addPointer(down5);
    drag2->addPointer(down5);
    tester.closeArena(5);
    tester.route(down5);
    log.push_back("-a");

    auto move1 = std::make_shared<PointerMoveEvent>(
        pointer5.move(std::make_shared<Offset>(100.0, 0.0))
    );
    tester.route(move1);
    log.push_back("-b");

    auto move2 = std::make_shared<PointerMoveEvent>(
        pointer5.move(std::make_shared<Offset>(50.0, 50.0))
    );
    tester.route(move2);
    log.push_back("-c");

    TestPointer pointer6(6);
    auto down6 = std::make_shared<PointerDownEvent>(
        pointer6.down(std::make_shared<Offset>(20.0, 20.0))
    );
    drag1->addPointer(down6);
    drag2->addPointer(down6);
    tester.closeArena(6);
    tester.route(down6);
    log.push_back("-d");

    // Current active pointer is pointer6.
    // Should not trigger the drag1-update.
    auto move3 = std::make_shared<PointerMoveEvent>(
        pointer5.move(std::make_shared<Offset>(0.0, 100.0))
    );
    tester.route(move3);
    log.push_back("-e");

    auto move4 = std::make_shared<PointerMoveEvent>(
        pointer5.move(std::make_shared<Offset>(70.0, 70.0))
    );
    tester.route(move4);
    log.push_back("-f");

    // The active pointer can trigger the drag1-update.
    auto move5 = std::make_shared<PointerMoveEvent>(
        pointer6.move(std::make_shared<Offset>(0.0, 100.0))
    );
    tester.route(move5);
    log.push_back("-g");

    auto move6 = std::make_shared<PointerMoveEvent>(
        pointer6.move(std::make_shared<Offset>(70.0, 70.0))
    );
    tester.route(move6);
    log.push_back("-h");

    TestPointer pointer7(7);
    auto down7 = std::make_shared<PointerDownEvent>(
        pointer7.down(std::make_shared<Offset>(20.0, 20.0))
    );
    drag1->addPointer(down7);
    drag2->addPointer(down7);
    tester.closeArena(7);
    tester.route(down7);
    log.push_back("-i");

    // Current active pointer is pointer7.
    // Release the active pointer.
    auto up1 = std::make_shared<PointerUpEvent>(
        pointer7.up()
    );
    tester.route(up1);
    log.push_back("-j");

    // Current active pointer should be pointer5 (the first accepted pointer).
    // The active pointer can trigger the drag1-update.
    auto move7 = std::make_shared<PointerMoveEvent>(
        pointer5.move(std::make_shared<Offset>(0.0, 100.0))
    );
    tester.route(move7);
    log.push_back("-k");

    auto move8 = std::make_shared<PointerMoveEvent>(
        pointer5.move(std::make_shared<Offset>(70.0, 70.0))
    );
    tester.route(move8);
    log.push_back("-l");

    auto up2 = std::make_shared<PointerUpEvent>(
        pointer5.up()
    );
    tester.route(up2);

    auto up3 = std::make_shared<PointerUpEvent>(
        pointer6.up()
    );
    tester.route(up3);

    std::vector<std::string> expectedLog = {
        "drag1-down",
        "drag2-down",
        "-a",
        "drag2-cancel",
        "drag1-start",
        "drag1-update",
        "-b",
        "drag1-update",
        "-c",
        "drag2-down",
        "drag2-cancel",
        "-d",
        "-e",
        "-f",
        "drag1-update",
        "-g",
        "drag1-update",
        "-h",
        "drag2-down",
        "drag2-cancel",
        "-i",
        "-j",
        "drag1-update",
        "-k",
        "drag1-update",
        "-l",
        "drag1-end"
    };
    EXPECT_EQ(log, expectedLog);
    drag1->dispose();
    drag2->dispose();
}

// FIXME: need binding base bugfix
/*
TEST_F(GestureDragTest, HorizontalDragWithMultiplePointersAverageBoundaryPointers) {
    testing::GestureTester tester;
    auto drag = std::make_shared<HorizontalDragGestureRecognizer>();
    drag->multitouchDragStrategy = MultitouchDragStrategy::averageBoundaryPointers;

    std::vector<std::string> log;

    drag->onUpdate = [&](const DragUpdateDetails& details) {
        log.push_back("drag-update (" + details.getDelta().toString() + ")");
    };

    // Pointer 5 down and move
    TestPointer pointer5(5);
    auto down5 = std::make_shared<PointerDownEvent>(
        pointer5.down(std::make_shared<Offset>(0, 0))
    );
    drag->addPointer(down5);
    tester.closeArena(5);
    tester.route(down5);

    log.push_back("-a");
    auto move5 = std::make_shared<PointerMoveEvent>(
        pointer5.move(std::make_shared<Offset>(100, 0))
    );
    tester.route(move5);

    // Pointer 6 down and move
    TestPointer pointer6(6);
    auto down6 = std::make_shared<PointerDownEvent>(
        pointer6.down(std::make_shared<Offset>(0, 0))
    );
    drag->addPointer(down6);
    tester.closeArena(6);
    tester.route(down6);

    log.push_back("-b");
    auto move6 = std::make_shared<PointerMoveEvent>(
        pointer6.move(std::make_shared<Offset>(110, 0))
    );
    tester.route(move6);

    // Pointer 7 down and move
    TestPointer pointer7(7);
    auto down7 = std::make_shared<PointerDownEvent>(
        pointer7.down(std::make_shared<Offset>(0, 0))
    );
    drag->addPointer(down7);
    tester.closeArena(7);
    tester.route(down7);

    log.push_back("-c");
    auto move7 = std::make_shared<PointerMoveEvent>(
        pointer7.move(std::make_shared<Offset>(-100, 0))
    );
    tester.route(move7);

    // Pointer 8 down and move
    TestPointer pointer8(8);
    auto down8 = std::make_shared<PointerDownEvent>(
        pointer8.down(std::make_shared<Offset>(0, 0))
    );
    drag->addPointer(down8);
    tester.closeArena(8);
    tester.route(down8);

    log.push_back("-d");
    auto move8 = std::make_shared<PointerMoveEvent>(
        pointer8.move(std::make_shared<Offset>(-110, 0))
    );
    tester.route(move8);

    log.push_back("-e");
    auto move9 = std::make_shared<PointerMoveEvent>(
        pointer5.move(std::make_shared<Offset>(120, 0))
    );
    tester.route(move9);

    log.push_back("-f");
    auto move10 = std::make_shared<PointerMoveEvent>(
        pointer7.move(std::make_shared<Offset>(-120, 0))
    );
    tester.route(move10);

    // Trigger frame
    SchedulerBinding& scheduler = SchedulerBinding::getInstance();
    scheduler.handleBeginFrame(Duration(100 * 1000));
    scheduler.handleDrawFrame();

    log.push_back("-g");
    auto move11 = std::make_shared<PointerMoveEvent>(
        pointer6.move(std::make_shared<Offset>(120, 0))
    );
    tester.route(move11);

    log.push_back("-h");
    auto move12 = std::make_shared<PointerMoveEvent>(
        pointer8.move(std::make_shared<Offset>(-120, 0))
    );
    tester.route(move12);

    log.push_back("-i");
    auto move13 = std::make_shared<PointerMoveEvent>(
        pointer5.move(std::make_shared<Offset>(130, 0))
    );
    tester.route(move13);

    log.push_back("-j");
    auto move14 = std::make_shared<PointerMoveEvent>(
        pointer7.move(std::make_shared<Offset>(-130, 0))
    );
    tester.route(move14);

    // Release all pointers
    auto up5 = std::make_shared<PointerUpEvent>(
        pointer5.up()
    );
    auto up6 = std::make_shared<PointerUpEvent>(
        pointer6.up()
    );
    auto up7 = std::make_shared<PointerUpEvent>(
        pointer7.up()
    );
    auto up8 = std::make_shared<PointerUpEvent>(
        pointer8.up()
    );
    tester.route(up5);
    tester.route(up6);
    tester.route(up7);
    tester.route(up8);

    // Final frame
    scheduler.handleBeginFrame(Duration(0));
    scheduler.handleDrawFrame();

    std::vector<std::string> expectedLog = {
        "-a",
        "drag-update (Offset(100.000000, 0.000000))",
        "-b",
        "drag-update (Offset(10.000000, 0.000000))",
        "-c",
        "drag-update (Offset(-100.000000, 0.000000))",
        "-d",
        "drag-update (Offset(-10.000000, 0.000000))",
        "-e",
        "drag-update (Offset(10.000000, 0.000000))",
        "-f",
        "drag-update (Offset(-10.000000, 0.000000))",
        "-g",
        "drag-update (Offset(10.000000, 0.000000))",
        "-h",
        "drag-update (Offset(-10.000000, 0.000000))",
        "-i",
        "drag-update (Offset(0.000000, 0.000000))",
        "-j",
        "drag-update (Offset(0.000000, 0.000000))"
    };
    EXPECT_EQ(log, expectedLog);
}

TEST_F(GestureDragTest, VerticalDragWithMultiplePointersAverageBoundaryPointers) {
    testing::GestureTester tester;
    auto drag = std::make_shared<VerticalDragGestureRecognizer>();
    drag->multitouchDragStrategy = MultitouchDragStrategy::averageBoundaryPointers;

    std::vector<std::string> log;

    drag->onUpdate = [&](const DragUpdateDetails& details) {
        log.push_back("drag-update (" + details.getDelta().toString() + ")");
    };

    TestPointer pointer5(5);
    auto down5 = std::make_shared<PointerDownEvent>(pointer5.down(std::make_shared<Offset>(0.0, 0.0)));
    drag->addPointer(down5);
    tester.closeArena(5);
    tester.route(down5);

    log.push_back("-a");
    auto move5 = std::make_shared<PointerMoveEvent>(pointer5.move(std::make_shared<Offset>(0.0, 100.0)));
    tester.route(move5);

    TestPointer pointer6(6);
    auto down6 = std::make_shared<PointerDownEvent>(pointer6.down(std::make_shared<Offset>(0.0, 0.0)));
    drag->addPointer(down6);
    tester.closeArena(6);
    tester.route(down6);

    log.push_back("-b");
    auto move6 = std::make_shared<PointerMoveEvent>(pointer6.move(std::make_shared<Offset>(0.0, 110.0)));
    tester.route(move6);

    TestPointer pointer7(7);
    auto down7 = std::make_shared<PointerDownEvent>(pointer7.down(std::make_shared<Offset>(0.0, 0.0)));
    drag->addPointer(down7);
    tester.closeArena(7);
    tester.route(down7);

    log.push_back("-c");
    auto move7 = std::make_shared<PointerMoveEvent>(pointer7.move(std::make_shared<Offset>(0.0, -100.0)));
    tester.route(move7);

    TestPointer pointer8(8);
    auto down8 = std::make_shared<PointerDownEvent>(pointer8.down(std::make_shared<Offset>(0.0, 0.0)));
    drag->addPointer(down8);
    tester.closeArena(8);
    tester.route(down8);

    log.push_back("-d");
    auto move8 = std::make_shared<PointerMoveEvent>(pointer8.move(std::make_shared<Offset>(0.0, -110.0)));
    tester.route(move8);

    log.push_back("-e");
    auto move9 = std::make_shared<PointerMoveEvent>(pointer5.move(std::make_shared<Offset>(0.0, 120.0)));
    tester.route(move9);

    log.push_back("-f");
    auto move10 = std::make_shared<PointerMoveEvent>(pointer7.move(std::make_shared<Offset>(0.0, -120.0)));
    tester.route(move10);

    SchedulerBinding& scheduler = SchedulerBinding::getInstance();
    scheduler.handleBeginFrame(Duration(100));
    scheduler.handleDrawFrame();

    log.push_back("-g");
    auto move11 = std::make_shared<PointerMoveEvent>(pointer6.move(std::make_shared<Offset>(0.0, 120.0)));
    tester.route(move11);

    log.push_back("-h");
    auto move12 = std::make_shared<PointerMoveEvent>(pointer8.move(std::make_shared<Offset>(0.0, -120.0)));
    tester.route(move12);

    log.push_back("-i");
    auto move13 = std::make_shared<PointerMoveEvent>(pointer5.move(std::make_shared<Offset>(0.0, 130.0)));
    tester.route(move13);

    log.push_back("-j");
    auto move14 = std::make_shared<PointerMoveEvent>(pointer7.move(std::make_shared<Offset>(0.0, -130.0)));
    tester.route(move14);

    auto up5 = std::make_shared<PointerUpEvent>(pointer5.up());
    auto up6 = std::make_shared<PointerUpEvent>(pointer6.up());
    auto up7 = std::make_shared<PointerUpEvent>(pointer7.up());
    auto up8 = std::make_shared<PointerUpEvent>(pointer8.up());
    tester.route(up5);
    tester.route(up6);
    tester.route(up7);
    tester.route(up8);

    scheduler.handleBeginFrame(Duration(0));
    scheduler.handleDrawFrame();

    std::vector<std::string> expectedLog = {
        "-a",
        "drag-update (Offset(0.0, 100.0))",
        "-b",
        "drag-update (Offset(0.0, 10.0))",
        "-c",
        "drag-update (Offset(0.0, -100.0))",
        "-d",
        "drag-update (Offset(0.0, -10.0))",
        "-e",
        "drag-update (Offset(0.0, 10.0))",
        "-f",
        "drag-update (Offset(0.0, -10.0))",
        "-g",
        "drag-update (Offset(0.0, 10.0))",
        "-h",
        "drag-update (Offset(0.0, -10.0))",
        "-i",
        "drag-update (Offset(0.0, 0.0))",
        "-j",
        "drag-update (Offset(0.0, 0.0))"
    };
    EXPECT_EQ(log, expectedLog);
}

TEST_F(GesturePanTest, PanDragWithMultiplePointersAverageBoundaryPointers) {
    testing::GestureTester tester;
    auto drag = std::make_shared<PanGestureRecognizer>();
    drag->multitouchDragStrategy = MultitouchDragStrategy::averageBoundaryPointers;

    std::vector<std::string> log;

    drag->onUpdate = [&](const DragUpdateDetails& details) {
        log.push_back(fmt::format("drag-update ({})", details.delta.toString()));
    };

    TestPointer pointer5(5);
    auto down5 = std::make_shared<PointerDownEvent>(
        pointer5.down(std::make_shared<Offset>(0, 0))
    );
    drag->addPointer(down5);
    tester.closeArena(5);
    tester.route(down5);

    log.push_back("-a");
    
    // #5 pointer move (100.0, 100.0)
    auto move5 = std::make_shared<PointerMoveEvent>(
        pointer5.move(std::make_shared<Offset>(100, 100))
    );
    tester.route(move5);

    TestPointer pointer6(6);
    auto down6 = std::make_shared<PointerDownEvent>(
        pointer6.down(std::make_shared<Offset>(0, 0))
    );
    drag->addPointer(down6);
    tester.closeArena(6);
    tester.route(down6);

    log.push_back("-b");
    
    // #6 pointer move (110.0, 110.0)
    auto move6 = std::make_shared<PointerMoveEvent>(
        pointer6.move(std::make_shared<Offset>(110, 110))
    );
    tester.route(move6);

    TestPointer pointer7(7);
    auto down7 = std::make_shared<PointerDownEvent>(
        pointer7.down(std::make_shared<Offset>(0, 0))
    );
    drag->addPointer(down7);
    tester.closeArena(7);
    tester.route(down7);

    log.push_back("-c");
    
    // #7 pointer move (-100.0, -100.0)
    auto move7 = std::make_shared<PointerMoveEvent>(
        pointer7.move(std::make_shared<Offset>(-100, -100))
    );
    tester.route(move7);

    TestPointer pointer8(8);
    auto down8 = std::make_shared<PointerDownEvent>(
        pointer8.down(std::make_shared<Offset>(0, 0))
    );
    drag->addPointer(down8);
    tester.closeArena(8);
    tester.route(down8);

    log.push_back("-d");
    
    // #8 pointer move (-110.0, -110.0)
    auto move8 = std::make_shared<PointerMoveEvent>(
        pointer8.move(std::make_shared<Offset>(-110, -110))
    );
    tester.route(move8);

    log.push_back("-e");
    
    // #5 pointer move (120.0, 120.0)
    auto move9 = std::make_shared<PointerMoveEvent>(
        pointer5.move(std::make_shared<Offset>(120, 120))
    );
    tester.route(move9);

    log.push_back("-f");
    
    // #7 pointer move (-120.0, -120.0)
    auto move10 = std::make_shared<PointerMoveEvent>(
        pointer7.move(std::make_shared<Offset>(-120, -120))
    );
    tester.route(move10);

    // Trigger frame
    SchedulerBinding::instance()->handleBeginFrame(Duration(100));
    SchedulerBinding::instance()->handleDrawFrame();

    log.push_back("-g");
    
    // #6 pointer move (120.0, 120.0)
    auto move11 = std::make_shared<PointerMoveEvent>(
        pointer6.move(std::make_shared<Offset>(120, 120))
    );
    tester.route(move11);

    log.push_back("-h");
    
    // #8 pointer move (-120.0, -120.0)
    auto move12 = std::make_shared<PointerMoveEvent>(
        pointer8.move(std::make_shared<Offset>(-120, -120))
    );
    tester.route(move12);

    log.push_back("-i");
    
    // #5 pointer move (130.0, 130.0)
    auto move13 = std::make_shared<PointerMoveEvent>(
        pointer5.move(std::make_shared<Offset>(130, 130))
    );
    tester.route(move13);

    log.push_back("-j");
    
    // #7 pointer move (-130.0, -130.0)
    auto move14 = std::make_shared<PointerMoveEvent>(
        pointer7.move(std::make_shared<Offset>(-130, -130))
    );
    tester.route(move14);

    // Release all pointers
    tester.route(pointer5.up());
    tester.route(pointer6.up());
    tester.route(pointer7.up());
    tester.route(pointer8.up());

    // Tear down frames
    SchedulerBinding::instance()->handleBeginFrame(Duration(0));
    SchedulerBinding::instance()->handleDrawFrame();

    std::vector<std::string> expectedLog = {
        "-a",
        "drag-update (Offset(100.0, 100.0))",
        "-b",
        "drag-update (Offset(5.0, 5.0))",
        "-c",
        "drag-update (Offset(-68.3, -68.3))",
        "-d",
        "drag-update (Offset(-36.7, -36.7))",
        "-e",
        "drag-update (Offset(5.0, 5.0))",
        "-f",
        "drag-update (Offset(-5.0, -5.0))",
        "-g",
        "drag-update (Offset(2.5, 2.5))",
        "-h",
        "drag-update (Offset(-2.5, -2.5))",
        "-i",
        "drag-update (Offset(2.5, 2.5))",
        "-j",
        "drag-update (Offset(-2.5, -2.5))"
    };
    EXPECT_EQ(log, expectedLog);
}

*/

TEST_F(GestureDragTest, ClampMaxVelocity) {
    testing::GestureTester tester;
    auto drag = std::make_shared<HorizontalDragGestureRecognizer>();
    drag->dragStartBehavior = DragStartBehavior::down;

    Velocity velocity(Offset::zero);
    std::optional<double> primaryVelocity = std::nullopt;
    drag->onEnd = [&velocity, &primaryVelocity](const DragEndDetails& details) {
        velocity = details.getVelocity();
        primaryVelocity = details.getPrimaryVelocity();
    };

    TestPointer pointer(5);
    auto down = std::make_shared<PointerDownEvent>(
        pointer.down(std::make_shared<Offset>(10.0, 25.0), Duration(10 * 1000))
    );
    drag->addPointer(down);
    tester.closeArena(5);
    tester.route(down);

    auto move1 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(20.0, 25.0), Duration(10 * 1000))
    );
    tester.route(move1);
    auto move2 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(30.0, 25.0), Duration(11 * 1000))
    );
    tester.route(move2);
    auto move3 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(40.0, 25.0), Duration(12 * 1000))
    );
    tester.route(move3);
    auto move4 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(50.0, 25.0), Duration(13 * 1000))
    );
    tester.route(move4);
    auto move5 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(60.0, 25.0), Duration(14 * 1000))
    );
    tester.route(move5);
    auto move6 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(70.0, 25.0), Duration(15 * 1000))
    );
    tester.route(move6);
    auto move7 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(80.0, 25.0), Duration(16 * 1000))
    );
    tester.route(move7);
    auto move8 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(90.0, 25.0), Duration(17 * 1000))
    );
    tester.route(move8);
    auto move9 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(100.0, 25.0), Duration(18 * 1000))
    );
    tester.route(move9);
    auto move10 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(110.0, 25.0), Duration(19 * 1000))
    );
    tester.route(move10);
    auto move11 = std::make_shared<PointerMoveEvent>(
        pointer.move(std::make_shared<Offset>(120.0, 25.0), Duration(20 * 1000))
    );
    tester.route(move11);

    auto up = std::make_shared<PointerUpEvent>(
        pointer.up(Duration(20 * 1000))
    );
    tester.route(up);

    EXPECT_TRUE(velocity.pixelsPerSecond.dx() >= 0.99 * kMaxFlingVelocity);
    EXPECT_TRUE(velocity.pixelsPerSecond.dx() <= kMaxFlingVelocity);
    EXPECT_NEAR(velocity.pixelsPerSecond.dy(), 0.0, 0.001);
    EXPECT_EQ(primaryVelocity, velocity.pixelsPerSecond.dx());

    drag->dispose();
}


}  // namespace keels