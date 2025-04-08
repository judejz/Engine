#ifndef FLUTTER_LIB_GESTURES_MONODRAG_H_
#define FLUTTER_LIB_GESTURES_MONODRAG_H_

#include "flutter/lib/gestures/constants.h"
#include "flutter/lib/gestures/drag_details.h"
#include "flutter/lib/gestures/events.h"
#include "flutter/lib/gestures/recognizer.h"
#include "flutter/lib/gestures/velocity_tracker.h"
#include "flutter/lib/ui/pointer.h"
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <vector>

namespace keels {
namespace {
enum class DragState {
    READY,
    POSSIBLE,
    ACCEPTED,
};

enum class DragDirection {
    HORIZONTAL,
    VERTICAL,
};
} // namespace
/// {@template flutter.gestures.monodrag.GestureDragEndCallback}
/// Signature for when a pointer that was previously in contact with the screen
/// and moving is no longer in contact with the screen.
///
/// The velocity at which the pointer was moving when it stopped contacting
/// the screen is available in the `details`.
/// {@endtemplate}
///
/// Used by [DragGestureRecognizer.onEnd].
using GestureDragEndCallback =
    std::function<void(const DragEndDetails &details)>;
/// Signature for when the pointer that previously triggered a
/// [GestureDragDownCallback] did not complete.
///
/// Used by [DragGestureRecognizer.onCancel].
using GestureDragCancelCallback = std::function<void()>;
/// Signature for a function that builds a [VelocityTracker].
///
/// Used by [DragGestureRecognizer.velocityTrackerBuilder].
using GestureVelocityTrackerBuilder =
    std::function<VelocityTracker(const std::shared_ptr<PointerEvent> &event)>;

/// Recognizes movement.
///
/// In contrast to [MultiDragGestureRecognizer], [DragGestureRecognizer]
/// recognizes a single gesture sequence for all the pointers it watches, which
/// means that the recognizer has at most one drag sequence active at any given
/// time regardless of how many pointers are in contact with the screen.
///
/// [DragGestureRecognizer] is not intended to be used directly. Instead,
/// consider using one of its subclasses to recognize specific types for drag
/// gestures.
///
/// [DragGestureRecognizer] competes on pointer events only when it has at
/// least one non-null callback. If it has no callbacks, it is a no-op.
///
/// See also:
///
///  * [HorizontalDragGestureRecognizer], for left and right drags.
///  * [VerticalDragGestureRecognizer], for up and down drags.
///  * [PanGestureRecognizer], for drags that are not locked to a single axis.
class DragGestureRecognizer : public OneSequenceGestureRecognizer {
public:
    explicit DragGestureRecognizer(
        DragStartBehavior dragStartBehavior = DragStartBehavior::start,
        MultitouchDragStrategy multitouchDragStrategy =
            MultitouchDragStrategy::latestPointer,
        GestureVelocityTrackerBuilder velocityTrackerBuilder = defaultBuilder,
        bool onlyAcceptDragOnThreshold = false,
        std::optional<std::string> debugOwner = std::nullopt,
        std::optional<std::set<PointerDeviceKind>> supportedDevices =
            std::nullopt,
        std::optional<AllowedButtonsFilter> allowedButtonsFilter =
            std::nullopt);

    virtual ~DragGestureRecognizer() = default;

    void addAllowedPointer(std::shared_ptr<PointerDownEvent> &event) override;
    void addAllowedPointerPanZoom(
        std::shared_ptr<PointerPanZoomStartEvent> &event) override;
    bool isPointerAllowed(std::shared_ptr<PointerDownEvent> &event) override;
    /// Determines if a gesture is a fling or not based on velocity.
    ///
    /// A fling calls its gesture end callback with a velocity, allowing the
    /// provider of the callback to respond by carrying the gesture forward with
    /// inertia, for example.
    virtual bool isFlingGesture(const VelocityEstimate &estimate,
                                const PointerDeviceKind &kind) = 0;

    std::optional<Duration> debugLastPendingEventTimestamp();

    static VelocityTracker
    defaultBuilder(const std::shared_ptr<PointerEvent> &event);
    static bool defaultButtonAcceptBehavior(int buttons);

