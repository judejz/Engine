#ifndef FLUTTER_LIB_WIDGETS_SCROLL_CONFIGURATION_H
#define FLUTTER_LIB_WIDGETS_SCROLL_CONFIGURATION_H

#include <memory>
#include <set>
#include <string>
#include <unordered_set>
#include "flutter/lib/ui/pointer.h"
#include "flutter/lib/services/keyboard_key.h"
#include "flutter/lib/gestures/monodrag.h"
#include "flutter/lib/gestures/velocity_tracker.h"
#include "flutter/lib/widgets/scroll_physics.h"

namespace keels {
/// Device types that scrollables should accept drag gestures from by default.
const std::set<PointerDeviceKind> _kTouchLikeDeviceTypes = {
    PointerDeviceKind::TOUCH,
    PointerDeviceKind::STYLUS,
    PointerDeviceKind::INVERTEDSTYLUS,
    PointerDeviceKind::TRACKPAD,
    // The VoiceAccess sends pointer events with unknown type when scrolling
    // scrollables.
    PointerDeviceKind::UNKNOWN
};

/// Describes how [Scrollable] widgets should behave.
///
/// {@template flutter.widgets.scrollBehavior}
/// Used by [ScrollConfiguration] to configure the [Scrollable] widgets in a
/// subtree.
///
/// This class can be extended to further customize a [ScrollBehavior] for a
/// subtree. For example, overriding [ScrollBehavior.getScrollPhysics] sets the
/// default [ScrollPhysics] for [Scrollable]s that inherit this [ScrollConfiguration].
/// Overriding [ScrollBehavior.buildOverscrollIndicator] can be used to add or change
/// the default [GlowingOverscrollIndicator] decoration, while
/// [ScrollBehavior.buildScrollbar] can be changed to modify the default [Scrollbar].
///
/// When looking to easily toggle the default decorations, you can use
/// [ScrollBehavior.copyWith] instead of creating your own [ScrollBehavior] class.
/// The `scrollbar` and `overscrollIndicator` flags can turn these decorations off.
/// {@endtemplate}
///
/// See also:
///
///   * [ScrollConfiguration], the inherited widget that controls how
///     [Scrollable] widgets behave in a subtree.
class ScrollBehavior : public std::enable_shared_from_this<ScrollBehavior>{
public:
    /// Creates a description of how [Scrollable] widgets should behave.
    ScrollBehavior();

    virtual ~ScrollBehavior() = default;

    /// Creates a copy of this ScrollBehavior, making it possible to
    /// easily toggle `scrollbar` and `overscrollIndicator` effects.
    ///
    /// This is used by widgets like [PageView] and [ListWheelScrollView] to
    /// override the current [ScrollBehavior] and manage how they are decorated.
    /// Widgets such as these have the option to provide a [ScrollBehavior] on
    /// the widget level, like [PageView.scrollBehavior], in order to change the
    /// default.
    virtual std::shared_ptr<ScrollBehavior> copyWith(
        const std::optional<bool> scrollbars = std::nullopt,
        const std::optional<bool> overscroll = std::nullopt,
        const std::set<PointerDeviceKind>& dragDevices = {},
        const std::optional<MultitouchDragStrategy>& multitouchDragStrategy = std::nullopt,
        const std::set<LogicalKeyboardKey>& pointerAxisModifiers = {},
        const std::shared_ptr<ScrollPhysics>& physics = nullptr,
        const std::optional<TargetPlatform>& platform = std::nullopt
    );

    /// The platform whose scroll physics should be implemented.
    ///
    /// Defaults to the current platform.
    // [TODO] : depend on class BuildContext
    // TargetPlatform getPlatform(const BuildContext& context);

    /// The device kinds that the scrollable will accept drag gestures from.
    ///
    /// By default only [PointerDeviceKind.touch], [PointerDeviceKind.stylus], and
    /// [PointerDeviceKind.invertedStylus] are configured to create drag gestures.
    /// Enabling this for [PointerDeviceKind.mouse] will make it difficult or
    /// impossible to select text in scrollable containers and is not recommended.
    virtual const std::set<PointerDeviceKind>& getDragDevices();

    /// Returns the multitouch drag strategy for the current platform.
    ///
    /// By default, [MultitouchDragStrategy.latestPointer] is configured to
    /// create drag gestures for non-Apple platforms, and
    /// [MultitouchDragStrategy.averageBoundaryPointers] for Apple platforms.
    // [TODO] : depend on class BuildContext
    // MultitouchDragStrategy getMultitouchDragStrategy(const BuildContext& context);

    /// A set of [LogicalKeyboardKey]s that, when any or all are pressed in
    /// combination with a [PointerDeviceKind.mouse] pointer scroll event, will
    /// flip the axes of the scroll input.
    ///
    /// This will for example, result in the input of a vertical mouse wheel, to
    /// move the [ScrollPosition] of a [ScrollView] with an [Axis.horizontal]
    /// scroll direction.
    ///
    /// If other keys exclusive of this set are pressed during a scroll event, in
    /// conjunction with keys from this set, the scroll input will still be
    /// flipped.
    ///
    /// Defaults to [LogicalKeyboardKey.shiftLeft],
    /// [LogicalKeyboardKey.shiftRight].
    virtual std::set<LogicalKeyboardKey> getPointerAxisModifiers();

    /// Applies a [RawScrollbar] to the child widget on desktop platforms.
    // [TODO] : depend on class BuildContext
    // std::shared_ptr<Widget> buildScrollbar(const BuildContext& context, std::shared_ptr<Widget> child, const ScrollableDetails& details);

