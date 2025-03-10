#include "flutter/lib/gestures/converter.h"
#include "flutter/lib/gestures/gesture_binding.h"
#include "flutter/lib/scheduler/binding.h"
#include "flutter/lib/ui/pointer.h"
#include <gtest/gtest.h>
#include <memory>

namespace keels {

class TestGestureFlutterBinding : public GestureBinding {
public:
    // The singleton instance of this object.
    //
    void initInstances() {}
    ~TestGestureFlutterBinding() {
        // std::cout << "TestGestureFlutterBinding destructor" << std::endl;
    }

    // Provides access to the features exposed by this class. The binding must
    // be initialized before using this getter; this is typically done by
    // calling TestGestureFlutterBinding::EnsureInitialized().
    static std::shared_ptr<TestGestureFlutterBinding> GetInstance() {
        static std::shared_ptr<TestGestureFlutterBinding> _instance = nullptr;
        if (!_instance) {
            _instance = std::make_shared<TestGestureFlutterBinding>();
            // BindingBase::checkInstance(_instance);
        }
        return _instance;
    }

    // Returns an instance of the [TestGestureFlutterBinding], creating and
    // initializing it if necessary.
    static std::shared_ptr<TestGestureFlutterBinding> EnsureInitialized() {
        return GetInstance();
    }

    std::function<void(std::shared_ptr<PointerEvent>)> onHandlePointerEvent;

    void HandlePointerEvent(std::shared_ptr<PointerEvent> event) {
        if (onHandlePointerEvent) {
            onHandlePointerEvent(event);
        }
        handlePointerEvent(event);
    }

    std::function<void(std::shared_ptr<PointerEvent>)> onHandleEvent;

