#include <gtest/gtest.h>
#include "flutter/lib/gestures/gesture_binding.h"
#include "flutter/lib/gestures/converter.h"
#include "flutter/lib/scheduler/binding.h"
#include "flutter/lib/ui/pointer.h"
#include <memory>

namespace keels {

class TestGestureFlutterBinding : public virtual BindingBase, public GestureBinding, public SchedulerBinding {
public:
    // The singleton instance of this object.
    //
    void initInstances() {
        // GestureBinding::initInstances();
        // SchedulerBinding::initInstances();
    }

    // Provides access to the features exposed by this class. The binding must
    // be initialized before using this getter; this is typically done by calling
    // TestGestureFlutterBinding::EnsureInitialized().
    static TestGestureFlutterBinding* GetInstance() {
        if (!_instance) {
            _instance = new TestGestureFlutterBinding();
        }
        return BindingBase::checkInstance<TestGestureFlutterBinding>(_instance);
    }

    // Returns an instance of the [TestGestureFlutterBinding], creating and
    // initializing it if necessary.
    static TestGestureFlutterBinding* EnsureInitialized() {
        if (!_instance) {
            _instance = GetInstance();
        }
        return _instance;
    }

    std::function<void(std::shared_ptr<PointerEvent>)> onHandlePointerEvent;

    void HandlePointerEvent(std::shared_ptr<PointerEvent> event) {
        if (onHandlePointerEvent) {
            onHandlePointerEvent(event);
        }
        handlePointerEvent(event);
    }

    std::function<void(std::shared_ptr<PointerEvent>)> onHandleEvent;

    void HandleEvent(std::shared_ptr<PointerEvent> event, const HitTestEntry& entry) {
        handleEvent(event, entry);
        if (onHandleEvent) {
            onHandleEvent(event);
        }
    }

private:
    static TestGestureFlutterBinding* _instance;
};

TestGestureFlutterBinding* TestGestureFlutterBinding::_instance = nullptr;

class GestureBindingTest : public ::testing::Test {
protected:
    void SetUp() override {
        binding = TestGestureFlutterBinding::EnsureInitialized();
    }

    void TearDown() override {}

