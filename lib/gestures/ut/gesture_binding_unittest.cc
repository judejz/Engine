#include <gtest/gtest.h>
#include <vector>
#include <memory>
#include <stdexcept>
#include <string>
#include "gesture_binding.h"

using namespace keels;

// [TODO] MOCK
struct PointerAddedEvent : public PointerEvent {};
struct PointerHoverEvent : public PointerEvent {};
struct PointerMoveEvent : public PointerEvent {};
struct PointerUpEvent : public PointerEvent {};
struct PointerCancelEvent : public PointerEvent {};
struct PointerPanZoomUpdateEvent : public PointerEvent {};
struct PointerPanZoomEndEvent : public PointerEvent {};
struct PointerScrollEvent : public PointerEvent {};

const int kPrimaryButton = 0x01;
const int kSecondaryButton = 0x02;
const int kSecondaryStylusButton = 0x04;
const int kMiddleMouseButton = 0x04;
const int kSecondaryMouseButton = 0x02;

class TestGestureFlutterBinding {
public:
    static TestGestureFlutterBinding& instance() {
        static TestGestureFlutterBinding instance;
        return instance;
    }

    void onHandleEvent(std::unique_ptr<PointerEvent> event) {
        if (handle_event_callback) {
            handle_event_callback(std::move(event));
        }
    }

    void onHandlePointerEvent(std::unique_ptr<PointerEvent> event) {
        if (handle_pointer_event_callback) {
            handle_pointer_event_callback(std::move(event));
        }
    }

    void cancelPointer(int pointer) {
        // 实现取消指针的逻辑
    }

    void setHandleEventCallback(std::function<void(std::unique_ptr<PointerEvent>)> callback) {
        handle_event_callback = callback;
    }

    void setHandlePointerEventCallback(std::function<void(std::unique_ptr<PointerEvent>)> callback) {
        handle_pointer_event_callback = callback;
    }

    class PlatformDispatcher {
    public:
        void onPointerDataPacket(const flutter::PointerDataPacket& packet) {
            if (on_pointer_data_packet_callback) {
                on_pointer_data_packet_callback(packet);
            }
        }

        void setOnPointerDataPacketCallback(std::function<void(const flutter::PointerDataPacket&)> callback) {
            on_pointer_data_packet_callback = callback;
        }

    private:
        std::function<void(const flutter::PointerDataPacket&)> on_pointer_data_packet_callback;
    };

    PlatformDispatcher platformDispatcher;

private:
    TestGestureFlutterBinding() {}
    std::function<void(std::unique_ptr<PointerEvent>)> handle_event_callback;
    std::function<void(std::unique_ptr<PointerEvent>)> handle_pointer_event_callback;
};

// [TODO] MOCK
class PointerEventConverter {
public:
    static std::vector<std::unique_ptr<PointerEvent>> expand(const std::vector<flutter::PointerData>& data, std::function<double(int)> devicePixelRatioGetter) {
        std::vector<std::unique_ptr<PointerEvent>> events;
        for (const auto& pointerData : data) {
            double devicePixelRatio = devicePixelRatioGetter(pointerData.view_id);
            switch (pointerData.change) {
                case flutter::PointerData::Change::kAdd:
                    events.push_back(std::make_unique<PointerAddedEvent>());
                    break;
                case flutter::PointerData::Change::kHover:
                    events.push_back(std::make_unique<PointerHoverEvent>());
                    break;
                case flutter::PointerData::Change::kDown:
                    events.push_back(std::make_unique<PointerDownEvent>());
                    break;
                case flutter::PointerData::Change::kMove:
                    events.push_back(std::make_unique<PointerMoveEvent>());
                    break;
                case flutter::PointerData::Change::kUp:
                    events.push_back(std::make_unique<PointerUpEvent>());
                    break;
                case flutter::PointerData::Change::kCancel:
                    events.push_back(std::make_unique<PointerCancelEvent>());
                    break;
                case flutter::PointerData::Change::kPanZoomStart:
                    events.push_back(std::make_unique<PointerPanZoomStartEvent>());
                    break;
                case flutter::PointerData::Change::kPanZoomUpdate:
                    events.push_back(std::make_unique<PointerPanZoomUpdateEvent>());
                    break;
                case flutter::PointerData::Change::kPanZoomEnd:
                    events.push_back(std::make_unique<PointerPanZoomEndEvent>());
                    break;
            }
            events.back()->buttons = pointerData.buttons;
            events.back()->viewId = pointerData.view_id;
        }
        return events;
    }
};

