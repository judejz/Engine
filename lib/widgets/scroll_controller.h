#ifndef FLUTTER_LIB_WIDGETS_SCROLL_CONTROLLER_H
#define FLUTTER_LIB_WIDGETS_SCROLL_CONTROLLER_H

#include <vector>
#include <future>
#include <cassert>
#include <functional>
#include <algorithm>
#include "flutter/lib/foundation/change_notifier.h"
#include "flutter/lib/foundation/diagnostics.h"
#include "flutter/lib/widgets/scroll_context.h"
#include "flutter/lib/widgets/scroll_physics.h"
#include "flutter/lib/widgets/scroll_position.h"

namespace keels {
/// Controls a scrollable widget.
///
/// Scroll controllers are typically stored as member variables in [State]
/// objects and are reused in each [State.build]. A single scroll controller can
/// be used to control multiple scrollable widgets, but some operations, such
/// as reading the scroll [offset], require the controller to be used with a
/// single scrollable widget.
///
/// A scroll controller creates a [ScrollPosition] to manage the state specific
/// to an individual [Scrollable] widget. To use a custom [ScrollPosition],
/// subclass [ScrollController] and override [createScrollPosition].
///
/// A [ScrollController] is a [Listenable]. It notifies its listeners whenever
/// any of the attached [ScrollPosition]s notify _their_ listeners (i.e.
/// whenever any of them scroll). It does not notify its listeners when the list
/// of attached [ScrollPosition]s changes.
///
/// Typically used with [ListView], [GridView], [CustomScrollView].
///
/// See also:
///
///  * [ListView], [GridView], [CustomScrollView], which can be controlled by a
///    [ScrollController].
///  * [Scrollable], which is the lower-level widget that creates and associates
///    [ScrollPosition] objects with [ScrollController] objects.
///  * [PageController], which is an analogous object for controlling a
///    [PageView].
///  * [ScrollPosition], which manages the scroll offset for an individual
///    scrolling widget.
///  * [ScrollNotification] and [NotificationListener], which can be used to watch
///    the scroll position without using a [ScrollController].
class ScrollController : public ChangeNotifier {
public:
    ScrollController(double initialScrollOffset = 0.0, bool keepScrollOffset = true, const std::string& debugLabel = "")
        : initialScrollOffset_(initialScrollOffset), keepScrollOffset_(keepScrollOffset), debugLabel_(debugLabel) { }

    /// The initial value to use for [offset].
    ///
    /// New [ScrollPosition] objects that are created and attached to this
    /// controller will have their offset initialized to this value
    /// if [keepScrollOffset] is false or a scroll offset hasn't been saved yet.
    ///
    /// Defaults to 0.0.
    double getInitialScrollOffset() const;

    bool getKeepScrollOffset() const;

    /// The currently attached positions.
    ///
    /// This should not be mutated directly. [ScrollPosition] objects can be added
    /// and removed using [attach] and [detach].
    const std::vector<std::shared_ptr<ScrollPosition>>& getPositions() const;

    /// Whether any [ScrollPosition] objects have attached themselves to the
    /// [ScrollController] using the [attach] method.
    ///
    /// If this is false, then members that interact with the [ScrollPosition],
    /// such as [position], [offset], [animateTo], and [jumpTo], must not be called.
    bool hasClients() const;

    /// Returns the attached [ScrollPosition], from which the actual scroll offset
    /// of the [ScrollView] can be obtained.
    ///
    /// Calling this is only valid when only a single position is attached.
    const std::shared_ptr<ScrollPosition>& getPosition() const;

    /// The current scroll offset of the scrollable widget.
    ///
    /// Requires the controller to be controlling exactly one scrollable widget.
    double getOffset() const;

