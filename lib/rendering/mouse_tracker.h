#ifndef RENDERING_MOUSE_TRACKER_H
#define RENDERING_MOUSE_TRACKER_H

#include <functional>
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/gestures/hit_test.h"
namespace keels {
using MouseTrackerHitTest = std::function<HitTestResult(Offset& offset, int64_t viewId)>;

class MouseTracker {
public:
    MouseTracker(MouseTrackerHitTest hitTestInView) : _hitTestInView(hitTestInView) {};
    void updateAllDevices() {
        // TODO
    }
    MouseTrackerHitTest _hitTestInView;
};
} // namespace keels
#endif // RENDERING_MOUSE_TRACKER_H