    TestGestureFlutterBinding* binding;
};

// TODO depend on platform._views values.
// TEST_F(GestureBindingTest, PointerTapEvents) {
//     const PointerDataPacket packet = PointerDataPacket({
//         PointerData(0, 0, Duration::Zero(), PointerChange::DOWN),
//         PointerData(0, 0, Duration::Zero(), PointerChange::UP),
//     });

//     std::vector<std::shared_ptr<PointerEvent>> events;
//     binding->onHandleEvent = [&events](std::shared_ptr<PointerEvent> event) {
//         events.push_back(event);
//     };
//     auto cb = binding->getPlatformDispatcher().onPointerDataPacket();
//     if (cb) {
//         cb(packet);
//     }
//     EXPECT_EQ(events.size(), static_cast<size_t>(2));
//     EXPECT_EQ(events[0]->getType(), PointerEventType::kPointerDown);
//     EXPECT_EQ(events[1]->getType(), PointerEventType::kPointerUp);
// }

// TEST_F(GestureBindingTest, PointerMoveEvents) {
//     const PointerDataPacket packet = PointerDataPacket({
//         PointerData(0, 0, Duration::Zero(), PointerChange::DOWN),
//         PointerData(0, 0, Duration::Zero(), PointerChange::MOVE),
//         PointerData(0, 0, Duration::Zero(), PointerChange::UP),
//     });

//     std::vector<std::shared_ptr<PointerEvent>> events;
//     binding->onHandleEvent = [&events](std::shared_ptr<PointerEvent> event, std::shared_ptr<HitTestEntry> entry) {
//         events.push_back(event);
//     };

//     binding->platformDispatcher().OnPointerDataPacket(&packet);
//     EXPECT_EQ(events.size(), 3);
//     EXPECT_TRUE(dynamic_cast<PointerDownEvent*>(events[0].get()) != nullptr);
//     EXPECT_TRUE(dynamic_cast<PointerMoveEvent*>(events[1].get()) != nullptr);
//     EXPECT_TRUE(dynamic_cast<PointerUpEvent*>(events[2].get()) != nullptr);
// }

// TEST_F(GestureBindingTest, PointerHoverEvents) {
//     const PointerDataPacket packet = PointerDataPacket({
//         PointerData(0, 0, Duration::Zero(), PointerChange::ADD),
//         PointerData(0, 0, Duration::Zero(), PointerChange::HOVER),

//         PointerData(0, 0, Duration::Zero(), PointerChange::HOVER),
//         PointerData(0, 0, Duration::Zero(), PointerChange::REMOVE),
//         PointerData(0, 0, Duration::Zero(), PointerChange::ADD),
//         PointerData(0, 0, Duration::Zero(), PointerChange::HOVER),
//     });

//     std::vector<std::shared_ptr<PointerEvent>> pointerRouterEvents;
//     binding->pointerRouter().AddGlobalRoute([&pointerRouterEvents](std::shared_ptr<PointerEvent> event) {
//         pointerRouterEvents.push_back(event);
//     });

//     std::vector<std::shared_ptr<PointerEvent>> events;
//     binding->onHandleEvent = [&events](std::shared_ptr<PointerEvent> event, std::shared_ptr<HitTestEntry> entry) {
//         events.push_back(event);
//     };

//     binding->platformDispatcher().OnPointerDataPacket(&packet);
//     EXPECT_EQ(events.size(), 3);
//     EXPECT_TRUE(dynamic_cast<PointerHoverEvent*>(events[0].get()) != nullptr);
//     EXPECT_TRUE(dynamic_cast<PointerHoverEvent*>(events[1].get()) != nullptr);
//     EXPECT_TRUE(dynamic_cast<PointerHoverEvent*>(events[2].get()) != nullptr);
//     EXPECT_EQ(pointerRouterEvents.size(), 6);
//     EXPECT_TRUE(dynamic_cast<PointerAddedEvent*>(pointerRouterEvents[0].get()) != nullptr);
//     EXPECT_TRUE(dynamic_cast<PointerHoverEvent*>(pointerRouterEvents[1].get()) != nullptr);
//     EXPECT_TRUE(dynamic_cast<PointerHoverEvent*>(pointerRouterEvents[2].get()) != nullptr);
//     EXPECT_TRUE(dynamic_cast<PointerRemovedEvent*>(pointerRouterEvents[3].get()) != nullptr);
//     EXPECT_TRUE(dynamic_cast<PointerAddedEvent*>(pointerRouterEvents[4].get()) != nullptr);
//     EXPECT_TRUE(dynamic_cast<PointerHoverEvent*>(pointerRouterEvents[5].get()) != nullptr);
// }

// TEST_F(GestureBindingTest, PointerCancelEvents) {
//     const PointerDataPacket packet = PointerDataPacket({
//         PointerData(0, 0, Duration::Zero(), PointerChange::DOWN),
//         PointerData(0, 0, Duration::Zero(), PointerChange::CANCEL),
//     });

//     std::vector<std::shared_ptr<PointerEvent>> events;
//     binding->onHandleEvent = [&events](std::shared_ptr<PointerEvent> event, std::shared_ptr<HitTestEntry> entry) {
//         events.push_back(event);
//     };

//     binding->platformDispatcher().OnPointerDataPacket(&packet);
//     EXPECT_EQ(events.size(), 2);
//     EXPECT_TRUE(dynamic_cast<PointerDownEvent*>(events[0].get()) != nullptr);
//     EXPECT_TRUE(dynamic_cast<PointerCancelEvent*>(events[1].get()) != nullptr);
// }

// TEST_F(GestureBindingTest, CanCancelPointers) {
//     const PointerDataPacket packet = PointerDataPacket({
//         PointerData(0, 0, Duration::Zero(), PointerChange::DOWN),
//         PointerData(0, 0, Duration::Zero(), PointerChange::UP),
//     });

//     std::vector<std::shared_ptr<PointerEvent>> events;
//     binding->onHandlePointerEvent = [&events, this](std::shared_ptr<PointerEvent> event) {
//         events.push_back(event);
//         if (dynamic_cast<PointerDownEvent*>(event.get())) {
//             binding->CancelPointer(event->GetPointer());
//         }
//     };

//     binding->platformDispatcher().OnPointerDataPacket(&packet);
//     EXPECT_EQ(events.size(), 2);
//     EXPECT_TRUE(dynamic_cast<PointerDownEvent*>(events[0].get()) != nullptr);
//     EXPECT_TRUE(dynamic_cast<PointerCancelEvent*>(events[1].get()) != nullptr);
// }

// TEST_F(GestureBindingTest, CanExpandAddAndHoverPointers) {
//     const int startID = 987654;
//     const std::vector<PointerData> data = {
//         PointerData(startID + 0, PointerChange::CANCEL),
//         PointerData(startID + 1, PointerChange::ADD),
//         PointerData(startID + 2, PointerChange::REMOVE),
//         PointerData(startID + 3, PointerChange::HOVER),
//         PointerData(startID + 4, PointerChange::DOWN),
//         PointerData(startID + 5, PointerChange::MOVE),
//         PointerData(startID + 6, PointerChange::UP),
//         PointerData(startID + 7, PointerChange::PANZOOMSTART),
//         PointerData(startID + 8, PointerChange::PANZOOMUPDATE),
//         PointerData(startID + 9, PointerChange::PANZOOMEND),
//     };

//     const std::vector<PointerData> packet_data = data;
//     const PointerDataPacket packet(packet_data);

//     std::vector<int> viewIds;
//     auto devicePixelRatioGetter = [&viewIds](int viewId) {
//         viewIds.push_back(viewId);
//         return static_cast<double>(viewId) / 10.0;
//     };

//     std::vector<std::shared_ptr<PointerEvent>> events;
//     PointerEventConverter::Expand(packet_data, devicePixelRatioGetter, &events);

//     std::vector<int> expectedViewIds(10);
//     for (int i = 0; i < 10; ++i) {
//         expectedViewIds[i] = startID + i;
//     }

//     EXPECT_EQ(viewIds, expectedViewIds);
//     EXPECT_EQ(events.size(), 10);
//     for (int i = 0; i < 10; ++i) {
//         EXPECT_EQ(events[i]->GetViewId(), expectedViewIds[i]);
//     }
// }

// TEST_F(GestureBindingTest, CanHandleMalformedScrollingEvent) {
//     PointerDataPacket packet = PointerDataPacket({
//         PointerData(24, PointerChange::ADD),
//     });

//     std::vector<std::shared_ptr<PointerEvent>> events;
//     PointerEventConverter::Expand(packet.data(), [&packet](int viewId) { return packet.data()[0].devicePixelRatio; }, &events);

//     EXPECT_EQ(events.size(), 1);
//     EXPECT_TRUE(dynamic_cast<PointerAddedEvent*>(events[0].get()) != nullptr);

//     // Send packet contains malformed scroll events.
//     packet = PointerDataPacket({
//         PointerData(PointerSignalKind::kScroll, 24, std::numeric_limits<double>::infinity(), 10),
//         PointerData(PointerSignalKind::kScroll, 24, std::numeric_limits<double>::quiet_NaN(), 10),
//         PointerData(PointerSignalKind::kScroll, 24, std::numeric_limits<double>::lowest(), 10),
//         PointerData(PointerSignalKind::kScroll, 24, 10, std::numeric_limits<double>::infinity()),
//         PointerData(PointerSignalKind::kScroll, 24, 10, std::numeric_limits<double>::quiet_NaN()),
//         PointerData(PointerSignalKind::kScroll, 24, 10, std::numeric_limits<double>::lowest()),
//     });

//     PointerEventConverter::Expand(packet.data(), [&packet](int viewId) { return packet.data()[0].devicePixelRatio; }, &events);
//     EXPECT_EQ(events.size(), 0);

//     // Send packet with a valid scroll event.
//     packet = PointerDataPacket({
//         PointerData(PointerSignalKind::kScroll, 24, 10, 10),
//     });

//     // Make sure PointerEventConverter can expand when device pixel ratio is valid.
//     PointerEventConverter::Expand(packet.data(), [&packet](int viewId) { return packet.data()[0].devicePixelRatio; }, &events);
//     EXPECT_EQ(events.size(), 1);
//     EXPECT_TRUE(dynamic_cast<PointerScrollEvent*>(events[0].get()) != nullptr);

//     // Make sure PointerEventConverter returns none when device pixel ratio is invalid.
//     PointerEventConverter::Expand(packet.data(), [](int viewId) { return 0; }, &events);
//     EXPECT_EQ(events.size(), 0);
// }

// TEST_F(GestureBindingTest, CanExpandPointerScrollEvents) {
//     const PointerDataPacket packet = PointerDataPacket({
//         PointerData(0, 0, Duration::Zero(), PointerChange::ADD),
//         PointerData(0, 0, Duration::Zero(), PointerChange::HOVER, PointerSignalKind::kScroll),
//     });

//     std::vector<std::shared_ptr<PointerEvent>> events;
//     PointerEventConverter::Expand(packet.data(), [&packet](int viewId) { return packet.data()[0].devicePixelRatio; }, &events);

//     EXPECT_EQ(events.size(), 2);
//     EXPECT_TRUE(dynamic_cast<PointerAddedEvent*>(events[0].get()) != nullptr);
//     EXPECT_TRUE(dynamic_cast<PointerScrollEvent*>(events[1].get()) != nullptr);
// }

// TEST_F(GestureBindingTest, ShouldSynthesizeKPrimaryButtonForTouchWhenNoButtonIsSet) {
//     const double devicePixelRatio = 2.5;
//     const Offset location = Offset(10.0, 10.0) * devicePixelRatio;

//     const PointerDataPacket packet = PointerDataPacket({
//         PointerData(location.dx, location.dy, PointerChange::ADD),
//         PointerData(location.dx, location.dy, PointerChange::HOVER),
//         PointerData(location.dx, location.dy, PointerChange::DOWN),
//         PointerData(location.dx, location.dy, PointerChange::MOVE),
//         PointerData(location.dx, location.dy, PointerChange::UP),
//     });

//     std::vector<std::shared_ptr<PointerEvent>> events;
//     PointerEventConverter::Expand(packet.data(), [&packet](int viewId) { return packet.data()[0].devicePixelRatio; }, &events);

//     EXPECT_EQ(events.size(), 5);
//     EXPECT_TRUE(dynamic_cast<PointerAddedEvent*>(events[0].get()) != nullptr);
//     EXPECT_EQ(events[0]->GetButtons(), 0);
//     EXPECT_TRUE(dynamic_cast<PointerHoverEvent*>(events[1].get()) != nullptr);
//     EXPECT_EQ(events[1]->GetButtons(), 0);
//     EXPECT_TRUE(dynamic_cast<PointerDownEvent*>(events[2].get()) != nullptr);
//     EXPECT_EQ(events[2]->GetButtons(), kPrimaryButton);
//     EXPECT_TRUE(dynamic_cast<PointerMoveEvent*>(events[3].get()) != nullptr);
//     EXPECT_EQ(events[3]->GetButtons(), kPrimaryButton);
//     EXPECT_TRUE(dynamic_cast<PointerUpEvent*>(events[4].get()) != nullptr);
//     EXPECT_EQ(events[4]->GetButtons(), 0);
// }

// TEST_F(GestureBindingTest, ShouldNotSynthesizeKPrimaryButtonForTouchWhenAButtonIsSet) {
//     const double devicePixelRatio = 2.5;
//     const Offset location = Offset(10.0, 10.0) * devicePixelRatio;

//     const PointerDataPacket packet = PointerDataPacket({
//         PointerData(location.dx, location.dy, PointerChange::ADD),
//         PointerData(location.dx, location.dy, PointerChange::HOVER),
//         PointerData(location.dx, location.dy, PointerChange::DOWN, kSecondaryButton),
//         PointerData(location.dx, location.dy, PointerChange::MOVE, kSecondaryButton),
//         PointerData(location.dx, location.dy, PointerChange::UP),
//     });

//     std::vector<std::shared_ptr<PointerEvent>> events;
//     PointerEventConverter::Expand(packet.data(), [&packet](int viewId) { return packet.data()[0].devicePixelRatio; }, &events);

//     EXPECT_EQ(events.size(), 5);
//     EXPECT_TRUE(dynamic_cast<PointerAddedEvent*>(events[0].get()) != nullptr);
//     EXPECT_EQ(events[0]->GetButtons(), 0);
//     EXPECT_TRUE(dynamic_cast<PointerHoverEvent*>(events[1].get()) != nullptr);
//     EXPECT_EQ(events[1]->GetButtons(), 0);
//     EXPECT_TRUE(dynamic_cast<PointerDownEvent*>(events[2].get()) != nullptr);
//     EXPECT_EQ(events[2]->GetButtons(), kSecondaryButton);
//     EXPECT_TRUE(dynamic_cast<PointerMoveEvent*>(events[3].get()) != nullptr);
//     EXPECT_EQ(events[3]->GetButtons(), kSecondaryButton);
//     EXPECT_TRUE(dynamic_cast<PointerUpEvent*>(events[4].get()) != nullptr);
//     EXPECT_EQ(events[4]->GetButtons(), 0);
// }

// TEST_F(GestureBindingTest, ShouldSynthesizeKPrimaryButtonForStylusWhenNoButtonIsSet) {
//     const double devicePixelRatio = 2.5;
//     const Offset location = Offset(10.0, 10.0) * devicePixelRatio;

//     for (const PointerDeviceKind kind : {PointerDeviceKind::kStylus, PointerDeviceKind::kInvertedStylus}) {
//         const PointerDataPacket packet = PointerDataPacket({
//             PointerData(location.dx, location.dy, PointerChange::ADD, kind),
//             PointerData(location.dx, location.dy, PointerChange::HOVER, kind),
//             PointerData(location.dx, location.dy, PointerChange::DOWN, kind),
//             PointerData(location.dx, location.dy, PointerChange::MOVE, kSecondaryStylusButton, kind),
//             PointerData(location.dx, location.dy, PointerChange::UP, kind),
//         });

//         std::vector<std::shared_ptr<PointerEvent>> events;
//         PointerEventConverter::Expand(packet.data(), [&packet](int viewId) { return packet.data()[0].devicePixelRatio; }, &events);

//         EXPECT_EQ(events.size(), 5);
//         EXPECT_TRUE(dynamic_cast<PointerAddedEvent*>(events[0].get()) != nullptr);
//         EXPECT_EQ(events[0]->GetButtons(), 0);
//         EXPECT_TRUE(dynamic_cast<PointerHoverEvent*>(events[1].get()) != nullptr);
//         EXPECT_EQ(events[1]->GetButtons(), 0);
//         EXPECT_TRUE(dynamic_cast<PointerDownEvent*>(events[2].get()) != nullptr);
//         EXPECT_EQ(events[2]->GetButtons(), kPrimaryButton);
//         EXPECT_TRUE(dynamic_cast<PointerMoveEvent*>(events[3].get()) != nullptr);
//         EXPECT_EQ(events[3]->GetButtons(), kSecondaryStylusButton);
//         EXPECT_TRUE(dynamic_cast<PointerUpEvent*>(events[4].get()) != nullptr);
//         EXPECT_EQ(events[4]->GetButtons(), 0);
//     }
// }

// TEST_F(GestureBindingTest, ShouldSynthesizeKPrimaryButtonForUnknownDevicesWhenNoButtonIsSet) {
//     const double devicePixelRatio = 2.5;
//     const Offset location = Offset(10.0, 10.0) * devicePixelRatio;
//     const PointerDeviceKind kind = PointerDeviceKind::kUnknown;

//     const PointerDataPacket packet = PointerDataPacket({
//         PointerData(location.dx, location.dy, PointerChange::ADD, kind),
//         PointerData(location.dx, location.dy, PointerChange::HOVER, kind),
//         PointerData(location.dx, location.dy, PointerChange::DOWN, kind),
//         PointerData(location.dx, location.dy, PointerChange::MOVE, kSecondaryButton, kind),
//         PointerData(location.dx, location.dy, PointerChange::UP, kind),
//     });

//     std::vector<std::shared_ptr<PointerEvent>> events;
//     PointerEventConverter::Expand(packet.data(), [&packet](int viewId) { return packet.data()[0].devicePixelRatio; }, &events);

//     EXPECT_EQ(events.size(), 5);
//     EXPECT_TRUE(dynamic_cast<PointerAddedEvent*>(events[0].get()) != nullptr);
//     EXPECT_EQ(events[0]->GetButtons(), 0);
//     EXPECT_TRUE(dynamic_cast<PointerHoverEvent*>(events[1].get()) != nullptr);
//     EXPECT_EQ(events[1]->GetButtons(), 0);
//     EXPECT_TRUE(dynamic_cast<PointerDownEvent*>(events[2].get()) != nullptr);
//     EXPECT_EQ(events[2]->GetButtons(), kPrimaryButton);
//     EXPECT_TRUE(dynamic_cast<PointerMoveEvent*>(events[3].get()) != nullptr);
//     EXPECT_EQ(events[3]->GetButtons(), kSecondaryButton);
//     EXPECT_TRUE(dynamic_cast<PointerUpEvent*>(events[4].get()) != nullptr);
//     EXPECT_EQ(events[4]->GetButtons(), 0);
// }

// TEST_F(GestureBindingTest, ShouldNotSynthesizeKPrimaryButtonForMouse) {
//     const double devicePixelRatio = 2.5;
//     const Offset location = Offset(10.0, 10.0) * devicePixelRatio;

//     for (const PointerDeviceKind kind : {PointerDeviceKind::kMouse}) {
//         const PointerDataPacket packet = PointerDataPacket({
//             PointerData(location.dx, location.dy, PointerChange::ADD, kind),
//             PointerData(location.dx, location.dy, PointerChange::HOVER, kind),
//             PointerData(location.dx, location.dy, PointerChange::DOWN, kind, kMiddleMouseButton),
//             PointerData(location.dx, location.dy, PointerChange::MOVE, kind, kMiddleMouseButton | kSecondaryMouseButton),
//             PointerData(location.dx, location.dy, PointerChange::UP, kind),
//         });

//         std::vector<std::shared_ptr<PointerEvent>> events;
//         PointerEventConverter::Expand(packet.data(), [&packet](int viewId) { return packet.data()[0].devicePixelRatio; }, &events);

//         EXPECT_EQ(events.size(), 5);
//         EXPECT_TRUE(dynamic_cast<PointerAddedEvent*>(events[0].get()) != nullptr);
//         EXPECT_EQ(events[0]->GetButtons(), 0);
//         EXPECT_TRUE(dynamic_cast<PointerHoverEvent*>(events[1].get()) != nullptr);
//         EXPECT_EQ(events[1]->GetButtons(), 0);
//         EXPECT_TRUE(dynamic_cast<PointerDownEvent*>(events[2].get()) != nullptr);
//         EXPECT_EQ(events[2]->GetButtons(), kMiddleMouseButton);
//         EXPECT_TRUE(dynamic_cast<PointerMoveEvent*>(events[3].get()) != nullptr);
//         EXPECT_EQ(events[3]->GetButtons(), kMiddleMouseButton | kSecondaryMouseButton);
//         EXPECT_TRUE(dynamic_cast<PointerUpEvent*>(events[4].get()) != nullptr);
//         EXPECT_EQ(events[4]->GetButtons(), 0);
//     }
// }

// TEST_F(GestureBindingTest, PointerPanZoomEvents) {
//     const PointerDataPacket packet = PointerDataPacket({
//         PointerData(0, 0, Duration::Zero(), PointerChange::PANZOOMSTART),
//         PointerData(0, 0, Duration::Zero(), PointerChange::PANZOOMUPDATE),
//         PointerData(0, 0, Duration::Zero(), PointerChange::PANZOOMEND),
//     });

//     std::vector<std::shared_ptr<PointerEvent>> events;
//     binding->onHandleEvent = [&events](std::shared_ptr<PointerEvent> event, std::shared_ptr<HitTestEntry> entry) {
//         events.push_back(event);
//     };

//     binding->platformDispatcher().OnPointerDataPacket(&packet);
//     EXPECT_EQ(events.size(), 3);
//     EXPECT_TRUE(dynamic_cast<PointerPanZoomStartEvent*>(events[0].get()) != nullptr);
//     EXPECT_TRUE(dynamic_cast<PointerPanZoomUpdateEvent*>(events[1].get()) != nullptr);
//     EXPECT_TRUE(dynamic_cast<PointerPanZoomEndEvent*>(events[2].get()) != nullptr);
// }

// TEST_F(GestureBindingTest, ErrorHandler) {
//     const PointerDataPacket packet = PointerDataPacket({
//         PointerData(0, 0, Duration::Zero(), PointerChange::DOWN),
//         PointerData(0, 0, Duration::Zero(), PointerChange::UP),
//     });

//     std::vector<std::string> events;
//     binding->onHandlePointerEvent = [&events](std::shared_ptr<PointerEvent> event) {
//         throw std::exception();
//     };
//     FlutterError::SetHandler([&events](const FlutterErrorDetails& details) {
//         events.push_back(details.ToString());
//     });

//     try {
//         binding->platformDispatcher().OnPointerDataPacket(&packet);
//         EXPECT_EQ(events.size(), 1);
//         EXPECT_TRUE(events[0].find("while handling a pointer data\npacket") != std::string::npos);
//         EXPECT_TRUE(events[0].find("zipzapzooey") != std::string::npos);
//         EXPECT_TRUE(events[0].find("PointerDownEvent") != std::string::npos);
//         EXPECT_TRUE(events[0].find("PointerUpEvent") == std::string::npos);
//     } catch (...) {
//         // Ignore exceptions for the purpose of the test
//     } finally {
//         binding->onHandlePointerEvent = nullptr;
//         FlutterError::SetHandler(FlutterError::PresentError);
//     }
// }

}  // namespace keels