    /// Animates the position from its current value to the given value.
    ///
    /// Any active animation is canceled. If the user is currently scrolling, that action is canceled.
    ///
    /// The returned [Future] will complete when the animation ends, whether it
    /// completed successfully or whether it was interrupted prematurely.
    ///
    /// An animation will be interrupted whenever the user attempts to scroll
    /// manually, or whenever another activity is started, or whenever the
    /// animation reaches the edge of the viewport and attempts to overscroll. (If
    /// the [ScrollPosition] does not overscroll but instead allows scrolling
    /// beyond the extents, then going beyond the extents will not interrupt the animation.)
    ///
    /// The animation is indifferent to changes to the viewport or content dimensions.
    ///
    /// Once the animation has completed, the scroll position will attempt to
    /// begin a ballistic activity in case its value is not stable (for example,
    /// if it is scrolled beyond the extents and in that situation the scroll
    /// position would normally bounce back).
    ///
    /// The duration must not be zero. To jump to a particular value without an animation, use [jumpTo].
    ///
    /// When calling [animateTo] in widget tests, `await`ing the returned [Future]
    /// may cause the test to hang and timeout. Instead, use [WidgetTester.pumpAndSettle].
    std::future<void> animateTo(double offset, const Duration& duration, const Curve& curve);

    /// Jumps the scroll position from its current value to the given value,
    /// without animation, and without checking if the new value is in range.
    ///
    /// Any active animation is canceled. If the user is currently scrolling, that action is canceled.
    ///
    /// If this method changes the scroll position, a sequence of start/update/end
    /// scroll notifications will be dispatched. No overscroll notifications can
    /// be generated by this method.
    ///
    /// Immediately after the jump, a ballistic activity is started, in case the value was out of range.
    void jumpTo(double value);

    /// Register the given position with this controller.
    ///
    /// After this function returns, the [animateTo] and [jumpTo] methods on this
    /// controller will manipulate the given position.
    void attach(const std::shared_ptr<ScrollPosition>& position);

    /// Unregister the given position with this controller.
    ///
    /// After this function returns, the [animateTo] and [jumpTo] methods on this
    /// controller will not manipulate the given position.
    void detach(const std::shared_ptr<ScrollPosition>& position);

    void dispose() override;

    /// Creates a [ScrollPosition] for use by a [Scrollable] widget.
    ///
    /// Subclasses can override this function to customize the [ScrollPosition]
    /// used by the scrollable widgets they control. For example, [PageController]
    /// overrides this function to return a page-oriented scroll position
    /// subclass that keeps the same page visible when the scrollable widget resizes.
    // [TODO] need to support ScrollPositionWithSingleContext
    // std::shared_ptr<ScrollPosition> createScrollPosition(
    //     std::shared_ptr<ScrollPhysics> physics,
    //     std::shared_ptr<ScrollContext> context,
    //     std::shared_ptr<ScrollPosition> oldPosition = nullptr
    // ) {
    //     return std::make_shared<ScrollPositionWithSingleContext>(
    //         physics,
    //         context,
    //         initialScrollOffset_,
    //         keepScrollOffset_,
    //         oldPosition,
    //         debugLabel_
    //     );
    // }

    std::string toString() const override;

    /// Add additional information to the given description for use by [toString].
    ///
    /// This method makes it easier for subclasses to coordinate to provide a
    /// high-quality [toString] implementation. The [toString] implementation on
    /// the [ScrollController] base class calls [debugFillDescription] to collect
    /// useful information from subclasses to incorporate into its return value.
    ///
    /// Implementations of this method should start with a call to the inherited
    /// method, as in `super.debugFillDescription(description)`.
    void debugFillDescription(std::vector<std::string>& description) const;

private:
    double initialScrollOffset_; 
    bool keepScrollOffset_; 
    std::string debugLabel_;
    std::vector<std::shared_ptr<ScrollPosition>> positions_; 

    bool isContainsPosition(const std::shared_ptr<ScrollPosition>& position) const;
    std::string toStringAsFixed(double number, int fractionDigits) const;
};
} // namespace keels

#endif // FLUTTER_LIB_WIDGETS_SCROLL_CONTROLLER_H