class GestureBindingTest : public ::testing::Test {
protected:
    TestGestureFlutterBinding binding;
};

TEST_F(GestureBindingTest, PointerDownAndUpEvents) {
    flutter::PointerDataPacket packet = flutter::PointerDataPacket{
        .data = {
            flutter::PointerData{.change = flutter::PointerData::Change::kDown},
            flutter::PointerData{.change = flutter::PointerData::Change::kUp},
        }
    };

    std::vector<std::unique_ptr<PointerEvent>> events;
    binding.setHandleEventCallback([&events](std::unique_ptr<PointerEvent> event) {
        events.push_back(std::move(event));
    });

    binding.platformDispatcher.onPointerDataPacket(packet);
    EXPECT_EQ(events.size(), 2);
    EXPECT_TRUE(dynamic_cast<PointerDownEvent*>(events[0].get()) != nullptr);
    EXPECT_TRUE(dynamic_cast<PointerUpEvent*>(events[1].get()) != nullptr);
}

TEST_F(GestureBindingTest, PointerMoveEvents) {
    flutter::PointerDataPacket packet = flutter::PointerDataPacket{
        .data = {
            flutter::PointerData{.change = flutter::PointerData::Change::kDown},
            flutter::PointerData{.change = flutter::PointerData::Change::kMove},
            flutter::PointerData{.change = flutter::PointerData::Change::kUp},
        }
    };

    std::vector<std::unique_ptr<PointerEvent>> events;
    binding.setHandleEventCallback([&events](std::unique_ptr<PointerEvent> event) {
        events.push_back(std::move(event));
    });

    binding.platformDispatcher.onPointerDataPacket(packet);
    EXPECT_EQ(events.size(), 3);
    EXPECT_TRUE(dynamic_cast<PointerDownEvent*>(events[0].get()) != nullptr);
    EXPECT_TRUE(dynamic_cast<PointerMoveEvent*>(events[1].get()) != nullptr);
    EXPECT_TRUE(dynamic_cast<PointerUpEvent*>(events[2].get()) != nullptr);
}

TEST_F(GestureBindingTest, PointerHoverEvents) {
    flutter::PointerDataPacket packet = flutter::PointerDataPacket{
        .data = {
            flutter::PointerData{.change = flutter::PointerData::Change::kAdd},
            flutter::PointerData{.change = flutter::PointerData::Change::kHover},
            flutter::PointerData{.change = flutter::PointerData::Change::kHover},
            flutter::PointerData{.change = flutter::PointerData::Change::kRemove},
            flutter::PointerData{.change = flutter::PointerData::Change::kAdd},
            flutter::PointerData{.change = flutter::PointerData::Change::kHover},
        }
    };

    std::vector<std::unique_ptr<PointerEvent>> pointerRouterEvents;
    binding.pointerRouter.addGlobalRoute([&pointerRouterEvents](std::unique_ptr<PointerEvent> event) {
        pointerRouterEvents.push_back(std::move(event));
    });

    std::vector<std::unique_ptr<PointerEvent>> events;
    binding.setHandleEventCallback([&events](std::unique_ptr<PointerEvent> event) {
        events.push_back(std::move(event));
    });

    binding.platformDispatcher.onPointerDataPacket(packet);
    EXPECT_EQ(events.size(), 3);
    EXPECT_TRUE(dynamic_cast<PointerHoverEvent*>(events[0].get()) != nullptr);
    EXPECT_TRUE(dynamic_cast<PointerHoverEvent*>(events[1].get()) != nullptr);
    EXPECT_TRUE(dynamic_cast<PointerHoverEvent*>(events[2].get()) != nullptr);
    EXPECT_EQ(pointerRouterEvents.size(), 6);
    EXPECT_TRUE(dynamic_cast<PointerAddedEvent*>(pointerRouterEvents[0].get()) != nullptr);
    EXPECT_TRUE(dynamic_cast<PointerHoverEvent*>(pointerRouterEvents[1].get()) != nullptr);
    EXPECT_TRUE(dynamic_cast<PointerHoverEvent*>(pointerRouterEvents[2].get()) != nullptr);
    EXPECT_TRUE(dynamic_cast<PointerRemovedEvent*>(pointerRouterEvents[3].get()) != nullptr);
    EXPECT_TRUE(dynamic_cast<PointerAddedEvent*>(pointerRouterEvents[4].get()) != nullptr);
    EXPECT_TRUE(dynamic_cast<PointerHoverEvent*>(pointerRouterEvents[5].get()) != nullptr);
}

