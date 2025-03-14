#include "flutter/lib/widgets/scroll_position.h"

namespace keels {
ScrollPosition::ScrollPosition(
    const std::shared_ptr<ScrollPhysics>& physics,
    const std::shared_ptr<ScrollContext>& context,
    bool keepScrollOffset,
    const std::shared_ptr<ScrollPosition>& oldPosition,
    const std::string& debugLabel
) : physics(physics),
    context(context),
    keepScrollOffset(keepScrollOffset),
    debugLabel(debugLabel) {
    if (oldPosition != nullptr) {
        absorb(oldPosition);
    }
    if (keepScrollOffset) {
        restoreScrollOffset();
    }
}

double ScrollPosition::getMinScrollExtent() const {
    return _minScrollExtent.value();
}

double ScrollPosition::getMaxScrollExtent() const {
    return _maxScrollExtent.value();
}

bool ScrollPosition::hasContentDimensions() const {
    return _minScrollExtent.has_value() && _maxScrollExtent.has_value();
}

double ScrollPosition::getPixels() const {
    return _pixels;
}

bool ScrollPosition::hasPixels() const {
    return _pixels != -1;
}

double ScrollPosition::getViewportDimension() const {
    return _viewportDimension;
}

bool ScrollPosition::hasViewportDimension() const {
    return _viewportDimension != -1;
}

AxisDirection ScrollPosition::getAxisDirection() const {
    return _axisDirection;
}

bool ScrollPosition::haveDimensions() const {
    return _haveDimensions;
}

// [TODO] : depend on class ScrollContext and class ScrollActivity
void ScrollPosition::absorb(const std::shared_ptr<ScrollPosition>& other) {
    // assert(other->context == context);
    // assert(_pixels == -1);
    // if (other->hasContentDimensions()) {
    //     _minScrollExtent = other->getMinScrollExtent();
    //     _maxScrollExtent = other->getMaxScrollExtent();
    // }
    // if (other->hasPixels()) {
    //     _pixels = other->getPixels();
    // }
    // if (other->hasViewportDimension()) {
    //     _viewportDimension = other->getViewportDimension();
    // }

    // assert(_activity == nullptr);
    // assert(other->getActivity() != nullptr);
    // _activity = other->getActivity();
    // other->_activity = nullptr;
    // if (other->runtimeType != runtimeType) {
    //     _activity->resetActivity();
    // }
    // context->setIgnorePointer(_activity->shouldIgnorePointer());
    // isScrollingNotifier->setValue(_activity->isScrolling());
}

// [TODO] : depend on class ScrollContext
double ScrollPosition::getDevicePixelRatio() const {
    // return context->devicePixelRatio();
    return 0.0;
}

double ScrollPosition::setPixels(double newPixels) {
    assert(hasPixels());
    assert(SchedulerBinding::getInstance().getSchedulerPhase() != SchedulerPhase::PERSISTENTCALLBACKS
        && "A scrollable's position should not change during the build, layout, and paint phases, otherwise the rendering will be confused.");
    if (newPixels != getPixels()) {
        double overscroll = applyBoundaryConditions(newPixels);
        assert([&]() {
            double delta = newPixels - getPixels();
            if (std::abs(overscroll) > std::abs(delta)) {
                // [TODO] : throw FlutterError
                // throw std::runtime_error("Overscroll value is invalid.");
            }
            return true;
        }());
        double oldPixels = getPixels();
        _pixels = newPixels - overscroll;
        if (_pixels != oldPixels) {
            notifyListeners();
            didUpdateScrollPositionBy(getPixels() - oldPixels);
        }
        if (std::abs(overscroll) > precisionErrorTolerance) {
            didOverscrollBy(overscroll);
            return overscroll;
        }
    }
    return 0.0;
}

void ScrollPosition::correctPixels(double value) {
    _pixels = value;
}

void ScrollPosition::correctBy(double correction) {
    assert(hasPixels() && "An initial pixels value must exist by calling correctPixels on the ScrollPosition");
    _pixels += correction;
    _didChangeViewportDimensionOrReceiveCorrection = true;
}

void ScrollPosition::forcePixels(double value) {
    assert(hasPixels());
    _impliedVelocity = value - getPixels();
    _pixels = value;
    notifyListeners();
    SchedulerBinding::getInstance().addPostFrameCallback([&](const Duration& timeStamp) {
        _impliedVelocity = 0.0;
    }, "ScrollPosition.resetVelocity");
}

// [TODO] : depend on class PageStorage and class ScrollContext
void ScrollPosition::saveScrollOffset() {
    // PageStorage::maybeOf(context->storageContext())->writeState(context->storageContext(), getPixels());
}

// [TODO] : depend on class PageStorage and class ScrollContext
void ScrollPosition::restoreScrollOffset() {
    // if (!hasPixels()) {
    //     double value = PageStorage::maybeOf(context->storageContext())->readState(context->storageContext());
    //     if (value != 0.0) {
    //         correctPixels(value);
    //     }
    // }
}

void ScrollPosition::restoreOffset(double offset, bool initialRestore) {
    if (initialRestore) {
        correctPixels(offset);
    } else {
        jumpTo(offset);
    }
}

// [TODO] : depend on class ScrollContext
void ScrollPosition::saveOffset() {
    // assert(hasPixels());
    // context->saveOffset(pixels());
}

// [TODO] : depend on class ScrollPhysics
double ScrollPosition::applyBoundaryConditions(double value) {
    // double result = physics->applyBoundaryConditions(this, value);
    // assert([&]() {
    //     double delta = value - pixels();
    //     if (std::abs(result) > std::abs(delta)) {
    //         throw std::runtime_error("Invalid overscroll value.");
    //     }
    //     return true;
    // }());
    // return result;
    return 0.0;
}

bool ScrollPosition::applyViewportDimension(double viewportDimension) {
    if (_viewportDimension != viewportDimension) {
        _viewportDimension = viewportDimension;
        _didChangeViewportDimensionOrReceiveCorrection = true;
        // If this is called, you can rely on applyContentDimensions being called
        // soon afterwards in the same layout phase. So we put all the logic that
        // relies on both values being computed into applyContentDimensions.
    }
    return true;
}

bool ScrollPosition::_isMetricsChanged() {  
    assert(haveDimensions());
    auto currentMetrics = copyWith();

    return _lastMetrics == nullptr ||
        !(currentMetrics->getExtentBefore() == _lastMetrics->getExtentBefore() &&
            currentMetrics->getExtentInside() == _lastMetrics->getExtentInside() &&
            currentMetrics->getExtentAfter() == _lastMetrics->getExtentAfter() &&
            currentMetrics->getAxisDirection() == _lastMetrics->getAxisDirection());
}

bool ScrollPosition::applyContentDimensions(double minScrollExtent, double maxScrollExtent) {
    assert(haveDimensions() == (_lastMetrics != nullptr));
    if (!nearEqual(_minScrollExtent, minScrollExtent, Tolerance::kDefaultTolerance.getDistance()) ||
        !nearEqual(_maxScrollExtent, maxScrollExtent, Tolerance::kDefaultTolerance.getDistance()) ||
        _didChangeViewportDimensionOrReceiveCorrection ||
        _lastAxis != getAxis()) {
        assert(minScrollExtent <= maxScrollExtent);
        _minScrollExtent = minScrollExtent;
        _maxScrollExtent = maxScrollExtent;
        _lastAxis = getAxis();
        std::shared_ptr<ScrollMetrics> currentMetrics = haveDimensions() ? copyWith() : nullptr;
        _didChangeViewportDimensionOrReceiveCorrection = false;
        _pendingDimensions = true;
        if (haveDimensions() && !correctForNewDimensions(*_lastMetrics, *currentMetrics)) {
            return false;
        }
        _haveDimensions = true;
    }
    assert(haveDimensions());
    if (_pendingDimensions) {
        applyNewDimensions();
        _pendingDimensions = false;
    }
    assert(!_didChangeViewportDimensionOrReceiveCorrection 
        && "Use correctForNewDimensions() (and return true) to change the scroll offset during applyContentDimensions().");
    if (_isMetricsChanged()) {
        // It is too late to send useful notifications, because the potential
        // listeners have, by definition, already been built this frame. To make
        // sure the notification is sent at all, we delay it until after the frame
        // is complete.
        if (!_haveScheduledUpdateNotification) {
            // scheduleMicrotask([this]() { didUpdateScrollMetrics(); }); // [TODO] : depend on scheduleMicrotask
            _haveScheduledUpdateNotification = true;
        }
        _lastMetrics = copyWith();
    }
    return true;
}

// [TODO] : depend on class ScrollPhysics
bool ScrollPosition::correctForNewDimensions(const ScrollMetrics& oldPosition, const ScrollMetrics& newPosition) {
    // double newPixels = physics->adjustPositionForNewDimensions(oldPosition, newPosition, _activity->isScrolling(), _activity->velocity());
    // if (newPixels != pixels()) {
    //     correctPixels(newPixels);
    //     return false;
    // }
    return true;
}

// [TODO] : depend on class ScrollActivity
void ScrollPosition::applyNewDimensions() {
    // assert(hasPixels());
    // assert(_pendingDimensions);
    // _activity->applyNewDimensions();
    // _updateSemanticActions();
}

// [TODO] : depend on class ScrollContext
void ScrollPosition::_updateSemanticActions() {
    auto result = [this]() {
        switch (getAxisDirection()) {
            case AxisDirection::UP:
                return std::make_pair(SemanticsAction::scrollDown, SemanticsAction::scrollUp);
            case AxisDirection::DOWN:
                return std::make_pair(SemanticsAction::scrollUp, SemanticsAction::scrollDown);
            case AxisDirection::LEFT:
                return std::make_pair(SemanticsAction::scrollRight, SemanticsAction::scrollLeft);
            case AxisDirection::RIGHT:
                return std::make_pair(SemanticsAction::scrollLeft, SemanticsAction::scrollRight);
        }
    }();

    std::set<SemanticsAction> actions;
    if (getPixels() > getMinScrollExtent()) {
        actions.insert(result.second);
    }
    if (getPixels() < getMaxScrollExtent()) {
        actions.insert(result.first);
    }

    if (actions == _semanticActions) {
        return;
    }

    _semanticActions = actions;
    // context->setSemanticsActions(_semanticActions);
}

ScrollPositionAlignmentPolicy ScrollPosition::_maybeFlipAlignment(ScrollPositionAlignmentPolicy alignmentPolicy) {
    switch (alignmentPolicy) {
        // Don't flip when explicit.
        case ScrollPositionAlignmentPolicy::EXPLICIT:
            return alignmentPolicy;
        case ScrollPositionAlignmentPolicy::KEEPVISIBLEATEND:
            return ScrollPositionAlignmentPolicy::KEEPVISIBLEATSTART;
        case ScrollPositionAlignmentPolicy::KEEPVISIBLEATSTART:
            return ScrollPositionAlignmentPolicy::KEEPVISIBLEATEND;
        case ScrollPositionAlignmentPolicy::UNSET:
            return ScrollPositionAlignmentPolicy::UNSET;
    }
}

ScrollPositionAlignmentPolicy ScrollPosition::_applyAxisDirectionToAlignmentPolicy(ScrollPositionAlignmentPolicy alignmentPolicy) {
    switch (getAxisDirection()) {
        // Start and end alignments must account for axis direction.
        // When focus is requested for example, it knows the directionality of the
        // keyboard keys initiating traversal, but not the direction of the
        // Scrollable.
        case AxisDirection::UP:
        case AxisDirection::LEFT:
            return _maybeFlipAlignment(alignmentPolicy);
        case AxisDirection::DOWN:
        case AxisDirection::RIGHT:
            return alignmentPolicy;
    }
}

std::future<void> ScrollPosition::ensureVisible(
    std::shared_ptr<RenderObject>& object,
    double alignment,
    Duration duration,
    Curve curve,
    ScrollPositionAlignmentPolicy alignmentPolicy,
    const std::shared_ptr<RenderObject>& targetRenderObject
) {
    assert(object->attached());
    auto viewport = RenderAbstractViewport::maybeOf(object.get());
    if (viewport == nullptr) {
        return std::async(std::launch::deferred, []{});
    }

    std::optional<Rect> targetRect;
    if (targetRenderObject != nullptr && targetRenderObject != object) {
        targetRect = MatrixUtils::transformRect(
            targetRenderObject->getTransformTo(object.get()),
            object->getPaintBounds().intersect(targetRenderObject->getPaintBounds())
        );
    }

    double target;
    switch (_applyAxisDirectionToAlignmentPolicy(alignmentPolicy)) {
        case ScrollPositionAlignmentPolicy::EXPLICIT:
            target = viewport->getOffsetToReveal(*object, alignment, targetRect, getAxis()).offset;
            target = std::clamp(target, getMinScrollExtent(), getMaxScrollExtent());
            break;
        case ScrollPositionAlignmentPolicy::KEEPVISIBLEATEND:
            target = viewport->getOffsetToReveal(*object, 1.0, targetRect, getAxis()).offset;
            target = std::clamp(target, getMinScrollExtent(), getMaxScrollExtent());
            if (target < getPixels()) {
                target = getPixels();
            }
            break;
        case ScrollPositionAlignmentPolicy::KEEPVISIBLEATSTART:
            target = viewport->getOffsetToReveal(*object, 0.0, targetRect, getAxis()).offset;
            target = std::clamp(target, getMinScrollExtent(), getMaxScrollExtent());
            if (target > getPixels()) {
                target = getPixels();
            }
            break;
        case ScrollPositionAlignmentPolicy::UNSET:
            target = 0.0;
            break;
    }

    if (target == getPixels()) {
        return std::async(std::launch::deferred, []{});
    }

    if (duration == Duration::Zero()) {
        jumpTo(target);
        return std::async(std::launch::deferred, []{});
    }

    return animateTo(target, duration, curve);
}

std::future<void> ScrollPosition::moveTo(
    double to,
    std::optional<Duration> duration,
    std::optional<Curve> curve,
    std::optional<bool> clamp
) {
    assert(!clamp.has_value());

    if (clamp) {
        to =  std::clamp(to, getMinScrollExtent(), getMaxScrollExtent());
    }

    return ViewportOffset::moveTo(to, duration, curve, std::nullopt);
}

// [TODO] : depend on  class ScrollPhysics
bool ScrollPosition::getAllowImplicitScrolling() const {
    // return physics->allowImplicitScrolling();
    return true;
}

std::shared_ptr<ScrollActivity> ScrollPosition::getActivity() const {
    return _activity;
}

// [TODO] : depend on  class ScrollActivity
void ScrollPosition::beginActivity(std::shared_ptr<ScrollActivity> newActivity) {
    // if (newActivity == nullptr) {
    //     return;
    // }
    // bool wasScrolling, oldIgnorePointer;
    // if (_activity != nullptr) {
    //     oldIgnorePointer = _activity->shouldIgnorePointer();
    //     wasScrolling = _activity->isScrolling();
    //     if (wasScrolling && !newActivity->isScrolling()) {
    //         didEndScroll();
    //     }
    //     _activity->dispose();
    // } else {
    //     oldIgnorePointer = false;
    //     wasScrolling = false;
    // }
    // _activity = newActivity;
    // if (oldIgnorePointer != _activity->shouldIgnorePointer()) {
    //     context->setIgnorePointer(_activity->shouldIgnorePointer());
    // }
    // isScrollingNotifier->setValue(_activity->isScrolling());
    // if (!wasScrolling && _activity->isScrolling()) {
    //     didStartScroll();
    // }
}

// [TODO] : depend on  class ScrollActivity
void ScrollPosition::didStartScroll() {
    // _activity->dispatchScrollStartNotification(copyWith(), context->notificationContext());
}

// [TODO] : depend on  class ScrollActivity
void ScrollPosition::didUpdateScrollPositionBy(double delta) {
    // _activity->dispatchScrollUpdateNotification(copyWith(), context->notificationContext(), delta);
}

// [TODO] : depend on  class ScrollActivity
void ScrollPosition::didEndScroll() {
    // _activity->dispatchScrollEndNotification(copyWith(), context->notificationContext());
    // saveOffset();
    // if (keepScrollOffset) {
    //     saveScrollOffset();
    // }
}

// [TODO] : depend on  class ScrollActivity
void ScrollPosition::didOverscrollBy(double value) {
    // assert(_activity->isScrolling());
    // _activity->dispatchOverscrollNotification(copyWith(), context->notificationContext(), value);
}

// [TODO] : depend on  class ScrollContext
void ScrollPosition::didUpdateScrollDirection(ScrollDirection direction) {
    // UserScrollNotification(copyWith(), context->notificationContext(), direction).dispatch(context->notificationContext());
}

// [TODO] : depend on  class ScrollContext
void ScrollPosition::didUpdateScrollMetrics() {
    // assert(SchedulerBinding::getInstance().getSchedulerPhase() != SchedulerPhase::PERSISTENTCALLBACKS);
    // assert(_haveScheduledUpdateNotification);
    // _haveScheduledUpdateNotification = false;
    // if (context->notificationContext() != nullptr) {
    //     ScrollMetricsNotification(copyWith(), context->notificationContext()).dispatch(context->notificationContext());
    // }
}

// [TODO] : depend on  class ScrollActivity
bool ScrollPosition::recommendDeferredLoading() {
    // assert(_activity != nullptr);
    // return physics->recommendDeferredLoading(_activity->velocity() + _impliedVelocity, copyWith(), context);
    return true;
}

// [TODO] : depend on  class ScrollActivity
void ScrollPosition::dispose() {
    // if (_activity != nullptr) {
    //     _activity->dispose();
    // }
    // _activity = nullptr;
    // isScrollingNotifier->dispose();
}

void ScrollPosition::notifyListeners() {
    _updateSemanticActions();  // will potentially request a semantics update.
    ViewportOffset::notifyListeners();
}

void ScrollPosition::debugFillDescription(std::vector<std::string>& description) const {
    if (debugLabel != "") {
        description.push_back(debugLabel);
    }
    std::string minStr = _minScrollExtent.has_value() ? std::to_string( _minScrollExtent.value()) : "null";
    std::string maxStr = _maxScrollExtent.has_value() ? std::to_string( _maxScrollExtent.value()) : "null";

    description.push_back("range: " +  minStr + ".." + maxStr);
    description.push_back("viewport: " + std::to_string(_viewportDimension));
}
} // namespace keels