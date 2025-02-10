#include <gtest/gtest.h>
#include <vector>
#include <functional>
#include <memory>
#include "pointer_router.h"
#include "events.h"
#include "matrix4.h"
#include "test_pointer.h"
#include "flutter/lib/base/geometry.h"


using namespace keels;

class PointerRouterTest : public ::testing::Test {
protected:
    
    PointerRoute route1 = {11, [this](const std::shared_ptr<PointerEvent> event) { 
        callbackRan = true; 
    }};
    PointerRoute route2 = {22, [this](const std::shared_ptr<PointerEvent> event) { 
        callbackRan2 = true; 
    }};

    void SetUp() override {
        callbackRan = false;
        callbackRan2 = false;
    }

    void TearDown() override {
        callbackRan = false;
        callbackRan2 = false;
    }
    bool callbackRan = false;
    bool callbackRan2 = false;
};

TEST_F(PointerRouterTest, ShouldRoutePointers) {
    TestPointer pointer2(2);
    TestPointer pointer3(3);
    PointerRouter router;
    router.addRoute(3, route1);
    std::shared_ptr<PointerDownEvent> event2 = std::make_shared<PointerDownEvent>(pointer2.down(std::make_shared<Offset>(Offset::zero)));
    std::shared_ptr<PointerDownEvent> event3 = std::make_shared<PointerDownEvent>(pointer3.down(std::make_shared<Offset>(Offset::zero)));
    std::shared_ptr<PointerUpEvent> event3up = std::make_shared<PointerUpEvent>(pointer3.up());
    router.route(event2);
    EXPECT_FALSE(callbackRan);
    router.route(event3);
    EXPECT_TRUE(callbackRan);
    callbackRan = false;
    router.removeRoute(3, route1);
    router.route(event3up);
    EXPECT_FALSE(callbackRan);
}

TEST_F(PointerRouterTest, SupportsReentrantCancellation) {
    PointerRouter router;
    PointerRoute route11 = {11, [&](const std::shared_ptr<PointerEvent> event) { 
        router.removeRoute(2, route1); 
    }};
    router.addRoute(2, route11);
    router.addRoute(2, route1);
    TestPointer pointer2(2);
    std::shared_ptr<PointerDownEvent> event2 = std::make_shared<PointerDownEvent>(pointer2.down(std::make_shared<Offset>(Offset::zero)));
    router.route(event2);
    EXPECT_FALSE(callbackRan);
}

TEST_F(PointerRouterTest, SupportsGlobalCallbacks) {
    PointerRouter router;
    PointerRoute route11 = {11, [&](const std::shared_ptr<PointerEvent> event) { 
        callbackRan = true; 
        router.addGlobalRoute(route2);
    }};
    router.addGlobalRoute(route11); 
    TestPointer pointer2(2);
    auto event2 = std::make_shared<PointerDownEvent>(pointer2.down(std::make_shared<Offset>(Offset::zero)));
    router.route(event2);
    EXPECT_TRUE(callbackRan);
    EXPECT_FALSE(callbackRan2);
}

TEST_F(PointerRouterTest, SupportsReentrantGlobalCancellation) {
    PointerRouter router;
    PointerRoute route11 = {11, [&](const std::shared_ptr<PointerEvent> event) { 
        router.removeGlobalRoute(route1);
    }};

    router.addGlobalRoute(route11);
    router.addGlobalRoute(route1);
    TestPointer pointer2(2);
    auto event2 = std::make_shared<PointerDownEvent>(pointer2.down(std::make_shared<Offset>(Offset::zero)));
    router.route(event2);
    EXPECT_FALSE(callbackRan);
}

TEST_F(PointerRouterTest, PerPointerCallbacksCannotReentrantlyAddGlobalRoutes) {
    bool perPointerCallbackRan = false;
    PointerRouter router;
    PointerRoute route11 = {11, [&](const std::shared_ptr<PointerEvent> event) {
        perPointerCallbackRan = true;
        router.addGlobalRoute(route1);
    }};
    router.addRoute(2, route11);
    TestPointer pointer2(2);
    auto event2 = std::make_shared<PointerDownEvent>(pointer2.down(std::make_shared<Offset>(Offset::zero)));
    router.route(event2);
    EXPECT_TRUE(perPointerCallbackRan);
    EXPECT_FALSE(callbackRan);
}

TEST_F(PointerRouterTest, PerPointerCallbacksHappenBeforeGlobalCallbacks) {
    std::vector<std::string> log;
    PointerRouter router;
    PointerRoute gRoute1 = {11, [&](const std::shared_ptr<PointerEvent> event) {
        log.push_back("global 1");
    }};
    PointerRoute preRoute1 = {22, [&](const std::shared_ptr<PointerEvent> event) {
        log.push_back("per-pointer 1");
    }};
    PointerRoute gRoute2 = {33, [&](const std::shared_ptr<PointerEvent> event) {
        log.push_back("global 2");
    }};
    PointerRoute preRoute2 = {44, [&](const std::shared_ptr<PointerEvent> event) {
        log.push_back("per-pointer 2");
    }};

    router.addGlobalRoute(gRoute1);
    router.addRoute(2, preRoute1);
    router.addGlobalRoute(gRoute2);
    router.addRoute(2, preRoute2);
    TestPointer pointer2(2);
    auto event2 = std::make_shared<PointerDownEvent>(pointer2.down(std::make_shared<Offset>(Offset::zero)));
    router.route(event2);
    EXPECT_EQ(log, std::vector<std::string>({
        "per-pointer 1",
        "per-pointer 2",
        "global 1",
        "global 2"
    }));
}

