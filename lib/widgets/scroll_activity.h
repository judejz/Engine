#ifndef FLUTTER_LIB_WIDGETS_SCROLL_ACTIVITY_H
#define FLUTTER_LIB_WIDGETS_SCROLL_ACTIVITY_H

#include <memory>
#include <string>
#include <unordered_set>
#include <optional>
#include "flutter/lib/foundation/diagnostics.h"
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
    virtual void dispose() { }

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
        Simulation* simulation,
        TickerProvider* vsync,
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
    ScrollActivityDelegate* _delegate;
    bool _shouldIgnorePointer;
    std::shared_ptr<AnimationController> _controller;

    void _tick();
    void _end();
};
} // namespace keels
#endif // FLUTTER_LIB_WIDGETS_SCROLL_ACTIVITY_H