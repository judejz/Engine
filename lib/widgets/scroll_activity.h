#ifndef FLUTTER_LIB_WIDGETS_SCROLL_ACTIVITY_H
#define FLUTTER_LIB_WIDGETS_SCROLL_ACTIVITY_H

#include <memory>
#include <optional>
#include <string>
#include <unordered_set>
#include "flutter/lib/foundation/diagnostics.h"
#include "flutter/lib/gestures/drag.h"
#include "flutter/lib/painting/basic_types.h"
#include "flutter/lib/widgets/scroll_metrics.h"
#include "flutter/lib/animation/animation_controller.h"

namespace keels {
/// A backend for a [ScrollActivity].
///
/// Used by subclasses of [ScrollActivity] to manipulate the scroll view that
/// they are acting upon.
///
/// See also:
///
///  * [ScrollActivity], which uses this class as its delegate.
///  * [ScrollPositionWithSingleContext], the main implementation of this interface.
class ScrollActivityDelegate {
public:
    ScrollActivityDelegate() = default;
    virtual ~ScrollActivityDelegate() = default;

    // The direction in which the scroll view scrolls.
    virtual AxisDirection getAxisDirection() const = 0;

    // Update the scroll position to the given pixel value.
    virtual double setPixels(double pixels) = 0;

    // Updates the scroll position by the given amount.
    // Appropriate for when the user is directly manipulating the scroll position, 
    // for example by dragging the scroll view. Typically applies [ScrollPhysics.applyPhysicsToUserOffset]
    // and other transformations that are appropriate for user-driving scrolling.
    virtual void applyUserOffset(double delta) = 0;

    // Terminate the current activity and start an idle activity.
    virtual void goIdle() = 0;

    // Terminate the current activity and start a ballistic activity with the given velocity.
    virtual void goBallistic(double velocity) = 0;
};
/// Base class for scrolling activities like dragging and flinging.
///
/// See also:
///
///  * [ScrollPosition], which uses [ScrollActivity] objects to manage the
///    [ScrollPosition] of a [Scrollable].
class ScrollActivity : public std::enable_shared_from_this<ScrollActivity> {
public:
    ScrollActivity() = default;
    explicit ScrollActivity(ScrollActivityDelegate* delegate) : _delegate(delegate) {}
    virtual ~ScrollActivity() = default;

    // The delegate that this activity will use to actuate the scroll view.
    ScrollActivityDelegate* getDelegate() const {
        return _delegate;
    }

    /// Updates the activity's link to the [ScrollActivityDelegate].
    ///
    /// This should only be called when an activity is being moved from a defunct
    /// (or about-to-be defunct) [ScrollActivityDelegate] object to a new one.
    void updateDelegate(ScrollActivityDelegate* value);

    /// Called by the [ScrollActivityDelegate] when it has changed type (for
    /// example, when changing from an Android-style scroll position to an
    /// iOS-style scroll position). If this activity can differ between the two
    /// modes, then it should tell the position to restart that activity
    /// appropriately.
    ///
    /// For example, [BallisticScrollActivity]'s implementation calls
    /// [ScrollActivityDelegate.goBallistic].
    virtual void resetActivity() { }

    /// Dispatch a [ScrollStartNotification] with the given metrics.
    // [TODO] need to support BuildContext
    // void dispatchScrollStartNotification(ScrollMetrics metrics, std::optional<BuildContext&> context) {
    //     ScrollStartNotification(metrics, context).dispatch(context);
    // }

    /// Dispatch a [ScrollUpdateNotification] with the given metrics and scroll delta.
    // [TODO] need to support BuildContext
    // void dispatchScrollUpdateNotification(ScrollMetrics metrics, BuildContext& context, double scrollDelta) {
    //     ScrollUpdateNotification(metrics, context, scrollDelta).dispatch(context);
    // }

    /// Dispatch an [OverscrollNotification] with the given metrics and overscroll.
    // [TODO] need to support BuildContext
    // void dispatchOverscrollNotification(ScrollMetrics metrics, BuildContext& context, double overscroll) {
    //     OverscrollNotification(metrics, context, overscroll).dispatch(context);
    // }

    /// Dispatch a [ScrollEndNotification] with the given metrics and overscroll.
    // [TODO] need to support BuildContext
    // void dispatchScrollEndNotification(ScrollMetrics metrics, BuildContext& context) {
    //     ScrollEndNotification(metrics, context).dispatch(context);
    // }

