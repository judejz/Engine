#include "change_notifier.h"
#include "constants.h"
#include "capture_output.h"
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

    virtual std::string toString() const override {
        return "Instance of 'TestNotifier'";
    }
};

template <typename T>
class HasListenersTester : public ValueNotifier<T> {
public:
    HasListenersTester(const T& value) : ValueNotifier<T>(value) {}

    bool testHasListeners() {
        return this->hasListeners();
    }

    void initialize() override{
        if (kFlutterMemoryAllocationsEnabled) {
            ChangeNotifier::maybeDispatchObjectCreation(
                std::static_pointer_cast<HasListenersTester<T>>(std::enable_shared_from_this<ChangeNotifier>::shared_from_this())
            );
        }
    }

    static std::shared_ptr<HasListenersTester<T>> create(const T& value) {
        auto obj  = std::make_shared<HasListenersTester<T>>(value);
        obj->initialize();
        return obj;
    }
};

class A {
public:
    bool result = false;
    virtual void test() {
        result = true;
    }
};

class B : public ChangeNotifier, public A {
public:
    B() {}

    void test() override {
        notifyListeners();
        A::test();
    }

    void initialize() {
        if (kFlutterMemoryAllocationsEnabled) {
            ChangeNotifier::maybeDispatchObjectCreation(
                std::static_pointer_cast<B>(std::enable_shared_from_this<ChangeNotifier>::shared_from_this())
            );
        }
    }

    static std::shared_ptr<B> create() {
        auto obj  = std::make_shared<B>();
        obj->initialize();
        return obj;
    }    
};

class Counter : public ChangeNotifier {
public:
    Counter() {}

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

    void initialize() {
        if (kFlutterMemoryAllocationsEnabled) {
            ChangeNotifier::maybeDispatchObjectCreation(
                std::static_pointer_cast<Counter>(std::enable_shared_from_this<ChangeNotifier>::shared_from_this())
            );
        }
    }

    static std::shared_ptr<Counter> create() {
        auto obj  = std::make_shared<Counter>();
        obj->initialize();
        return obj;
    }    

private:
    int64_t value_ = 0;
};

#ifdef NDEBUG
#else
TEST(ChangeNotifierTest, ChangeNotifierCanNotDisposeInCallback) {
    auto test = std::make_shared<TestNotifier>();
    bool callbackDidFinish = false;
    auto foo = std::make_shared<VoidCallback>([&](){
        test->dispose();
        callbackDidFinish = true;
    });
    test->addListener(foo);
    EXPECT_DEATH(test->notify(), ".*dispose().*");
    EXPECT_EQ(callbackDidFinish, false);
    test->dispose();
}

TEST(ChangeNotifierTest, ThrowsFlutterErrorWhenDisposedAndCalled) {
    auto testNotifier = std::make_shared<TestNotifier>();
    testNotifier->dispose();
    EXPECT_DEATH(testNotifier->dispose(), ".*A .* was used after being disposed.*");
}

TEST(ChangeNotifierTest, CallingDebugAssertNotDisposedWorksAsIntended) {
    auto testNotifier = std::make_shared<TestNotifier>();
    EXPECT_TRUE(ChangeNotifier::debugAssertNotDisposed(testNotifier));
    testNotifier->dispose();
    EXPECT_DEATH(ChangeNotifier::debugAssertNotDisposed(testNotifier), ".*A .* was used after being disposed.*");
}

TEST(ChangeNotifierTest, CannotUseADisposedChangeNotifierExceptForRemoveListener) {
    auto source = std::make_shared<TestNotifier>();
    auto listener = std::make_shared<VoidCallback>([](){});

    source->dispose();
    EXPECT_DEATH(source->addListener(listener);, ".*A .* was used after being disposed.*");
    EXPECT_DEATH(source->dispose();, ".*A .* was used after being disposed.*");
    EXPECT_DEATH(source->notify();, ".*A .* was used after being disposed.*");
}

#endif

