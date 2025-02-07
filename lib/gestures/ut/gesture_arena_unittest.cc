#include <iostream>
#include <gtest/gtest.h>
#include <memory>
#include "arena.h"

using namespace keels;

const int primaryKey = 4;

class TestGestureArenaMember : public GestureArenaMember {
public:
    bool acceptRan = false;
    bool rejectRan = false;

    void acceptGesture(int key) override {
        EXPECT_EQ(key, primaryKey);
        acceptRan = true;
    }

    void rejectGesture(int key) override {
        EXPECT_EQ(key, primaryKey);
        rejectRan = true;
    }
};

class GestureTester : public ::testing::Test {
public:
    void SetUp() override {
        arena = std::make_shared<GestureArenaManager>();
    }

    void TearDown() override {
        arena = nullptr;
    }
    std::shared_ptr<GestureArenaManager> arena;
    // GestureArenaManager arena;
    TestGestureArenaMember first{};
    TestGestureArenaMember second{};

    std::unique_ptr<GestureArenaEntry> firstEntry;
    void addFirst() {
        firstEntry = arena->add(primaryKey, &first);
    }

    std::unique_ptr<GestureArenaEntry> secondEntry;
    void addSecond() {
        secondEntry = arena->add(primaryKey, &second);
    }

    void expectNothing() {
        EXPECT_FALSE(first.acceptRan);
        EXPECT_FALSE(first.rejectRan);
        EXPECT_FALSE(second.acceptRan);
        EXPECT_FALSE(second.rejectRan);
    }

    void expectFirstWin() {
        EXPECT_TRUE(first.acceptRan);
        EXPECT_FALSE(first.rejectRan);
        EXPECT_FALSE(second.acceptRan);
        EXPECT_TRUE(second.rejectRan);
    }

    void expectSecondWin() {
        EXPECT_FALSE(first.acceptRan);
        EXPECT_TRUE(first.rejectRan);
        EXPECT_TRUE(second.acceptRan);
        EXPECT_FALSE(second.rejectRan);
    }
};

TEST_F(GestureTester, ShouldWinByAccepting) {
    addFirst();
    addSecond();
    arena->close(primaryKey);
    expectNothing();
    firstEntry->resolve(GestureDisposition::accepted);
    expectFirstWin();
}

TEST_F(GestureTester, ShouldWinBySweep) {
    addFirst();
    addSecond();
    arena->close(primaryKey);
    expectNothing();
    arena->sweep(primaryKey);
    expectFirstWin();
}

TEST_F(GestureTester, ShouldWinOnReleaseAfterHoldSweepRelease) {
    addFirst();
    addSecond();
    arena->close(primaryKey);
    expectNothing();
    arena->hold(primaryKey);
    expectNothing();
    arena->sweep(primaryKey);
    expectNothing();
    arena->release(primaryKey);
    expectFirstWin();
}

TEST_F(GestureTester, ShouldWinOnSweepAfterHoldReleaseSweep) {
    addFirst();
    addSecond();
    arena->close(primaryKey);
    expectNothing();
    arena->hold(primaryKey);
    expectNothing();
    arena->release(primaryKey);
    expectNothing();
    arena->sweep(primaryKey);
    expectFirstWin();
}

TEST_F(GestureTester, OnlyFirstWinnerShouldWin) {
    addFirst();
    addSecond();
    arena->close(primaryKey);
    expectNothing();
    firstEntry->resolve(GestureDisposition::accepted);
    secondEntry->resolve(GestureDisposition::accepted);
    expectFirstWin();
}

TEST_F(GestureTester, OnlyFirstWinnerShouldWinRegardlessOfOrder) {
    addFirst();
    addSecond();
    arena->close(primaryKey);
    expectNothing();
    secondEntry->resolve(GestureDisposition::accepted);
    firstEntry->resolve(GestureDisposition::accepted);
    expectSecondWin();
}

TEST_F(GestureTester, WinBeforeCloseIsDelayedToClose) {
    addFirst();
    addSecond();
    expectNothing();
    firstEntry->resolve(GestureDisposition::accepted);
    expectNothing();
    arena->close(primaryKey);
    expectFirstWin();
}

TEST_F(GestureTester, WinBeforeCloseIsDelayedToCloseAndOnlyFirstWinnerShouldWin) {
    addFirst();
    addSecond();
    expectNothing();
    firstEntry->resolve(GestureDisposition::accepted);
    secondEntry->resolve(GestureDisposition::accepted);
    expectNothing();
    arena->close(primaryKey);
    expectFirstWin();
}

TEST_F(GestureTester, WinBeforeCloseIsDelayedToCloseAndOnlyFirstWinnerShouldWinRegardlessOfOrder) {
    addFirst();
    addSecond();
    expectNothing();
    secondEntry->resolve(GestureDisposition::accepted);
    firstEntry->resolve(GestureDisposition::accepted);
    expectNothing();
    arena->close(primaryKey);
    expectSecondWin();
}