    /// Applies a [GlowingOverscrollIndicator] to the child widget on
    /// [TargetPlatform.android] and [TargetPlatform.fuchsia].
    // [TODO] : depend on class BuildContext
    // std::shared_ptr<Widget> buildOverscrollIndicator(const BuildContext& context, std::shared_ptr<Widget> child, const ScrollableDetails& details);

    /// Specifies the type of velocity tracker to use in the descendant
    /// [Scrollable]s' drag gesture recognizers, for estimating the velocity of a
    /// drag gesture.
    // [TODO] : depend on class BuildContext
    // GestureVelocityTrackerBuilder velocityTrackerBuilder(const BuildContext& context);

    /// The scroll physics to use for the platform given by [getPlatform].
    ///
    /// Defaults to [RangeMaintainingScrollPhysics] mixed with
    /// [BouncingScrollPhysics] on iOS and [ClampingScrollPhysics] on
    /// Android.
    // [TODO] : depend on class BuildContext
    // std::shared_ptr<ScrollPhysics> getScrollPhysics(const BuildContext& context);

    /// Called whenever a [ScrollConfiguration] is rebuilt with a new
    /// [ScrollBehavior] of the same [runtimeType].
    ///
    /// If the new instance represents different information than the old
    /// instance, then the method should return true, otherwise it should return
    /// false.
    virtual bool shouldNotify(const std::shared_ptr<ScrollBehavior>& oldDelegate);

    /// Returns a string representation of this object.
    virtual std::string toString() const;

    virtual std::string getType();

private:
    // [TODO] : depend on scroll_physics.dart 
    // static const std::shared_ptr<ScrollPhysics> _bouncingPhysics;
    // static const std::shared_ptr<ScrollPhysics> _bouncingDesktopPhysics;
    // static const std::shared_ptr<ScrollPhysics> _clampingPhysics;
};

class _WrappedScrollBehavior : public ScrollBehavior {
public:
    _WrappedScrollBehavior(
        const std::shared_ptr<ScrollBehavior>& delegate,
        bool scrollbars = true,
        bool overscroll = true,
        const std::set<PointerDeviceKind>& dragDevices = {},
        const std::optional<MultitouchDragStrategy>& multitouchDragStrategy = std::nullopt,
        const std::set<LogicalKeyboardKey>& pointerAxisModifiers = {},
        const std::shared_ptr<ScrollPhysics>& physics = nullptr,
        const std::optional<TargetPlatform>& platform = std::nullopt
    );

    /// Returns the device kinds that the scrollable will accept drag gestures from.
    const std::set<PointerDeviceKind>& getDragDevices() override;

    /// Returns the keyboard keys that flip the scroll axes.
    std::set<LogicalKeyboardKey> getPointerAxisModifiers() override;

    /// Returns the multitouch drag strategy for the current platform.
    // [TODO] : depend on class BuildContext
    // MultitouchDragStrategy getMultitouchDragStrategy(const BuildContext& context) override;

    /// Applies an overscroll indicator to the child widget.
    // [TODO] : depend on class BuildContext
    // std::shared_ptr<Widget> buildOverscrollIndicator(const BuildContext& context, std::shared_ptr<Widget> child, const ScrollableDetails& details) override;

    /// Applies a scrollbar to the child widget.
    // [TODO] : depend on class BuildContext
    // std::shared_ptr<Widget> buildScrollbar(const BuildContext& context, std::shared_ptr<Widget> child, const ScrollableDetails& details) override;

    /// Creates a copy of this [_WrappedScrollBehavior].
    std::shared_ptr<ScrollBehavior> copyWith(
        const std::optional<bool> scrollbars = std::nullopt,
        const std::optional<bool> overscroll = std::nullopt,
        const std::set<PointerDeviceKind>& dragDevices = {},
        const std::optional<MultitouchDragStrategy>& multitouchDragStrategy = std::nullopt,
        const std::set<LogicalKeyboardKey>& pointerAxisModifiers = {},
        const std::shared_ptr<ScrollPhysics>& physics = nullptr,
        const std::optional<TargetPlatform>& platform = std::nullopt
    ) override;

    /// Returns the target platform.
    // [TODO] : depend on class BuildContext
    // TargetPlatform getPlatform(const BuildContext& context) override;

    /// Returns the scroll physics to use.
    // [TODO] : depend on class BuildContext
    // std::shared_ptr<ScrollPhysics> getScrollPhysics(const BuildContext& context) override;

    /// Checks if the scroll behavior should notify listeners.
    bool shouldNotify(const std::shared_ptr<ScrollBehavior>& oldDelegate) override;

    /// Returns the velocity tracker builder for the current platform.
    // [TODO] : depend on class BuildContext
    // GestureVelocityTrackerBuilder velocityTrackerBuilder(const BuildContext& context) override;

    /// Returns a string representation of this object.
    std::string toString() const override;

    std::string getType() override;

private:
    std::shared_ptr<ScrollBehavior> delegate;
    bool scrollbars;
    bool overscroll;
    std::shared_ptr<ScrollPhysics> physics;
    std::optional<TargetPlatform> platform;
    std::set<PointerDeviceKind> _dragDevices;
    std::optional<MultitouchDragStrategy> multitouchDragStrategy;
    std::set<LogicalKeyboardKey> _pointerAxisModifiers;
};
} // namespace keels
#endif // FLUTTER_LIB_WIDGETS_SCROLL_CONFIGURATION_H