    /// Called when the scroll view that is performing this activity changes its metrics.
    virtual void applyNewDimensions() { }

    /// Whether the scroll view should ignore pointer events while performing this activity.
    ///
    /// See also:
    ///  * [isScrolling], which describes whether the activity is considered to represent user interaction or not.
    virtual bool getShouldIgnorePointer() const = 0;

    /// Whether performing this activity constitutes scrolling.
    ///
    /// Used, for example, to determine whether the user scroll
    /// direction (see [ScrollPosition.userScrollDirection]) is
    /// [ScrollDirection.idle].
    ///
    /// See also:
    ///
    ///  * [shouldIgnorePointer], which controls whether pointer events
    ///    are allowed while the activity is live.
    ///  * [UserScrollNotification], which exposes this status.
    virtual bool getIsScrolling() const = 0;

    /// If applicable, the velocity at which the scroll offset is currently
    /// independently changing (i.e. without external stimuli such as a dragging
    /// gestures) in logical pixels per second for this activity.
    virtual double getVelocity() const = 0;

    /// Called when the scroll view stops performing this activity.
    virtual void dispose() {}

    virtual std::string toString() const;

    bool _isDisposed = false;

private:
    ScrollActivityDelegate* _delegate;
};

/// A scroll activity that does nothing.
///
/// When a scroll view is not scrolling, it is performing the idle activity.
///
/// If the [Scrollable] changes dimensions, this activity triggers a ballistic
/// activity to restore the view.
class IdleScrollActivity : public ScrollActivity {
    public:
        /// Creates a scroll activity that does nothing.
        explicit IdleScrollActivity(ScrollActivityDelegate* delegate) : ScrollActivity(delegate) {}
      
        void applyNewDimensions() override;
        bool getShouldIgnorePointer() const override;
        bool getIsScrolling() const override;
        double getVelocity() const override;
};

/// Interface for holding a [Scrollable] stationary.
///
/// An object that implements this interface is returned by
/// [ScrollPosition.hold]. It holds the scrollable stationary until an activity
/// is started or the [cancel] method is called.
class ScrollHoldController {
public:
    /// Release the [Scrollable], potentially letting it go ballistic if
    /// necessary.
    virtual void cancel() = 0;

    /// Virtual destructor to ensure proper cleanup of derived classes
    virtual ~ScrollHoldController() = default;
};

/// A scroll activity that does nothing but can be released to resume
/// normal idle behavior.
///
/// This is used while the user is touching the [Scrollable] but before the
/// touch has become a [Drag].
///
/// For the purposes of [ScrollNotification]s, this activity does not constitute
/// scrolling, and does not prevent the user from interacting with the contents
/// of the [Scrollable] (unlike when a drag has begun or there is a scroll
/// animation underway).
class HoldScrollActivity : public ScrollActivity, public ScrollHoldController {
public:
    /// Creates a scroll activity that does nothing.
    HoldScrollActivity(
        ScrollActivityDelegate* delegate,
        std::optional<std::function<void()>> onHoldCanceled
    ) : ScrollActivity(delegate),
        _onHoldCanceled(std::move(onHoldCanceled)) {}

    /// Called when [dispose] is called.
    std::optional<std::function<void()>> _onHoldCanceled;

    bool getShouldIgnorePointer() const override { return false; }

    bool getIsScrolling() const override { return false; }

    double getVelocity() const override { return 0.0; }

    void cancel() override {
        getDelegate()->goBallistic(0.0);
    }

    void dispose() override {
        if (_onHoldCanceled) {
            (*_onHoldCanceled)();
        }
        ScrollActivity::dispose();
    }
};

class DragDetails {
public:
    enum class Type { START, UPDATE, END } type;
    
    union {
        DragStartDetails start;
        DragUpdateDetails update;
        DragEndDetails end;
    };

    DragDetails(const DragStartDetails& d) 
        : type(Type::START), start(d) {}
    
    DragDetails(const DragUpdateDetails& d)
        : type(Type::UPDATE), update(d) {}
    
    DragDetails(const DragEndDetails& d)
        : type(Type::END), end(d) {}
    