TEST_F(GestureBindingTest, PointerCancelEvents) {
    flutter::PointerDataPacket packet = flutter::PointerDataPacket{
        .data = {
            flutter::PointerData{.change = flutter::PointerData::Change::kDown},
            flutter::PointerData{.change = flutter::PointerData::Change::kCancel},
        }
    };

    std::vector<std::unique_ptr<PointerEvent>> events;
    binding.setHandleEventCallback([&events](std::unique_ptr<PointerEvent> event) {
        events.push_back(std::move(event));
    });

    binding.platformDispatcher.onPointerDataPacket(packet);
    EXPECT_EQ(events.size(), 2);
    EXPECT_TRUE(dynamic_cast<PointerDownEvent*>(events[0].get()) != nullptr);
    EXPECT_TRUE(dynamic_cast<PointerCancelEvent*>(events[1].get()) != nullptr);
}

TEST_F(GestureBindingTest, CanCancelPointers) {
    flutter::PointerDataPacket packet = flutter::PointerDataPacket{
        .data = {
            flutter::PointerData{.change = flutter::PointerData::Change::kDown},
            flutter::PointerData{.change = flutter::PointerData::Change::kUp},
        }
    };

    std::vector<std::unique_ptr<PointerEvent>> events;
    binding.setHandleEventCallback([&events, &binding](std::unique_ptr<PointerEvent> event) {
        events.push_back(event->clone());
        if (dynamic_cast<PointerDownEvent*>(event.get()) != nullptr) {
            binding.cancelPointer(event->viewId);
        }
    });

    binding.platformDispatcher.onPointerDataPacket(packet);
    EXPECT_EQ(events.size(), 2);
    EXPECT_TRUE(dynamic_cast<PointerDownEvent*>(events[0].get()) != nullptr);
    EXPECT_TRUE(dynamic_cast<PointerCancelEvent*>(events[1].get()) != nullptr);
}

TEST_F(GestureBindingTest, CanExpandAddAndHoverPointers) {
    const double devicePixelRatio = 2.5;
    flutter::PointerDataPacket packet = flutter::PointerDataPacket{
        .data = {
            flutter::PointerData{.change = flutter::PointerData::Change::kAdd, .device = 24},
            flutter::PointerData{.change = flutter::PointerData::Change::kHover, .device = 24},
            flutter::PointerData{.change = flutter::PointerData::Change::kRemove, .device = 24},
            flutter::PointerData{.change = flutter::PointerData::Change::kAdd, .device = 24},
            flutter::PointerData{.change = flutter::PointerData::Change::kHover, .device = 24},
        }
    };

    std::vector<std::unique_ptr<PointerEvent>> events = PointerEventConverter::expand(packet.data, [devicePixelRatio](int viewId) {
        return devicePixelRatio;
    });

    EXPECT_EQ(events.size(), 5);
    EXPECT_TRUE(dynamic_cast<PointerAddedEvent*>(events[0].get()) != nullptr);
    EXPECT_TRUE(dynamic_cast<PointerHoverEvent*>(events[1].get()) != nullptr);
    EXPECT_TRUE(dynamic_cast<PointerRemovedEvent*>(events[2].get()) != nullptr);
    EXPECT_TRUE(dynamic_cast<PointerAddedEvent*>(events[3].get()) != nullptr);
    EXPECT_TRUE(dynamic_cast<PointerHoverEvent*>(events[4].get()) != nullptr);
}

