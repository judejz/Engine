#include "change_notifier.h"
#include "constants.h"
#include <gtest/gtest.h>
#include <sstream>
#include <vector>

using namespace keels;

class TestNotifier :public ChangeNotifier {
public:
    void notify() {
        notifyListeners();
    }

    bool isListenedTo() {
        return hasListeners();
    }
};

template <typename T>
class HasListenersTester : public ValueNotifier<T> {
public:
    HasListenersTester(const T& value) : ValueNotifier<T>() {}

    bool testHasListeners() {
        return this->hasListeners();
    }
};

class A {
public:
    bool result = false;
    virtual void test() {
        result = true;
    }
};

class B : public ChangeNotifier, A {
public:
    B() {
        if (kFlutterMemoryAllocationsEnabled) {
            ChangeNotifier::maybeDispatchObjectCreation(std::make_shared<B>(*this));
        }
    }

    void test() override {
        notifyListeners();
        A::test();
    }
};

class Counter : public ChangeNotifier {
public:
    Counter() {
        if (kFlutterMemoryAllocationsEnabled) {
            ChangeNotifier::maybeDispatchObjectCreation(std::make_shared<Counter>(*this));
        }
    }

    int64_t getValue() {
        return value_;
    }

    void setValue(int64_t value) {
        if (value_ != value) {
            value_ = value;
            notifyListeners();
        }
    }

    void notify() {
        notifyListeners();
    }

private:
    int64_t value_ = 0;
};

#ifdef NDEBUG
#else
TEST(ChangeNotifierTest, ChangeNotifierCanNotDisposeInCallback) {
    TestNotifier test;
    bool callbackDidFinish = false;
    auto foo = [&](){
        test.dispose();
        callbackDidFinish = true;
    };
    test.addListener(foo);
    EXPECT_DEATH(test.notify(), ".*dispose().*");
    EXPECT_EQ(callbackDidFinish, false);
    test.dispose();
}
#endif