    ~DragDetails() {
        switch(type) {
            case Type::START: start.~DragStartDetails(); break;
            case Type::UPDATE: update.~DragUpdateDetails(); break;
            case Type::END: end.~DragEndDetails(); break;
        }
    }

    DragDetails& operator=(DragDetails&& other) noexcept {
        if (this != &other) {
            this->~DragDetails();
            switch (other.type) {
                case Type::START:
                    new(this) DragDetails(other.start);
                    break;
                case Type::UPDATE:
                    new(this) DragDetails(other.update);
                    break;
                case Type::END:
                    new(this) DragDetails(other.end);
                    break;
            }
        }
        return *this;
    }
    
    DragDetails& operator=(const DragDetails&) = delete;
};

/// Scrolls a scroll view as the user drags their finger across the screen.
///
/// See also:
///
///  * [DragScrollActivity], which is the activity the scroll view performs
///    while a drag is underway.
class ScrollDragController : public Drag,
                             public std::enable_shared_from_this<ScrollDragController> {
public:
    /// Creates an object that scrolls a scroll view as the user drags their
    /// finger across the screen.
    ScrollDragController(
        ScrollActivityDelegate& delegate,
        const DragStartDetails& details,
        std::function<void()> onDragCanceled = nullptr,
        std::optional<double> carriedVelocity = std::nullopt,
        std::optional<double> motionStartDistanceThreshold = std::nullopt
    );

    ScrollActivityDelegate& getDelegate() const { return _delegate; }
    
    void updateDelegate(ScrollActivityDelegate& value);

    void update(const DragUpdateDetails& details) override;

    void end(const DragEndDetails& details) override;

    void cancel() override {_delegate.goBallistic(0.0);}

    /// Called by the delegate when it is no longer sending events to this object.
    void dispose();

    std::string toString() const {return describeIdentity(shared_from_this());}

    /// The type of input device driving the drag.
    const PointerDeviceKind _kind;

private:
    /// Determines whether to lose the existing incoming velocity when starting
    /// the drag.
    void _maybeLoseMomentum(double offset, std::optional<Duration> timestamp);

    /// If a motion start threshold exists, determine whether the threshold needs
    /// to be broken to scroll. Also possibly apply an offset adjustment when
    /// threshold is first broken.
    ///
    /// Returns `0.0` when stationary or within threshold. Returns `offset`
    /// transparently when already in motion.
    double _adjustForScrollStartThreshold(double offset, std::optional<Duration> timestamp);

    /// The object that will actuate the scroll view as the user drags.
    ScrollActivityDelegate& _delegate;

    const std::function<void()> _onDragCanceled;

    /// Velocity that was present from a previous [ScrollActivity] when this drag
    /// began.
    const std::optional<double> _carriedVelocity;

    /// Amount of pixels in either direction the drag has to move by to start
    /// scroll movement again after each time scrolling came to a stop.
    const std::optional<double> _motionStartDistanceThreshold;

    /// The most recently observed [DragStartDetails], [DragUpdateDetails], or
    /// [DragEndDetails] object.
    std::shared_ptr<DragDetails> _lastDetails;

    std::optional<Duration> _lastNonStationaryTimestamp;

    bool _retainMomentum;

    /// Null if already in motion or has no [motionStartDistanceThreshold].
    std::optional<double> _offsetSinceLastStop;

    std::optional<DragEndDetails> _endDetails;

    /// Called when [dispose] is called.
    std::function<void()> onDragCanceled;

    /// Maximum amount of time interval the drag can have consecutive stationary
    /// pointer update events before losing the momentum carried from a previous
    /// scroll activity.
    static const Duration MOMENTUM_RETAIN_STATIONARY_DURATION_THRESHOLD;

    /// The minimum amount of velocity needed to apply the [carriedVelocity] at
    /// the end of a drag. Expressed as a factor. For example with a
    /// [carriedVelocity] of 2000, we will need a velocity of at least 1000 to
    /// apply the [carriedVelocity] as well. If the velocity does not meet the
    /// threshold, the [carriedVelocity] is lost. Decided by fair eyeballing
    /// with the scroll_overlay platform test.
    static constexpr double MOMENTUM_RETAIN_VELOCITY_THRESHOLD_FACTOR = 0.5;

    /// Maximum amount of time interval the drag can have consecutive stationary
    /// pointer update events before needing to break the
    /// [motionStartDistanceThreshold] to start motion again.
    static const Duration MOTION_STOPPED_DURATION_THRESHOLD;

    /// The drag distance past which, a [motionStartDistanceThreshold] breaking
    /// drag is considered a deliberate fling.
    static constexpr double BIG_THRESHOLD_BREAK_DISTANCE = 24.0;

    bool _reversed() const;
};

/// The activity a scroll view performs when the user drags their finger
/// across the screen.
///
/// See also:
///
///  * [ScrollDragController], which listens to the [Drag] and actually scrolls
///    the scroll view.
class DragScrollActivity : public ScrollActivity {
public:
    /// Creates an activity for when the user drags their finger across the
    /// screen.
    DragScrollActivity(
        ScrollActivityDelegate* delegate,
        std::shared_ptr<ScrollDragController> controller
    );