    void addPointer(std::shared_ptr<PointerDownEvent> &event) override;
    /// Configure the behavior of offsets passed to [onStart].
    ///
    /// If set to [DragStartBehavior.start], the [onStart] callback will be
    /// called with the position of the pointer at the time this gesture
    /// recognizer won the arena. If [DragStartBehavior.down], [onStart] will be
    /// called with the position of the first detected down event for the
    /// pointer. When there are no other gestures competing with this gesture in
    /// the arena, there's no difference in behavior between the two settings.
    DragStartBehavior dragStartBehavior;
    /// {@template
    /// flutter.gestures.monodrag.DragGestureRecognizer.multitouchDragStrategy}
    /// Configure the multi-finger drag strategy on multi-touch devices.
    ///
    /// If set to [MultitouchDragStrategy.latestPointer], the drag gesture
    /// recognizer will only track the latest active (accepted by this
    /// recognizer) pointer, which appears to be only one finger dragging.
    ///
    /// If set to [MultitouchDragStrategy.averageBoundaryPointers], all active
    /// pointers will be tracked, and the result is computed from the boundary
    /// pointers.
    ///
    /// If set to [MultitouchDragStrategy.sumAllPointers],
    /// all active pointers will be tracked together and the scrolling offset
    /// is the sum of the offsets of all active pointers
    /// {@endtemplate}
    ///
    /// By default, the strategy is [MultitouchDragStrategy.latestPointer].
    ///
    /// See also:
    ///
    ///  * [MultitouchDragStrategy], which defines several different drag
    ///  strategies for multi-finger drag.
    MultitouchDragStrategy multitouchDragStrategy{};
    /// A pointer has contacted the screen with a primary button and might begin
    /// to move.
    ///
    /// The position of the pointer is provided in the callback's `details`
    /// argument, which is a [DragDownDetails] object.
    ///
    /// See also:
    ///
    ///  * [allowedButtonsFilter], which decides which button will be allowed.
    ///  * [DragDownDetails], which is passed as an argument to this callback.
    GestureDragDownCallback onDown{};
    /// {@template flutter.gestures.monodrag.DragGestureRecognizer.onStart}
    /// A pointer has contacted the screen with a primary button and has begun
    /// to move.
    /// {@endtemplate}
    ///
    /// The position of the pointer is provided in the callback's `details`
    /// argument, which is a [DragStartDetails] object. The [dragStartBehavior]
    /// determines this position.
    ///
    /// See also:
    ///
    ///  * [allowedButtonsFilter], which decides which button will be allowed.
    ///  * [DragStartDetails], which is passed as an argument to this callback.
    GestureDragStartCallback onStart{};
    /// {@template flutter.gestures.monodrag.DragGestureRecognizer.onUpdate}
    /// A pointer that is in contact with the screen with a primary button and
    /// moving has moved again.
    /// {@endtemplate}
    ///
    /// The distance traveled by the pointer since the last update is provided
    /// in the callback's `details` argument, which is a [DragUpdateDetails]
    /// object.
    ///
    /// If this gesture recognizer recognizes movement on a single axis (a
    /// [VerticalDragGestureRecognizer] or [HorizontalDragGestureRecognizer]),
    /// then `details` will reflect movement only on that axis and its
    /// [DragUpdateDetails.primaryDelta] will be non-null.
    /// If this gesture recognizer recognizes movement in all directions
    /// (a [PanGestureRecognizer]), then `details` will reflect movement on
    /// both axes and its [DragUpdateDetails.primaryDelta] will be null.
    ///
    /// See also:
    ///
    ///  * [allowedButtonsFilter], which decides which button will be allowed.
    ///  * [DragUpdateDetails], which is passed as an argument to this callback.
    GestureDragUpdateCallback onUpdate{};
    /// {@template flutter.gestures.monodrag.DragGestureRecognizer.onEnd}
    /// A pointer that was previously in contact with the screen with a primary
    /// button and moving is no longer in contact with the screen and was moving
    /// at a specific velocity when it stopped contacting the screen.
    /// {@endtemplate}
    ///
    /// The velocity is provided in the callback's `details` argument, which is
    /// a [DragEndDetails] object.
    ///
    /// If this gesture recognizer recognizes movement on a single axis (a
    /// [VerticalDragGestureRecognizer] or [HorizontalDragGestureRecognizer]),
    /// then `details` will reflect movement only on that axis and its
    /// [DragEndDetails.primaryVelocity] will be non-null.
    /// If this gesture recognizer recognizes movement in all directions
    /// (a [PanGestureRecognizer]), then `details` will reflect movement on
    /// both axes and its [DragEndDetails.primaryVelocity] will be null.
    ///
    /// See also:
    ///
    ///  * [allowedButtonsFilter], which decides which button will be allowed.
    ///  * [DragEndDetails], which is passed as an argument to this callback.
    GestureDragEndCallback onEnd{};
    /// The pointer that previously triggered [onDown] did not complete.
    ///
    /// See also:
    ///
    ///  * [allowedButtonsFilter], which decides which button will be allowed.
    GestureDragCancelCallback onCancel{};
    /// The minimum distance an input pointer drag must have moved
    /// to be considered a fling gesture.
    ///
    /// This value is typically compared with the distance traveled along the
    /// scrolling axis. If null then [kTouchSlop] is used.
    std::optional<double> minFlingDistance;
    /// The minimum velocity for an input pointer drag to be considered fling.
    ///
    /// This value is typically compared with the magnitude of fling gesture's
    /// velocity along the scrolling axis. If null then [kMinFlingVelocity]
    /// is used.
    std::optional<double> minFlingVelocity;
    /// Fling velocity magnitudes will be clamped to this value.
    ///
    /// If null then [kMaxFlingVelocity] is used.
    std::optional<double> maxFlingVelocity;
    /// Whether the drag threshold should be met before dispatching any drag
    /// callbacks.
    ///
    /// The drag threshold is met when the global distance traveled by a pointer
    /// has exceeded the defined threshold on the relevant axis, i.e. y-axis for
    /// the [VerticalDragGestureRecognizer], x-axis for the
    /// [HorizontalDragGestureRecognizer], and the entire plane for
    /// [PanGestureRecognizer]. The threshold for both
    /// [VerticalDragGestureRecognizer] and [HorizontalDragGestureRecognizer]
    /// are calculated by [computeHitSlop], while [computePanSlop] is used for
    /// [PanGestureRecognizer].
    ///
    /// If true, the drag callbacks will only be dispatched when this recognizer
    /// has won the arena and the drag threshold has been met.
    ///
    /// If false, the drag callbacks will be dispatched immediately when this
    /// recognizer has won the arena.
    ///
    /// This value defaults to false.
    bool onlyAcceptDragOnThreshold;
    /// Determines the type of velocity estimation method to use for a potential
    /// drag gesture, when a new pointer is added.
    ///
    /// To estimate the velocity of a gesture, [DragGestureRecognizer] calls
    /// [velocityTrackerBuilder] when it starts to track a new pointer in
    /// [addAllowedPointer], and add subsequent updates on the pointer to the
    /// resulting velocity tracker, until the gesture recognizer stops tracking
    /// the pointer. This allows you to specify a different velocity estimation
    /// strategy for each allowed pointer added, by changing the type of
    /// velocity tracker this [GestureVelocityTrackerBuilder] returns.
    ///
    /// If left unspecified the default [velocityTrackerBuilder] creates a new
    /// [VelocityTracker] for every pointer added.
    ///
    /// See also:
    ///
    ///  * [VelocityTracker], a velocity tracker that uses least squares
    ///  estimation
    ///    on the 20 most recent pointer data samples. It's a well-rounded
    ///    velocity tracker and is used by default.
    ///  * [IOSScrollViewFlingVelocityTracker], a specialized velocity tracker
    ///  for
    ///    determining the initial fling velocity for a [Scrollable] on iOS, to
    ///    match the native behavior on that platform.
    GestureVelocityTrackerBuilder velocityTrackerBuilder{};
    virtual void handleEvent(std::shared_ptr<PointerEvent> event) override;
    virtual void acceptGesture(int pointer) override;
    virtual void rejectGesture(int pointer) override;
    virtual void didStopTrackingLastPointer(int pointer) override;
    virtual void dispose() override;

protected:
    virtual std::optional<double>
    getPrimaryValueFromOffset(const Offset &value) = 0;
    /// Determines if a gesture is a fling or not, and if so its effective
    /// velocity.
    ///
    /// A fling calls its gesture end callback with a velocity, allowing the
    /// provider of the callback to respond by carrying the gesture forward with
    /// inertia, for example.
    virtual std::shared_ptr<DragEndDetails>
    considerFling(std::shared_ptr<VelocityEstimate> &estimate,
                  const PointerDeviceKind &kind) = 0;
    virtual bool hasSufficientGlobalDistanceToAccept(
        const PointerDeviceKind &pointerDeviceKind,
        std::optional<double> deviceTouchSlop) = 0;
    virtual Offset getDeltaForDetails(const Offset &value) = 0;
    void addPointer_(const std::shared_ptr<PointerEvent> &event);
    void checkDown();
    void checkDrag(int pointer);
    void checkStart(std::optional<Duration> timestamp, int pointer);
    void checkUpdate(std::optional<Duration> sourceTimeStamp,
                     const Offset &delta, std::optional<double> primaryDelta,
                     const Offset &globalPosition,
                     std::optional<Offset> localPosition);
    void checkEnd(int pointer);
    void checkCancel();
    std::optional<int64_t> getMaxSumDeltaPointer(bool positive,
                                                 const DragDirection &axis);
    virtual std::optional<DragDirection> getPrimaryDragAxis();

