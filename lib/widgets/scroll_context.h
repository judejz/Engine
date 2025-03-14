#ifndef FLUTTER_LIB_WIDGETS_SCROLL_CONTEXT_H
#define FLUTTER_LIB_WIDGETS_SCROLL_CONTEXT_H

#include <memory>
#include <string>
#include <unordered_set>
#include <optional>
#include "flutter/lib/painting/basic_types.h"
#include "flutter/lib/scheduler/ticker.h"

namespace keels {
/// An interface that [Scrollable] widgets implement in order to use
/// [ScrollPosition].
///
/// See also:
///
///  * [ScrollableState], which is the most common implementation of this
///    interface.
///  * [ScrollPosition], which uses this interface to communicate with the
///    scrollable widget.
class ScrollContext {
public:
    virtual ~ScrollContext() = default;

    /// The [BuildContext] that should be used when dispatching
    /// [ScrollNotification]s.
    ///
    /// This context is typically different that the context of the scrollable
    /// widget itself. For example, [Scrollable] uses a context outside the
    /// [Viewport] but inside the widgets created by
    /// [ScrollBehavior.buildOverscrollIndicator] and [ScrollBehavior.buildScrollbar].
    // [TODO] : depend on BuildContext
    // virtual std::shared_ptr<BuildContext> notificationContext() const = 0;

    /// The [BuildContext] that should be used when searching for a [PageStorage].
    ///
    /// This context is typically the context of the scrollable widget itself. In
    /// particular, it should involve any [GlobalKey]s that are dynamically
    /// created as part of creating the scrolling widget, since those would be
    /// different each time the widget is created.
    // TODO(goderbauer): Deprecate this when state restoration supports all features of PageStorage.
    // [TODO] : depend on BuildContext
    // virtual std::shared_ptr<BuildContext> storageContext() const = 0;

    /// A [TickerProvider] to use when animating the scroll position.
    // [TODO] : depend on TickerProvider
    virtual std::shared_ptr<TickerProvider> vsync() const = 0;

    /// The direction in which the widget scrolls.
    virtual AxisDirection axisDirection() const = 0;

    /// The [FlutterView.devicePixelRatio] of the view that the [Scrollable] this
    /// [ScrollContext] is associated with is drawn into.
    virtual double devicePixelRatio() const = 0;

    /// Whether the contents of the widget should ignore [PointerEvent] inputs.
    ///
    /// Setting this value to true prevents the use from interacting with the
    /// contents of the widget with pointer events. The widget itself is still
    /// interactive.
    ///
    /// For example, if the scroll position is being driven by an animation, it
    /// might be appropriate to set this value to ignore pointer events to
    /// prevent the user from accidentally interacting with the contents of the
    /// widget as it animates. The user will still be able to touch the widget,
    /// potentially stopping the animation.
    virtual void setIgnorePointer(bool value) = 0;

    /// Whether the user can drag the widget, for example to initiate a scroll.
    virtual void setCanDrag(bool value) = 0;

    /// Set the [SemanticsAction]s that should be expose to the semantics tree.
    virtual void setSemanticsActions(const std::unordered_set<SemanticsAction>& actions) = 0;

    /// Called by the [ScrollPosition] whenever scrolling ends to persist the
    /// provided scroll `offset` for state restoration purposes.
    ///
    /// The [ScrollContext] may pass the value back to a [ScrollPosition] by
    /// calling [ScrollPosition.restoreOffset] at a later point in time or after
    /// the application has restarted to restore the scroll offset.
    virtual void saveOffset(double offset) = 0;
};
} // namespace keels
#endif // FLUTTER_LIB_WIDGETS_SCROLL_CONTEXT_H