TEST(ChangeNotifierTest, ChangeNotifierSuccess) {
    std::vector<std::string> log = {};
    auto listener = std::make_shared<VoidCallback>([&](){
        log.push_back("listener");
    });

    auto listener1 = std::make_shared<VoidCallback>([&](){
        log.push_back("listener1");
    });
    
    auto listener2 = std::make_shared<VoidCallback>([&](){
        log.push_back("listener2");
    });

    auto badListener = std::make_shared<VoidCallback>([&](){
        log.push_back("badListener");
        std::cout << "ArgumentError" << std::endl;
    });

    auto test = std::make_shared<TestNotifier>();
    test->addListener(listener);
    test->addListener(listener);
    test->notify();
    EXPECT_EQ(log, (std::vector<std::string>{"listener", "listener"}));
    log.clear();

    test->removeListener(listener);
    test->notify();
    EXPECT_EQ(log, (std::vector<std::string>{"listener"}));
    log.clear();

    test->removeListener(listener);
    test->notify();
    EXPECT_EQ(log, (std::vector<std::string>{}));
    log.clear();

    test->removeListener(listener);
    test->notify();
    EXPECT_EQ(log, (std::vector<std::string>{}));
    log.clear();

    test->addListener(listener);
    test->notify();
    EXPECT_EQ(log, (std::vector<std::string>{"listener"}));
    log.clear();

    test->addListener(listener1);
    test->notify();
    EXPECT_EQ(log, (std::vector<std::string>{"listener", "listener1"}));
    log.clear();

    test->addListener(listener2);
    test->notify();
    EXPECT_EQ(log, (std::vector<std::string>{"listener", "listener1", "listener2"}));
    log.clear();

    test->removeListener(listener1);
    test->notify();
    EXPECT_EQ(log, (std::vector<std::string>{"listener", "listener2"}));
    log.clear();

    test->addListener(listener1);
    test->notify();
    EXPECT_EQ(log, (std::vector<std::string>{"listener", "listener2", "listener1"}));
    log.clear();

    OutputCapturer oc;
    test->addListener(badListener);
    test->notify();
    EXPECT_EQ(log, (std::vector<std::string>{"listener", "listener2", "listener1", "badListener"}));
    EXPECT_EQ(oc.getLines(), (std::vector<std::string>{"ArgumentError"}));
    log.clear();
    oc.reset();

    test->addListener(listener1);
    test->removeListener(listener);
    test->removeListener(listener1);
    test->removeListener(listener2);
    test->addListener(listener2);
    test->notify();
    EXPECT_EQ(log, (std::vector<std::string>{"badListener", "listener1", "listener2"}));
    EXPECT_EQ(oc.getLines(), (std::vector<std::string>{"ArgumentError"}));
    log.clear();
    oc.reset();
    test->dispose();
}

TEST(ChangeNotifierTest, ChangeNotifierWithMutatingListener) {
    auto test = std::make_shared<TestNotifier>();
    std::vector<std::string> log = {};
    auto listener1 = std::make_shared<VoidCallback>([&](){
        log.push_back("listener1");
    });

    auto listener3 = std::make_shared<VoidCallback>([&](){
        log.push_back("listener3");
    });
    
    auto listener4 = std::make_shared<VoidCallback>([&](){
        log.push_back("listener4");
    });

    auto listener2 = std::make_shared<VoidCallback>([&](){
        log.push_back("listener2");
        test->removeListener(listener1);
        test->removeListener(listener3);
        test->addListener(listener4);
    });

    test->addListener(listener1);
    test->addListener(listener2);
    test->addListener(listener3);
    test->notify();
    EXPECT_EQ(log, (std::vector<std::string>{"listener1", "listener2"}));
    log.clear();

    test->notify();
    EXPECT_EQ(log, (std::vector<std::string>{"listener2", "listener4"}));
    log.clear();

    test->notify();
    EXPECT_EQ(log, (std::vector<std::string>{"listener2", "listener4", "listener4"}));
    log.clear();
}

TEST(ChangeNotifierTest, AddAndRemovedImmediatelyDuringNotifyListeners) {
    auto source = std::make_shared<TestNotifier>();
    std::vector<std::string> log = {};
    auto listener3 = std::make_shared<VoidCallback>([&](){
        log.push_back("listener3");
    });

    auto listener2 = std::make_shared<VoidCallback>([&](){
        log.push_back("listener2");
    });

    auto listener1 = std::make_shared<VoidCallback>([&](){
        log.push_back("listener1");
        source->addListener(listener2);
        source->removeListener(listener2);
        source->addListener(listener3);
    });

    source->addListener(listener1);
    source->notify();
    EXPECT_EQ(log, (std::vector<std::string>{"listener1"}));
    log.clear();
}

