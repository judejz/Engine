#include <gtest/gtest.h>
#include <vector>
#include <functional>
#include <memory>
#include "pointer_router.h"
#include "events.h"
#include "matrix4.h"
#include "flutter/lib/base/geometry.h"


using namespace keels;
// 假设 PointerRouter、PointerEvent、TestPointer、Offset 和 Matrix4 已经定义

class TestPointer {
public:
    TestPointer(int id = 0) : id_(id) {}

    PointerEvent down(const Offset& offset) {
        return PointerEvent(offset);
    }

    PointerEvent up() {
        return PointerEvent(Offset::zero());
    }

    PointerEvent move(const Offset& offset) {
        return PointerEvent(offset);
    }

private:
    int id_;
};

class PointerRouterTest : public ::testing::Test {
protected:
    
    void callback(PointerEvent event) {
        callbackRan = true;
    }
    void SetUp() override {
        callbackRan = false;
    }
    bool callbackRan = false;
};

TEST_F(PointerRouterTest, ShouldRoutePointers) {

    TestPointer pointer2(2);
    TestPointer pointer3(3);

    PointerRouter router;
    router.addRoute(3, std::bind(&PointerRouterTest::callback, this, std::placeholders::_1));
    router.route(pointer2.down(Offset::zero()));
    EXPECT_FALSE(callbackRan);
    router.route(pointer3.down(Offset::zero()));
    EXPECT_TRUE(callbackRan);
    callbackRan = false;
    router.removeRoute(3, std::bind(&PointerRouterTest::callback, this, std::placeholders::_1));
    router.route(pointer3.up());
    EXPECT_FALSE(callbackRan);
}

TEST_F(PointerRouterTest, SupportsReentrantCancellation) {
    callbackRan = false;
    PointerRouter router;
    router.addRoute(2, [&](PointerEvent event) {
        router.removeRoute(2, std::bind(&PointerRouterTest::callback, this, std::placeholders::_1));
    });
    router.addRoute(2, std::bind(&PointerRouterTest::callback, this, std::placeholders::_1));
    TestPointer pointer2(2);
    router.route(pointer2.down(Offset::zero()));
    EXPECT_FALSE(callbackRan);
}

TEST_F(PointerRouterTest, SupportsGlobalCallbacks) {
    bool secondCallbackRan = false;
    auto secondCallback = [&](PointerEvent event) {
        secondCallbackRan = true;
    };

    bool firstCallbackRan = false;
    PointerRouter router;
    router.addGlobalRoute([&](PointerEvent event) {
        firstCallbackRan = true;
        router.addGlobalRoute(secondCallback);
    });

    TestPointer pointer2(2);
    router.route(pointer2.down(Offset::zero()));
    EXPECT_TRUE(firstCallbackRan);
    EXPECT_FALSE(secondCallbackRan);
}

TEST_F(PointerRouterTest, SupportsReentrantGlobalCancellation) {
    callbackRan = false;
    PointerRouter router;
    router.addGlobalRoute([&](PointerEvent event) {
        router.removeGlobalRoute(std::bind(&PointerRouterTest::callback, this, std::placeholders::_1));
    });
    router.addGlobalRoute(std::bind(&PointerRouterTest::callback, this, std::placeholders::_1));
    TestPointer pointer2(2);
    router.route(pointer2.down(Offset::zero()));
    EXPECT_FALSE(callbackRan);
}

TEST_F(PointerRouterTest, PerPointerCallbacksCannotReentrantlyAddGlobalRoutes) {
    callbackRan = false;
    bool perPointerCallbackRan = false;
    PointerRouter router;
    router.addRoute(2, [&](PointerEvent event) {
        perPointerCallbackRan = true;
        router.addGlobalRoute(std::bind(&PointerRouterTest::callback, this, std::placeholders::_1));
    });
    TestPointer pointer2(2);
    router.route(pointer2.down(Offset::zero()));
    EXPECT_TRUE(perPointerCallbackRan);
    EXPECT_FALSE(callbackRan);
}

TEST_F(PointerRouterTest, PerPointerCallbacksHappenBeforeGlobalCallbacks) {
    std::vector<std::string> log;
    PointerRouter router;
    router.addGlobalRoute([&](PointerEvent event) {
        log.push_back("global 1");
    });
    router.addRoute(2, [&](PointerEvent event) {
        log.push_back("per-pointer 1");
    });
    router.addGlobalRoute([&](PointerEvent event) {
        log.push_back("global 2");
    });
    router.addRoute(2, [&](PointerEvent event) {
        log.push_back("per-pointer 2");
    });
    TestPointer pointer2(2);
    router.route(pointer2.down(Offset::zero()));
    EXPECT_EQ(log, std::vector<std::string>({
        "per-pointer 1",
        "per-pointer 2",
        "global 1",
        "global 2"
    }));
}

