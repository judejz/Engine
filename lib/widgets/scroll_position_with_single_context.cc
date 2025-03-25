#include "flutter/lib/physics/utils.h"
#include "flutter/lib/widgets/scroll_position_with_single_context.h"

namespace keels {
ScrollPositionWithSingleContext::ScrollPositionWithSingleContext(
    const std::shared_ptr<ScrollPhysics>& physics,
    const std::shared_ptr<ScrollContext>& context,
    double initialPixels,
    bool keepScrollOffset,
    const std::shared_ptr<ScrollPosition>& oldPosition,
    const std::string& debugLabel
) : ScrollPosition(physics, context, keepScrollOffset, oldPosition, debugLabel),
    physics(physics),
    context(context) {
    if (!ScrollPosition::hasPixels()) {
        ScrollPosition::correctPixels(initialPixels);
    }
    const std::shared_ptr<ScrollActivity>& activity = ScrollPosition::getActivity();
    if (activity == nullptr) {
        goIdle();
    }
    assert(activity != nullptr);
}

AxisDirection ScrollPositionWithSingleContext::getAxisDirection() const {
    return ScrollPosition::getAxisDirection();
}

double ScrollPositionWithSingleContext::getPixels() const {
    return ScrollPosition::getPixels();
}

bool ScrollPositionWithSingleContext::getHasPixels() const {
    return ScrollPosition::hasPixels();
}

double ScrollPositionWithSingleContext::setPixels(double newPixels) {
    return ScrollPosition::setPixels(newPixels);
}

void ScrollPositionWithSingleContext::absorb(const std::shared_ptr<ScrollPosition>& other) {
    ScrollPosition::absorb(other);
    // [TODO]
    // auto singleContextOther = dynamic_cast<ScrollPositionWithSingleContext*>(other);
    // if (singleContextOther == nullptr) {
    //     goIdle();
    //     return;
    // }
    // std::shared_ptr<ScrollActivity> activity = ScrollPosition::getActivity();
    // if (activity != nullptr) {
    //     activity->updateDelegate(this);
    // }
    // _userScrollDirection = singleContextOther->_userScrollDirection;
    // [TODO] depends on ScrollDragController
    // assert(_currentDrag == nullptr);
    // if (singleContextOther->_currentDrag != nullptr) {
    //     _currentDrag = singleContextOther->_currentDrag;
    //     _currentDrag->updateDelegate(this);
    //     singleContextOther->_currentDrag = nullptr;
    // }
}

void ScrollPositionWithSingleContext::applyNewDimensions() {
    ScrollPosition::applyNewDimensions();
    context->setCanDrag(physics->shouldAcceptUserOffset(*this));
}

void ScrollPositionWithSingleContext::beginActivity(const std::shared_ptr<ScrollActivity>& newActivity) {
    _heldPreviousVelocity = 0.0;
    if (!newActivity) {
      return;
    }
    assert(newActivity->getDelegate() == this);
    ScrollPosition::beginActivity(newActivity);
    // [TODO] depends on ScrollDragController
    // if (_currentDrag != nullptr) {
    //     _currentDrag->dispose();
    //     _currentDrag = nullptr;
    // }
    // if (activity != nullptr && !activity->isScrolling()) {
    //     updateUserScrollDirection(ScrollDirection::IDLE);
    // }
}

void ScrollPositionWithSingleContext::applyUserOffset(double delta) {
    updateUserScrollDirection((delta > 0.0) ? ScrollDirection::FORWARD : ScrollDirection::REVERSE);
    setPixels(getPixels() - physics->applyPhysicsToUserOffset(*this, delta));
}

void ScrollPositionWithSingleContext::goIdle() {
    // [TODO] depend on IdleScrollActivity
    // beginActivity(IdleScrollActivity(this));
}

void ScrollPositionWithSingleContext::goBallistic(double velocity) {
    // [TODO] depend on BallisticScrollActivity
    // assert(hasPixels);
    // final Simulation? simulation = physics.createBallisticSimulation(this, velocity);
    // if (simulation != null) {
    //     beginActivity(BallisticScrollActivity(
    //         this,
    //         simulation,
    //         context.vsync,
    //         activity?.shouldIgnorePointer ?? true,
    //     ));
    // } else {
    //     goIdle();
    // }
}

ScrollDirection ScrollPositionWithSingleContext::getUserScrollDirection() const {
    return _userScrollDirection;
}

void ScrollPositionWithSingleContext::updateUserScrollDirection(ScrollDirection value) {
    if (getUserScrollDirection() == value) {
      return;
    }
    _userScrollDirection = value;
    ScrollPosition::didUpdateScrollDirection(value);
}

std::future<void> ScrollPositionWithSingleContext::animateTo(double to, const Duration& duration, const Curve& curve) {
    if (nearEqual(to, getPixels(), physics->getTolerance().getDistance())) {
      // Skip the animation, go straight to the position as we are already close.
      jumpTo(to);
      return std::future<void>();
    }
    // [TODO] depend on DrivenScrollActivity
    // auto activity = std::make_shared<DrivenScrollActivity>(
    //     this,
    //     pixels,
    //     to,
    //     duration,
    //     curve,
    //     context.vsync
    // );
    // beginActivity(activity);
    // return activity->done;
    return std::future<void>();
}

void ScrollPositionWithSingleContext::jumpTo(double value) {
    double pixels = getPixels();
    goIdle();
    if (pixels != value) {
        double oldPixels = pixels;
        forcePixels(value);
        didStartScroll();
        didUpdateScrollPositionBy(pixels - oldPixels);
        didEndScroll();
    }
    goBallistic(0.0);
}

void ScrollPositionWithSingleContext::pointerScroll(double delta) {
    // If an update is made to pointer scrolling here, consider if the same
    // (or similar) change should be made in
    // _NestedScrollCoordinator.pointerScroll.
    if (delta == 0.0) {
      goBallistic(0.0);
      return;
    }
    double pixels = getPixels();
    double minScrollExtent = ScrollPosition::getMinScrollExtent();
    double maxScrollExtent = ScrollPosition::getMaxScrollExtent();
    double targetPixels = std::min(std::max(pixels + delta, minScrollExtent), maxScrollExtent);
    if (targetPixels != pixels) {
      goIdle();
      ScrollDirection direction = (-delta > 0.0) ? ScrollDirection::FORWARD : ScrollDirection::REVERSE;
      updateUserScrollDirection(direction);
      double oldPixels = pixels;
      // Set the notifier before calling force pixels.
      // This is set to false again after going ballistic below.
      ScrollPosition::isScrollingNotifier->setValue(true);
      forcePixels(targetPixels);
      didStartScroll();
      didUpdateScrollPositionBy(pixels - oldPixels);
      didEndScroll();
      goBallistic(0.0);
    }
}

std::shared_ptr<Drag> ScrollPositionWithSingleContext::drag(DragStartDetails details, VoidCallback dragCancelCallback) {
    auto scrollDragController = std::make_shared<ScrollDragController>(
        *this,
        details,
        dragCancelCallback,
        physics->carriedMomentum(_heldPreviousVelocity),
        physics->getDragStartDistanceMotionThreshold()
    );
    auto drag = std::static_pointer_cast<Drag>(scrollDragController);
    beginActivity(std::static_pointer_cast<ScrollActivity>(std::make_shared<DragScrollActivity>(this, scrollDragController)));
    assert(_currentDrag == nullptr);
    _currentDrag = scrollDragController;
    return drag;
}

void ScrollPositionWithSingleContext::dispose() {
    // [TODO] depend on ScrollDragController
    // if (_currentDrag) {
    //     _currentDrag->dispose();
    //     _currentDrag = nullptr;
    // }
    ScrollPosition::dispose();
}

void ScrollPositionWithSingleContext::debugFillDescription(std::vector<std::string>& description) const {
    ScrollPosition::debugFillDescription(description);
    description.push_back("context.runtimeType");
    description.push_back("physics");
    description.push_back("activity");
    description.push_back("userScrollDirection");
}
}  // namespace keels