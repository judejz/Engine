// Copyright 2014 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <gtest/gtest.h>
#include <vector>
#include <memory>
#include <functional>
#include "pointer_signal_resolver.h"

using namespace keels;

class TestPointerSignalListener {
public:
    TestPointerSignalListener(const std::shared_ptr<PointerSignalEvent> event) 
        : event(event), callbackRan(false) {}

    
    void callback(const std::shared_ptr<PointerSignalEvent> event) {
        EXPECT_EQ(event.get(), this->event.get());
        EXPECT_FALSE(callbackRan);
        std::cout << "event.pointer:" << event->getPointer() << std::endl;
        callbackRan = true;
    }

    const std::shared_ptr<PointerSignalEvent> getEvent() const { return event; }
    bool getCallbackRan() const { return callbackRan; }

private:
    std::shared_ptr<PointerSignalEvent> event;
    bool callbackRan;
};

// tester
class PointerSignalTester {
public:
    PointerSignalTester() : event(std::make_shared<PointerScrollEvent>()) {}
    TestPointerSignalListener addListener() {
        TestPointerSignalListener listener(event);
        PointerSignalResolvedCallback func = [&](const std::shared_ptr<PointerSignalEvent>) {
            listener.callback(event);
            std::cout << "callback called"<< std::endl;
        };
        resolver.registerCallback(event, std::make_shared<PointerSignalResolvedCallback>(func));
        return listener;
    }

    void resolve() {
        resolver.resolve(event);
        event = std::make_shared<PointerScrollEvent>();
    }
    PointerSignalResolver resolver;
    std::shared_ptr<PointerScrollEvent> event;
};

class PointerSignalResolverTest : public ::testing::Test {
protected:
    void SetUp() override {
        tester = PointerSignalTester();
    }
    PointerSignalTester tester;
};

// test cases
TEST_F(PointerSignalResolverTest, ResolvingWithNoEntriesShouldBeANoOp) {
    tester.resolver.resolve(tester.event);
}

TEST_F(PointerSignalResolverTest, FirstEntryShouldAlwaysWin) {
    TestPointerSignalListener first = tester.addListener();
    TestPointerSignalListener second = tester.addListener();
    tester.resolve();
    EXPECT_TRUE(first.getCallbackRan());
    EXPECT_FALSE(second.getCallbackRan());
}

TEST_F(PointerSignalResolverTest, ReUseAfterResolveShouldWork) {
    TestPointerSignalListener first = tester.addListener();
    TestPointerSignalListener second = tester.addListener();
    tester.resolve();
    EXPECT_TRUE(first.getCallbackRan());
    EXPECT_FALSE(second.getCallbackRan());

    TestPointerSignalListener newEventListener = tester.addListener();
    tester.resolve();
    EXPECT_TRUE(newEventListener.getCallbackRan());
    // Nothing should have changed for the previous event's listeners.
    EXPECT_TRUE(first.getCallbackRan());
    EXPECT_FALSE(second.getCallbackRan());
}

// TODO: events compare is not implemented yet.
// TEST_F(PointerSignalResolverTest, WorksWithTransformedEvents) {
//     auto transform1 = std::make_shared<Matrix4>(Matrix4::translationValues(10.0f, 20.0f, 0.0f));
//     auto transform2 = std::make_shared<Matrix4>(Matrix4::translationValues(30.0f, 50.0f, 0.0f));
//     std::shared_ptr<PointerScrollEvent> originalEvent = std::make_shared<PointerScrollEvent>();
//     auto transformedEvent = originalEvent->transformed(transform1);
//     auto anotherTransformedEvent = originalEvent->transformed(transform2);
//     auto oriOriginalEvent = transformedEvent->getOriginal();
//     auto anotherOriginalEvent = anotherTransformedEvent->getOriginal();
//     std::cout << "originalEvent.pointer:" << originalEvent.get() << std::endl;
//     std::cout << "transformedEvent.pointer:" << transformedEvent.get() << std::endl;
//     std::cout << "anotherTransformedEvent.pointer:" << anotherTransformedEvent.get() << std::endl;
//     std::cout << "oriOriginalEvent.pointer:" << oriOriginalEvent.get() << std::endl;
//     std::cout << (oriOriginalEvent.get() == nullptr) << std::endl;

//     EXPECT_FALSE(originalEvent.get() == transformedEvent.get());
//     EXPECT_TRUE(oriOriginalEvent.get() == transformedEvent.get());

//     EXPECT_FALSE(originalEvent.get() == anotherTransformedEvent.get());
//     EXPECT_TRUE(anotherOriginalEvent.get() == anotherTransformedEvent.get());

    // std::vector<std::shared_ptr<PointerSignalEvent>> events;
    // resolver.registerCallback(transformedEvent, [&events](const std::shared_ptr<PointerSignalEvent> event) {
    //     events.push_back(event);
    // });

    // // Registering a second transformed event should not throw an assertion.
    // EXPECT_NO_THROW(resolver.registerCallback(anotherTransformedEvent, [&events](const std::shared_ptr<PointerSignalEvent> event) {
    //     // This shouldn't be called because only the first registered callback is
    //     // invoked.
    //     events.push_back(event);
    // }));

    // resolver.resolve(originalEvent);

    // EXPECT_EQ(1, events.size());
    // EXPECT_EQ(transformedEvent.get(), events[0].get());
// }