// TODO: need add throw exception
// TEST_F(PointerRouterTest, ExceptionsDoNotStopPointerRouting) {
//     std::vector<std::string> log;
//     PointerRouter router;
//     PointerRoute route1 = {11, [&](const std::shared_ptr<PointerEvent> event) {
//         log.push_back("per-pointer 1");
//     }};
//     PointerRoute route2 = {22, [&](const std::shared_ptr<PointerEvent> event) {
//         log.push_back("per-pointer 2");
//         // TODO: need add throw exception
//         // throw std::runtime_error("Exception in per-pointer callback");
//     }};
//     PointerRoute route3 = {33, [&](const std::shared_ptr<PointerEvent> event) {
//         log.push_back("per-pointer 3");
//     }};

//     router.addRoute(2, route1);
//     router.addRoute(2, route2);
//     router.addRoute(2, route3);

//     FlutterExceptionHandler* previousErrorHandler = FlutterError::GetHandler();
//     FlutterError::SetHandler([&](const FlutterErrorDetails& details) {
//         log.push_back("error report");
//     });

//     TestPointer pointer2(2);
//     router.route(pointer2.down(std::make_shared<Offset>(Offset::zero)));
//     EXPECT_EQ(log, std::vector<std::string>({
//         "per-pointer 1",
//         "per-pointer 2",
//         "error report",
//         "per-pointer 3"
//     }));

//     FlutterError::SetHandler(previousErrorHandler);
// }

// TODO: need add throw exception
// TEST_F(PointerRouterTest, ExceptionsIncludeRouterRouteEvent) {
//     try {
//         PointerRouter router;
//         router.addRoute(2, [&](PointerEvent event) {
//             throw std::runtime_error("Pointer exception");
//         });
//     } catch (const std::exception& e) {
//         std::string errorMessage = e.what();
//         EXPECT_TRUE(errorMessage.find("router: Instance of 'PointerRouter'") != std::string::npos);
//         EXPECT_TRUE(errorMessage.find("route: Closure: (PointerEvent) => Null") != std::string::npos);
//         EXPECT_TRUE(errorMessage.find("event: PointerDownEvent#[a-zA-Z0-9]{5}(position: Offset(0.0, 0.0))") != std::string::npos);
//     }
// }

TEST_F(PointerRouterTest, ShouldTransformEvents) {
    std::vector<std::shared_ptr<PointerEvent>> events;
    std::vector<std::shared_ptr<PointerEvent>> globalEvents;
    PointerRouter router;
    auto transform = std::make_shared<Matrix4>(Matrix4::identity());
    transform->scale(1 / 2.0, 1 / 2.0, 1.0);
    transform = std::make_shared<Matrix4>(transform->multiply(Matrix4().translationValues(-10, -30, 0)));

    PointerRoute route = {11, [&](const std::shared_ptr<PointerEvent> event) {
        events.push_back(event);
    }};
    PointerRoute gRoute = {22, [&](const std::shared_ptr<PointerEvent> event) {
        globalEvents.push_back(event);
    }};

    router.addRoute(1, route, transform);
    router.addGlobalRoute(gRoute, transform);

    TestPointer pointer1;
    const auto firstPosition = std::make_shared<Offset>(16, 36);
    auto down = std::make_shared<PointerDownEvent>(pointer1.down(firstPosition));
    router.route(down);

    EXPECT_EQ(*events[0]->getTransform(), *transform);
    EXPECT_EQ(events[0]->getPosition(), *firstPosition);
    EXPECT_EQ(events[0]->getDelta(), Offset::zero);
    EXPECT_EQ(events[0]->getLocalPosition(), Offset(3, 3));
    EXPECT_EQ(events[0]->getLocalDelta(), Offset::zero);

    EXPECT_EQ(*globalEvents[0]->getTransform(), *transform);
    EXPECT_EQ(globalEvents[0]->getPosition(), *firstPosition);
    EXPECT_EQ(globalEvents[0]->getDelta(), Offset::zero);
    EXPECT_EQ(globalEvents[0]->getLocalPosition(), Offset(3, 3));
    EXPECT_EQ(globalEvents[0]->getLocalDelta(), Offset::zero);

    events.clear();
    globalEvents.clear();

    const auto newPosition = std::make_shared<Offset>(20, 40);
    auto move = std::make_shared<PointerMoveEvent>(pointer1.move(newPosition));
    router.route(move);

    EXPECT_EQ(*events[0]->getTransform(), *transform);
    EXPECT_EQ(events[0]->getPosition(), *newPosition);
    EXPECT_EQ(events[0]->getDelta(), *newPosition - *firstPosition);
    EXPECT_EQ(events[0]->getLocalPosition(), Offset(5, 5));
    EXPECT_EQ(events[0]->getLocalDelta(), Offset(2, 2));

    EXPECT_EQ(*globalEvents[0]->getTransform(), *transform);
    EXPECT_EQ(globalEvents[0]->getPosition(), *newPosition);
    EXPECT_EQ(globalEvents[0]->getDelta(), *newPosition - *firstPosition);
    EXPECT_EQ(globalEvents[0]->getLocalPosition(), Offset(5, 5));
    EXPECT_EQ(globalEvents[0]->getLocalDelta(), Offset(2, 2));
}

// // 假设 FlutterExceptionHandler 和 FlutterError 已经定义
// class FlutterErrorDetails {
//     // ...
// };

// class FlutterError {
// public:
//     typedef std::function<void(const FlutterErrorDetails&)> FlutterExceptionHandler;

//     static FlutterExceptionHandler GetHandler() {
//         // 返回当前的错误处理程序
//         return nullptr;
//     }

//     static void SetHandler(FlutterExceptionHandler handler) {
//         // 设置新的错误处理程序
//     }
// };
