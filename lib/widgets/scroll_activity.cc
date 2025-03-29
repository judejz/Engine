#include "flutter/lib/foundation/constants.h"
#include "flutter/lib/widgets/scroll_activity.h"
#include "flutter/lib/foundation/memory_allocations.h"

namespace keels {
const Duration ScrollDragController::MOMENTUM_RETAIN_STATIONARY_DURATION_THRESHOLD = Duration(20);

const Duration ScrollDragController::MOTION_STOPPED_DURATION_THRESHOLD = Duration(50);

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

ScrollDragController::ScrollDragController(
    ScrollActivityDelegate& delegate,
    const DragStartDetails& details,
    std::function<void()> onDragCanceled,
    std::optional<double> carriedVelocity,
    std::optional<double> motionStartDistanceThreshold
) : _kind(details.getKind().value_or(PointerDeviceKind::UNKNOWN)),
    _delegate(delegate),
    _onDragCanceled(std::move(onDragCanceled)),
    _carriedVelocity(carriedVelocity),
    _motionStartDistanceThreshold(motionStartDistanceThreshold),
    _lastDetails(std::make_shared<DragDetails>(details)),
    _lastNonStationaryTimestamp(details.getSourceTimeStamp()),
    _retainMomentum(carriedVelocity.has_value() && *carriedVelocity != 0.0),
    _offsetSinceLastStop(motionStartDistanceThreshold.has_value() 
        ? std::optional<double>(0.0) 
        : std::nullopt)
{
    // FIXME: Timestamp conversion may lose precision
    // No direct equivalent for Dart's memory tracking in C++
    assert(!motionStartDistanceThreshold.has_value() || 
           *motionStartDistanceThreshold > 0.0);
}

void ScrollDragController::updateDelegate(ScrollActivityDelegate& value) {
    _delegate = value;
}

void ScrollDragController::_maybeLoseMomentum(
    double offset,
    std::optional<Duration> timestamp
) {
    if (_retainMomentum && offset == 0.0) {
        if (!timestamp.has_value() || // If drag event has no timestamp, we lose momentum.
            (timestamp.value() - _lastNonStationaryTimestamp.value()) > 
             MOMENTUM_RETAIN_STATIONARY_DURATION_THRESHOLD) 
        {
            // If pointer is stationary for too long, we lose momentum.
            _retainMomentum = false;
        }
    }
}

double ScrollDragController::_adjustForScrollStartThreshold(
    double offset,
    std::optional<Duration> timestamp
) {
    if (!timestamp.has_value()) {
        // If we can't track time, we can't apply thresholds.
        // May be null for proxied drags like via accessibility.
        return offset;
    }

    if (offset == 0.0) {
        if (_motionStartDistanceThreshold.has_value() && 
            !_offsetSinceLastStop.has_value() &&
            (timestamp.value() - _lastNonStationaryTimestamp.value()) > 
             MOTION_STOPPED_DURATION_THRESHOLD)
        {
            // Enforce a new threshold.
            _offsetSinceLastStop = 0.0;
        }
        // Not moving can't break threshold.
        return 0.0;
    }

    if (!_offsetSinceLastStop.has_value()) {
        // Already in motion or no threshold behavior configured such as for
        // Android. Allow transparent offset transmission.
        return offset;
    }

    *_offsetSinceLastStop += offset;
    if (std::abs(*_offsetSinceLastStop) > *_motionStartDistanceThreshold) {
        // Threshold broken.
        const double result = (std::abs(offset) > BIG_THRESHOLD_BREAK_DISTANCE)
            // This is heuristically a very deliberate fling. Leave the motion
            // unaffected.
            ? offset
            // This is a normal speed threshold break.
            // Ease into the motion when the threshold is initially broken
            // to avoid a visible jump.
            : std::min(*_motionStartDistanceThreshold / 3.0, std::abs(offset)) * std::copysign(1.0, offset);
        _offsetSinceLastStop = std::nullopt;
        return result;
    }
    return 0.0;
}

void ScrollDragController::update(const DragUpdateDetails& details) {
    _lastDetails = std::make_shared<DragDetails>(details);
    double offset = details.getPrimaryDelta().value_or(0.0);
    // FIXME: Timestamp conversion may lose precision
    std::optional<Duration> timestamp = details.getSourceTimeStamp();

    if (offset != 0.0) {
        _lastNonStationaryTimestamp = timestamp;
    }
    // By default, iOS platforms carries momentum and has a start threshold
    // (configured in [BouncingScrollPhysics]). The 2 operations below are
    // no-ops on Android.
    _maybeLoseMomentum(offset, timestamp);
    offset = _adjustForScrollStartThreshold(offset, timestamp);

    if (offset == 0.0) {
        return;
    }

    if (_reversed()) {
        offset = -offset;
    }

    _delegate.applyUserOffset(offset);
}

bool ScrollDragController::_reversed() const {
    return axisDirectionIsReversed(_delegate.getAxisDirection());
}

void ScrollDragController::end(const DragEndDetails& details) {
    assert(details.getPrimaryVelocity().has_value());
    // We negate the velocity here because if the touch is moving downwards,
    // the scroll has to move upwards. It's the same reason that update()
    // above negates the delta before applying it to the scroll offset.
    double velocity = -(*details.getPrimaryVelocity());
    if (_reversed()) {
        velocity = -velocity;
    }
    _endDetails.emplace(details.getVelocity(),
        details.getPrimaryVelocity(),
        details.getGlobalPosition(),
        details.getLocalPosition()
    );

    if (_retainMomentum && _carriedVelocity) {
        // Build momentum only if dragging in the same direction.
        bool isSameDirection = std::signbit(velocity) == std::signbit(*_carriedVelocity);
        // Build momentum only if the velocity of the last drag was not
        // substantially lower than the carried momentum.
        bool isVelocitySufficient = std::abs(velocity) > 
            std::abs(*_carriedVelocity) * MOMENTUM_RETAIN_VELOCITY_THRESHOLD_FACTOR;
        
        if (isSameDirection && isVelocitySufficient) {
            velocity += *_carriedVelocity;
        }
    }
    _delegate.goBallistic(velocity);
}

void ScrollDragController::dispose() {
    if (kFlutterMemoryAllocationsEnabled) {
        // [TODO] uncomment below
        //FlutterMemoryAllocations<ScrollDragController>::getInstance()->dispatchObjectDisposed(*this);
    }
    _lastDetails = nullptr; 
    if (onDragCanceled) {
        onDragCanceled();
    }
}

DragScrollActivity::DragScrollActivity(
    ScrollActivityDelegate* delegate,
    std::shared_ptr<ScrollDragController> controller
) : ScrollActivity(delegate), _controller(std::move(controller)) {}

// [TODO] need to support BuildContext
// void DragScrollActivity::dispatchScrollStartNotification(ScrollMetrics metrics, BuildContext* context) {
//     auto lastDetails = _controller->lastDetails();
//     assert(lastDetails && dynamic_cast<DragStartDetails*>(lastDetails.get()));
//     ScrollStartNotification(metrics, context, std::dynamic_pointer_cast<DragStartDetails>(lastDetails)).dispatch(context);
// }

// [TODO] need to support BuildContext
// void DragScrollActivity::dispatchScrollUpdateNotification(ScrollMetrics metrics, BuildContext* context, double scrollDelta) {
//     auto lastDetails = _controller->lastDetails();
//     assert(lastDetails && dynamic_cast<DragUpdateDetails*>(lastDetails.get()));
//     ScrollUpdateNotification(metrics, context, scrollDelta, std::dynamic_pointer_cast<DragUpdateDetails>(lastDetails)).dispatch(context);
// }

// [TODO] need to support BuildContext
// void DragScrollActivity::dispatchOverscrollNotification(ScrollMetrics metrics, BuildContext* context, double overscroll) {
//     auto lastDetails = _controller->lastDetails();
//     assert(lastDetails && dynamic_cast<DragUpdateDetails*>(lastDetails.get()));
//     OverscrollNotification(metrics, context, overscroll, std::dynamic_pointer_cast<DragUpdateDetails>(lastDetails)).dispatch(context);
// }

// [TODO] need to support BuildContext
// void DragScrollActivity::dispatchScrollEndNotification(ScrollMetrics metrics, BuildContext* context) {
//     // We might not have DragEndDetails yet if we're being called from beginActivity.
//     auto lastDetails = _controller->lastDetails();
//     ScrollEndNotification(
//         metrics,
//         context,
//         (lastDetails && dynamic_cast<DragEndDetails*>(lastDetails.get())) ? std::dynamic_pointer_cast<DragEndDetails>(lastDetails) : nullptr
//     ).dispatch(context);
// }

bool DragScrollActivity::getShouldIgnorePointer() const {
    return _controller && _controller->_kind != PointerDeviceKind::TRACKPAD;
}

bool DragScrollActivity::getIsScrolling() const {
    return true;
}

double DragScrollActivity::getVelocity() const {
    return 0.0;
}

void DragScrollActivity::dispose() {
    _controller = nullptr;
    ScrollActivity::dispose();
}

std::string DragScrollActivity::toString() const {
    return describeIdentity(shared_from_this()) + "(" + (_controller ? _controller->toString() : "null") + ")";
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