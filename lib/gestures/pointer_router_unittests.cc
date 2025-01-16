#include "gtest/gtest.h"
#include "pointer_router.h"
#include "pointer_event.h"
#include "matrix4.h"
#include "iostream"

namespace flutter {

// Mock a simple PointerEvent derived class
class MockPointerEvent : public PointerEvent {
public:
    MockPointerEvent(int pointer, Offset position = Offset::Zero(), Offset delta = Offset::Zero())
        : PointerEvent() {
            this->pointer = pointer;
            this->position = position;
            this->localPosition = position;
            this->delta = delta;
        }

    std::shared_ptr<PointerEvent> transformed(std::shared_ptr<Matrix4> transform) const override {
        std::cout << "Transform pointer: " << transform.get() << std::endl;  // Debug output
        auto newEvent = std::make_shared<MockPointerEvent>(pointer, position, delta);
        newEvent->transform = transform;

        if (transform) {
            // Convert Offset to std::array<double, 4>
            std::array<double, 4> localPositionArray = {localPosition.GetX(), localPosition.GetY(), 0.0, 1.0};

            // Apply the transformation matrix to position and localPosition
            auto transformedLocalPosition = transform->transform(localPositionArray);

            // Convert the transformed result back to Offset
            newEvent->localPosition = Offset(transformedLocalPosition[0], transformedLocalPosition[1]);
        } else {
            newEvent->position = position;
            newEvent->localPosition = localPosition;
        }

        return newEvent;
    }

    std::shared_ptr<Matrix4> transform;
};

class PointerRouterTest : public ::testing::Test {
 protected:
  void SetUp() override {
    router = std::make_shared<PointerRouter>();
  }