    void handleEvent(std::shared_ptr<PointerEvent> event,
                     const HitTestEntry<HitTestTarget> &entry) {
        GestureBinding::handleEvent(event, entry);
        if (onHandleEvent) {
            onHandleEvent(event);
        }
    }
};

class GestureBindingTest : public ::testing::Test {
protected:
    static void SetUpTestCase() {
        binding = TestGestureFlutterBinding::EnsureInitialized();
        viewConfiguration = std::make_shared<_ViewConfiguration>();
        // MOCK
        binding->getPlatformDispatcher()._addView(0, viewConfiguration);
    }
    void SetUp() override {}
    void TearDown() override {}
    static std::shared_ptr<TestGestureFlutterBinding> binding;
    static std::shared_ptr<_ViewConfiguration> viewConfiguration;
    const double devicePixelRatio = 2.5;
    PointerData CreateScrollPointerData(PointerSignalKind sigKind,
                                        int64_t device, double scrollDeltaX,
                                        double scrollDeltaY) {
        return PointerData(
            /* viewId */ 0,
            /* embedderId */ 0,
            /* timeStamp */ Duration::Zero(),
            /* change */ PointerChange::CANCEL,
            /* kind */ PointerDeviceKind::TOUCH,
            /* signalKind */ sigKind,
            /* device */ device,
            /* pointerIdentifier */ 0,
            /* physicalX */ 0.0,
            /* physicalY */ 0.0,
            /* physicalDeltaX */ 0.0,
            /* physicalDeltaY */ 0.0,
            /* buttons */ 0,
            /* obscured */ false,
            /* synthesized */ false,
            /* pressure */ 0.0,
            /* pressureMin */ 0.0,
            /* pressureMax */ 0.0,
            /* distance */ 0.0,
            /* distanceMax */ 0.0,
            /* size */ 0.0,
            /* radiusMajor */ 0.0,
            /* radiusMinor */ 0.0,
            /* radiusMin */ 0.0,
            /* radiusMax */ 0.0,
            /* orientation */ 0.0,
            /* tilt */ 0.0,
            /* platformData */ 0,
            /* scrollDeltaX */ scrollDeltaX,
            /* scrollDeltaY */ scrollDeltaY,
            /* panX */ 0.0,
            /* panY */ 0.0,
            /* panDeltaX */ 0.0,
            /* panDeltaY */ 0.0,
            /* scale */ 0.0,
            /* rotation */ 0.0);
    }
    PointerData CreatePointerDataWithPosition(
        PointerChange change, double physicalX, double physicalY,
        int64_t buttons = 0,
        PointerDeviceKind kind = PointerDeviceKind::TOUCH) {
        return PointerData(
            /* viewId */ 0,
            /* embedderId */ 0,
            /* timeStamp */ Duration::Zero(),
            /* change */ change,
            /* kind */ kind,
            /* signalKind */ PointerSignalKind::NONE,
            /* device */ 0,
            /* pointerIdentifier */ 0,
            /* physicalX */ physicalX,
            /* physicalY */ physicalY,
            /* physicalDeltaX */ 0.0,
            /* physicalDeltaY */ 0.0,
            /* buttons */ buttons);
    }
};

std::shared_ptr<TestGestureFlutterBinding> GestureBindingTest::binding;
std::shared_ptr<_ViewConfiguration> GestureBindingTest::viewConfiguration;

// TODO depend on platform._views values.
TEST_F(GestureBindingTest, PointerTapEvents) {
    const PointerDataPacket packet = PointerDataPacket({
        PointerData(0, 0, Duration::Zero(), PointerChange::DOWN),
        PointerData(0, 0, Duration::Zero(), PointerChange::UP),
    });

    std::vector<std::shared_ptr<PointerEvent>> events;
    binding->onHandleEvent = [&events](std::shared_ptr<PointerEvent> event) {
        events.push_back(event);
    };
    auto cb = binding->getPlatformDispatcher().onPointerDataPacket();
    if (cb) {
        cb(packet);
    }
    ASSERT_EQ(events.size(), static_cast<size_t>(2));
    // equals to expect(events[0], isA<PointerDownEvent>());
    EXPECT_TRUE(events[0]->getType() == PointerEventType::kPointerDown ||
                events[0]->getType() == PointerEventType::kTransPointerDown);

    EXPECT_TRUE(events[1]->getType() == PointerEventType::kPointerUp ||
                events[1]->getType() == PointerEventType::kTransPointerUp);
}

TEST_F(GestureBindingTest, PointerMoveEvents) {
    const PointerDataPacket packet = PointerDataPacket({
        PointerData(0, 0, Duration::Zero(), PointerChange::DOWN),
        PointerData(0, 0, Duration::Zero(), PointerChange::MOVE),
        PointerData(0, 0, Duration::Zero(), PointerChange::UP),
    });

    std::vector<std::shared_ptr<PointerEvent>> events;
    binding->onHandleEvent = [&events](std::shared_ptr<PointerEvent> event) {
        events.push_back(event);
    };
    auto cb = binding->getPlatformDispatcher().onPointerDataPacket();
    if (cb) {
        cb(packet);
    }

    ASSERT_EQ(events.size(), static_cast<size_t>(3));
    // equals to expect(events[0], isA<PointerDownEvent>());
    EXPECT_TRUE(events[0]->getType() == PointerEventType::kPointerDown ||
                events[0]->getType() == PointerEventType::kTransPointerDown);

    EXPECT_TRUE(events[1]->getType() == PointerEventType::kPointerMove ||
                events[1]->getType() == PointerEventType::kTransPointerMove);

    EXPECT_TRUE(events[2]->getType() == PointerEventType::kPointerUp ||
                events[2]->getType() == PointerEventType::kTransPointerUp);
}

TEST_F(GestureBindingTest, PointerHoverEvents) {
    const PointerDataPacket packet = PointerDataPacket({
        PointerData(0, 0, Duration::Zero(), PointerChange::ADD),
        PointerData(0, 0, Duration::Zero(), PointerChange::HOVER),
        PointerData(0, 0, Duration::Zero(), PointerChange::HOVER),
        PointerData(0, 0, Duration::Zero(), PointerChange::REMOVE),
        PointerData(0, 0, Duration::Zero(), PointerChange::ADD),
        PointerData(0, 0, Duration::Zero(), PointerChange::HOVER),
    });

    std::vector<std::shared_ptr<PointerEvent>> pointerRouterEvents;
    PointerRoute route = {
        0, [&pointerRouterEvents](const std::shared_ptr<PointerEvent> event) {
            pointerRouterEvents.push_back(event);
        }};
    binding->pointerRouter.addGlobalRoute(route);

    std::vector<std::shared_ptr<PointerEvent>> events;
    binding->onHandleEvent = [&events](std::shared_ptr<PointerEvent> event) {
        events.push_back(event);
    };
    auto cb = binding->getPlatformDispatcher().onPointerDataPacket();
    if (cb) {
        cb(packet);
    }
    ASSERT_EQ(events.size(), static_cast<size_t>(3));
    EXPECT_TRUE(events[0]->getType() == PointerEventType::kPointerHover ||
                events[0]->getType() == PointerEventType::kTransPointerHover);
    EXPECT_TRUE(events[1]->getType() == PointerEventType::kPointerHover ||
                events[1]->getType() == PointerEventType::kTransPointerHover);
    EXPECT_TRUE(events[2]->getType() == PointerEventType::kPointerHover ||
                events[2]->getType() == PointerEventType::kTransPointerHover);
    ASSERT_EQ(pointerRouterEvents.size(), static_cast<size_t>(6));
    EXPECT_TRUE(pointerRouterEvents[0]->getType() ==
                    PointerEventType::kPointerAdded ||
                pointerRouterEvents[0]->getType() ==
                    PointerEventType::kTransPointerAdded);
    EXPECT_TRUE(pointerRouterEvents[1]->getType() ==
                    PointerEventType::kPointerHover ||
                pointerRouterEvents[1]->getType() ==
                    PointerEventType::kTransPointerHover);
    EXPECT_TRUE(pointerRouterEvents[2]->getType() ==
                    PointerEventType::kPointerHover ||
                pointerRouterEvents[2]->getType() ==
                    PointerEventType::kTransPointerHover);
    EXPECT_TRUE(pointerRouterEvents[3]->getType() ==
                    PointerEventType::kPointerRemoved ||
                pointerRouterEvents[3]->getType() ==
                    PointerEventType::kTransPointerRemoved);
    EXPECT_TRUE(pointerRouterEvents[4]->getType() ==
                    PointerEventType::kPointerAdded ||
                pointerRouterEvents[4]->getType() ==
                    PointerEventType::kTransPointerAdded);
    EXPECT_TRUE(pointerRouterEvents[5]->getType() ==
                    PointerEventType::kPointerHover ||
                pointerRouterEvents[5]->getType() ==
                    PointerEventType::kTransPointerHover);
    binding->pointerRouter.removeGlobalRoute(
        route); // avoid affecting other tests.
}

TEST_F(GestureBindingTest, PointerCancelEvents) {
    const PointerDataPacket packet = PointerDataPacket({
        PointerData(0, 0, Duration::Zero(), PointerChange::DOWN),
        PointerData(0, 0, Duration::Zero(), PointerChange::CANCEL),
    });

    std::vector<std::shared_ptr<PointerEvent>> events;
    binding->onHandleEvent = [&events](std::shared_ptr<PointerEvent> event) {
        events.push_back(event);
    };

    auto cb = binding->getPlatformDispatcher().onPointerDataPacket();
    if (cb) {
        cb(packet);
    }
    EXPECT_EQ(events.size(), static_cast<size_t>(2));
    EXPECT_TRUE(events[0]->getType() == PointerEventType::kPointerDown ||
                events[0]->getType() == PointerEventType::kTransPointerDown);
    EXPECT_TRUE(events[1]->getType() == PointerEventType::kPointerCancel ||
                events[1]->getType() == PointerEventType::kTransPointerCancel);
}

TEST_F(GestureBindingTest, CanCancelPointers) {
    const PointerDataPacket packet = PointerDataPacket({
        PointerData(0, 0, Duration::Zero(), PointerChange::DOWN),
        PointerData(0, 0, Duration::Zero(), PointerChange::UP),
    });

    std::vector<std::shared_ptr<PointerEvent>> events;
    binding->onHandleEvent = [&events,
                              this](std::shared_ptr<PointerEvent> event) {
        events.push_back(event);
        if (event->getType() == PointerEventType::kPointerDown ||
            event->getType() == PointerEventType::kTransPointerDown) {
            this->binding->cancelPointer(event->getPointer());
        }
    };
    auto cb = binding->getPlatformDispatcher().onPointerDataPacket();
    if (cb) {
        cb(packet);
    }
    EXPECT_EQ(events.size(), static_cast<size_t>(2));
    EXPECT_TRUE(events[0]->getType() == PointerEventType::kPointerDown ||
                events[0]->getType() == PointerEventType::kTransPointerDown);
    EXPECT_TRUE(events[1]->getType() == PointerEventType::kPointerCancel ||
                events[1]->getType() == PointerEventType::kTransPointerCancel);
}

TEST_F(GestureBindingTest, CanExpandAddAndHoverPointers) {
    const PointerDataPacket packet = PointerDataPacket({
        PointerData(0, 0, Duration::Zero(), PointerChange::ADD,
                    PointerDeviceKind::TOUCH, PointerSignalKind::NONE, 24),
        PointerData(0, 0, Duration::Zero(), PointerChange::HOVER,
                    PointerDeviceKind::TOUCH, PointerSignalKind::NONE, 24),
        PointerData(0, 0, Duration::Zero(), PointerChange::REMOVE,
                    PointerDeviceKind::TOUCH, PointerSignalKind::NONE, 24),
        PointerData(0, 0, Duration::Zero(), PointerChange::ADD,
                    PointerDeviceKind::TOUCH, PointerSignalKind::NONE, 24),
        PointerData(0, 0, Duration::Zero(), PointerChange::HOVER,
                    PointerDeviceKind::TOUCH, PointerSignalKind::NONE, 24),
    });
    std::vector<std::shared_ptr<PointerData>> data;
    for (auto const &d : packet.getData()) {
        data.emplace_back(std::make_shared<PointerData>(d));
    }

    std::vector<std::shared_ptr<PointerEvent>> events =
        PointerEventConverter::expand(
            data, [this](int viewId) { return this->devicePixelRatio; });

    ASSERT_EQ(events.size(), static_cast<size_t>(5));
    EXPECT_TRUE(events[0]->getType() == PointerEventType::kPointerAdded ||
                events[0]->getType() == PointerEventType::kTransPointerAdded);
    EXPECT_TRUE(events[1]->getType() == PointerEventType::kPointerHover ||
                events[1]->getType() == PointerEventType::kTransPointerHover);
    EXPECT_TRUE(events[2]->getType() == PointerEventType::kPointerRemoved ||
                events[2]->getType() == PointerEventType::kTransPointerRemoved);
    EXPECT_TRUE(events[3]->getType() == PointerEventType::kPointerAdded);
    EXPECT_TRUE(events[4]->getType() == PointerEventType::kPointerHover ||
                events[4]->getType() == PointerEventType::kTransPointerHover);
}

TEST_F(GestureBindingTest, CanHandleMalformedScrollingEvent) {
    // Test initial packet with a valid PointerAddedEvent.
    PointerDataPacket packet = PointerDataPacket({
        PointerData(0, 0, Duration::Zero(), PointerChange::ADD,
                    PointerDeviceKind::TOUCH, PointerSignalKind::NONE, 24),
    });
    std::vector<std::shared_ptr<PointerData>> data;
    for (auto const &d : packet.getData()) {
        data.emplace_back(std::make_shared<PointerData>(d));
    }
    std::vector<std::shared_ptr<PointerEvent>> events =
        PointerEventConverter::expand(
            data, [this](int viewId) { return this->devicePixelRatio; });
    ASSERT_EQ(events.size(), static_cast<size_t>(1));
    EXPECT_TRUE(events[0]->getType() == PointerEventType::kPointerAdded);

    // Test packet with malformed scroll events.
    data.clear();
    packet = PointerDataPacket({
        CreateScrollPointerData(PointerSignalKind::SCROLL, 24, INFINITY, 10),
        CreateScrollPointerData(PointerSignalKind::SCROLL, 24, NAN, 10),
        CreateScrollPointerData(PointerSignalKind::SCROLL, 24, -INFINITY, 10),
        CreateScrollPointerData(PointerSignalKind::SCROLL, 24, INFINITY, 10),
        CreateScrollPointerData(PointerSignalKind::SCROLL, 24, NAN, 10),
        CreateScrollPointerData(PointerSignalKind::SCROLL, 24, -INFINITY, 10),
    });
    for (auto const &d : packet.getData()) {
        data.emplace_back(std::make_shared<PointerData>(d));
    }
    events = PointerEventConverter::expand(
        data, [this](int viewId) { return this->devicePixelRatio; });
    EXPECT_EQ(events.size(), static_cast<size_t>(0));

    // Test packet with a valid scroll event.
    data.clear();
    packet = PointerDataPacket({
        CreateScrollPointerData(PointerSignalKind::SCROLL, 24, 10, 10),
    });
    for (auto const &d : packet.getData()) {
        data.emplace_back(std::make_shared<PointerData>(d));
    }
    events = PointerEventConverter::expand(
        data, [this](int viewId) { return this->devicePixelRatio; });
    ASSERT_EQ(events.size(), static_cast<size_t>(1));
    EXPECT_TRUE(events[0]->getType() == PointerEventType::kPointerScroll ||
                events[0]->getType() == PointerEventType::kTransPointerScroll);

    // Make sure PointerEventConverter returns none when device pixel ratio is
    // invalid.
    events = PointerEventConverter::expand(data, [](int viewId) { return 0; });
    EXPECT_EQ(events.size(), static_cast<size_t>(0));
}

TEST_F(GestureBindingTest, CanExpandPointerScrollEvents) {
    // Create a PointerDataPacket with a PointerAddedEvent and a
    // PointerScrollEvent.
    PointerDataPacket packet = PointerDataPacket({
        PointerData(0, 0, Duration::Zero(), PointerChange::ADD,
                    PointerDeviceKind::TOUCH, PointerSignalKind::NONE),
        PointerData(0, 0, Duration::Zero(), PointerChange::HOVER,
                    PointerDeviceKind::TOUCH, PointerSignalKind::SCROLL),
    });

    // Convert PointerData to shared_ptr for PointerEventConverter.
    std::vector<std::shared_ptr<PointerData>> data;
    for (auto const &d : packet.getData()) {
        data.emplace_back(std::make_shared<PointerData>(d));
    }

    // Expand the PointerData into PointerEvents.
    std::vector<std::shared_ptr<PointerEvent>> events =
        PointerEventConverter::expand(
            data, [this](int viewId) { return this->devicePixelRatio; });

    // Verify the results.
    ASSERT_EQ(events.size(), static_cast<size_t>(2));
    EXPECT_TRUE(events[0]->getType() == PointerEventType::kPointerAdded);
    EXPECT_TRUE(events[1]->getType() == PointerEventType::kPointerScroll ||
                events[1]->getType() == PointerEventType::kTransPointerScroll);
}

TEST_F(GestureBindingTest,
       ShouldSynthesizeKPrimaryButtonForTouchWhenNoButtonIsSet) {
    const Offset location = Offset(10.0f, 10.0f) * devicePixelRatio;

    // Create a PointerDataPacket with various pointer changes.
    PointerDataPacket packet = PointerDataPacket({
        CreatePointerDataWithPosition(PointerChange::ADD, location.dx(),
                                      location.dy()),
        CreatePointerDataWithPosition(PointerChange::HOVER, location.dx(),
                                      location.dy()),
        CreatePointerDataWithPosition(PointerChange::DOWN, location.dx(),
                                      location.dy()),
        CreatePointerDataWithPosition(PointerChange::MOVE, location.dx(),
                                      location.dy()),
        CreatePointerDataWithPosition(PointerChange::UP, location.dx(),
                                      location.dy()),
    });

    // Convert PointerData to shared_ptr for PointerEventConverter.
    std::vector<std::shared_ptr<PointerData>> data;
    for (auto const &d : packet.getData()) {
        data.emplace_back(std::make_shared<PointerData>(d));
    }

    // Expand the PointerData into PointerEvents.
    std::vector<std::shared_ptr<PointerEvent>> events =
        PointerEventConverter::expand(
            data, [this](int viewId) { return this->devicePixelRatio; });

    // Verify the results.
    ASSERT_EQ(events.size(), static_cast<size_t>(5));

    EXPECT_TRUE(events[0]->getType() == PointerEventType::kPointerAdded);
    EXPECT_EQ(events[0]->getButtons(), 0);

    EXPECT_TRUE(events[1]->getType() == PointerEventType::kPointerHover ||
                events[1]->getType() == PointerEventType::kTransPointerHover);
    EXPECT_EQ(events[1]->getButtons(), 0);

    EXPECT_TRUE(events[2]->getType() == PointerEventType::kPointerDown ||
                events[2]->getType() == PointerEventType::kTransPointerDown);
    EXPECT_EQ(events[2]->getButtons(), kPrimaryButton);

    EXPECT_TRUE(events[3]->getType() == PointerEventType::kPointerMove ||
                events[3]->getType() == PointerEventType::kTransPointerMove);
    EXPECT_EQ(events[3]->getButtons(), kPrimaryButton);

    EXPECT_TRUE(events[4]->getType() == PointerEventType::kPointerUp ||
                events[4]->getType() == PointerEventType::kTransPointerUp);
    EXPECT_EQ(events[4]->getButtons(), 0);
}

TEST_F(GestureBindingTest,
       ShouldNotSynthesizeKPrimaryButtonForTouchWhenButtonIsSet) {
    const Offset location = Offset(10.0f, 10.0f) * devicePixelRatio;

    // Create a PointerDataPacket with various pointer changes.
    PointerDataPacket packet = PointerDataPacket({
        CreatePointerDataWithPosition(PointerChange::ADD, location.dx(),
                                      location.dy()),
        CreatePointerDataWithPosition(PointerChange::HOVER, location.dx(),
                                      location.dy()),
        CreatePointerDataWithPosition(PointerChange::DOWN, location.dx(),
                                      location.dy(), kSecondaryButton),
        CreatePointerDataWithPosition(PointerChange::MOVE, location.dx(),
                                      location.dy(), kSecondaryButton),
        CreatePointerDataWithPosition(PointerChange::UP, location.dx(),
                                      location.dy()),
    });

    // Convert PointerData to shared_ptr for PointerEventConverter.
    std::vector<std::shared_ptr<PointerData>> data;
    for (auto const &d : packet.getData()) {
        data.emplace_back(std::make_shared<PointerData>(d));
    }

    // Expand the PointerData into PointerEvents.
    std::vector<std::shared_ptr<PointerEvent>> events =
        PointerEventConverter::expand(
            data, [this](int viewId) { return this->devicePixelRatio; });

    // Verify the results.
    ASSERT_EQ(events.size(), static_cast<size_t>(5));

    // Check PointerAddedEvent.
    EXPECT_TRUE(events[0]->getType() == PointerEventType::kPointerAdded);
    EXPECT_EQ(events[0]->getButtons(), 0);

    // Check PointerHoverEvent.
    EXPECT_TRUE(events[1]->getType() == PointerEventType::kPointerHover ||
                events[1]->getType() == PointerEventType::kTransPointerHover);
    EXPECT_EQ(events[1]->getButtons(), 0);

    // Check PointerDownEvent.
    EXPECT_TRUE(events[2]->getType() == PointerEventType::kPointerDown ||
                events[2]->getType() == PointerEventType::kTransPointerDown);
    EXPECT_EQ(events[2]->getButtons(), kSecondaryButton);

    // Check PointerMoveEvent.
    EXPECT_TRUE(events[3]->getType() == PointerEventType::kPointerMove ||
                events[3]->getType() == PointerEventType::kTransPointerMove);
    EXPECT_EQ(events[3]->getButtons(), kSecondaryButton);

    // Check PointerUpEvent.
    EXPECT_TRUE(events[4]->getType() == PointerEventType::kPointerUp ||
                events[4]->getType() == PointerEventType::kTransPointerUp);
    EXPECT_EQ(events[4]->getButtons(), 0);
}

TEST_F(GestureBindingTest,
       ShouldSynthesizeKPrimaryButtonForStylusWhenNoButtonIsSet) {
    const Offset location = Offset(10.0f, 10.0f) * devicePixelRatio;

    // Test for both stylus and inverted stylus.
    for (const PointerDeviceKind kind :
         {PointerDeviceKind::STYLUS, PointerDeviceKind::INVERTEDSTYLUS}) {
        // Create a PointerDataPacket with various pointer changes.
        PointerDataPacket packet = PointerDataPacket({
            CreatePointerDataWithPosition(PointerChange::ADD, location.dx(),
                                          location.dy(), 0, kind),
            CreatePointerDataWithPosition(PointerChange::HOVER, location.dx(),
                                          location.dy(), 0, kind),
            CreatePointerDataWithPosition(PointerChange::DOWN, location.dx(),
                                          location.dy(), 0, kind),
            CreatePointerDataWithPosition(PointerChange::MOVE, location.dx(),
                                          location.dy(), kSecondaryButton,
                                          kind),
            CreatePointerDataWithPosition(PointerChange::UP, location.dx(),
                                          location.dy(), 0, kind),
        });

        // Convert PointerData to shared_ptr for PointerEventConverter.
        std::vector<std::shared_ptr<PointerData>> data;
        for (auto const &d : packet.getData()) {
            data.emplace_back(std::make_shared<PointerData>(d));
        }

        // Expand the PointerData into PointerEvents.
        std::vector<std::shared_ptr<PointerEvent>> events =
            PointerEventConverter::expand(
                data, [this](int viewId) { return this->devicePixelRatio; });

        // Verify the results.
        ASSERT_EQ(events.size(), static_cast<size_t>(5));

        // Check PointerAddedEvent.
        EXPECT_TRUE(events[0]->getType() == PointerEventType::kPointerAdded);
        EXPECT_EQ(events[0]->getButtons(), 0);

        // Check PointerHoverEvent.
        EXPECT_TRUE(events[1]->getType() == PointerEventType::kPointerHover ||
                    events[1]->getType() ==
                        PointerEventType::kTransPointerHover);
        EXPECT_EQ(events[1]->getButtons(), 0);

        // Check PointerDownEvent.
        EXPECT_TRUE(events[2]->getType() == PointerEventType::kPointerDown ||
                    events[2]->getType() ==
                        PointerEventType::kTransPointerDown);
        EXPECT_EQ(events[2]->getButtons(), kPrimaryButton);

        // Check PointerMoveEvent.
        EXPECT_TRUE(events[3]->getType() == PointerEventType::kPointerMove ||
                    events[3]->getType() ==
                        PointerEventType::kTransPointerMove);
        EXPECT_EQ(events[3]->getButtons(), kSecondaryButton);

        // Check PointerUpEvent.
        EXPECT_TRUE(events[4]->getType() == PointerEventType::kPointerUp ||
                    events[4]->getType() == PointerEventType::kTransPointerUp);
        EXPECT_EQ(events[4]->getButtons(), 0);
    }
}

TEST_F(GestureBindingTest, ShouldNotSynthesizeKPrimaryButtonForMouse) {
    const Offset location = Offset(10.0f, 10.0f) * devicePixelRatio;

    // Test for mouse device.
    for (const PointerDeviceKind kind : {PointerDeviceKind::MOUSE}) {
        // Create a PointerDataPacket with various pointer changes.
        PointerDataPacket packet = PointerDataPacket({
            CreatePointerDataWithPosition(PointerChange::ADD, location.dx(),
                                          location.dy(), 0, kind),
            CreatePointerDataWithPosition(PointerChange::HOVER, location.dx(),
                                          location.dy(), 0, kind),
            CreatePointerDataWithPosition(PointerChange::DOWN, location.dx(),
                                          location.dy(), kMiddleMouseButton,
                                          kind),
            CreatePointerDataWithPosition(
                PointerChange::MOVE, location.dx(), location.dy(),
                kMiddleMouseButton | kSecondaryMouseButton, kind),
            CreatePointerDataWithPosition(PointerChange::UP, location.dx(),
                                          location.dy(), 0, kind),
        });

        // Convert PointerData to shared_ptr for PointerEventConverter.
        std::vector<std::shared_ptr<PointerData>> data;
        for (auto const &d : packet.getData()) {
            data.emplace_back(std::make_shared<PointerData>(d));
        }

        // Expand the PointerData into PointerEvents.
        std::vector<std::shared_ptr<PointerEvent>> events =
            PointerEventConverter::expand(
                data, [this](int viewId) { return this->devicePixelRatio; });

        // Verify the results.
        ASSERT_EQ(events.size(), static_cast<size_t>(5));

        // Check PointerAddedEvent.
        EXPECT_TRUE(events[0]->getType() == PointerEventType::kPointerAdded);
        EXPECT_EQ(events[0]->getButtons(), 0);

        // Check PointerHoverEvent.
        EXPECT_TRUE(events[1]->getType() == PointerEventType::kPointerHover ||
                    events[1]->getType() ==
                        PointerEventType::kTransPointerHover);
        EXPECT_EQ(events[1]->getButtons(), 0);

        // Check PointerDownEvent.
        EXPECT_TRUE(events[2]->getType() == PointerEventType::kPointerDown ||
                    events[2]->getType() ==
                        PointerEventType::kTransPointerDown);
        EXPECT_EQ(events[2]->getButtons(), kMiddleMouseButton);

        // Check PointerMoveEvent.
        EXPECT_TRUE(events[3]->getType() == PointerEventType::kPointerMove ||
                    events[3]->getType() ==
                        PointerEventType::kTransPointerMove);
        EXPECT_EQ(events[3]->getButtons(),
                  kMiddleMouseButton | kSecondaryMouseButton);

        // Check PointerUpEvent.
        EXPECT_TRUE(events[4]->getType() == PointerEventType::kPointerUp ||
                    events[4]->getType() == PointerEventType::kTransPointerUp);
        EXPECT_EQ(events[4]->getButtons(), 0);
    }
}

TEST_F(GestureBindingTest, PointerPanZoomEvents) {
    // Create a PointerDataPacket with pan/zoom events.
    const PointerDataPacket packet = PointerDataPacket({
        PointerData(0, 0, Duration::Zero(), PointerChange::PANZOOMSTART),
        PointerData(0, 0, Duration::Zero(), PointerChange::PANZOOMUPDATE),
        PointerData(0, 0, Duration::Zero(), PointerChange::PANZOOMEND),
    });

    // Convert PointerData to shared_ptr for PointerEventConverter.
    std::vector<std::shared_ptr<PointerData>> data;
    for (auto const &d : packet.getData()) {
        data.emplace_back(std::make_shared<PointerData>(d));
    }

    // List to store the generated PointerEvents.
    std::vector<std::shared_ptr<PointerEvent>> events;

    // Set up the event handler to capture the generated events.
    binding->onHandleEvent = [&events](std::shared_ptr<PointerEvent> event) {
        events.push_back(event);
    };

    // Trigger the platform dispatcher to process the PointerDataPacket.
    auto cb = binding->getPlatformDispatcher().onPointerDataPacket();
    if (cb) {
        cb(packet);
    }

    // Verify the results.
    ASSERT_EQ(events.size(), static_cast<size_t>(3));
    EXPECT_TRUE(
        events[0]->getType() == PointerEventType::kPointerPanZoomStart ||
        events[0]->getType() == PointerEventType::kTransPointerPanZoomStart);
    EXPECT_TRUE(
        events[1]->getType() == PointerEventType::kPointerPanZoomUpdate ||
        events[1]->getType() == PointerEventType::kTransPointerPanZoomUpdate);
    EXPECT_TRUE(events[2]->getType() == PointerEventType::kPointerPanZoomEnd ||
                events[2]->getType() ==
                    PointerEventType::kTransPointerPanZoomEnd);
}

TEST_F(GestureBindingTest, ErrorHandling) {
    GTEST_SKIP() << "try-catch is not enabled in this test yet";
}

TEST_F(GestureBindingTest, ProcessesViewIDs) {
    const int64_t startID = 987654;
    const std::vector<PointerData> data = {
        PointerData(startID, 0, Duration::Zero(), PointerChange::CANCEL),
        PointerData(startID + 1, 0, Duration::Zero(), PointerChange::ADD),
        PointerData(startID + 2, 0, Duration::Zero(), PointerChange::REMOVE),
        PointerData(startID + 3, 0, Duration::Zero(), PointerChange::HOVER),
        PointerData(startID + 4, 0, Duration::Zero(), PointerChange::DOWN),
        PointerData(startID + 5, 0, Duration::Zero(), PointerChange::MOVE),
        PointerData(startID + 6, 0, Duration::Zero(), PointerChange::UP),
        PointerData(startID + 7, 0, Duration::Zero(),
                    PointerChange::PANZOOMSTART),
        PointerData(startID + 8, 0, Duration::Zero(),
                    PointerChange::PANZOOMUPDATE),
        PointerData(startID + 9, 0, Duration::Zero(),
                    PointerChange::PANZOOMEND),
    };

    std::vector<int64_t> viewIds;
    auto devicePixelRatioGetter = [&viewIds](int64_t viewId) -> double {
        viewIds.push_back(viewId);
        return static_cast<double>(viewId) / 10.0;
    };

    // Convert PointerData to shared_ptr for PointerEventConverter.
    std::vector<std::shared_ptr<PointerData>> pointerData;
    for (auto const &d : data) {
        pointerData.emplace_back(std::make_shared<PointerData>(d));
    }

    // Expand the PointerData into PointerEvents.
    std::vector<std::shared_ptr<PointerEvent>> events =
        PointerEventConverter::expand(pointerData, devicePixelRatioGetter);

    // Generate the expected view IDs.
    std::vector<int64_t> expectedViewIds;
    for (int64_t i = 0; i < 10; ++i) {
        expectedViewIds.push_back(startID + i);
    }

    // Verify the results.
    EXPECT_EQ(viewIds, expectedViewIds);
    ASSERT_EQ(events.size(), static_cast<size_t>(10));

    // Check the view IDs of the generated events.
    std::vector<int64_t> eventViewIds;
    for (auto const &event : events) {
        eventViewIds.push_back(event->getViewId());
    }
    EXPECT_EQ(eventViewIds, expectedViewIds);
}

} // namespace keels
