#include "flutter/lib/foundation/constants.h"
#include "flutter/lib/widgets/scroll_activity.h"

namespace keels {
void ScrollActivity::updateDelegate(ScrollActivityDelegate* value) {
    assert(_delegate != value);
    _delegate = value;
}

std::string ScrollActivity::toString() const {
    return describeIdentity(shared_from_this());
}

void IdleScrollActivity::applyNewDimensions() {
    getDelegate()->goBallistic(0.0);
}

bool IdleScrollActivity::getShouldIgnorePointer() const {
    return false;
}

bool IdleScrollActivity::getIsScrolling() const {
    return false;
}

double IdleScrollActivity::getVelocity() const {
    return 0.0;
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

BallisticScrollActivity::BallisticScrollActivity(
    ScrollActivityDelegate* delegate,
    Simulation& simulation,
    TickerProvider& vsync,
    bool shouldIgnorePointer
) : ScrollActivity(delegate),
    _shouldIgnorePointer(shouldIgnorePointer) {
    // [TODO] : There is no "unbounded" method in AnimationController.
    _controller = std::make_shared<AnimationController>(
        vsync,
        0.0,   // double lowerBound
        100.0, // double upperBound
        std::nullopt,  // std::optional<double> initialValue 
        Duration::Zero(),  // const Duration& duration
        Duration::Zero(),  // const Duration& reverseDuration
        AnimationBehavior::Normal  // AnimationBehavior behavior
    );

    auto listenerTick = std::make_shared<VoidCallback>([this]() {_tick();});
    _controller->addListener(listenerTick);
    // [TODO] : There is no "whenComplete" method in TickerFuture
    // auto tickerFuture = _controller->animateWith(std::make_unique<Simulation>(simulation));
    // auto listenerEnd = std::make_shared<VoidCallback>([this]() {_end();});
    // tickerFuture->whenComplete(listenerEnd);
}

void BallisticScrollActivity::resetActivity() {
    getDelegate()->goBallistic(getVelocity());
}

void BallisticScrollActivity::applyNewDimensions() {
    getDelegate()->goBallistic(getVelocity());
}

bool BallisticScrollActivity::getShouldIgnorePointer() const {
    return _shouldIgnorePointer;
}

bool BallisticScrollActivity::getIsScrolling() const {
    return true;
}

double BallisticScrollActivity::getVelocity() const {
    return _controller->getVelocity();
}

void BallisticScrollActivity::dispose() {
    _controller->dispose();
    ScrollActivity::dispose();
}

std::string BallisticScrollActivity::toString() const {
    // return '${describeIdentity(this)}($_controller)';
    return describeIdentity(shared_from_this()) + "AnimationController";
}

/// Move the position to the given location.
///
/// If the new position was fully applied, returns true. If there was any
/// overflow, returns false.
///
/// The default implementation calls [ScrollActivityDelegate.setPixels]
/// and returns true if the overflow was zero.
bool BallisticScrollActivity::applyMoveTo(double value) {
    return std::abs(getDelegate()->setPixels(value)) < precisionErrorTolerance;
}

void BallisticScrollActivity::_tick() {
    if (!applyMoveTo(_controller->getValue())) {
        getDelegate()->goIdle();
    }
}

void BallisticScrollActivity::_end() {
    getDelegate()->goBallistic(0.0);
}
} // namespace keels