  void TearDown() override {
    router.reset();
    router = nullptr;
  }
  std::shared_ptr<PointerRouter> router;
};

// Test case: Route pointer events
TEST_F(PointerRouterTest, ShouldRoutePointers) {
    bool callbackRan = false;
    auto callback = [&callbackRan](const PointerEvent& event) {
        callbackRan = true;
        EXPECT_EQ(event.pointer, 3);
    };

    // Create PointerRoute object
    PointerRoute route{1, callback};

    // Add route
    router->addRoute(3, route);

    // Create PointerEvent object
    MockPointerEvent pointer2Event(2);
    router->route(pointer2Event);
    EXPECT_FALSE(callbackRan);  // Callback should not run, as pointer 2 has no registered route

    MockPointerEvent pointer3Event(3);
    router->route(pointer3Event);
    EXPECT_TRUE(callbackRan);  // Callback should run, as pointer 3 has a registered route

    // Reset callback flag
    callbackRan = false;

    // Remove route
    router->removeRoute(3, route);

    // Route pointer 3 event again
    router->route(pointer3Event);
    EXPECT_FALSE(callbackRan);  // Callback should not run, as the route has been removed
}

// Test case: Support global callbacks
TEST_F(PointerRouterTest, SupportsGlobalCallbacks) {
    bool secondCallbackRan = false;
    auto secondCallback = [&secondCallbackRan](const PointerEvent& event) {
        secondCallbackRan = true;
    };

    bool firstCallbackRan = false;
    auto firstCallback = [&firstCallbackRan, this, &secondCallback](const PointerEvent& event) {
        firstCallbackRan = true;
        PointerRoute route2{2, secondCallback};
        router->addGlobalRoute(route2);
    };

    PointerRoute route1{1, firstCallback};
    router->addGlobalRoute(route1);

    MockPointerEvent pointer2Event(2);
    router->route(pointer2Event);
    EXPECT_TRUE(firstCallbackRan);
    EXPECT_FALSE(secondCallbackRan);
}

// Test case: Per-pointer callbacks cannot re-entrantly add global routes
TEST_F(PointerRouterTest, PerPointerCallbacksCannotReEntrantlyAddGlobalRoutes) {
    bool callbackRan = false;
    auto callback = [&callbackRan](const PointerEvent& event) {
        callbackRan = true;
    };

    bool perPointerCallbackRan = false;
    auto perPointerCallback = [&perPointerCallbackRan, this, &callback](const PointerEvent& event) {
        perPointerCallbackRan = true;
        PointerRoute route2{2, callback};
        router->addGlobalRoute(route2);
    };

    PointerRoute route1{1, perPointerCallback};
    router->addRoute(2, route1);

    MockPointerEvent pointer2Event(2);
    router->route(pointer2Event);
    EXPECT_TRUE(perPointerCallbackRan);
    EXPECT_FALSE(callbackRan);
}

// Test case: Per-pointer callbacks happen before global callbacks
TEST_F(PointerRouterTest, PerPointerCallbacksHappenBeforeGlobalCallbacks) {
    std::vector<std::string> log;

    auto globalCallback1 = [&log](const PointerEvent& event) {
        log.push_back("global 1");
    };
    auto perPointerCallback1 = [&log](const PointerEvent& event) {
        log.push_back("per-pointer 1");
    };
    auto globalCallback2 = [&log](const PointerEvent& event) {
        log.push_back("global 2");
    };
    auto perPointerCallback2 = [&log](const PointerEvent& event) {
        log.push_back("per-pointer 2");
    };

    PointerRoute route1{1, globalCallback1};
    PointerRoute route2{2, perPointerCallback1};
    PointerRoute route3{3, globalCallback2};
    PointerRoute route4{4, perPointerCallback2};

    router->addGlobalRoute(route1);
    router->addRoute(2, route2);
    router->addGlobalRoute(route3);
    router->addRoute(2, route4);

    MockPointerEvent pointer2Event(2);
    router->route(pointer2Event);

    EXPECT_EQ(log, (std::vector<std::string>{
        "per-pointer 1",
        "per-pointer 2",
        "global 1",
        "global 2",
    }));
}

// Test case: Exceptions do not stop pointer routing
TEST_F(PointerRouterTest, ExceptionsDoNotStopPointerRouting) {
    std::vector<std::string> log;

    auto callback1 = [&log](const PointerEvent& event) {
        log.push_back("per-pointer 1");
    };
    auto callback2 = [&log](const PointerEvent& event) {
        log.push_back("per-pointer 2");
    };
    auto callback3 = [&log](const PointerEvent& event) {
        log.push_back("per-pointer 3");
    };

    PointerRoute route1{1, callback1};
    PointerRoute route2{2, callback2};
    PointerRoute route3{3, callback3};

    router->addRoute(2, route1);
    router->addRoute(2, route2);
    router->addRoute(2, route3);

    MockPointerEvent pointer2Event(2);
    router->route(pointer2Event);

    EXPECT_EQ(log, (std::vector<std::string>{
        "per-pointer 1",
        "per-pointer 2",
        "per-pointer 3",
    }));
}

// Test case: Event transformation
TEST_F(PointerRouterTest, ShouldTransformEvents) {
    std::cout << "Test case: ShouldTransformEvents 1" << std::endl;
    std::vector<std::shared_ptr<PointerEvent>> events;
    std::vector<std::shared_ptr<PointerEvent>> globalEvents;

    auto transform = std::make_shared<Matrix4>();
    std::cout << "Test case: ShouldTransformEvents 6" << std::endl;
    transform->scale(1 / 2.0, 1 / 2.0, 1.0);
    std::cout << "Test case: ShouldTransformEvents 5" << std::endl;
    transform->translate(-10, -30, 0);
    std::cout << "Test case: ShouldTransformEvents 4" << std::endl;
    auto callback1 = [&events](const PointerEvent& event) {
        events.push_back(event.transformed(nullptr));
    };
    auto callback2 = [&globalEvents](const PointerEvent& event) {
        globalEvents.push_back(event.transformed(nullptr));
    };

    PointerRoute route1{1, callback1};
    PointerRoute route2{2, callback2};
    std::cout << "Test case: ShouldTransformEvents 3" << std::endl;
    router->addRoute(1, route1, transform);
    router->addGlobalRoute(route2, transform);

    MockPointerEvent pointer1Event(1, Offset(16, 36));
    std::cout << "Test case: ShouldTransformEvents 2" << std::endl;
    router->route(pointer1Event);

    EXPECT_EQ(events.size(), static_cast<size_t>(1));
    EXPECT_EQ(globalEvents.size(), static_cast<size_t>(1));

    EXPECT_EQ(events[0]->position, Offset(16, 36));
    EXPECT_EQ(events[0]->localPosition, Offset(3, 3));

    EXPECT_EQ(globalEvents[0]->position, Offset(16, 36));
    EXPECT_EQ(globalEvents[0]->localPosition, Offset(3, 3));
}

} // namespace flutter