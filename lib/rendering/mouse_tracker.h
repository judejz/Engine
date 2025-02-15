

class HitTestResult {
    // TODO
};
class Offset {
    // TODO
};

class MouseTracker {
public:
    using MouseTrackerHitTest = std::function<HitTestResult(Offset offset, int64_t viewId)>;
    MouseTracker(MouseTrackerHitTest hitTestInView) : _hitTestInView(hitTestInView) {};
    void updateAllDevices() {
        // TODO
    }
    MouseTrackerHitTest _hitTestInView;
};