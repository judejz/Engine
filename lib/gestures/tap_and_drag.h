#ifndef FLUTTER_GESTURES_TAP_AND_DRAG_H
#define FLUTTER_GESTURES_TAP_AND_DRAG_H

#include "recognizer.h"
#include "events.h"
#include <set>
// #include <memory>
// #include <functional>
#include <chrono>

// 发布版删除
// #include "../ui/pointer.h"
#include "velocity_tracker.h"

namespace keels {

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

class BaseTapAndDragGestureRecognizer : public OneSequenceGestureRecognizer {
public:
    using TapDownCallback = std::function<void(const TapDragDownDetails&)>;
    using DragStartCallback = std::function<void(const TapDragStartDetails&)>;
    using DragUpdateCallback = std::function<void(const TapDragUpdateDetails&)>;
    using DragEndCallback = std::function<void(const TapDragEndDetails&)>;
    using TapUpCallback = std::function<void(const TapDragUpDetails&)>;
    using CancelCallback = std::function<void()>;

    BaseTapAndDragGestureRecognizer(
        Duration deadline = Duration(100 * 1000),  // 100 milliseconds
        DragStartBehavior start_behavior = DragStartBehavior::start,
        const std::set<PointerDeviceKind>& supported_devices = {}
    );

    virtual ~BaseTapAndDragGestureRecognizer() = default;

    void setTapDownCallback(TapDownCallback cb) { on_tap_down_ = std::move(cb); }
    void setDragStartCallback(DragStartCallback cb) { on_drag_start_ = std::move(cb); }
    void setDragUpdateCallback(DragUpdateCallback cb) { on_drag_update_ = std::move(cb); }
    void setDragEndCallback(DragEndCallback cb) { on_drag_end_ = std::move(cb); }
    void setTapUpCallback(TapUpCallback cb) { on_tap_up_ = std::move(cb); }
    void setCancelCallback(CancelCallback cb) { on_cancel_ = std::move(cb); }

    void addAllowedPointer(const PointerDownEvent& event) override;
    void handleEvent(std::shared_ptr<PointerEvent> event) override;
    void acceptGesture(int pointer) override;
    void rejectGesture(int pointer) override;
    void didStopTrackingLastPointer(int pointer) override;

protected:
    virtual bool hasSufficientDrag(const PointerEvent& event) const = 0;
    virtual Offset computeDelta(const Offset& delta) const = 0;
    virtual double getPrimaryValue(const Offset& value) const = 0;

private:
    void stopDeadlineTimer();
    void handleDownEvent_(const PointerDownEvent& event) {};    // TODO: handleDownEvent_
    void handleMoveEvent_(const PointerMoveEvent& event);
    void handleUpEvent_(const PointerUpEvent& event) {};        // TODO: handleUpEvent_
    void triggerTapDown_();
    void triggerDragStart_(const PointerEvent& event);
    void triggerDragUpdate_(const PointerMoveEvent& event);
    void triggerDragEnd_();
    void resetState_();

    DragState drag_state_ = DragState::Ready;
    std::unique_ptr<PointerDownEvent> initial_event_;
    std::set<int> tracked_pointers_;
    Duration deadline_duration_;
    DragStartBehavior drag_behavior_;
    // std::unique_ptr<Timer> deadline_timer_;  // TODO: related to Timer

    // callback
    TapDownCallback on_tap_down_;
    DragStartCallback on_drag_start_;
    DragUpdateCallback on_drag_update_;
    DragEndCallback on_drag_end_;
    TapUpCallback on_tap_up_;
    CancelCallback on_cancel_;
};


class TapAndHorizontalDragRecognizer : public BaseTapAndDragGestureRecognizer {
public:
    explicit TapAndHorizontalDragRecognizer(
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
    explicit TapAndPanGestureRecognizer(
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