TEST(ChangeNotifierTest, ListenerRemovesItself) {
    auto source = std::make_shared<TestNotifier>();
    std::vector<std::string> log = {};

    std::shared_ptr<VoidCallback> selfRemovingListener = std::make_shared<VoidCallback>([&](){
        log.push_back("selfRemovingListener");
        source->removeListener(selfRemovingListener);
    });

    auto listener1 = std::make_shared<VoidCallback>([&](){
        log.push_back("listener1");
    });

    source->addListener(listener1);
    source->addListener(selfRemovingListener);
    source->addListener(listener1);

    source->notify();
    EXPECT_EQ(log, (std::vector<std::string>{"listener1", "selfRemovingListener", "listener1"}));
    log.clear();
}

TEST(ChangeNotifierTest, FirstListenerRemovesItself) {
    auto source = std::make_shared<TestNotifier>();
    std::vector<std::string> log = {};

    std::shared_ptr<VoidCallback> selfRemovingListener = std::make_shared<VoidCallback>([&](){
        log.push_back("selfRemovingListener");
        source->removeListener(selfRemovingListener);
    });

    auto listener1 = std::make_shared<VoidCallback>([&](){
        log.push_back("listener1");
    });

    source->addListener(selfRemovingListener);
    source->addListener(listener1);
    
    source->notifyListeners();
    EXPECT_EQ(log, (std::vector<std::string>{"selfRemovingListener", "listener1"}));
    log.clear();
}

TEST(ChangeNotifierTest, MergingChangeNotifiers) {
    auto source1 = std::make_shared<TestNotifier>();
    auto source2 = std::make_shared<TestNotifier>();
    auto source3 = std::make_shared<TestNotifier>();
    std::vector<std::string> log = {};
    std::vector<std::shared_ptr<Listenable>> sources = {};
    sources.push_back(source1);
    sources.push_back(source2);

    auto merged = Listenable::merge(sources);

    auto listener1 = std::make_shared<VoidCallback>([&](){
        log.push_back("listener1");
    });
    auto listener2 = std::make_shared<VoidCallback>([&](){
        log.push_back("listener2");
    });

    merged->addListener(listener1);
    source1->notify();
    source2->notify();
    source3->notify();
    EXPECT_EQ(log, (std::vector<std::string>{"listener1", "listener1"}));
    log.clear();

    merged->removeListener(listener1);
    source1->notify();
    source2->notify();
    source3->notify();
    EXPECT_EQ(log, (std::vector<std::string>{}));
    log.clear();

    merged->addListener(listener1);
    merged->addListener(listener2);
    source1->notify();
    source2->notify();
    source3->notify();
    EXPECT_EQ(log, (std::vector<std::string>{"listener1", "listener2", "listener1", "listener2"}));
    log.clear();
}

TEST(ChangeNotifierTest, MergingChangeNotifiersSupportsAnyIterable) {
    auto source1 = std::make_shared<TestNotifier>();
    auto source2 = std::make_shared<TestNotifier>();
    std::vector<std::string> log = {};
    std::vector<std::shared_ptr<Listenable>> sources = {};
    sources.push_back(source1);
    sources.push_back(source2);
    auto merged = Listenable::merge(sources);

    auto listener = std::make_shared<VoidCallback>([&](){
        log.push_back("listener");
    });

    merged->addListener(listener);
    source1->notify();
    source2->notify();
    EXPECT_EQ(log, (std::vector<std::string>{"listener", "listener"}));
    log.clear();
}

TEST(ChangeNotifierTest, MergingChangeNotifiersIgnoresNull) {
    auto source1 = std::make_shared<TestNotifier>();
    auto source2 = std::make_shared<TestNotifier>();
    std::vector<std::string> log = {};
    std::vector<std::shared_ptr<Listenable>> sources = {};
    sources.push_back(nullptr);
    sources.push_back(source1);
    sources.push_back(nullptr);
    sources.push_back(source2);
    sources.push_back(nullptr);
    auto merged = Listenable::merge(sources);

    auto listener = std::make_shared<VoidCallback>([&](){
        log.push_back("listener");
    });


    merged->addListener(listener);
    source1->notify();
    source2->notify();
    EXPECT_EQ(log, (std::vector<std::string>{"listener", "listener"}));
    log.clear();
}

