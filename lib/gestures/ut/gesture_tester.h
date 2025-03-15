#ifndef FLUTTER_LIB__UT_GESTURES_TESTER_H_
#define FLUTTER_LIB__UT_GESTURES_TESTER_H_
#include "gesture_binding.h"

namespace keels {
namespace testing {
class MockHitTestTarget : public HitTestTarget {
public:
    void handleEvent(std::shared_ptr<PointerEvent> event,
                     const HitTestEntry<HitTestTarget> &entry) override {}
};

class GestureTester {
public:
    void closeArena(int pointer) {
        GestureBinding::getInstance().gestureArena.close(pointer);
    }

    void route(std::shared_ptr<PointerEvent> event) {
        GestureBinding::getInstance().pointerRouter.route(event);
        // GestureBinding::getInstance().handleEvent(
        //     event,
        //     HitTestEntry<HitTestTarget>(std::make_unique<MockHitTestTarget>()));
    }

    void async_flushMicrotasks() {
        // TODO : Implement async method
    }
};
} // namespace testing
} // namespace keels
#endif // FLUTTER_LIB__UT_GESTURES_TESTER_H_