#ifndef FLUTTER_LIB_WIDGETS_SCROLL_POSITION_WITH_SINGLE_CONTEXT_H
#define FLUTTER_LIB_WIDGETS_SCROLL_POSITION_WITH_SINGLE_CONTEXT_H

#include <memory>
#include <optional>
#include <string>
#include "flutter/lib/widgets/scroll_activity.h"
#include "flutter/lib/widgets/scroll_context.h"
#include "flutter/lib/widgets/scroll_physics.h"
#include "flutter/lib/widgets/scroll_position.h"

namespace keels {
/// A scroll position that manages scroll activities for a single
/// [ScrollContext].
///
/// This class is a concrete subclass of [ScrollPosition] logic that handles a
/// single [ScrollContext], such as a [Scrollable]. An instance of this class
/// manages [ScrollActivity] instances, which change what content is visible in
/// the [Scrollable]'s [Viewport].
///
/// See also:
///
///  * [ScrollPosition], which defines the underlying model for a position
///    within a [Scrollable] but is agnostic as to how that position is
///    changed.
///  * [ScrollView] and its subclasses such as [ListView], which use
///    [ScrollPositionWithSingleContext] to manage their scroll position.
///  * [ScrollController], which can manipulate one or more [ScrollPosition]s,
///    and which uses [ScrollPositionWithSingleContext] as its default class for
///    scroll positions.
class ScrollPositionWithSingleContext : public ScrollPosition,
                                        public ScrollActivityDelegate  {
public:
    ScrollPositionWithSingleContext(
        const std::shared_ptr<ScrollPhysics>& physics,
        const std::shared_ptr<ScrollContext>& context,
        double initialPixels = 0.0,
        bool keepScrollOffset = true,
        const std::shared_ptr<ScrollPosition>& oldPosition = nullptr,
        const std::string& debugLabel = ""
    );
    ~ScrollPositionWithSingleContext() = default;

    AxisDirection getAxisDirection() const override;

    double getPixels() const override;

    bool getHasPixels() const override;

    double setPixels(double newPixels) override;

    void absorb(const std::shared_ptr<ScrollPosition>&) override;

    void applyNewDimensions() override;

    void beginActivity(const std::shared_ptr<ScrollActivity>& newActivity) override;

    void applyUserOffset(double delta) override;

    void goIdle() override;

    /// Start a physics-driven simulation that settles the [pixels] position,
    /// starting at a particular velocity.
    ///
    /// This method defers to [ScrollPhysics.createBallisticSimulation], which
    /// typically provides a bounce simulation when the current position is out of
    /// bounds and a friction simulation when the position is in bounds but has a
    /// non-zero velocity.
    ///
    /// The velocity should be in logical pixels per second.
    void goBallistic(double velocity) override;

    ScrollDirection getUserScrollDirection() const override;

    std::future<void> animateTo(double to, const Duration& duration, const Curve& curve) override;
    
    void jumpTo(double value) override;

    void pointerScroll(double delta) override;

    // [TODO] depend on ScrollHoldController
    // ScrollHoldController hold(VoidCallback holdCancelCallback) override;

    // [TODO] depend on ScrollDragController
    // Drag drag(DragStartDetails details, VoidCallback dragCancelCallback) override;

    void dispose() override;

    void debugFillDescription(std::vector<std::string>& description) const override;

protected:
    /// Set [userScrollDirection] to the given value.
    ///
    /// If this changes the value, then a [UserScrollNotification] is dispatched.
    void updateUserScrollDirection(ScrollDirection value);

private:
    std::shared_ptr<ScrollPhysics> physics;
    std::shared_ptr<ScrollContext> context;
    double _heldPreviousVelocity = 0.0;
    // [TODO] depend on ScrollDragController
    // std::shared_ptr<ScrollDragController> _currentDrag;
    ScrollDirection _userScrollDirection = ScrollDirection::IDLE;
};
} // namespace keels
#endif // FLUTTER_LIB_WIDGETS_SCROLL_POSITION_WITH_SINGLE_CONTEXT_H