#include "animation_controller.h"

namespace keels {
class TestTickerProvider : public TickerProvider {
public:
    std::unique_ptr<class Ticker> createTicker(TickerCallback onTick) {
        // printf("TestTickerProvider is called. An unique pointer of Ticker is created with a valid callback function.\n");
        return std::make_unique<Ticker>(onTick);
    }
};
}   // namespace keels