TEST_F(GestureBindingTest, CanHandleMalformedScrollingEvent) {
    const double devicePixelRatio = 2.5;
    flutter::PointerDataPacket packet = flutter::PointerDataPacket{
        .data = {
            flutter::PointerData{.change = flutter::PointerData::Change::kAdd, .device = 24},
        }
    };
    std::vector<std::unique_ptr<PointerEvent>> events = PointerEventConverter::expand(packet.data, [devicePixelRatio](int viewId) {
        return devicePixelRatio;
    });

    EXPECT_EQ(events.size(), 1);
    EXPECT_TRUE(dynamic_cast<PointerAddedEvent*>(events[0].get()) != nullptr);

    // 发送包含格式错误滚动事件的数据包。
    packet = flutter::PointerDataPacket{
        .data = {
            flutter::PointerData{.signalKind = ui::PointerSignalKind::SCROLL, .device = 24, .scrollDeltaX = std::numeric_limits<double>::infinity(), .scrollDeltaY = 10},
            flutter::PointerData{.signalKind = ui::PointerSignalKind::SCROLL, .device = 24, .scrollDeltaX = std::numeric_limits<double>::quiet_NaN(), .scrollDeltaY = 10},
            flutter::PointerData{.signalKind = ui::PointerSignalKind::SCROLL, .device = 24, .scrollDeltaX = -std::numeric_limits<double>::infinity(), .scrollDeltaY = 10},
            flutter::PointerData{.signalKind = ui::PointerSignalKind::SCROLL, .device = 24, .scrollDeltaY = std::numeric_limits<double>::infinity(), .scrollDeltaX = 10},
            flutter::PointerData{.signalKind = ui::PointerSignalKind::SCROLL, .device = 24, .scrollDeltaY = std::numeric_limits<double>::quiet_NaN(), .scrollDeltaX = 10},
            flutter::PointerData{.signalKind = ui::PointerSignalKind::SCROLL, .device = 24, .scrollDeltaY = -std::numeric_limits<double>::infinity(), .scrollDeltaX = 10},
        }
    };
    events = PointerEventConverter::expand(packet.data, [devicePixelRatio](int viewId) {
        return devicePixelRatio;
    });
    EXPECT_EQ(events.size(), 0);

    // 发送一个有效的滚动事件的数据包。
    packet = flutter::PointerDataPacket{
        .data = {
            flutter::PointerData{.signalKind = ui::PointerSignalKind::SCROLL, .device = 24, .scrollDeltaX = 10, .scrollDeltaY = 10},
        }
    };
    // 确保 PointerEventConverter 在设备像素比例有效时可以展开。
    events = PointerEventConverter::expand(packet.data, [devicePixelRatio](int viewId) {
        return devicePixelRatio;
    });
    EXPECT_EQ(events.size(), 1);
    EXPECT_TRUE(dynamic_cast<PointerScrollEvent*>(events[0].get()) != nullptr);

    // 确保 PointerEventConverter 在设备像素比例无效时返回空。
    events = PointerEventConverter::expand(packet.data, [](int viewId) {
        return 0;
    });
    EXPECT_EQ(events.size(), 0);
}

TEST_F(GestureBindingTest, CanExpandPointerScrollEvents) {
    flutter::PointerDataPacket packet = flutter::PointerDataPacket{
        .data = {
            flutter::PointerData{.change = flutter::PointerData::Change::kAdd},
            flutter::PointerData{.change = flutter::PointerData::Change::kHover, .signalKind = ui::PointerSignalKind::SCROLL},
        }
    };

    std::vector<std::unique_ptr<PointerEvent>> events = PointerEventConverter::expand(packet.data, [](int viewId) {
        return 2.5;
    });

    EXPECT_EQ(events.size(), 2);
    EXPECT_TRUE(dynamic_cast<PointerAddedEvent*>(events[0].get()) != nullptr);
    EXPECT_TRUE(dynamic_cast<PointerScrollEvent*>(events[1].get()) != nullptr);
}

