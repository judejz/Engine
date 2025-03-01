#ifndef FLUTTER_GESTURES_TAP_AND_DRAG_H
#define FLUTTER_GESTURES_TAP_AND_DRAG_H

#include "recognizer.h"
#include "events.h"
#include "velocity_tracker.h"
#include <set>
#include <chrono>

// 发布版删除
// #include "../ui/pointer.h"
// #include "velocity_tracker.h"
// #include "pointer_router.h"
// #include "gesture_settings.h"
// #include "../base/duration.h"

namespace keels {

double _getGlobalDistance(
    const PointerEvent& event, 
    const std::optional<OffsetPair>& origin
) {
    if (!origin.has_value()) {
        return 0.0;
    }
    return (event.getPosition() - origin->global).distance();
}

// The possible states of a [BaseTapAndDragGestureRecognizer].
enum class DragState {
    // The recognizer is ready to start recognizing a drag.
    Ready,
    // The sequence of pointer events seen thus far is consistent with a drag but
    // it has not been accepted definitively.
    Possible,
    // The sequence of pointer events has been accepted definitively as a drag.
    Accepted
};

// TODO： TapDragDownDetails, TapDragUpDetails, TapDragStartDetails, 
//      TapDragUpdateDetails, TapDragEndDetails with Diagnosticable(in foundation)

//=== TapDragDownDetails ===//
class TapDragDownDetails {
public:
    TapDragDownDetails(
        const Offset& global,
        const Offset& local,
        std::optional<PointerDeviceKind> kind,
        int count
    ) : global_pos(global),
        local_pos(local),
        device_kind(kind),
        tap_count(count) {}

    const Offset& globalPosition() const & noexcept { return global_pos; }
    const Offset& localPosition() const & noexcept { return local_pos; }
    std::optional<PointerDeviceKind> deviceKind() const noexcept { return device_kind; }
    int consecutiveTapCount() const noexcept { return tap_count; }

private:
    Offset global_pos;
    Offset local_pos;
    std::optional<PointerDeviceKind> device_kind;
    int tap_count;
};

//=== TapDragUpDetails ===//
class TapDragUpDetails {
public:
    TapDragUpDetails(
        PointerDeviceKind kind,
        const Offset& global,
        const Offset& local,
        int count
    ) : device_kind(kind),
        global_pos(global),
        local_pos(local),
        tap_count(count) {}

    const Offset& globalPosition() const & noexcept { return global_pos; }
    const Offset& localPosition() const & noexcept { return local_pos; }
    PointerDeviceKind deviceKind() const noexcept { return device_kind; }
    int consecutiveTapCount() const noexcept { return tap_count; }

private:
    PointerDeviceKind device_kind;
    Offset global_pos;
    Offset local_pos;
    int tap_count;
};

//=== TapDragStartDetails ===//
class TapDragStartDetails {
public:
    TapDragStartDetails(
        std::optional<Duration> timestamp,
        const Offset& global,
        const Offset& local,
        std::optional<PointerDeviceKind> kind,
        int count
    ) : source_timestamp(timestamp),
        global_pos(global),
        local_pos(local),
        device_kind(kind),
        tap_count(count) {}

    std::optional<Duration> sourceTimestamp() const noexcept { return source_timestamp; }
    const Offset& globalPosition() const & noexcept { return global_pos; }
    const Offset& localPosition() const & noexcept { return local_pos; }
    std::optional<PointerDeviceKind> deviceKind() const noexcept { return device_kind; }
    int consecutiveTapCount() const noexcept { return tap_count; }

private:
    std::optional<Duration> source_timestamp;
    Offset global_pos;
    Offset local_pos;
    std::optional<PointerDeviceKind> device_kind;
    int tap_count;
};

//=== TapDragUpdateDetails ===//
class TapDragUpdateDetails {
public:
    TapDragUpdateDetails(
        std::optional<Duration> timestamp,
        const Offset& delta_,
        std::optional<double> primary_delta_,
        std::optional<PointerDeviceKind> kind,
        const Offset& global,
        const Offset& local,
        const Offset& offset_from_origin_,
        const Offset& local_offset_from_origin_,
        int count
    ) : source_timestamp(timestamp),
        delta_(delta_),
        primary_delta(primary_delta_),
        global_pos(global),
        device_kind(kind),
        local_pos(local),
        offset_from_origin(offset_from_origin_),
        local_offset_from_origin(local_offset_from_origin_),
        tap_count(count) 
    {
        assert(!primary_delta.has_value() || 
               (primary_delta == delta_.dx() && delta_.dy() == 0.0) ||
               (primary_delta == delta_.dy() && delta_.dx() == 0.0));
    }

