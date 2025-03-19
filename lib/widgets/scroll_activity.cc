#include "flutter/lib/widgets/scroll_activity.h"

namespace keels {
void ScrollActivity::updateDelegate(ScrollActivityDelegate* value) {
    assert(_delegate != value);
    _delegate = value;
}

std::string ScrollActivity::toString() const {
    return describeIdentity(shared_from_this());
}

DrivenScrollActivity::DrivenScrollActivity(
    ScrollActivityDelegate* delegate,
    double from,
    double to,
    const Duration& duration,
    const Curve& curve,
    TickerProvider& vsync
) : ScrollActivity(delegate) {
    assert(duration > Duration::Zero());
    _completer = std::promise<void>();
    // [TODO] : There is no "unbounded" method in AnimationController.
    _controller = std::make_shared<AnimationController>(
        vsync,
        from,
        Duration::Zero(),
        Duration::Zero(),
        AnimationBehavior::Preserve
    );

    auto listenerTick = std::make_shared<VoidCallback>([this]() {_tick();});
    _controller->addListener(listenerTick);
    auto tickerFuture = _controller->animateTo(to, duration, curve);

    // [TODO] : There is no "whenComplete" method in TickerFuture
    // auto listenerEnd = std::make_shared<VoidCallback>([this]() {_end();});
    // tickerFuture->whenComplete(listenerEnd);
}

std::future<void> DrivenScrollActivity::getDone() {
    return _completer.get_future();
}

void DrivenScrollActivity::_tick() {
    if (getDelegate()->setPixels(_controller->getValue()) != 0.0) {
        getDelegate()->goIdle();
    }
}

void DrivenScrollActivity::_end() {
    // Check if the activity was disposed before going ballistic because _end might be called
    // if _controller is disposed just after completion.
    if (!_isDisposed) {
        getDelegate()->goBallistic(getVelocity());
    }
}

// [TODO] need to support BuildContext
// void DrivenScrollActivity::dispatchOverscrollNotification(ScrollMetrics metrics, BuildContext* context, double overscroll) {
//     OverscrollNotification(metrics, context, overscroll, velocity()).dispatch(context);
// }

bool DrivenScrollActivity::getShouldIgnorePointer() const {
    return true;
}

bool DrivenScrollActivity::getIsScrolling() const {
    return true;
}

double DrivenScrollActivity::getVelocity() const {
    return _controller->getVelocity();
    return 0.0;
}

void DrivenScrollActivity::dispose() {
    _completer.set_value();
    _controller->dispose();
    ScrollActivity::dispose();
}

// [TODO] : There is no "toString" method in AnimationController
std::string DrivenScrollActivity::toString() const {
    // return describeIdentity(shared_from_this()) + "(" + _controller->toString() + ")";
    return describeIdentity(shared_from_this()) + "(AnimationController)";
}
} // namespace keels