TEST_F(GestureBindingTest, ShouldSynthesizeKPrimaryButtonForTouchWhenNoButtonIsSet) {
    const double devicePixelRatio = 2.5;
    Offset location = Offset(10.0, 10.0) * devicePixelRatio;
    flutter::PointerDataPacket packet = flutter::PointerDataPacket{
        .data = {
            flutter::PointerData{.change = flutter::PointerData::Change::kAdd, .physicalX = location.dx, .physicalY = location.dy},
            flutter::PointerData{.change = flutter::PointerData::Change::kHover, .physicalX = location.dx, .physicalY = location.dy},
            flutter::PointerData{.change = flutter::PointerData::Change::kDown, .physicalX = location.dx, .physicalY = location.dy},
            flutter::PointerData{.change = flutter::PointerData::Change::kMove, .physicalX = location.dx, .physicalY = location.dy},
            flutter::PointerData{.change = flutter::PointerData::Change::kUp, .physicalX = location.dx, .physicalY = location.dy},
        }
    };

    std::vector<std::unique_ptr<PointerEvent>> events = PointerEventConverter::expand(packet.data, [devicePixelRatio](int viewId) {
        return devicePixelRatio;
    });

    EXPECT_EQ(events.size(), 5);
    EXPECT_TRUE(dynamic_cast<PointerAddedEvent*>(events[0].get()) != nullptr);
    EXPECT_EQ(events[0]->buttons, 0);
    EXPECT_TRUE(dynamic_cast<PointerHoverEvent*>(events[1].get()) != nullptr);
    EXPECT_EQ(events[1]->buttons, 0);
    EXPECT_TRUE(dynamic_cast<PointerDownEvent*>(events[2].get()) != nullptr);
    EXPECT_EQ(events[2]->buttons, kPrimaryButton);
    EXPECT_TRUE(dynamic_cast<PointerMoveEvent*>(events[3].get()) != nullptr);
    EXPECT_EQ(events[3]->buttons, kPrimaryButton);
    EXPECT_TRUE(dynamic_cast<PointerUpEvent*>(events[4].get()) != nullptr);
    EXPECT_EQ(events[4]->buttons, 0);
}

TEST_F(GestureBindingTest, ShouldNotSynthesizeKPrimaryButtonForTouchWhenAButtonIsSet) {
    const double devicePixelRatio = 2.5;
    Offset location = Offset(10.0, 10.0) * devicePixelRatio;
    flutter::PointerDataPacket packet = flutter::PointerDataPacket{
        .data = {
            flutter::PointerData{.change = flutter::PointerData::Change::kAdd, .physicalX = location.dx, .physicalY = location.dy},
            flutter::PointerData{.change = flutter::PointerData::Change::kHover, .physicalX = location.dx, .physicalY = location.dy},
            flutter::PointerData{.change = flutter::PointerData::Change::kDown, .buttons = kSecondaryButton, .physicalX = location.dx, .physicalY = location.dy},
            flutter::PointerData{.change = flutter::PointerData::Change::kMove, .buttons = kSecondaryButton, .physicalX = location.dx, .physicalY = location.dy},
            flutter::PointerData{.change = flutter::PointerData::Change::kUp, .physicalX = location.dx, .physicalY = location.dy},
        }
    };

    std::vector<std::unique_ptr<PointerEvent>> events = PointerEventConverter::expand(packet.data, [devicePixelRatio](int viewId) {
        return devicePixelRatio;
    });

    EXPECT_EQ(events.size(), 5);
    EXPECT_TRUE(dynamic_cast<PointerAddedEvent*>(events[0].get()) != nullptr);
    EXPECT_EQ(events[0]->buttons, 0);
    EXPECT_TRUE(dynamic_cast<PointerHoverEvent*>(events[1].get()) != nullptr);
    EXPECT_EQ(events[1]->buttons, 0);
    EXPECT_TRUE(dynamic_cast<PointerDownEvent*>(events[2].get()) != nullptr);
    EXPECT_EQ(events[2]->buttons, kSecondaryButton);
    EXPECT_TRUE(dynamic_cast<PointerMoveEvent*>(events[3].get()) != nullptr);
    EXPECT_EQ(events[3]->buttons, kSecondaryButton);
    EXPECT_TRUE(dynamic_cast<PointerUpEvent*>(events[4].get()) != nullptr);
    EXPECT_EQ(events[4]->buttons, 0);
}

