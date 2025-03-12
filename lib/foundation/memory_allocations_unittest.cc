#include "flutter/lib/foundation/memory_allocations.h"
#include "flutter/lib/foundation/capture_output.h"
#include "flutter/lib/foundation/change_notifier.h"
#include <gtest/gtest.h>
#include <memory>
#include <string>
#include <any>
#include <future>
#include <iostream>

namespace keels {

} // namespace keels

using namespace keels;

void checkSdkHandlersSet() {
    EXPECT_EQ(Image::onCreate.has_value(), true);
    EXPECT_EQ(Image::onDispose.has_value(), true);
    EXPECT_TRUE(Picture::onCreate);
    EXPECT_TRUE(Picture::onDispose);
}

void checkSdkHandlersNotSet() {
    EXPECT_EQ(Image::onCreate.has_value(), false);
    EXPECT_EQ(Image::onDispose.has_value(), false);
    EXPECT_EQ(Picture::onCreate, nullptr);
    EXPECT_EQ(Picture::onDispose, nullptr);
}

fml::RefPtr<Picture> createPicture() {
    fml::RefPtr<PictureRecorder> recorder = PictureRecorder::Create();
    fml::RefPtr<Canvas> canvas = Canvas::Create(recorder.get());
    Rect rect = Rect::fromLTWH(0.0, 0.0, 100.0, 100.0);
    canvas->clipRect(rect, 1);
    return recorder->endRecording();
}

std::shared_ptr<Image> createImage() {
    fml::RefPtr<Picture> picture = createPicture();
    auto future = picture->toImage(10, 10);
    std::shared_ptr<Image> result = future.get();
    picture->dispose();
    return result;
}

int64_t activateFlutterObjectsAndReturnCountOfEvents() {
    int64_t count = 0;
    auto valueNotifier = ValueNotifier<bool>::create(true);
    count++;

    auto changeNotifier = std::make_shared<ChangeNotifier>();
    changeNotifier->addListener(std::make_shared<std::function<void()>>([](){}));
    count++;

    valueNotifier->dispose(); 
    count++;
    
    changeNotifier->dispose(); 
    count++;

    // TODO picture and image dispose and create should dispatch object event
    // auto picture = createPicture();
    // count++;
    
    // picture->dispose(); 
    // count++;

    // auto image = createImage();
    // count += 3;
    
    // image->dispose(); 
    // count++;

    return count;
}

class MemoryAllocationsTest : public ::testing::Test {
public:
    void SetUp() override {
        assert(!ma->hasListeners());
        checkSdkHandlersNotSet();
    }

    std::shared_ptr<FlutterMemoryAllocations> ma = FlutterMemoryAllocations::getInstance();
};

TEST_F(MemoryAllocationsTest, AddAndRemoveListener) {
    auto event = std::make_shared<ObjectDisposed>(std::make_shared<std::any>("object"));
    std::shared_ptr<ObjectEvent> receivedEvent = nullptr;
    auto listener = std::make_shared<std::function<void(const std::shared_ptr<ObjectEvent>&)>>(
        [&](const std::shared_ptr<ObjectEvent>& event) {
            receivedEvent = event;
        }
    );
    ma->addListener(listener);
    checkSdkHandlersSet();
    ma->dispatchObjectEvent(event);
    EXPECT_EQ(receivedEvent, event);
    EXPECT_EQ(ma->hasListeners(), true);
    receivedEvent = nullptr;

    ma->removeListener(listener);
    ma->dispatchObjectEvent(event);
    EXPECT_EQ(receivedEvent, nullptr);
    EXPECT_EQ(ma->hasListeners(), false);
    checkSdkHandlersNotSet();
}

TEST_F(MemoryAllocationsTest, DispatchObjectEventHandlesBadListeners) {
    auto event = std::make_shared<ObjectDisposed>(std::make_shared<std::any>("object"));
    OutputCapturer oc;
    std::vector<std::string> log = {};
    auto badListener1 = std::make_shared<std::function<void(const std::shared_ptr<ObjectEvent>&)>>(
        [&](const std::shared_ptr<ObjectEvent>& event) {
            log.push_back("badListener1");
            // TODO throw error
            std::cout << "badListener1 throw error" << std::endl;
        }
    );

    auto listener1 = std::make_shared<std::function<void(const std::shared_ptr<ObjectEvent>&)>>(
        [&](const std::shared_ptr<ObjectEvent>& event) {
            log.push_back("listener1");
        }
    );

    auto badListener2 = std::make_shared<std::function<void(const std::shared_ptr<ObjectEvent>&)>>(
        [&](const std::shared_ptr<ObjectEvent>& event) {
            log.push_back("badListener2");
            // TODO throw error
            std::cout << "badListener2 throw error" << std::endl;
        }
    );

    auto listener2 = std::make_shared<std::function<void(const std::shared_ptr<ObjectEvent>&)>>(
        [&](const std::shared_ptr<ObjectEvent>& event) {
            log.push_back("listener2");
        }
    );

    ma->addListener(badListener1);
    checkSdkHandlersSet();
    ma->addListener(listener1);
    ma->addListener(badListener2);
    ma->addListener(listener2);

    ma->dispatchObjectEvent(event);
    EXPECT_EQ(log, (std::vector<std::string>{"badListener1", "listener1", "badListener2","listener2"}));
    EXPECT_EQ(oc.getLines(), (std::vector<std::string>{"badListener1 throw error", "badListener2 throw error"}));

    ma->removeListener(badListener1);
    checkSdkHandlersSet();
    ma->removeListener(listener1);
    ma->removeListener(badListener2);
    ma->removeListener(listener2);
    checkSdkHandlersNotSet();

    log.clear();
    EXPECT_EQ(ma->hasListeners(), false);
    ma->dispatchObjectEvent(event);
    EXPECT_EQ(log, (std::vector<std::string>{}));
}

