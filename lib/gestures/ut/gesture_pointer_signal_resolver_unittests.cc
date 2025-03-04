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
        };
        resolver.registerCallback(event, func);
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
    bool expectTransformedEvent(
        std::shared_ptr<PointerEvent> original,
        std::shared_ptr<PointerEvent> transformed) {
    if (transformed->getLocalDelta() != original->getLocalDelta()) return false;
    if (transformed->getLocalPosition() != original->getLocalPosition()) return false;
    if (transformed->getButtons() != original->getButtons()) return false;
    if (transformed->getDelta() != original->getDelta()) return false;
    if (transformed->getDevice() != original->getDevice()) return false;
    if (transformed->getDistance() != original->getDistance()) return false;
    if (transformed->getDistanceMax() != original->getDistanceMax()) return false;
    if (transformed->getDistanceMin() != original->getDistanceMin()) return false;
    if (transformed->isDown() != original->isDown()) return false;
    if (transformed->getKind() != original->getKind()) return false;
    if (transformed->isObscured() != original->isObscured()) return false;
    if (transformed->getOrientation() != original->getOrientation()) return false;
    if (transformed->getPlatformData() != original->getPlatformData()) return false;
    if (transformed->getPointer() != original->getPointer()) return false;
    if (transformed->getPosition() != original->getPosition()) return false;
    if (transformed->getPressure() != original->getPressure()) return false;
    if (transformed->getPressureMax() != original->getPressureMax()) return false;
    if (transformed->getPressureMin() != original->getPressureMin()) return false;
    if (transformed->getRadiusMajor() != original->getRadiusMajor()) return false;
    if (transformed->getRadiusMax() != original->getRadiusMax()) return false;
    if (transformed->getRadiusMin() != original->getRadiusMin()) return false;
    if (transformed->getRadiusMinor() != original->getRadiusMinor()) return false;
    if (transformed->getSize() != original->getSize()) return false;
    if (transformed->isSynthesized() != original->isSynthesized()) return false;
    if (transformed->getTilt() != original->getTilt()) return false;
    if (transformed->getTimeStamp() != original->getTimeStamp()) return false;
    return true;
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
TEST_F(PointerSignalResolverTest, WorksWithTransformedEvents) {
    auto transform1 = std::make_shared<Matrix4>(Matrix4::translationValues(10.0f, 20.0f, 0.0f));
    auto transform2 = std::make_shared<Matrix4>(Matrix4::translationValues(30.0f, 50.0f, 0.0f));
    std::shared_ptr<PointerScrollEvent> originalEvent = std::make_shared<PointerScrollEvent>();
    auto transformedEvent = originalEvent->transformed(transform1);
    auto anotherTransformedEvent = originalEvent->transformed(transform2);
    auto oriOriginalEvent = transformedEvent->getOriginal();
    auto anotherOriginalEvent = anotherTransformedEvent->getOriginal();

    EXPECT_FALSE(expectTransformedEvent(originalEvent, transformedEvent));
    EXPECT_TRUE(expectTransformedEvent(oriOriginalEvent, originalEvent));

    EXPECT_FALSE(expectTransformedEvent(originalEvent, anotherTransformedEvent));
    EXPECT_TRUE(expectTransformedEvent(anotherOriginalEvent, originalEvent));

    std::vector<std::shared_ptr<PointerSignalEvent>> events;
    tester.resolver.registerCallback(std::static_pointer_cast<PointerSignalEvent>(transformedEvent), [&events](const std::shared_ptr<PointerSignalEvent> event) {
        events.push_back(event);
    });

    // Registering a second transformed event should not throw an assertion.
    tester.resolver.registerCallback(std::static_pointer_cast<PointerSignalEvent>(anotherTransformedEvent), 
        [&events](const std::shared_ptr<PointerSignalEvent> event) {
        // This shouldn't be called because only the first registered callback is
        // invoked.
        events.push_back(event);
    });

    tester.resolver.resolve(originalEvent);

    EXPECT_EQ(static_cast<size_t>(1), events.size());
    EXPECT_TRUE(expectTransformedEvent(transformedEvent, events[0]));
}