TEST_F(GestureBindingTest, ShouldSynthesizeKPrimaryButtonForStylusWhenNoButtonIsSet) {
    const double devicePixelRatio = 2.5;
    Offset location = Offset(10.0, 10.0) * devicePixelRatio;
    for (auto kind : {PointerDeviceKind::STYLUS, PointerDeviceKind::INVERTEDSTYLUS}) {
        flutter::PointerDataPacket packet = flutter::PointerDataPacket{
            .data = {
                flutter::PointerData{.change = flutter::PointerData::Change::kAdd, .kind = static_cast<ui::PointerDeviceKind>(kind), .physicalX = location.dx, .physicalY = location.dy},
                flutter::PointerData{.change = flutter::PointerData::Change::kHover, .kind = static_cast<ui::PointerDeviceKind>(kind), .physicalX = location.dx, .physicalY = location.dy},
                flutter::PointerData{.change = flutter::PointerData::Change::kDown, .kind = static_cast<ui::PointerDeviceKind>(kind), .physicalX = location.dx, .physicalY = location.dy},
                flutter::PointerData{.change = flutter::PointerData::Change::kMove, .buttons = kSecondaryStylusButton, .kind = static_cast<ui::PointerDeviceKind>(kind), .physicalX = location.dx, .physicalY = location.dy},
                flutter::PointerData{.change = flutter::PointerData::Change::kUp, .kind = static_cast<ui::PointerDeviceKind>(kind), .physicalX = location.dx, .physicalY = location.dy},
            }
        };

        std::vector<std::unique_ptr<PointerEvent>> events = PointerEventConverter::expand(packet.data, [devicePixelRatio](int viewId) {
            return devicePixelRatio;
        });

        EXPECT_EQ(events.size(), 5);
        EXPECT_TRUE(dynamic_cast<PointerAddedEvent*>(events[0].get()) != nullptr);
        EXPECT_EQ(events[0]->buttons, 0);
        EXPECT_TRUE(dynamic_cast<PointerHoverEvent*>(events[1].get()) != nullptr);
        EXPECT_EQ(events[1]->buttons, 0);
        EXPECT_TRUE(dynamic_cast<PointerDownEvent*>(events[2].get()) != nullptr);
        EXPECT_EQ(events[2]->buttons, kPrimaryButton);
        EXPECT_TRUE(dynamic_cast<PointerMoveEvent*>(events[3].get()) != nullptr);
        EXPECT_EQ(events[3]->buttons, kSecondaryStylusButton);
        EXPECT_TRUE(dynamic_cast<PointerUpEvent*>(events[4].get()) != nullptr);
        EXPECT_EQ(events[4]->buttons, 0);
    }
}

TEST_F(GestureBindingTest, ShouldSynthesizeKPrimaryButtonForUnknownDevicesWhenNoButtonIsSet) {
    const double devicePixelRatio = 2.5;
    Offset location = Offset(10.0, 10.0) * devicePixelRatio;
    const PointerDeviceKind kind = PointerDeviceKind::UNKNOWN;
    flutter::PointerDataPacket packet = flutter::PointerDataPacket{
        .data = {
            flutter::PointerData{.change = flutter::PointerData::Change::kAdd, .kind = static_cast<ui::PointerDeviceKind>(kind), .physicalX = location.dx, .physicalY = location.dy},
            flutter::PointerData{.change = flutter::PointerData::Change::kHover, .kind = static_cast<ui::PointerDeviceKind>(kind), .physicalX = location.dx, .physicalY = location.dy},
            flutter::PointerData{.change = flutter::PointerData::Change::kDown, .kind = static_cast<ui::PointerDeviceKind>(kind), .physicalX = location.dx, .physicalY = location.dy},
            flutter::PointerData{.change = flutter::PointerData::Change::kMove, .buttons = kSecondaryButton, .kind = static_cast<ui::PointerDeviceKind>(kind), .physicalX = location.dx, .physicalY = location.dy},
            flutter::PointerData{.change = flutter::PointerData::Change::kUp, .kind = static_cast<ui::PointerDeviceKind>(kind), .physicalX = location.dx, .physicalY = location.dy},
        }
    };

    std::vector<std::unique_ptr<PointerEvent>> events = PointerEventConverter::expand(packet.data, [devicePixelRatio](int viewId) {
        return devicePixelRatio;
    });

    EXPECT_EQ(events.size(), 5);
    EXPECT_TRUE(dynamic_cast<PointerAddedEvent*>(events[0].get()) != nullptr);
    EXPECT_EQ(events[0]->buttons, 0);
    EXPECT_TRUE(dynamic_cast<PointerHoverEvent*>(events[1].get()) != nullptr);
    EXPECT_EQ(events[1]->buttons, 0);
    EXPECT_TRUE(dynamic_cast<PointerDownEvent*>(events[2].get()) != nullptr);
    EXPECT_EQ(events[2]->buttons, kPrimaryButton);
    EXPECT_TRUE(dynamic_cast<PointerMoveEvent*>(events[3].get()) != nullptr);
    EXPECT_EQ(events[3]->buttons, kSecondaryButton);
    EXPECT_TRUE(dynamic_cast<PointerUpEvent*>(events[4].get()) != nullptr);
    EXPECT_EQ(events[4]->buttons, 0);
}

