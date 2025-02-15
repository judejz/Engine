#ifndef RENDERING_MOUSE_TRACKER_H
#define RENDERING_MOUSE_TRACKER_H

#include "external.h"

class MouseTracker {
public:
    using MouseTrackerHitTest = std::function<HitTestResult(Offset offset, int64_t viewId)>;
    MouseTracker(MouseTrackerHitTest hitTestInView) : _hitTestInView(hitTestInView) {};
    void updateAllDevices() {
        // TODO
    }
    MouseTrackerHitTest _hitTestInView;
};
#endif // RENDERING_MOUSE_TRACKER_H