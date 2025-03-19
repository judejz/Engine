#include <gtest/gtest.h>
#include "listener_helpers.h"

namespace keels {

class TestAnimationLocalStatusListeners : public AnimationLocalStatusListeners{
public:
    int callsToStart = 0;
    int callsToStop = 0;

    const auto& statusListeners() const { return _statusListeners; }
    size_t statusListenerCount() const { return _statusListeners.size(); }

protected:
    void didStartListening() override {
        ++callsToStart;
        AnimationLazyListener::didStartListening();
    }

    void didStopListening() override {
        ++callsToStop;
        AnimationLazyListener::didStopListening();
    }
};

TEST(ListenerMixinTest, StatusListenerRemovalNoOp) {
    TestAnimationLocalStatusListeners uut;
    
    auto fakeListener = std::make_shared<AnimationStatusListener>([](AnimationStatus) {});
    uut.removeStatusListener(fakeListener);
    
    EXPECT_EQ(uut.callsToStart, 0);
    EXPECT_EQ(uut.callsToStop, 0);
    EXPECT_EQ(uut.statusListenerCount(), (size_t)0);
}

class TestAnimationLocalListeners : public AnimationLocalListeners{
public:
    int callsToStart = 0;
    int callsToStop = 0;

    const auto& listeners() const { return _listeners; }
    size_t listenerCount() const { return _listeners.size(); }

protected:
    void didStartListening() override {
        ++callsToStart;
        AnimationLazyListener::didStartListening();
    }

    void didStopListening() override {
        ++callsToStop;
        AnimationLazyListener::didStopListening();
    }
};

TEST(ListenerMixinTest, NormalListenerRemovalNoOp) {
    TestAnimationLocalListeners uut;
    
    auto fakeListener = std::make_shared<VoidCallback>([]() {});
    uut.removeListener(fakeListener);
    
    EXPECT_EQ(uut.callsToStart, 0);
    EXPECT_EQ(uut.callsToStop, 0);
    EXPECT_EQ(uut.listenerCount(), (size_t)0);
}

// test: whole life test with listener
TEST(ListenerMixinTest, ListenerLifecycleWithAccessors) {
    TestAnimationLocalListeners uut;

    int callbackCount = 0;
    auto listener = std::make_shared<VoidCallback>([&]() { ++callbackCount; });
    
    uut.addListener(listener);
    EXPECT_EQ(uut.listenerCount(), (size_t)1);
    EXPECT_EQ(uut.callsToStart, 1);
    
    uut.notifyListeners();
    EXPECT_EQ(callbackCount, 1);
    
    uut.removeListener(listener);
    EXPECT_EQ(uut.listenerCount(), (size_t)0);
    EXPECT_EQ(uut.callsToStop, 1);
}

// test: whole life test with statusListener
TEST(ListenerMixinTest, StatusListenerLifecycleWithAccessors) {
    TestAnimationLocalStatusListeners uut;

    int callbackCount = 0;
    auto listener = std::make_shared<AnimationStatusListener>([&](AnimationStatus _status) { ++callbackCount; });
    
    uut.addStatusListener(listener);
    EXPECT_EQ(uut.statusListenerCount(), (size_t)1);
    EXPECT_EQ(uut.callsToStart, 1);
    
    uut.notifyStatusListeners(AnimationStatus::unknown);
    EXPECT_EQ(callbackCount, 1);
    
    uut.removeStatusListener(listener);
    EXPECT_EQ(uut.statusListenerCount(), (size_t)0);
    EXPECT_EQ(uut.callsToStop, 1);
}

}   // namespace keels