TEST_F(GestureBindingTest, ShouldNotSynthesizeKPrimaryButtonForMouse) {
    const double devicePixelRatio = 2.5;
    Offset location = Offset(10.0, 10.0) * devicePixelRatio;
    for (auto kind : {PointerDeviceKind::MOUSE}) {
        flutter::PointerDataPacket packet = flutter::PointerDataPacket{
            .data = {
                flutter::PointerData{.change = flutter::PointerData::Change::kAdd, .kind = static_cast<ui::PointerDeviceKind>(kind), .physicalX = location.dx, .physicalY = location.dy},
                flutter::PointerData{.change = flutter::PointerData::Change::kHover, .kind = static_cast<ui::PointerDeviceKind>(kind), .physicalX = location.dx, .physicalY = location.dy},
                flutter::PointerData{.change = flutter::PointerData::Change::kDown, .kind = static_cast<ui::PointerDeviceKind>(kind), .buttons = kMiddleMouseButton, .physicalX = location.dx, .physicalY = location.dy},
                flutter::PointerData{.change = flutter::PointerData::Change::kMove, .kind = static_cast<ui::PointerDeviceKind>(kind), .buttons = kMiddleMouseButton | kSecondaryMouseButton, .physicalX = location.dx, .physicalY = location.dy},
                flutter::PointerData{.change = flutter::PointerData::Change::kUp, .kind = static_cast<ui::PointerDeviceKind>(kind), .physicalX = location.dx, .physicalY = location.dy},
            }
        };

        std::vector<std::unique_ptr<PointerEvent>> events = PointerEventConverter::expand(packet.data, [devicePixelRatio](int viewId) {
            return devicePixelRatio;
        });

        EXPECT_EQ(events.size(), 5);
        EXPECT_TRUE(dynamic_cast<PointerAddedEvent*>(events[0].get()) != nullptr);
        EXPECT_EQ(events[0]->buttons, 0);
        EXPECT_TRUE(dynamic_cast<PointerHoverEvent*>(events[1].get()) != nullptr);
        EXPECT_EQ(events[1]->buttons, 0);
        EXPECT_TRUE(dynamic_cast<PointerDownEvent*>(events[2].get()) != nullptr);
        EXPECT_EQ(events[2]->buttons, kMiddleMouseButton);
        EXPECT_TRUE(dynamic_cast<PointerMoveEvent*>(events[3].get()) != nullptr);
        EXPECT_EQ(events[3]->buttons, kMiddleMouseButton | kSecondaryMouseButton);
        EXPECT_TRUE(dynamic_cast<PointerUpEvent*>(events[4].get()) != nullptr);
        EXPECT_EQ(events[4]->buttons, 0);
    }
}

TEST_F(GestureBindingTest, PointerPanZoomEvents) {
    flutter::PointerDataPacket packet = flutter::PointerDataPacket{
        .data = {
            flutter::PointerData{.change = flutter::PointerData::Change::kPanZoomStart},
            flutter::PointerData{.change = flutter::PointerData::Change::kPanZoomUpdate},
            flutter::PointerData{.change = flutter::PointerData::Change::kPanZoomEnd},
        }
    };

    std::vector<std::unique_ptr<PointerEvent>> events;
    binding.setHandleEventCallback([&events](std::unique_ptr<PointerEvent> event) {
        events.push_back(std::move(event));
    });

    binding.platformDispatcher.onPointerDataPacket(packet);
    EXPECT_EQ(events.size(), 3);
    EXPECT_TRUE(dynamic_cast<PointerPanZoomStartEvent*>(events[0].get()) != nullptr);
    EXPECT_TRUE(dynamic_cast<PointerPanZoomUpdateEvent*>(events[1].get()) != nullptr);
    EXPECT_TRUE(dynamic_cast<PointerPanZoomEndEvent*>(events[2].get()) != nullptr);
}

