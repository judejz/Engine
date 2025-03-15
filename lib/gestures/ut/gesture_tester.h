#ifndef FLUTTER_LIB__UT_GESTURES_TESTER_H_
#define FLUTTER_LIB__UT_GESTURES_TESTER_H_
#include "flutter/lib/gestures/gesture_binding.h"
#include "flutter/lib/gestures/utils.h"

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
        MicrotaskQueue::instance().flush();
    }

    void async_flushMicrotasks() {
        MicrotaskQueue::instance().flush();
        // MicrotaskQueue::instance().flush_timer();
        // MicrotaskQueue::instance().flush();
    }
};
} // namespace testing
} // namespace keels
#endif // FLUTTER_LIB__UT_GESTURES_TESTER_H_