#ifndef FLUTTER_LIB_WIDGETS_SCROLL_MANAGER_H
#define FLUTTER_LIB_WIDGETS_SCROLL_MANAGER_H

#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <functional>
#include <cmath>
#include <algorithm>
#include <vector>
#include <future>

#include "flutter/lib/widgets/ticker.h"
#include "flutter/lib/widgets/restoration.h"
#include "flutter/lib/widgets/scroll_context.h"
#include "flutter/lib/widgets/scroll_controller.h"
#include "flutter/lib/widgets/scroll_configuration.h"
#include "flutter/lib/widgets/scrollable_helpers.h"

namespace keels {
// from Scrollable and ScrollableState
/// A widget that manages scrolling in one dimension and informs the [Viewport]
/// through which the content is viewed.
///
/// [Scrollable] implements the interaction model for a scrollable widget,
/// including gesture recognition, but does not have an opinion about how the
/// viewport, which actually displays the children, is constructed.
///
/// It's rare to construct a [Scrollable] directly. Instead, consider [ListView]
/// or [GridView], which combine scrolling, viewporting, and a layout model. To
/// combine layout models (or to use a custom layout mode), consider using
/// [CustomScrollView].
///
/// The static [Scrollable.of] and [Scrollable.ensureVisible] functions are
/// often used to interact with the [Scrollable] widget inside a [ListView] or
/// a [GridView].
///
/// To further customize scrolling behavior with a [Scrollable]:
///
/// 1. You can provide a [viewportBuilder] to customize the child model. For
///    example, [SingleChildScrollView] uses a viewport that displays a single
///    box child whereas [CustomScrollView] uses a [Viewport] or a
///    [ShrinkWrappingViewport], both of which display a list of slivers.
///
/// 2. You can provide a custom [ScrollController] that creates a custom
///    [ScrollPosition] subclass. For example, [PageView] uses a
///    [PageController], which creates a page-oriented scroll position subclass
///    that keeps the same page visible when the [Scrollable] resizes.
///
/// ## Persisting the scroll position during a session
///
/// Scrollables attempt to persist their scroll position using [PageStorage].
/// This can be disabled by setting [ScrollController.keepScrollOffset] to false
/// on the [controller]. If it is enabled, using a [PageStorageKey] for the
/// [key] of this widget (or one of its ancestors, e.g. a [ScrollView]) is
/// recommended to help disambiguate different [Scrollable]s from each other.
///
/// See also:
///
///  * [ListView], which is a commonly used [ScrollView] that displays a
///    scrolling, linear list of child widgets.
///  * [PageView], which is a scrolling list of child widgets that are each the
///    size of the viewport.
///  * [GridView], which is a [ScrollView] that displays a scrolling, 2D array
///    of child widgets.
///  * [CustomScrollView], which is a [ScrollView] that creates custom scroll
///    effects using slivers.
///  * [SingleChildScrollView], which is a scrollable widget that has a single
///    child.
///  * [ScrollNotification] and [NotificationListener], which can be used to watch
///    the scroll position without using a [ScrollController].
class ScrollManager : public TickerProviderMixin, public RenderRestorationMixin, public ScrollContext, 
    public std::enable_shared_from_this<ScrollManager> {
public:
    /// Creates a widget that scrolls.
    ScrollManager(
        AxisDirection oriAxisDirection = AxisDirection::DOWN,
        std::shared_ptr<ScrollController> controller = nullptr,
        std::shared_ptr<ScrollPhysics> physics = nullptr,
        ScrollIncrementCalculator incrementCalculator = nullptr,
        bool excludeFromSemantics = false,
        int64_t semanticChildCount = 0,
        DragStartBehavior dragStartBehavior = DragStartBehavior::start,
        std::string restorationId = "",
        std::shared_ptr<ScrollBehavior> scrollBehavior = nullptr,
        Clip clipBehavior = Clip::HARD_EDGE
    );

    /// {@template flutter.widgets.Scrollable.axisDirection}
    /// The direction in which this widget scrolls.
    ///
    /// For example, if the [Scrollable.axisDirection] is [AxisDirection.down],
    /// increasing the scroll position will cause content below the bottom of the
    /// viewport to become visible through the viewport. Similarly, if the
    /// axisDirection is [AxisDirection.right], increasing the scroll position
    /// will cause content beyond the right edge of the viewport to become visible
    /// through the viewport.
    ///
    /// Defaults to [AxisDirection.down].
    /// {@endtemplate}
    AxisDirection oriAxisDirection;

    /// {@template flutter.widgets.Scrollable.controller}
    /// An object that can be used to control the position to which this widget is
    /// scrolled.
    ///
    /// A [ScrollController] serves several purposes. It can be used to control
    /// the initial scroll position (see [ScrollController.initialScrollOffset]).
    /// It can be used to control whether the scroll view should automatically
    /// save and restore its scroll position in the [PageStorage] (see
    /// [ScrollController.keepScrollOffset]). It can be used to read the current
    /// scroll position (see [ScrollController.offset]), or change it (see
    /// [ScrollController.animateTo]).
    ///
    /// If null, a [ScrollController] will be created internally by [Scrollable]
    /// in order to create and manage the [ScrollPosition].
    ///
    /// See also:
    ///
    ///  * [Scrollable.ensureVisible], which animates the scroll position to
    ///    reveal a given [BuildContext].
    /// {@endtemplate}
    std::shared_ptr<ScrollController> controller;

    /// {@template flutter.widgets.Scrollable.physics}
    /// How the widgets should respond to user input.
    ///
    /// For example, determines how the widget continues to animate after the
    /// user stops dragging the scroll view.
    ///
    /// Defaults to matching platform conventions via the physics provided from
    /// the ambient [ScrollConfiguration].
    ///
    /// If an explicit [ScrollBehavior] is provided to
    /// [Scrollable.scrollBehavior], the [ScrollPhysics] provided by that behavior
    /// will take precedence after [Scrollable.physics].
    ///
    /// The physics can be changed dynamically, but new physics will only take
    /// effect if the _class_ of the provided object changes. Merely constructing
    /// a new instance with a different configuration is insufficient to cause the
    /// physics to be reapplied. (This is because the final object used is
    /// generated dynamically, which can be relatively expensive, and it would be
    /// inefficient to speculatively create this object each frame to see if the
    /// physics should be updated.)
    ///
    /// See also:
    ///
    ///  * [AlwaysScrollableScrollPhysics], which can be used to indicate that the
    ///    scrollable should react to scroll requests (and possible overscroll)
    ///    even if the scrollable's contents fit without scrolling being necessary.
    /// {@endtemplate}
    std::shared_ptr<ScrollPhysics> physics;

    /// Builds the viewport through which the scrollable content is displayed.
    ///
    /// A typical viewport uses the given [ViewportOffset] to determine which part
    /// of its content is actually visible through the viewport.
    ///
    /// See also:
    ///
    ///  * [Viewport], which is a viewport that displays a list of slivers.
    ///  * [ShrinkWrappingViewport], which is a viewport that displays a list of
    ///    slivers and sizes itself based on the size of the slivers.
    // final ViewportBuilder viewportBuilder;

    /// {@template flutter.widgets.Scrollable.incrementCalculator}
    /// An optional function that will be called to calculate the distance to
    /// scroll when the scrollable is asked to scroll via the keyboard using a
    /// [ScrollAction].
    ///
    /// If not supplied, the [Scrollable] will scroll a default amount when a
    /// keyboard navigation key is pressed (e.g. pageUp/pageDown, control-upArrow,
    /// etc.), or otherwise invoked by a [ScrollAction].
    ///
    /// If [incrementCalculator] is null, the default for
    /// [ScrollIncrementType.page] is 80% of the size of the scroll window, and
    /// for [ScrollIncrementType.line], 50 logical pixels.
    /// {@endtemplate}
    std::optional<ScrollIncrementCalculator> incrementCalculator;

    /// {@template flutter.widgets.scrollable.excludeFromSemantics}
    /// Whether the scroll actions introduced by this [Scrollable] are exposed
    /// in the semantics tree.
    ///
    /// Text fields with an overflow are usually scrollable to make sure that the
    /// user can get to the beginning/end of the entered text. However, these
    /// scrolling actions are generally not exposed to the semantics layer.
    /// {@endtemplate}
    ///
    /// See also:
    ///
    ///  * [GestureDetector.excludeFromSemantics], which is used to accomplish the
    ///    exclusion.
    bool excludeFromSemantics;

    /// The number of children that will contribute semantic information.
    ///
    /// The value will be null if the number of children is unknown or unbounded.
    ///
    /// Some subtypes of [ScrollView] can infer this value automatically. For
    /// example [ListView] will use the number of widgets in the child list,
    /// while the [ListView.separated] constructor will use half that amount.
    ///
    /// For [CustomScrollView] and other types which do not receive a builder
    /// or list of widgets, the child count must be explicitly provided.
    ///
    /// See also:
    ///
    ///  * [CustomScrollView], for an explanation of scroll semantics.
    ///  * [SemanticsConfiguration.scrollChildCount], the corresponding semantics property.
    int64_t semanticChildCount;

    // TODO(jslavitz): Set the DragStartBehavior default to be start across all widgets.
    /// {@template flutter.widgets.scrollable.dragStartBehavior}
    /// Determines the way that drag start behavior is handled.
    ///
    /// If set to [DragStartBehavior.start], scrolling drag behavior will
    /// begin at the position where the drag gesture won the arena. If set to
    /// [DragStartBehavior.down] it will begin at the position where a down
    /// event is first detected.
    ///
    /// In general, setting this to [DragStartBehavior.start] will make drag
    /// animation smoother and setting it to [DragStartBehavior.down] will make
    /// drag behavior feel slightly more reactive.
    ///
    /// By default, the drag start behavior is [DragStartBehavior.start].
    ///
    /// See also:
    ///
    ///  * [DragGestureRecognizer.dragStartBehavior], which gives an example for
    ///    the different behaviors.
    ///
    /// {@endtemplate}
    DragStartBehavior dragStartBehavior;

    /// {@template flutter.widgets.scrollable.restorationId}
    /// Restoration ID to save and restore the scroll offset of the scrollable.
    ///
    /// If a restoration id is provided, the scrollable will persist its current
    /// scroll offset and restore it during state restoration.
    ///
    /// The scroll offset is persisted in a [RestorationBucket] claimed from
    /// the surrounding [RestorationScope] using the provided restoration ID.
    ///
    /// See also:
    ///
    ///  * [RestorationManager], which explains how state restoration works in
    ///    Flutter.
    /// {@endtemplate}
    std::string restorationId;

    /// {@macro flutter.widgets.shadow.scrollBehavior}
    ///
    /// [ScrollBehavior]s also provide [ScrollPhysics]. If an explicit
    /// [ScrollPhysics] is provided in [physics], it will take precedence,
    /// followed by [scrollBehavior], and then the inherited ancestor
    /// [ScrollBehavior].
    std::shared_ptr<ScrollBehavior> scrollBehavior;

    /// {@macro flutter.material.Material.clipBehavior}
    ///
    /// Defaults to [Clip.hardEdge].
    ///
    /// This is passed to decorators in [ScrollableDetails], and does not directly affect
    /// clipping of the [Scrollable]. This reflects the same [Clip] that is provided
    /// to [ScrollView.clipBehavior] and is supplied to the [Viewport].
    Clip clipBehavior;

    /// The axis along which the scroll view scrolls.
    ///
    /// Determined by the [oriAxisDirection].
    Axis getAxis() const;

    // TODO:
    // @override
    // ScrollableState createState() => ScrollableState();

    // TODO:
    // @override
    // void debugFillProperties(DiagnosticPropertiesBuilder properties) {
    //   super.debugFillProperties(properties);
    //   properties.add(EnumProperty<AxisDirection>('axisDirection', axisDirection));
    //   properties.add(DiagnosticsProperty<ScrollPhysics>('physics', physics));
    //   properties.add(StringProperty('restorationId', restorationId));
    // }

    /// The state from the closest instance of this class that encloses the given
    /// context, or null if none is found.
    ///
    /// Typical usage is as follows:
    ///
    /// ```dart
    /// ScrollableState? scrollable = Scrollable.maybeOf(context);
    /// ```
    ///
    /// Calling this method will create a dependency on the [ScrollableState]
    /// that is returned, if there is one. This is typically the closest
    /// [Scrollable], but may be a more distant ancestor if [axis] is used to
    /// target a specific [Scrollable].
    ///
    /// Using the optional [Axis] is useful when Scrollables are nested and the
    /// target [Scrollable] is not the closest instance. When [axis] is provided,
    /// the nearest enclosing [ScrollableState] in that [Axis] is returned, or
    /// null if there is none.
    ///
    /// This finds the nearest _ancestor_ [Scrollable] of the `context`. This
    /// means that if the `context` is that of a [Scrollable], it will _not_ find
    /// _that_ [Scrollable].
    ///
    /// See also:
    ///
    /// * [Scrollable.of], which is similar to this method, but asserts
    ///   if no [Scrollable] ancestor is found.
    // static ScrollableState? maybeOf(BuildContext context, {Axis? axis}) {
    //   // This is the context that will need to establish the dependency.
    //   final BuildContext originalContext = context;
    //   InheritedElement? element =
    //       context.getElementForInheritedWidgetOfExactType<_ScrollableScope>();
    //   while (element != null) {
    //     final ScrollableState scrollable =
    //         (element.widget as _ScrollableScope).scrollable;
    //     if (axis == null ||
    //         axisDirectionToAxis(scrollable.axisDirection) == axis) {
    //       // Establish the dependency on the correct context.
    //       originalContext.dependOnInheritedElement(element);
    //       return scrollable;
    //     }
    //     context = scrollable.context;
    //     element =
    //         context.getElementForInheritedWidgetOfExactType<_ScrollableScope>();
    //   }
    //   return null;
    // }

    /// The state from the closest instance of this class that encloses the given
    /// context.
    ///
    /// Typical usage is as follows:
    ///
    /// ```dart
    /// ScrollableState scrollable = Scrollable.of(context);
    /// ```
    ///
    /// Calling this method will create a dependency on the [ScrollableState]
    /// that is returned, if there is one. This is typically the closest
    /// [Scrollable], but may be a more distant ancestor if [axis] is used to
    /// target a specific [Scrollable].
    ///
    /// Using the optional [Axis] is useful when Scrollables are nested and the
    /// target [Scrollable] is not the closest instance. When [axis] is provided,
    /// the nearest enclosing [ScrollableState] in that [Axis] is returned.
    ///
    /// This finds the nearest _ancestor_ [Scrollable] of the `context`. This
    /// means that if the `context` is that of a [Scrollable], it will _not_ find
    /// _that_ [Scrollable].
    ///
    /// If no [Scrollable] ancestor is found, then this method will assert in
    /// debug mode, and throw an exception in release mode.
    ///
    /// See also:
    ///
    /// * [Scrollable.maybeOf], which is similar to this method, but returns null
    ///   if no [Scrollable] ancestor is found.
    // static ScrollableState of(BuildContext context, {Axis? axis}) {
    //   final ScrollableState? scrollableState = maybeOf(context, axis: axis);
    //   assert(() {
    //     if (scrollableState == null) {
    //       throw FlutterError.fromParts(<DiagnosticsNode>[
    //         ErrorSummary(
    //           'Scrollable.of() was called with a context that does not contain a '
    //           'Scrollable widget.',
    //         ),
    //         ErrorDescription(
    //           'No Scrollable widget ancestor could be found '
    //           '${axis == null ? '' : 'for the provided Axis: $axis '}'
    //           'starting from the context that was passed to Scrollable.of(). This '
    //           'can happen because you are using a widget that looks for a Scrollable '
    //           'ancestor, but no such ancestor exists.\n'
    //           'The context used was:\n'
    //           '  $context',
    //         ),
    //         if (axis != null)
    //           ErrorHint(
    //             'When specifying an axis, this method will only look for a Scrollable '
    //             'that matches the given Axis.',
    //           ),
    //       ]);
    //     }
    //     return true;
    //   }());
    //   return scrollableState!;
    // }

    /// Provides a heuristic to determine if expensive frame-bound tasks should be
    /// deferred for the [context] at a specific point in time.
    ///
    /// Calling this method does _not_ create a dependency on any other widget.
    /// This also means that the value returned is only good for the point in time
    /// when it is called, and callers will not get updated if the value changes.
    ///
    /// The heuristic used is determined by the [physics] of this [Scrollable]
    /// via [ScrollPhysics.recommendDeferredLoading]. That method is called with
    /// the current [ScrollPosition.activity]'s [ScrollActivity.velocity].
    ///
    /// The optional [Axis] allows targeting of a specific [Scrollable] of that
    /// axis, useful when Scrollables are nested. When [axis] is provided,
    /// [ScrollPosition.recommendDeferredLoading] is called for the nearest
    /// [Scrollable] in that [Axis].
    ///
    /// If there is no [Scrollable] in the widget tree above the [context], this
    /// method returns false.
    // TODO:
    // static bool recommendDeferredLoadingForContext(BuildContext context,
    //     {Axis? axis}) {
    //   _ScrollableScope? widget =
    //       context.getInheritedWidgetOfExactType<_ScrollableScope>();
    //   while (widget != null) {
    //     if (axis == null ||
    //         axisDirectionToAxis(widget.scrollable.axisDirection) == axis) {
    //       return widget.position.recommendDeferredLoading(context);
    //     }
    //     context = widget.scrollable.context;
    //     widget = context.getInheritedWidgetOfExactType<_ScrollableScope>();
    //   }
    //   return false;
    // }

    /// Scrolls the scrollables that enclose the given context so as to make the
    /// given context visible.
    ///
    /// If the [Scrollable] of the provided [BuildContext] is a
    /// [TwoDimensionalScrollable], both vertical and horizontal axes will ensure
    /// the target is made visible.
    // TODO:
    // static Future<void> ensureVisible(
    //   BuildContext context, {
    //   double alignment = 0.0,
    //   Duration duration = Duration.zero,
    //   Curve curve = Curves.ease,
    //   ScrollPositionAlignmentPolicy alignmentPolicy =
    //       ScrollPositionAlignmentPolicy.explicit,
    // }) {
    //   final List<Future<void>> futures = <Future<void>>[];

    //   // The targetRenderObject is used to record the first target renderObject.
    //   // If there are multiple scrollable widgets nested, the targetRenderObject
    //   // is made to be as visible as possible to improve the user experience. If
    //   // the targetRenderObject is already visible, then let the outer
    //   // renderObject be as visible as possible.
    //   //
    //   // Also see https://github.com/flutter/flutter/issues/65100
    //   RenderObject? targetRenderObject;
    //   ScrollableState? scrollable = Scrollable.maybeOf(context);
    //   while (scrollable != null) {
    //     final List<Future<void>> newFutures;
    //     (newFutures, scrollable) = scrollable._performEnsureVisible(
    //       context.findRenderObject()!,
    //       alignment: alignment,
    //       duration: duration,
    //       curve: curve,
    //       alignmentPolicy: alignmentPolicy,
    //       targetRenderObject: targetRenderObject,
    //     );
    //     futures.addAll(newFutures);

    //     targetRenderObject ??= context.findRenderObject();
    //     context = scrollable.context;
    //     scrollable = Scrollable.maybeOf(context);
    //   }

    //   if (futures.isEmpty || duration == Duration.zero) {
    //     return Future<void>.value();
    //   }
    //   if (futures.length == 1) {
    //     return futures.single;
    //   }
    //   return Future.wait<void>(futures).then<void>((List<void> _) => null);
    // }

    // GETTERS

    /// The manager for this [Scrollable] widget's viewport position.
    ///
    /// To control what kind of [ScrollPosition] is created for a [Scrollable],
    /// provide it with custom [ScrollController] that creates the appropriate
    /// [ScrollPosition] in its [ScrollController.createScrollPosition] method.
    std::shared_ptr<ScrollPosition> getPosition() const;

    /// The resolved [ScrollPhysics] of the [ScrollableState].
    std::shared_ptr<ScrollPhysics> getResolvedPhysics() const;

    /// An [Offset] that represents the absolute distance from the origin, or 0,
    /// of the [ScrollPosition] expressed in the associated [Axis].
    ///
    /// Used by [EdgeDraggingAutoScroller] to progress the position forward when a
    /// drag gesture reaches the edge of the [Viewport].
    Offset getDeltaToScrollOrigin() const;

    /// The axis direction of the scrollable.
    AxisDirection axisDirection() const override;

    /// The ticker provider for the scrollable.
    std::shared_ptr<TickerProvider> vsync() const override;

    /// The device pixel ratio.
    double devicePixelRatio() const override;

    /// The notification context.
    // [TODO] : depend on BuildContext
    // BuildContext notificationContext() const override;

    /// The storage context.
    // [TODO] : depend on BuildContext
    // BuildContext storageContext() const override;

    /// Restores the scroll state.
    // [TODO] : depend on RestorationBucket
    // void restoreState(RestorationBucket* oldBucket, bool initialRestore) override;

    /// Saves the scroll offset.
    void saveOffset(double offset) override;

    void setSemanticsActions(const std::set<SemanticsAction>& actions) override;

    // [TODO] : depend on Type and GestureRecognizerFactory
    // std::map<Type, GestureRecognizerFactory> getGestureRecognizers();

    void setCanDrag(bool value) override;

    void setIgnorePointer(bool value) override;

    /// Initializes the scroll manager.
    void init();

private:
    /// The effective scroll controller.
    std::shared_ptr<ScrollController> _getEffectiveScrollController() const;

    /// Updates the scroll position.
    void _updatePosition();

    /// The scroll position.
    std::shared_ptr<ScrollPosition> _position;

    /// The resolved physics.
    std::shared_ptr<ScrollPhysics> _physics;

    /// The device pixel ratio.
    double _devicePixelRatio;

    /// The persisted scroll offset.
    // [TODO] : depend on class _RestorableScrollOffset
    // _RestorableScrollOffset _persistedScrollOffset;

    /// The configuration.
    ScrollBehavior _configuration;

    /// The fallback scroll controller.
    std::shared_ptr<ScrollController> _fallbackScrollController;

    /// The media query gesture settings.
    // [TODO] : _mediaQueryGestureSettings is not used
    // DeviceGestureSettings* _mediaQueryGestureSettings;

    // [TODO] : depend on GlobalKey
    // GlobalKey _scrollSemanticsKey;

    /// The gesture detector key.
    // [TODO] : depend on GlobalKey
    // GlobalKey<RawGestureDetectorState> _gestureDetectorKey;

    /// The ignore pointer key.
    // [TODO] : depend on GlobalKey
    // GlobalKey _ignorePointerKey;

    /// The gesture recognizers.
    // [TODO] : depend on Type and GestureRecognizerFactory
    // std::map<Type, GestureRecognizerFactory> _gestureRecognizers;

    /// Whether to ignore pointer events.
    bool _shouldIgnorePointer = false;

    /// Whether the last can drag.
    std::optional<bool> _lastCanDrag;

    /// The last axis direction.
    Axis _lastAxisDirection;

    /// The drag.
    std::shared_ptr<Drag> _drag;

    /// The hold.
    std::shared_ptr<ScrollHoldController> _hold;

    /// Handles drag down.
    void _handleDragDown(DragDownDetails details);

    /// Handles drag start.
    void _handleDragStart(DragStartDetails details);

    /// Handles drag update.
    void _handleDragUpdate(DragUpdateDetails details);

    /// Handles drag end.
    void _handleDragEnd(DragEndDetails details);

    /// Handles drag cancel.
    void _handleDragCancel();

    /// Disposes the hold.
    void _disposeHold();

    /// Disposes the drag.
    void _disposeDrag();

    // Returns the offset that should result from applying [event] to the current
    // position, taking min/max scroll extent into account.
    double _targetScrollOffsetForPointerScroll(double delta) const;

    // Returns the delta that should result from applying [event] with axis,
    // direction, and any modifiers specified by the ScrollBehavior taken into
    // account.
    double _pointerSignalEventDelta(PointerScrollEvent event) const;

    /// Handles pointer signal events.
    void _receivedPointerSignal(std::shared_ptr<PointerSignalEvent> event);

    /// Handles pointer scroll.
    void _handlePointerScroll(std::shared_ptr<PointerEvent> event);

    /// Handles scroll metrics notifications.
    // [TODO] : depend on ScrollMetricsNotification
    // bool _handleScrollMetricsNotification(ScrollMetricsNotification notification);
};
} // namespace keels
#endif // FLUTTER_LIB_WIDGETS_SCROLL_MANAGER_H