TEST(ChangeNotifierTest, CanRemoveFromMergedNotifier) {
    auto source1 = std::make_shared<TestNotifier>();
    auto source2 = std::make_shared<TestNotifier>();
    std::vector<std::string> log = {};
    std::vector<std::shared_ptr<Listenable>> sources = {};
    sources.push_back(source1);
    sources.push_back(source2);
    auto merged = Listenable::merge(sources);

    auto listener = std::make_shared<VoidCallback>([&](){
        log.push_back("listener");
    });

    merged->addListener(listener);
    source1->notify();
    source2->notify();
    EXPECT_EQ(log, (std::vector<std::string>{"listener", "listener"}));
    log.clear();

    merged->removeListener(listener);
    source1->notify();
    source2->notify();
    EXPECT_EQ(log, (std::vector<std::string>{}));
    log.clear();
}

TEST(ChangeNotifierTest, CanRemoveListenerOnADisposedChangeNotifier) {
    auto source = std::make_shared<TestNotifier>();
    source->dispose();
    auto listener = std::make_shared<VoidCallback>([](){});
    source->removeListener(listener);
}

TEST(ChangeNotifierTest, CanCheckHasListenerOnADisposedChangeNotifier) {
    auto source = HasListenersTester<int64_t>::create(0);
    auto listener = std::make_shared<VoidCallback>([](){});
    source->addListener(listener);
    EXPECT_TRUE(source->testHasListeners());
    source->dispose();
    EXPECT_FALSE(source->testHasListeners());
}

TEST(ChangeNotifierTest, ValueNotifier) {
    
    auto notifier = ValueNotifier<double>::create(2.0);;
    std::vector<double> log = {};
    auto listener = std::make_shared<VoidCallback>([&](){
        log.push_back(notifier->getValue());
    });

    notifier->addListener(listener);
    notifier->setValue(3.0);
    EXPECT_EQ(log, (std::vector<double>{3.0}));
    log.clear();
    notifier->setValue(3.0);
    EXPECT_EQ(log, (std::vector<double>{}));
}

TEST(ChangeNotifierTest, ListenableMergeToString) {
    auto source1 = std::make_shared<TestNotifier>();
    auto source2 = std::make_shared<TestNotifier>();
    std::vector<std::shared_ptr<Listenable>> sources = {};
    auto listenableUnderTest = Listenable::merge(sources);
    EXPECT_EQ(listenableUnderTest->toString(), "Listenable.merge([])");

    sources.push_back(nullptr);
    listenableUnderTest = Listenable::merge(sources);
    EXPECT_EQ(listenableUnderTest->toString(), "Listenable.merge([null])");
    sources.clear();

    sources.push_back(source1);
    listenableUnderTest = Listenable::merge(sources);
    EXPECT_EQ(listenableUnderTest->toString(), "Listenable.merge([Instance of 'TestNotifier'])");
    sources.clear();

    sources.push_back(source1);
    sources.push_back(source2);
    listenableUnderTest = Listenable::merge(sources);
    EXPECT_EQ(listenableUnderTest->toString(), "Listenable.merge([Instance of 'TestNotifier', Instance of 'TestNotifier'])");
    sources.clear();

    sources.push_back(nullptr);
    sources.push_back(source2);
    listenableUnderTest = Listenable::merge(sources);
    EXPECT_EQ(listenableUnderTest->toString(), "Listenable.merge([null, Instance of 'TestNotifier'])");
    sources.clear();
}