    std::optional<Duration> sourceTimestamp() const noexcept { return source_timestamp; }
    const Offset& delta() const & noexcept { return delta_; }
    std::optional<double> primaryDelta() const noexcept { return primary_delta; }
    const Offset& globalPosition() const & noexcept { return global_pos; }
    std::optional<PointerDeviceKind> deviceKind() const noexcept { return device_kind; }
    const Offset& localPosition() const & noexcept { return local_pos; }
    const Offset& offsetFromOrigin() const & noexcept { return offset_from_origin; }
    const Offset& localOffsetFromOrigin() const & noexcept { return local_offset_from_origin; }
    int consecutiveTapCount() const noexcept { return tap_count; }

private:
    std::optional<Duration> source_timestamp;
    Offset delta_;
    std::optional<double> primary_delta;
    Offset global_pos;
    std::optional<PointerDeviceKind> device_kind;
    Offset local_pos;
    Offset offset_from_origin;
    Offset local_offset_from_origin;
    int tap_count;
};

//=== TapDragEndDetails ===//
class TapDragEndDetails {
public:
    TapDragEndDetails(
        const Velocity& velocity,
        std::optional<double> primary_velocity_,
        int count_
    ) : velocity_(velocity),
        primary_velocity(primary_velocity_),
        tap_count(count_) 
    {
        assert(!primary_velocity.has_value() || 
               primary_velocity == velocity_.pixelsPerSecond.dx() ||
               primary_velocity == velocity_.pixelsPerSecond.dy());
    }

