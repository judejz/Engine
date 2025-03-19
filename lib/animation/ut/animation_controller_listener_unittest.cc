#include <gtest/gtest.h>
#include "animation_controller.h"
#include <functional>
#include <vector>
#include <memory>

namespace keels {

class TestTickerProvider : public TickerProvider {
public:
    std::unique_ptr<class Ticker> createTicker(TickerCallback onTick) {
        printf("TestTickerProvider is called. Do nothing in createRicker.\n");
        std::function<void(const Duration&)> empty_func{};
        return std::make_unique<Ticker>(empty_func);
    }
};

TEST(AnimationControllerTest, DisposeRemovesListeners) {
    TestTickerProvider testTickProvider = TestTickerProvider();
    auto controller = std::make_unique<AnimationController>(
        testTickProvider, 0.0, Duration(std::chrono::milliseconds(100))
    );

    int statusCount = 0;
    int listenerCount = 0;

    // add listener
    controller->addListener(std::make_shared<VoidCallback>([&]() { ++listenerCount; }));
    controller->addStatusListener(std::make_shared<AnimationStatusListener>([&](auto) { ++statusCount; }));

    // initial state
    EXPECT_EQ(statusCount, 0);
    EXPECT_EQ(listenerCount, 0);

    // trigger notification
    controller->notifyListeners();
    controller->notifyStatusListeners(AnimationStatus::completed);
    
    EXPECT_EQ(statusCount, 1);
    EXPECT_EQ(listenerCount, 1);

    // remove listener
    controller->dispose();

    // retrigger (nothing happens)
    controller->notifyListeners();
    controller->notifyStatusListeners(AnimationStatus::completed);
    
    EXPECT_EQ(statusCount, 1);
    EXPECT_EQ(listenerCount, 1);
}

}   // namespace keels