TEST(ChangeNotifierTest, ListenableMergeDoesNotLeak) {
    auto source1 = std::make_shared<TestNotifier>();
    auto source2 = std::make_shared<TestNotifier>();
    std::vector<std::shared_ptr<Listenable>> sources = {};
    
    auto fakeListener = std::make_shared<VoidCallback>([](){});

    sources.push_back(source1);
    sources.push_back(source2);
    auto listenableUnderTest = Listenable::merge(sources);
    EXPECT_FALSE(source1->isListenedTo());
    EXPECT_FALSE(source2->isListenedTo());

    listenableUnderTest->addListener(fakeListener);
    EXPECT_TRUE(source1->isListenedTo());
    EXPECT_TRUE(source2->isListenedTo());

    listenableUnderTest->removeListener(fakeListener);
    EXPECT_FALSE(source1->isListenedTo());
    EXPECT_FALSE(source2->isListenedTo());
}

TEST(ChangeNotifierTest, HasListeners) {
    auto notifier = HasListenersTester<bool>::create(true);
    EXPECT_FALSE(notifier->testHasListeners());

    auto test1 = std::make_shared<VoidCallback>([](){});
    auto test2 = std::make_shared<VoidCallback>([](){});

    notifier->addListener(test1);
    EXPECT_TRUE(notifier->testHasListeners());

    notifier->addListener(test1);
    EXPECT_TRUE(notifier->testHasListeners());
    
    notifier->removeListener(test1);
    EXPECT_TRUE(notifier->testHasListeners());
    
    notifier->removeListener(test1);
    EXPECT_FALSE(notifier->testHasListeners());
    
    notifier->addListener(test1);
    EXPECT_TRUE(notifier->testHasListeners());
    
    notifier->addListener(test2);
    EXPECT_TRUE(notifier->testHasListeners());
    
    notifier->removeListener(test1);
    EXPECT_TRUE(notifier->testHasListeners());
    
    notifier->removeListener(test2);
    EXPECT_FALSE(notifier->testHasListeners());
}

TEST(ChangeNotifierTest, ChangeNotifierAsAMixin) {
    auto b = B::create();
    int64_t notifications = 0;
    auto listener = std::make_shared<VoidCallback>([&](){
        notifications += 1;
    });
    b->addListener(listener);
    EXPECT_FALSE(b->result);
    EXPECT_EQ(notifications, 0);
    b->test();
    EXPECT_TRUE(b->result);
    EXPECT_EQ(notifications, 1);
}

TEST(ChangeNotifierTest, NotifyListenerCanBeCalledRecursively) {
    auto counter = Counter::create();
    std::vector<std::string> log = {};
    auto listener1 = std::make_shared<VoidCallback>([&](){
        log.push_back("listener1");
        if (counter->getValue() < 0) {
            counter->setValue(0);
        }
    });

    counter->addListener(listener1);
    counter->notify();
    EXPECT_EQ(log, (std::vector<std::string>{"listener1"}));
    log.clear();

    counter->setValue(3);
    EXPECT_EQ(log, (std::vector<std::string>{"listener1"}));
    log.clear();

    counter->setValue(-3);
    EXPECT_EQ(log, (std::vector<std::string>{"listener1", "listener1"}));
    log.clear();
}

TEST(ChangeNotifierTest, RemoveListenersWhileNotifyingOnAListWhichWillNotResize) {
    auto test = std::make_shared<TestNotifier>();
    std::vector<std::string> log = {};
    std::vector<std::shared_ptr<VoidCallback>> listeners = {};

    std::shared_ptr<VoidCallback> autoRemove = std::make_shared<VoidCallback>([&](){
        test->removeListener(listeners[1]);
        test->removeListener(listeners[3]);
        test->removeListener(listeners[4]);
        test->removeListener(autoRemove);
    });

    test->addListener(autoRemove);

    for (int i = 0; i < 12; i++) {
        auto listener = std::make_shared<VoidCallback>([&log, i](){
            log.push_back("listener" + std::to_string(i));
        });
  
        listeners.push_back(listener);
        test->addListener(listener);
    }

    std::vector<int64_t> remainingListenerIndexes = {0, 2, 5, 6, 7, 8, 9, 10, 11};
    std::vector<std::string> expectedLog = {};
    for (auto i : remainingListenerIndexes) {
        expectedLog.push_back("listener" + std::to_string(i));
    }
    test->notify();
    EXPECT_EQ(log, expectedLog);
    for (auto i : remainingListenerIndexes) {
        test->removeListener(listeners[i]);
    }
    log.clear();
    test->notify();
    EXPECT_EQ(log, (std::vector<std::string>{}));
}