    double getSumDelta(int pointer, bool positive, const DragDirection &axis);
    void giveUpPointer(int pointer);
    double resolveDelta(int64_t pointer, const DragDirection &axis,
                        const Offset &localDelta);
    void recordMoveDeltaForMultitouch(int pointer, const Offset &local_delta);
    double resolveDeltaForPanGesture(const DragDirection &axis,
                                     const Offset &localDelta);
    Offset resolveLocalDeltaForMultitouch(int pointer,
                                          const Offset &localDelta);
    bool shouldTrackMoveEvent(int pointer);

    // Internal state management
    bool hasDragThresholdBeenMet_{false};
    double globalDistanceMoved_{0.0};
    DragState state_ = DragState::READY;
    Offset lastUpdatedDeltaForPan_ = Offset::zero;
    OffsetPair initialPosition_ = OffsetPair::zero;
    OffsetPair pendingDragOffset_ = OffsetPair::zero;
    OffsetPair finalPosition_ = OffsetPair::zero;
    std::optional<Duration> frameTimeStamp_{};
    std::optional<Duration> lastPendingEventTimestamp_{};
    std::optional<int64_t> activePointer_{};
    std::optional<int64_t> initialButtons_{};
    std::optional<Matrix4> lastTransform_{};
    std::map<int64_t, std::shared_ptr<VelocityTracker>> velocityTrackers_{};
    std::map<int64_t, Offset> moveDeltaBeforeFrame_{};
    std::vector<int64_t> acceptedActivePointers_{};
};
/// Recognizes movement in the vertical direction.
///
/// Used for vertical scrolling.
///
/// See also:
///
///  * [HorizontalDragGestureRecognizer], for a similar recognizer but for
///    horizontal movement.
///  * [MultiDragGestureRecognizer], for a family of gesture recognizers that
///    track each touch point independently.
class VerticalDragGestureRecognizer : public DragGestureRecognizer {
public:
    VerticalDragGestureRecognizer(
        DragStartBehavior dragStartBehavior = DragStartBehavior::start,
        MultitouchDragStrategy multitouchDragStrategy =
            MultitouchDragStrategy::latestPointer,
        GestureVelocityTrackerBuilder velocityTrackerBuilder = defaultBuilder,
        bool onlyAcceptDragOnThreshold = false,
        std::optional<std::string> debugOwner = std::nullopt,
        std::optional<std::set<PointerDeviceKind>> supportedDevices =
            std::nullopt,
        std::optional<AllowedButtonsFilter> allowedButtonsFilter = std::nullopt)
        : DragGestureRecognizer(dragStartBehavior, multitouchDragStrategy,
                                velocityTrackerBuilder,
                                onlyAcceptDragOnThreshold, debugOwner,
                                supportedDevices, allowedButtonsFilter) {}