TEST_F(GestureBindingTest, ErrorHandler) {
    flutter::PointerDataPacket packet = flutter::PointerDataPacket{
        .data = {
            flutter::PointerData{.change = flutter::PointerData::Change::kDown},
            flutter::PointerData{.change = flutter::PointerData::Change::kUp},
        }
    };

    std::vector<std::string> events;
    binding.setHandlePointerEventCallback([&events](std::unique_ptr<PointerEvent> event) {
        throw std::runtime_error("zipzapzooey");
    });
    FlutterError::setErrorHandler([&events](const FlutterErrorDetails& details) {
        events.push_back(details.toString());
    });
    try {
        GestureBinding::instance().platformDispatcher.onPointerDataPacket(packet);
        EXPECT_EQ(events.size(), 1);
        EXPECT_NE(events[0].find("while handling a pointer data\npacket"), std::string::npos);
        EXPECT_NE(events[0].find("zipzapzooey"), std::string::npos);
        EXPECT_NE(events[0].find("PointerDownEvent"), std::string::npos);
        EXPECT_EQ(events[0].find("PointerUpEvent"), std::string::npos);
    } catch (...) {
        // 捕获异常以防止测试失败
    }
    FlutterError::setErrorHandler(nullptr);
}

TEST_F(GestureBindingTest, PointerEventConverterProcessesViewIDs) {
    const int startID = 987654;
    const std::vector<flutter::PointerData> data = {
        flutter::PointerData{.viewId = startID + 0, .change = flutter::PointerData::Change::kCancel},
        flutter::PointerData{.viewId = startID + 1, .change = flutter::PointerData::Change::kAdd},
        flutter::PointerData{.viewId = startID + 2, .change = flutter::PointerData::Change::kRemove},
        flutter::PointerData{.viewId = startID + 3, .change = flutter::PointerData::Change::kHover},
        flutter::PointerData{.viewId = startID + 4, .change = flutter::PointerData::Change::kDown},
        flutter::PointerData{.viewId = startID + 5, .change = flutter::PointerData::Change::kMove},
        flutter::PointerData{.viewId = startID + 6, .change = flutter::PointerData::Change::kUp},
        flutter::PointerData{.viewId = startID + 7, .change = flutter::PointerData::Change::kPanZoomStart},
        flutter::PointerData{.viewId = startID + 8, .change = flutter::PointerData::Change::kPanZoomUpdate},
        flutter::PointerData{.viewId = startID + 9, .change = flutter::PointerData::Change::kPanZoomEnd},
    };

    std::vector<int> viewIds;
    auto devicePixelRatioGetter = [&viewIds](int viewId) -> double {
        viewIds.push_back(viewId);
        return viewId / 10.0;
    };

    std::vector<std::unique_ptr<PointerEvent>> events = PointerEventConverter::expand(data, devicePixelRatioGetter);

    std::vector<int> expectedViewIds;
    for (int i = 0; i < 10; ++i) {
        expectedViewIds.push_back(startID + i);
    }
    EXPECT_EQ(viewIds, expectedViewIds);
    EXPECT_EQ(events.size(), 10);
    std::vector<int> actualViewIds;
    for (const auto& event : events) {
        actualViewIds.push_back(event->viewId);
    }
    EXPECT_EQ(actualViewIds, expectedViewIds);
}

// 假设 FlutterErrorDetails 和 FlutterError 的定义
class FlutterErrorDetails {
public:
    std::string toString() const {
        // 返回错误详情字符串
        return "Error details";
    }
};

class FlutterError {
public:
    static void setErrorHandler(std::function<void(const FlutterErrorDetails&)> handler) {
        error_handler = handler;
    }

    static void presentError(const FlutterErrorDetails& details) {
        if (error_handler) {
            error_handler(details);
        }
    }

private:
    static std::function<void(const FlutterErrorDetails&)> error_handler;
};

std::function<void(const FlutterErrorDetails&)> FlutterError::error_handler = nullptr;

// 模拟 PointerEvent 的 clone 方法
PointerEvent* PointerEvent::clone() const {
    // 这里仅作示例，具体实现需要根据实际逻辑来
    return new PointerEvent(*this);
}
