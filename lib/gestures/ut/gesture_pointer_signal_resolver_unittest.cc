// Copyright 2014 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <gtest/gtest.h>
#include <vector>
#include <functional>
#include "matrix4.h"
#include "pointer_signal_resolver.h"
#include "pointer_event.h"

using namespace keels;

// TODO: NEED TO BE REALIZED
class PointerScrollEvent : public virtual PointerSignalEvent {
public:
    PointerScrollEvent(++number) {
        return PointerSignalEvent(number++);
    }
    virtual ~PointerScrollEvent() {}
    // 其他成员和方法
private:
    static int number = 0;
};

// TestPointerSignalListener类
class TestPointerSignalListener {
public:
    TestPointerSignalListener(PointerSignalEvent event)
        : event(event), callbackRan(false) {}

    bool getCallbackRan() const { return callbackRan; }

    void callback(PointerSignalEvent event) {
        EXPECT_EQ(event, this->event);
        EXPECT_FALSE(callbackRan);
        callbackRan = true;
    }

private:
    PointerSignalEvent event;
    bool callbackRan{false};
};

// PointerSignalTester类
class PointerSignalTester : public ::testing::Test {
public:
    PointerSignalTester()
        : event(PointerScrollEvent()) {}

    PointerSignalResolver resolver;
    PointerSignalEvent event;

    TestPointerSignalListener* addListener() {
        TestPointerSignalListener* listener = new TestPointerSignalListener(event);
        resolver.registerSignal(event, [listener](PointerSignalEvent event) { listener->callback(event); });
        return listener;
    }

    /// Simulates a new event dispatch cycle by resolving the current event and
    /// setting a new event to use for future calls.
    void resolve() {
        resolver.resolve(event);
        event = PointerScrollEvent();
    }
};

// 测试用例
TEST_F(PointerSignalTester, ResolvingWithNoEntriesShouldBeANoOp) {
    PointerSignalTester tester;
    tester.resolver.resolve(tester.event);
}

TEST_F(PointerSignalTester, FirstEntryShouldAlwaysWin) {
    PointerSignalTester tester;
    TestPointerSignalListener* first = tester.addListener();
    TestPointerSignalListener* second = tester.addListener();
    tester.resolve();
    EXPECT_TRUE(first->getCallbackRan());
    EXPECT_FALSE(second->getCallbackRan());
}

TEST_F(PointerSignalTester, ReUseAfterResolveShouldWork) {
    PointerSignalTester tester;
    TestPointerSignalListener* first = tester.addListener();
    TestPointerSignalListener* second = tester.addListener();
    tester.resolve();
    EXPECT_TRUE(first->getCallbackRan());
    EXPECT_FALSE(second->getCallbackRan());

    TestPointerSignalListener* newEventListener = tester.addListener();
    tester.resolve();
    EXPECT_TRUE(newEventListener->getCallbackRan());
    // Nothing should have changed for the previous event's listeners.
    EXPECT_TRUE(first->getCallbackRan());
    EXPECT_FALSE(second->getCallbackRan());
}

// TEST_F(PointerSignalTester, WorksWithTransformedEvents) {
//     PointerSignalResolver resolver;
//     const PointerScrollEvent originalEvent;
//     const PointerSignalEvent transformedEvent = PointerSignalEvent(originalEvent, Matrix4::translationValues(10.0, 20.0, 0.0));
//     const PointerSignalEvent anotherTransformedEvent = PointerSignalEvent(originalEvent, Matrix4::translationValues(30.0, 50.0, 0.0));

//     EXPECT_NE(&originalEvent, &transformedEvent);
//     EXPECT_EQ(transformedEvent.getOriginal(), &originalEvent);

//     EXPECT_NE(&originalEvent, &anotherTransformedEvent);
//     EXPECT_EQ(anotherTransformedEvent.getOriginal(), &originalEvent);

//     std::vector<PointerSignalEvent> events;
//     resolver.registerSignal(transformedEvent, [&events](PointerSignalEvent event) { events.push_back(event); });

//     // Registering a second transformed event should not throw an assertion.
//     EXPECT_NO_THROW(
//         resolver.registerSignal(anotherTransformedEvent, [&events](PointerSignalEvent event) {
//             // This shouldn't be called because only the first registered callback is
//             // invoked.
//             events.push_back(event);
//         })
//     );

//     resolver.resolve(originalEvent);

//     EXPECT_EQ(events.size(), 1);
//     EXPECT_EQ(events[0], transformedEvent);
// }