    ~VerticalDragGestureRecognizer() = default;
    std::string debugDescription() const override;
    bool isFlingGesture(const VelocityEstimate &estimate,
                        const PointerDeviceKind &kind) override;

private:
    Offset getDeltaForDetails(const Offset &value) override;

    std::optional<double>
    getPrimaryValueFromOffset(const Offset &value) override;

    std::shared_ptr<DragEndDetails>
    considerFling(std::shared_ptr<VelocityEstimate> &estimate,
                  const PointerDeviceKind &kind) override;

    bool hasSufficientGlobalDistanceToAccept(
        const PointerDeviceKind &pointerDeviceKind,
        std::optional<double> deviceTouchSlop) override;

    std::optional<DragDirection> getPrimaryDragAxis() override;
};
/// Recognizes movement in the horizontal direction.
///
/// Used for horizontal scrolling.
///
/// See also:
///
///  * [VerticalDragGestureRecognizer], for a similar recognizer but for
///    vertical movement.
///  * [MultiDragGestureRecognizer], for a family of gesture recognizers that
///    track each touch point independently.
class HorizontalDragGestureRecognizer : public DragGestureRecognizer {
public:
    HorizontalDragGestureRecognizer(
        DragStartBehavior dragStartBehavior = DragStartBehavior::start,
        MultitouchDragStrategy multitouchDragStrategy =
            MultitouchDragStrategy::latestPointer,
        GestureVelocityTrackerBuilder velocityTrackerBuilder = defaultBuilder,
        bool onlyAcceptDragOnThreshold = false,
        std::optional<std::string> debugOwner = std::nullopt,
        std::optional<std::set<PointerDeviceKind>> supportedDevices =
            std::nullopt,
        std::optional<AllowedButtonsFilter> allowedButtonsFilter = std::nullopt)
        : DragGestureRecognizer(dragStartBehavior, multitouchDragStrategy,
                                velocityTrackerBuilder,
                                onlyAcceptDragOnThreshold, debugOwner,
                                supportedDevices, allowedButtonsFilter) {}
    ~HorizontalDragGestureRecognizer() = default;
    std::string debugDescription() const override;
    bool isFlingGesture(const VelocityEstimate &estimate,
                        const PointerDeviceKind &kind) override;

private:
    Offset getDeltaForDetails(const Offset &value) override;
    std::optional<double>
    getPrimaryValueFromOffset(const Offset &value) override;
    std::shared_ptr<DragEndDetails>
    considerFling(std::shared_ptr<VelocityEstimate> &estimate,
                  const PointerDeviceKind &kind) override;
    bool hasSufficientGlobalDistanceToAccept(
        const PointerDeviceKind &pointerDeviceKind,
        std::optional<double> deviceTouchSlop) override;
    std::optional<DragDirection> getPrimaryDragAxis() override;
};

/// Recognizes movement both horizontally and vertically.
///
/// See also:
///
///  * [ImmediateMultiDragGestureRecognizer], for a similar recognizer that
///    tracks each touch point independently.
///  * [DelayedMultiDragGestureRecognizer], for a similar recognizer that
///    tracks each touch point independently, but that doesn't start until
///    some time has passed.
class PanGestureRecognizer : public DragGestureRecognizer {
public:
    PanGestureRecognizer(
        DragStartBehavior dragStartBehavior = DragStartBehavior::start,
        MultitouchDragStrategy multitouchDragStrategy =
            MultitouchDragStrategy::latestPointer,
        GestureVelocityTrackerBuilder velocityTrackerBuilder = defaultBuilder,
        bool onlyAcceptDragOnThreshold = false,
        std::optional<std::string> debugOwner = std::nullopt,
        std::optional<std::set<PointerDeviceKind>> supportedDevices =
            std::nullopt,
        std::optional<AllowedButtonsFilter> allowedButtonsFilter = std::nullopt)
        : DragGestureRecognizer(dragStartBehavior, multitouchDragStrategy,
                                velocityTrackerBuilder,
                                onlyAcceptDragOnThreshold, debugOwner,
                                supportedDevices, allowedButtonsFilter) {}
    ~PanGestureRecognizer() = default;
    std::string debugDescription() const override;
    bool isFlingGesture(const VelocityEstimate &estimate,
                        const PointerDeviceKind &kind) override;

private:
    Offset getDeltaForDetails(const Offset &value) override;
    std::optional<double>
    getPrimaryValueFromOffset(const Offset &value) override;
    std::shared_ptr<DragEndDetails>
    considerFling(std::shared_ptr<VelocityEstimate> &estimate,
                  const PointerDeviceKind &kind) override;
    bool hasSufficientGlobalDistanceToAccept(
        const PointerDeviceKind &pointerDeviceKind,
        std::optional<double> deviceTouchSlop) override;
};
} // namespace keels
#endif // FLUTTER_LIB_GESTURES_MONODRAG_H_