    Velocity velocity() const noexcept { return velocity_; }
    std::optional<double> primaryVelocity() const noexcept { return primary_velocity; }
    int consecutiveTapCount() const noexcept { return tap_count; }

private:
    Velocity velocity_;
    std::optional<double> primary_velocity;
    int tap_count;
};

/// A base class for gesture recognizers that recognize taps and movements.
///
/// Takes on the responsibilities of [TapGestureRecognizer] and
/// [DragGestureRecognizer] in one [GestureRecognizer].
class BaseTapAndDragGestureRecognizer
    : public OneSequenceGestureRecognizer {
public:
    // Public state available to [OneSequenceGestureRecognizer].
    std::optional<PointerDownEvent> currentDown() const { return _down; }

    // The [PointerUpEvent] that was most recently tracked in [handleEvent].
    std::optional<PointerUpEvent> currentUp() const { return _up; }

    // The number of consecutive taps that the most recently tracked [PointerDownEvent]
    // in [currentDown] represents.
    int consecutiveTapCount() const { return _consecutiveTapCount; }

    // The upper limit for the [consecutiveTapCount]. When this limit is reached
    // all tap related state is reset and a new tap series is tracked.
    //
    // If this value is null, [consecutiveTapCount] can grow infinitely large.
    std::optional<int64_t> maxConsecutiveTap() const { return _maxConsecutiveTap; }

    BaseTapAndDragGestureRecognizer(
        std::optional<std::string> debugOwner = std::nullopt,
        std::optional<std::set<PointerDeviceKind>> supportedDevices = std::nullopt,
        std::function<bool(int64_t)> allowedButtonsFilter = nullptr
    );

    // TODO: realization
    BaseTapAndDragGestureRecognizer(
        Duration deadline = Duration(100 * 1000),  // 100 milliseconds
        DragStartBehavior start_behavior = DragStartBehavior::start,
        const std::set<PointerDeviceKind>& supported_devices = {}
    );

    ~BaseTapAndDragGestureRecognizer() override;

    DragStartBehavior dragStartBehavior = DragStartBehavior::start;
    std::optional<Duration> dragUpdateThrottleFrequency;

    std::function<void(const TapDragDownDetails&)> onTapDown;
    std::function<void(const TapDragUpDetails&)> onTapUp;
    std::function<void(const TapDragStartDetails&)> onDragStart;
    std::function<void(const TapDragUpdateDetails&)> onDragUpdate;
    std::function<void(const TapDragEndDetails&)> onDragEnd;
    std::function<void()> onCancel;

    std::string debugDescription() const override { return "tap_and_drag"; }

protected:
    virtual bool hasSufficientDrag(const PointerEvent& event) const = 0;
    virtual Offset computeDelta(const Offset& delta) const = 0;
    virtual double getPrimaryValue(const Offset& value) const = 0;

    void addAllowedPointer(const PointerDownEvent& event) override;
    bool isPointerAllowed(const PointerDownEvent& event) override;
    void handleEvent(std::shared_ptr<PointerEvent> event) override;
    void handleNonAllowedPointer(const PointerDownEvent& event) override;
    void resolve(const GestureDisposition& disposition) override;
    void resolvePointer(int pointer, GestureDisposition disposition) override;
    void acceptGesture(int pointer) override;
    void rejectGesture(int pointer) override;
    void didStopTrackingLastPointer(int pointer) override;
    void dispose() override;

    void _trackTap(const PointerDownEvent& event);
    bool _hasSameButton(int64_t buttons) const;
    bool _isWithinConsecutiveTapTolerance(const Offset& secondTapOffset) const;
    bool _representsSameSeries(const PointerDownEvent& event) const;
    void _consecutiveTapTimerStart();
    void _consecutiveTapTimerStop();
    void _consecutiveTapTimerTimeout();
    void _tapTrackerReset();

private:
    int _consecutiveTapCount = 0;
    std::optional<int64_t> _maxConsecutiveTap = 2;

    std::optional<OffsetPair> _originPosition;
    std::optional<int64_t> _previousButtons;

    // std::unique_ptr<Timer> _consecutiveTapTimer;     // TODO: Timer
    std::optional<Offset> _lastTapOffset;

    std::function<void()> onTapTrackStart;
    std::function<void()> onTapTrackReset;

    enum class DragState { ready, possible, accepted };

    void _acceptDrag(const PointerEvent& event);
    void _checkDrag(const PointerMoveEvent& event);
    void _checkTapDown(const PointerDownEvent& event);
    void _checkTapUp(const PointerUpEvent& event);
    void _checkDragStart(const PointerEvent& event);
    void _checkDragUpdate(const PointerEvent& event);
    void _checkDragEnd();
    void _checkCancel();
    void _didExceedDeadlineWithEvent(const PointerDownEvent& event);
    void _didExceedDeadline();
    void _giveUpPointer(int64_t pointer);
    void _resetTaps();
    void _resetDragUpdateThrottle();
    void _stopDeadlineTimer();

    bool _pastSlopTolerance = false;
    bool _sentTapDown = false;
    bool _wonArenaForPrimaryPointer = false;

    std::optional<int64_t> _primaryPointer;
    // std::unique_ptr<Timer> _deadlineTimer;   // TODO: Timer
    const Duration _deadline;

    DragState _dragState = DragState::ready;
    std::optional<PointerDownEvent> _down;  // TODO: .cc初始化
    std::optional<PointerUpEvent> _up;      // TODO: .cc初始化
    std::optional<PointerMoveEvent> _start;   // TODO: 解引用后父类无法用子类初始化
    OffsetPair _initialPosition = OffsetPair::zero;
    double _globalDistanceMoved = 0.0;
    double _globalDistanceMovedAllAxes = 0.0;
    std::optional<OffsetPair> _correctedPosition;

    std::unique_ptr<TapDragUpdateDetails> _lastDragUpdateDetails;
    // std::unique_ptr<Timer> _dragUpdateThrottleTimer; // TODO: Timer

    std::set<int64_t> _acceptedActivePointers;
};

class TapAndHorizontalDragRecognizer : public BaseTapAndDragGestureRecognizer {
public:
    TapAndHorizontalDragRecognizer(
        Duration deadline = Duration(100 * 1000),  // 100 milliseconds
        const std::set<PointerDeviceKind>& supported_devices = {}
    ) : BaseTapAndDragGestureRecognizer(deadline, DragStartBehavior::start, supported_devices) {}

protected:
    bool hasSufficientDrag(const PointerEvent& event) const override;
    Offset computeDelta(const Offset& delta) const override;
    double getPrimaryValue(const Offset& value) const override;
};


class TapAndPanGestureRecognizer : public BaseTapAndDragGestureRecognizer {
public:
    TapAndPanGestureRecognizer(
        Duration deadline = Duration(100 * 1000),  // 100 milliseconds
        const std::set<PointerDeviceKind>& supported_devices = {}
    ) : BaseTapAndDragGestureRecognizer(deadline, DragStartBehavior::start, supported_devices) {}

protected:
    bool hasSufficientDrag(const PointerEvent& event) const override;
    Offset computeDelta(const Offset& delta) const override;
    double getPrimaryValue(const Offset& value) const override;
};

}   // namespace keels

#endif // TAP_DRAG_GESTURE_RECOGNIZER_H