// Copyright 2014 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <gtest/gtest.h>
#include <vector>
#include <string>
#include <functional>
#include "flutter/lib/gestures/team.h"
#include "flutter/lib/gestures/recognizer.h"
#include "flutter/lib/gestures/ut/gesture_tester.h"
#include "flutter/lib/gestures/monodrag.h"
#include "flutter/lib/gestures/tap.h"
#include "flutter/lib/gestures/test_pointer.h"

namespace keels {
namespace {
    using GestureAcceptedCallback = std::function<void()>;
} // namespace name


class PassiveGestureRecognizer : public OneSequenceGestureRecognizer {
public:
    PassiveGestureRecognizer() = default;
    void addPointer(std::shared_ptr<PointerDownEvent> &event) {
        startTrackingPointer(event->getPointer());
    }
    void didStopTrackingLastPointer(int pointer) {
        resolve(GestureDisposition::rejected);
    }
    void handleEvent(std::shared_ptr<PointerEvent> event) {
        if (event->getType() == PointerEventType::kPointerUp || event->getType() == PointerEventType::kTransPointerUp || 
            event->getType() == PointerEventType::kPointerCancel || event->getType() == PointerEventType::kTransPointerCancel) {
            stopTrackingPointer(event->getPointer());
        }
    }
    void acceptGesture(int pointer) {
        if (onGestureAccepted) {
            onGestureAccepted();
        }
    }
    void rejectGesture(int pointer) {}

    std::string getDebugDescription() const {
        return "passive";
    }
    GestureAcceptedCallback onGestureAccepted;
};

class GestureTeamTest : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

TEST_F(GestureTeamTest, GestureArenaTeamRejectionTest) {
    testing::GestureTester tester;
    auto team = std::make_shared<GestureArenaTeam>();
    auto h = std::make_shared<HorizontalDragGestureRecognizer>();
    h->setTeam(team);
    auto v = std::make_shared<VerticalDragGestureRecognizer>();
    v->setTeam(team);
    auto tap = std::make_shared<TapGestureRecognizer>();
    EXPECT_EQ(h->getTeam(), team);
    EXPECT_EQ(v->getTeam(), team);
    EXPECT_EQ(tap->getTeam(), nullptr);

    std::vector<std::string> log;
    h->onStart = [&log] (DragStartDetails details) {
        log.push_back("Horizontal-drag-start");
    };
    v->onStart = [&log] (DragStartDetails details) {
        log.push_back("Vertical-drag-start");
    };
    tap->onTap = [&log] () {
        log.push_back("tap");
    };
    std::function<void(Offset)> test = [&] (Offset delta) {
        const Offset origin = Offset(10.0f, 10.0f);
        TestPointer pointer(5);
        auto down = std::make_shared<PointerDownEvent>(
            pointer.down(std::make_shared<Offset>(origin)));
        if (h->velocityTrackerBuilder == nullptr) {
            std::cout << "h->velocityTrackerBuilder == nullptr" << std::endl;
        }
        h->addPointer(down);
        v->addPointer(down);
        tap->addPointer(down);
        EXPECT_TRUE(log.empty());
        tester.closeArena(5);
        EXPECT_TRUE(log.empty());
        tester.route(down);
        EXPECT_TRUE(log.empty());
        auto move = std::make_shared<PointerMoveEvent>(
            pointer.move(std::make_shared<Offset>(origin + delta)));
        tester.route(move);
        auto up = std::make_shared<PointerUpEvent>(pointer.up());
        tester.route(up);
    };
    test(Offset::zero);
    ASSERT_EQ(log.size(), static_cast<size_t>(1));
    EXPECT_EQ(log[0], "tap");
    log.clear();

    auto offset2 = Offset(0.0f, 30.0f);
    test(offset2);
    ASSERT_EQ(log.size(), static_cast<size_t>(1));
    EXPECT_EQ(log[0], "Vertical-drag-start");
    log.clear();
    h->dispose();
    v->dispose();
    tap->dispose();
}

TEST_F(GestureTeamTest, GestureArenaTeamCaptainTest) {
    testing::GestureTester tester;
    auto team = std::make_shared<GestureArenaTeam>();
    auto captain = std::make_shared<PassiveGestureRecognizer>();
    captain->setTeam(team);
    auto h = std::make_shared<HorizontalDragGestureRecognizer>();
    h->setTeam(team);
    auto v = std::make_shared<VerticalDragGestureRecognizer>();
    v->setTeam(team);
    auto tap = std::make_shared<TapGestureRecognizer>();

    team->captain = captain;

    std::vector<std::string> log;
    captain->onGestureAccepted = [&log]() {
        log.push_back("captain accepted gesture");
    };
    h->onStart = [&log](DragStartDetails details) {
        log.push_back("horizontal-drag-start");
    };
    v->onStart = [&log](DragStartDetails details) {
        log.push_back("vertical-drag-start");
    };
    tap->onTap = [&log]() {
        log.push_back("tap");
    };

    std::function<void(Offset)> test = [&](Offset delta) {
        const Offset origin(10.0f, 10.0f);
        TestPointer pointer(5);
        auto down = std::make_shared<PointerDownEvent>(
            pointer.down(std::make_shared<Offset>(origin))
        );
        captain->addPointer(down);
        h->addPointer(down);
        v->addPointer(down);
        tap->addPointer(down);
        EXPECT_TRUE(log.empty());
        tester.closeArena(5);
        EXPECT_TRUE(log.empty());
        tester.route(down);
        EXPECT_TRUE(log.empty());
        auto move = std::make_shared<PointerMoveEvent>(
            pointer.move(std::make_shared<Offset>(origin + delta))
        );
        tester.route(move);
        auto up = std::make_shared<PointerUpEvent>(pointer.up());
        tester.route(up);
    };

    test(Offset::zero);
    ASSERT_EQ(log.size(), static_cast<size_t>(1));
    EXPECT_EQ(log[0], "tap");
    log.clear();

    test(Offset(0.0f, 30.0f));
    ASSERT_EQ(log.size(), static_cast<size_t>(1));
    EXPECT_EQ(log[0], "captain accepted gesture");
    log.clear();

    h->dispose();
    v->dispose();
    tap->dispose();
    captain->dispose();
}

}   // namespace keels