    // [TODO] need to support BuildContext
    // void dispatchScrollStartNotification(ScrollMetrics metrics, BuildContext* context) override;

    // [TODO] need to support BuildContext
    // void dispatchScrollUpdateNotification(ScrollMetrics metrics, BuildContext* context, double scrollDelta) override;
    
    // [TODO] need to support BuildContext
    // void dispatchOverscrollNotification(ScrollMetrics metrics, BuildContext* context, double overscroll) override;
    
    // [TODO] need to support BuildContext
    // void dispatchScrollEndNotification(ScrollMetrics metrics, BuildContext* context) override;

    bool getShouldIgnorePointer() const override;
    bool getIsScrolling() const override;
    double getVelocity() const override;

    void dispose() override;
    std::string toString() const override;

private:
    std::shared_ptr<ScrollDragController> _controller;
};

/// An activity that animates a scroll view based on animation parameters.
///
/// For example, a [DrivenScrollActivity] is used to implement
/// [ScrollController.animateTo].
///
/// See also:
///
///  * [BallisticScrollActivity], which animates a scroll view based on a
///    physics [Simulation].
class DrivenScrollActivity : public ScrollActivity {
public:
    /// Creates an activity that animates a scroll view based on animation
    /// parameters.
    DrivenScrollActivity(
        ScrollActivityDelegate* delegate,
        double from,
        double to,
        const Duration& duration,
        const Curve& curve,
        TickerProvider& vsync
    );

    /// A [Future] that completes when the activity stops.
    ///
    /// For example, this [Future] will complete if the animation reaches the end
    /// or if the user interacts with the scroll view in way that causes the
    /// animation to stop before it reaches the end.
    std::future<void> getDone();

    // [TODO] need to support BuildContext
    // void dispatchOverscrollNotification(ScrollMetrics metrics, BuildContext* context, double overscroll) override;
    
    bool getShouldIgnorePointer() const override;
    bool getIsScrolling() const override;
    double getVelocity() const override;
    void dispose() override;
    std::string toString() const override;

private:
    void _tick();
    void _end();

    std::promise<void> _completer;
    std::shared_ptr<AnimationController> _controller;
};

/// An activity that animates a scroll view based on a physics [Simulation].
///
/// A [BallisticScrollActivity] is typically used when the user lifts their
/// finger off the screen to continue the scrolling gesture with the current velocity.
///
/// [BallisticScrollActivity] is also used to restore a scroll view to a valid
/// scroll offset when the geometry of the scroll view changes. In these
/// situations, the [Simulation] typically starts with a zero velocity.
///
/// See also:
///
///  * [DrivenScrollActivity], which animates a scroll view based on a set of
///    animation parameters.
class BallisticScrollActivity : public ScrollActivity {
public:
    /// Creates an activity that animates a scroll view based on a [simulation].
    BallisticScrollActivity(
        ScrollActivityDelegate* delegate,
        Simulation& simulation,
        TickerProvider& vsync,
        bool shouldIgnorePointer);

    void resetActivity() override;
    void applyNewDimensions() override;
    bool getShouldIgnorePointer() const override;
    bool getIsScrolling() const override;
    double getVelocity() const override;
    void dispose() override;
    std::string toString() const override;

protected:
    bool applyMoveTo(double value);

private:
    bool _shouldIgnorePointer;
    std::shared_ptr<AnimationController> _controller;

    void _tick();
    void _end();
};
} // namespace keels
#endif // FLUTTER_LIB_WIDGETS_SCROLL_ACTIVITY_H