TEST_F(MemoryAllocationsTest, DispatchObjectEventDoesNotInvokeConcurrentlyAddedListeners) {
    auto event = std::make_shared<ObjectDisposed>(std::make_shared<std::any>("object"));
    std::vector<std::string> log = {};

    auto listener2 = std::make_shared<std::function<void(const std::shared_ptr<ObjectEvent>&)>>(
        [&](const std::shared_ptr<ObjectEvent>& event) {
            log.push_back("listener2");
        }
    );

    auto listener1 = std::make_shared<std::function<void(const std::shared_ptr<ObjectEvent>&)>>(
        [&](const std::shared_ptr<ObjectEvent>& event) {
            log.push_back("listener1");
            ma ->addListener(listener2);
        }
    );

    ma->addListener(listener1);
    checkSdkHandlersSet();
    ma->dispatchObjectEvent(event);
    EXPECT_EQ(log, (std::vector<std::string>{"listener1"}));
    log.clear();

    ma->dispatchObjectEvent(event);
    EXPECT_EQ(log, (std::vector<std::string>{"listener1", "listener2"}));
    log.clear();

    ma->removeListener(listener1);
    ma->removeListener(listener2);
    checkSdkHandlersNotSet();
    EXPECT_EQ(ma->hasListeners(), false);
    ma->dispatchObjectEvent(event);
    EXPECT_EQ(log, (std::vector<std::string>{}));
}

TEST_F(MemoryAllocationsTest, DispatchObjectEventDoesNotInvokeConcurrentlyRemovedListeners) {
    auto event = std::make_shared<ObjectDisposed>(std::make_shared<std::any>("object"));
    std::vector<std::string> log = {};

    auto listener2 = std::make_shared<std::function<void(const std::shared_ptr<ObjectEvent>&)>>(
        [&](const std::shared_ptr<ObjectEvent>& event) {
            log.push_back("listener2");
        }
    );

    auto listener1 = std::make_shared<std::function<void(const std::shared_ptr<ObjectEvent>&)>>(
        [&](const std::shared_ptr<ObjectEvent>& event) {
            log.push_back("listener1");
            ma->removeListener(listener2);
        }
    );

    ma->addListener(listener1);
    ma->addListener(listener2);

    ma->dispatchObjectEvent(event);
    EXPECT_EQ(log, (std::vector<std::string>{"listener1"}));
    log.clear();

    ma->removeListener(listener1);
    checkSdkHandlersNotSet();
    EXPECT_EQ(ma->hasListeners(), false);
}

TEST_F(MemoryAllocationsTest, LastRemoveListenerUnsubscribesFromFlutterSDKEvents) {
    auto listener1 = std::make_shared<std::function<void(const std::shared_ptr<ObjectEvent>&)>>(
        [&](const std::shared_ptr<ObjectEvent>& event) {}
    );

    auto listener2 = std::make_shared<std::function<void(const std::shared_ptr<ObjectEvent>&)>>(
        [&](const std::shared_ptr<ObjectEvent>& event) {}
    );

    ma->addListener(listener1);
    checkSdkHandlersSet();

    ma->addListener(listener2);
    checkSdkHandlersSet();

    ma->removeListener(listener1);
    checkSdkHandlersSet();

    ma->removeListener(listener2);
    checkSdkHandlersNotSet();
}

TEST_F(MemoryAllocationsTest, KFlutterMemoryAllocationsEnabledIsTrueInDebugMode) {
    EXPECT_TRUE(kFlutterMemoryAllocationsEnabled);
}

TEST_F(MemoryAllocationsTest, PublishersInFlutterDispatchEventsInDebugMode) {
    int64_t eventCount = 0;
    auto listener = std::make_shared<std::function<void(const std::shared_ptr<ObjectEvent>&)>>(
        [&](const std::shared_ptr<ObjectEvent>& event) {
            eventCount++;
        }
    );

    ma->addListener(listener);
    int expectedEventCount = activateFlutterObjectsAndReturnCountOfEvents();
    EXPECT_EQ(eventCount, expectedEventCount);
}