TEST_F(PointerRouterTest, ExceptionsDoNotStopPointerRouting) {
    std::vector<std::string> log;
    PointerRouter router;
    router.addRoute(2, [&](PointerEvent event) {
        log.push_back("per-pointer 1");
    });
    router.addRoute(2, [&](PointerEvent event) {
        log.push_back("per-pointer 2");
        throw std::runtime_error("Having a bad day!");
    });
    router.addRoute(2, [&](PointerEvent event) {
        log.push_back("per-pointer 3");
    });

    FlutterExceptionHandler* previousErrorHandler = FlutterError::GetHandler();
    FlutterError::SetHandler([&](const FlutterErrorDetails& details) {
        log.push_back("error report");
    });

    TestPointer pointer2(2);
    router.route(pointer2.down(Offset::zero()));
    EXPECT_EQ(log, std::vector<std::string>({
        "per-pointer 1",
        "per-pointer 2",
        "error report",
        "per-pointer 3"
    }));

    FlutterError::SetHandler(previousErrorHandler);
}

TEST_F(PointerRouterTest, ExceptionsIncludeRouterRouteEvent) {
    try {
        PointerRouter router;
        router.addRoute(2, [&](PointerEvent event) {
            throw std::runtime_error("Pointer exception");
        });
    } catch (const std::exception& e) {
        std::string errorMessage = e.what();
        EXPECT_TRUE(errorMessage.find("router: Instance of 'PointerRouter'") != std::string::npos);
        EXPECT_TRUE(errorMessage.find("route: Closure: (PointerEvent) => Null") != std::string::npos);
        EXPECT_TRUE(errorMessage.find("event: PointerDownEvent#[a-zA-Z0-9]{5}(position: Offset(0.0, 0.0))") != std::string::npos);
    }
}

TEST_F(PointerRouterTest, ShouldTransformEvents) {
    std::vector<PointerEvent> events;
    std::vector<PointerEvent> globalEvents;
    PointerRouter router;
    Matrix4 transform = Matrix4::identity().scale(1 / 2.0, 1 / 2.0, 1.0).multiplied(Matrix4().translationValues(-10, -30, 0));

    router.addRoute(1, [&](PointerEvent event) {
        events.push_back(event);
    }, transform);

    router.addGlobalRoute([&](PointerEvent event) {
        globalEvents.push_back(event);
    }, transform);

    TestPointer pointer1;
    const Offset firstPosition(16, 36);
    router.route(pointer1.down(firstPosition));

    EXPECT_EQ(events[0].transform, transform);
    EXPECT_EQ(events[0].position, firstPosition);
    EXPECT_EQ(events[0].delta, Offset::zero());
    EXPECT_EQ(events[0].localPosition, Offset(3, 3));
    EXPECT_EQ(events[0].localDelta, Offset::zero());

    EXPECT_EQ(globalEvents[0].transform, transform);
    EXPECT_EQ(globalEvents[0].position, firstPosition);
    EXPECT_EQ(globalEvents[0].delta, Offset::zero());
    EXPECT_EQ(globalEvents[0].localPosition, Offset(3, 3));
    EXPECT_EQ(globalEvents[0].localDelta, Offset::zero());

    events.clear();
    globalEvents.clear();

    const Offset newPosition(20, 40);
    router.route(pointer1.move(newPosition));

    EXPECT_EQ(events[0].transform, transform);
    EXPECT_EQ(events[0].position, newPosition);
    EXPECT_EQ(events[0].delta, newPosition - firstPosition);
    EXPECT_EQ(events[0].localPosition, Offset(5, 5));
    EXPECT_EQ(events[0].localDelta, Offset(2, 2));

    EXPECT_EQ(globalEvents[0].transform, transform);
    EXPECT_EQ(globalEvents[0].position, newPosition);
    EXPECT_EQ(globalEvents[0].delta, newPosition - firstPosition);
    EXPECT_EQ(globalEvents[0].localPosition, Offset(5, 5));
    EXPECT_EQ(globalEvents[0].localDelta, Offset(2, 2));
}

// 假设 FlutterExceptionHandler 和 FlutterError 已经定义
class FlutterErrorDetails {
    // ...
};

class FlutterError {
public:
    typedef std::function<void(const FlutterErrorDetails&)> FlutterExceptionHandler;

    static FlutterExceptionHandler GetHandler() {
        // 返回当前的错误处理程序
        return nullptr;
    }

    static void SetHandler(FlutterExceptionHandler handler) {
        // 设置新的错误处理程序
    }
};
