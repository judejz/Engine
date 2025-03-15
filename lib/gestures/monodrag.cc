#include "flutter/lib/gestures/monodrag.h"
#include "flutter/lib/base/clamp.h"

namespace keels {
DragGestureRecognizer::DragGestureRecognizer(
    DragStartBehavior dragStartBehavior,
    MultitouchDragStrategy multitouchDragStrategy,
    GestureVelocityTrackerBuilder velocityTrackerBuilder,
    bool onlyAcceptDragOnThreshold, std::optional<std::string> debugOwner,
    std::optional<std::set<PointerDeviceKind>> supportedDevices,
    std::optional<AllowedButtonsFilter> allowedButtonsFilter)
    : OneSequenceGestureRecognizer(debugOwner, supportedDevices,
                                   allowedButtonsFilter.has_value()
                                       ? allowedButtonsFilter
                                       : defaultButtonAcceptBehavior),
      dragStartBehavior(dragStartBehavior),
      multitouchDragStrategy(multitouchDragStrategy),
      onlyAcceptDragOnThreshold(onlyAcceptDragOnThreshold),
      velocityTrackerBuilder(velocityTrackerBuilder) {}
// static functions
bool DragGestureRecognizer::defaultButtonAcceptBehavior(int buttons) {
    return buttons == kPrimaryButton;
}

std::optional<Duration>
DragGestureRecognizer::debugLastPendingEventTimestamp() {
    std::optional<Duration> lastPendingEventTimestamp = std::nullopt;
#ifndef NDEBUG
    lastPendingEventTimestamp = lastPendingEventTimestamp_;
#endif
    return lastPendingEventTimestamp;
}

VelocityTracker DragGestureRecognizer::defaultBuilder(
    const std::shared_ptr<PointerEvent> &event) {
    return VelocityTracker(event->getKind());
}

// public functions
void DragGestureRecognizer::addAllowedPointer(const PointerDownEvent &event) {
    OneSequenceGestureRecognizer::addAllowedPointer(event);
    if (state_ == DragState::READY) {
        initialButtons_ = event.getButtons();
    }
    addPointer_(std::make_shared<PointerDownEvent>(event));
}

void DragGestureRecognizer::addAllowedPointerPanZoom(
    const PointerPanZoomStartEvent &event) {
    OneSequenceGestureRecognizer::addAllowedPointerPanZoom(event);
    startTrackingPointer(event.getPointer(), event.getTransform());
    if (state_ == DragState::READY) {
        initialButtons_ = event.getButtons();
    }
    addPointer_(std::make_shared<PointerPanZoomStartEvent>(event));
}

bool DragGestureRecognizer::isPointerAllowed(const PointerDownEvent &event) {
    if (!initialButtons_.has_value()) {
        if (onDown == nullptr && onStart == nullptr && onUpdate == nullptr &&
            onEnd == nullptr && onCancel == nullptr) {
            return false;
        }
    } else {
        if (event.getButtons() != initialButtons_.value()) {
            return false;
        }
    }
    return OneSequenceGestureRecognizer::isPointerAllowed(event);
}

// protected functions
void DragGestureRecognizer::handleEvent(std::shared_ptr<PointerEvent> event) {
    assert(state_ != DragState::READY);
    assert(velocityTrackers_.find(event->getPointer()) !=
           velocityTrackers_.end());
    std::shared_ptr<VelocityTracker> tracker =
        velocityTrackers_[event->getPointer()];
    if (!event->isSynthesized() &&
        (event->getType() == PointerEventType::kPointerDown ||
         event->getType() == PointerEventType::kTransPointerDown ||
         event->getType() == PointerEventType::kPointerMove ||
         event->getType() == PointerEventType::kTransPointerMove)) {
        tracker->addPosition(event->getTimeStamp(), event->getLocalPosition());
    }

    if (!event->isSynthesized() &&
        (event->getType() == PointerEventType::kPointerPanZoomStart ||
         event->getType() == PointerEventType::kTransPointerPanZoomStart)) {
        tracker->addPosition(event->getTimeStamp(), Offset::zero);
    }

    if (!event->isSynthesized() &&
        (event->getType() == PointerEventType::kPointerPanZoomUpdate ||
         event->getType() == PointerEventType::kTransPointerPanZoomUpdate)) {
        tracker->addPosition(
            event->getTimeStamp(),
            std::static_pointer_cast<PointerPanZoomUpdateEvent>(event)
                ->getPan());
    }

    if ((event->getType() == PointerEventType::kPointerMove ||
         event->getType() == PointerEventType::kTransPointerMove) &&
        event->getButtons() != initialButtons_.value()) {
        giveUpPointer(event->getPointer());
        return;
    }
    bool isMoveEvent =
        (event->getType() == PointerEventType::kPointerMove ||
         event->getType() == PointerEventType::kTransPointerMove);
    bool isPanZoomUpdateEvent =
        (event->getType() == PointerEventType::kPointerPanZoomUpdate ||
         event->getType() == PointerEventType::kTransPointerPanZoomUpdate);
    if ((isMoveEvent || isPanZoomUpdateEvent) &&
        shouldTrackMoveEvent(event->getPointer())) {
        Offset delta =
            isMoveEvent
                ? event->getDelta()
                : std::static_pointer_cast<PointerPanZoomUpdateEvent>(event)
                      ->getPanDelta();
        Offset localDelta =
            isMoveEvent
                ? event->getLocalDelta()
                : std::static_pointer_cast<PointerPanZoomUpdateEvent>(event)
                      ->getLocalPanDelta();
        Offset position =
            isMoveEvent
                ? event->getPosition()
                : std::static_pointer_cast<PointerPanZoomUpdateEvent>(event)
                          ->getPan() +
                      event->getPosition();
        Offset localPosition =
            isMoveEvent
                ? event->getLocalPosition()
                : std::static_pointer_cast<PointerPanZoomUpdateEvent>(event)
                          ->getLocalPan() +
                      event->getLocalPosition();
        finalPosition_ = OffsetPair(localPosition, position);
        Offset resolvedDelta =
            resolveLocalDeltaForMultitouch(event->getPointer(), localDelta);
        switch (state_) {
        case DragState::READY:
        case DragState::POSSIBLE: {
            pendingDragOffset_ =
                pendingDragOffset_ + OffsetPair(localDelta, delta);
            lastPendingEventTimestamp_ = event->getTimeStamp();
            lastTransform_ =
                event->getTransform() != nullptr
                    ? std::make_optional(event->getTransform()->clone())
                    : std::nullopt;
            Offset movedLocally = getDeltaForDetails(localDelta);
            std::optional<Matrix4> localToGlobalTransform =
                event->getTransform() == nullptr
                    ? std::nullopt
                    : Matrix4::tryInvert(event->getTransform()->clone());
            double hasOffset =
                (getPrimaryValueFromOffset(movedLocally).has_value()
                     ? getPrimaryValueFromOffset(movedLocally).value()
                     : 1.0);
            int orientation;
            if (hasOffset > 0.0) {
                orientation = 1;
            } else if (hasOffset < 0.0) {
                orientation = -1;
            } else {
                orientation = 0;
            }
            globalDistanceMoved_ =
                globalDistanceMoved_ + PointerEvent::transformDeltaViaPositions(
                    localToGlobalTransform.has_value() ? &localToGlobalTransform.value() : nullptr,
                                           Offset::zero, movedLocally,
                                           localPosition)
                                               .distance() *
                                           orientation;
            if (hasSufficientGlobalDistanceToAccept(
                    event->getKind(),
                    gestureSettings.has_value()
                        ? gestureSettings.value().GetTouchSlop()
                        : std::nullopt)) {
                hasDragThresholdBeenMet_ = true;
                if (std::find(acceptedActivePointers_.begin(),
                              acceptedActivePointers_.end(),
                              event->getPointer()) !=
                    acceptedActivePointers_.end()) {
                    checkDrag(event->getPointer());
                } else {
                    resolve(GestureDisposition::accepted);
                }
            }
            break;
        }
        case DragState::ACCEPTED: {
            checkUpdate(event->getTimeStamp(),
                        getDeltaForDetails(resolvedDelta),
                        getPrimaryValueFromOffset(resolvedDelta), position,
                        localPosition);
            break;
        }
        default:
            assert(false);
        }
        recordMoveDeltaForMultitouch(event->getPointer(), localDelta);
    }

    if (event->getType() == PointerEventType::kPointerUp ||
        event->getType() == PointerEventType::kTransPointerUp ||
        event->getType() == PointerEventType::kPointerCancel ||
        event->getType() == PointerEventType::kTransPointerCancel ||
        event->getType() == PointerEventType::kPointerPanZoomEnd ||
        event->getType() == PointerEventType::kTransPointerPanZoomEnd) {
        giveUpPointer(event->getPointer());
        return;
    }
}

void DragGestureRecognizer::acceptGesture(int pointer) {
    auto iter = std::find(acceptedActivePointers_.begin(),
                          acceptedActivePointers_.end(), pointer);
    if (iter != acceptedActivePointers_.end()) {
        return;
    }
    acceptedActivePointers_.push_back(pointer);
    activePointer_ = pointer;
    if (!onlyAcceptDragOnThreshold || hasDragThresholdBeenMet_) {
        checkDrag(pointer);
    }
}

void DragGestureRecognizer::rejectGesture(int pointer) {
    giveUpPointer(pointer);
}

void DragGestureRecognizer::didStopTrackingLastPointer(int pointer) {
    assert(state_ != DragState::READY);
    switch (state_) {
    case DragState::READY:
        break;
    case DragState::POSSIBLE: {
        resolve(GestureDisposition::rejected);
        checkCancel();
        break;
    }
    case DragState::ACCEPTED: {
        checkEnd(pointer);
        break;
    }
    default:
        assert(false);
    }
    hasDragThresholdBeenMet_ = false;
    state_ = DragState::READY;
    initialButtons_ = std::nullopt;
    velocityTrackers_.clear();
}

void DragGestureRecognizer::dispose() {
    velocityTrackers_.clear();
    OneSequenceGestureRecognizer::dispose();
}

void DragGestureRecognizer::addPointer_(
    const std::shared_ptr<PointerEvent> &event) {
    auto pointer = event->getPointer();
    velocityTrackers_.emplace(pointer, std::make_shared<VelocityTracker>(
                                           velocityTrackerBuilder(event)));
    switch (state_) {
    case DragState::READY: {
        initialPosition_ =
            OffsetPair(event->getLocalPosition(), event->getPosition());
        finalPosition_ = initialPosition_;
        pendingDragOffset_ = OffsetPair::zero;
        globalDistanceMoved_ = 0.0;
        lastPendingEventTimestamp_ = event->getTimeStamp();
        lastTransform_ =
            event->getTransform() != nullptr
                ? std::make_optional(event->getTransform()->clone())
                : std::nullopt;
        state_ = DragState::POSSIBLE;
        checkDown();
        break;
    }
    case DragState::POSSIBLE: {
        break;
    }
    case DragState::ACCEPTED: {
        resolve(GestureDisposition::accepted);
        break;
    }
    default:
        assert(false);
    }
}

void DragGestureRecognizer::addPointer(const PointerDownEvent &event) {
    _pointerToKind[event.getPointer()] = event.getKind();
    if (isPointerAllowed(event)) {
        addAllowedPointer(event);
    } else {
        OneSequenceGestureRecognizer::handleNonAllowedPointer(event);
    }
}

void DragGestureRecognizer::checkDown() {
    if (onDown != nullptr) {
        DragDownDetails details =
            DragDownDetails(finalPosition_.global, finalPosition_.local);
        invokeCallback("onDown",
                       [this, details]() -> void { onDown(details); });
    }
}

void DragGestureRecognizer::checkDrag(int pointer) {
    if (state_ == DragState::ACCEPTED) {
        return;
    }
    state_ = DragState::ACCEPTED;
    OffsetPair delta = pendingDragOffset_;
    std::optional<Duration> timestamp = lastPendingEventTimestamp_;
    std::optional<Matrix4> transform = lastTransform_;
    Offset localUpdateDelta;

    switch (dragStartBehavior) {
    case DragStartBehavior::down: {
        localUpdateDelta = getDeltaForDetails(delta.local);
        break;
    }
    case DragStartBehavior::start: {
        initialPosition_ = initialPosition_ + delta;
        localUpdateDelta = Offset::zero;
        break;
    }
    default:
        assert(false);
    }
    pendingDragOffset_ = OffsetPair::zero;
    lastPendingEventTimestamp_ = std::nullopt;
    lastTransform_ = std::nullopt;
    checkStart(timestamp, pointer);
    if (localUpdateDelta != Offset::zero && onUpdate != nullptr) {
        assert(transform.has_value());
        std::optional<Matrix4> localToGlobal =
            transform.has_value() ? Matrix4::tryInvert(transform.value())
                                  : std::nullopt;
        Offset correctedLocalPosition =
            initialPosition_.local + localUpdateDelta;
        Offset globalUpdateDelta = PointerEvent::transformDeltaViaPositions(
            &localToGlobal.value(), Offset::zero, correctedLocalPosition,
            localUpdateDelta);
        OffsetPair updateDelta =
            OffsetPair(localUpdateDelta, globalUpdateDelta);
        OffsetPair correctedPosition = initialPosition_ + updateDelta;
        checkUpdate(timestamp, localUpdateDelta,
                    getPrimaryValueFromOffset(localUpdateDelta),
                    correctedPosition.global, correctedPosition.local);
    }
    resolve(GestureDisposition::accepted);
}

void DragGestureRecognizer::checkStart(std::optional<Duration> timestamp,
                                       int pointer) {
    if (onStart != nullptr) {
        DragStartDetails details =
            DragStartDetails(timestamp, finalPosition_.global,
                             finalPosition_.local, getKindForPointer(pointer));
        invokeCallback("onStart",
                       [this, details]() -> void { onStart(details); });
    }
}

void DragGestureRecognizer::checkUpdate(std::optional<Duration> sourceTimeStamp,
                                        const Offset &delta,
                                        std::optional<double> primaryDelta,
                                        const Offset &globalPosition,
                                        std::optional<Offset> localPosition) {
    if (onUpdate != nullptr) {
        DragUpdateDetails details =
            DragUpdateDetails(sourceTimeStamp, delta, primaryDelta.value(),
                              globalPosition, localPosition.value());
        invokeCallback("onUpdate",
                       [this, details]() -> void { onUpdate(details); });
    }
}

void DragGestureRecognizer::checkEnd(int pointer) {
    if (!onEnd) {
        return;
    }
    assert(velocityTrackers_.find(pointer) != velocityTrackers_.end());
    std::shared_ptr<VelocityTracker> tracker = velocityTrackers_[pointer];
    std::shared_ptr<VelocityEstimate> estimate = tracker->getVelocityEstimate();
    std::shared_ptr<DragEndDetails> details;
    std::string debugReport;
    if (estimate == nullptr) {
        debugReport = "Could not estimate velocity.";
    } else {
        details = considerFling(estimate, tracker->kind);
        debugReport =
            details != nullptr
                ? estimate->toString() + "; fling at " +
                      details->getVelocity().toString()
                : estimate->toString() + "; judged to not be a fling.";
    }
    if (details == nullptr) {
        details = std::make_shared<DragEndDetails>(
            Velocity::zero, 0.0, finalPosition_.global, finalPosition_.local);
    }
    if (onEnd) {
        invokeCallback(
            "onEnd", [this, details]() -> void { onEnd(*details.get()); },
            [debugReport]() -> std::string { return debugReport; });
    }
}

void DragGestureRecognizer::checkCancel() {
    if (onCancel) {
        invokeCallback("onCancel", [this]() -> void { onCancel(); });
    }
}

std::optional<int64_t>
DragGestureRecognizer::getMaxSumDeltaPointer(bool positive,
                                             const DragDirection &axis) {
    if (moveDeltaBeforeFrame_.empty()) {
        return std::nullopt;
    }

    std::optional<int64_t> ret;
    std::optional<double> max;
    double sum = 0.0;
    for (const auto &[pointer, _] : moveDeltaBeforeFrame_) {
        sum = getSumDelta(pointer, positive, axis);

        if (!ret.has_value()) {
            ret = pointer;
            max = sum;
        } else {
            if (positive) {
                if (sum > max.value()) {
                    ret = pointer;
                    max = sum;
                }
            } else {
                if (sum < max.value()) {
                    ret = pointer;
                    max = sum;
                }
            }
        }
    }
    assert(ret.has_value());
    return ret;
}

std::optional<DragDirection> DragGestureRecognizer::getPrimaryDragAxis() {
    return std::nullopt;
}

double DragGestureRecognizer::getSumDelta(int pointer, bool positive,
                                          const DragDirection &axis) {
    double sum = 0.0;
    if (moveDeltaBeforeFrame_.find(pointer) == moveDeltaBeforeFrame_.end()) {
        return sum;
    }
    Offset offset = moveDeltaBeforeFrame_[pointer];
    if (positive) {
        if (axis == DragDirection::VERTICAL) {
            sum = std::max(0.0, offset.dy());
        } else {
            sum = std::max(0.0, offset.dx());
        }
    } else {
        if (axis == DragDirection::VERTICAL) {
            sum = std::min(0.0, offset.dy());
        } else {
            sum = std::min(0.0, offset.dx());
        }
    }
    return sum;
}

void DragGestureRecognizer::giveUpPointer(int pointer) {
    stopTrackingPointer(pointer);
    auto it = std::find(acceptedActivePointers_.begin(),
                        acceptedActivePointers_.end(), pointer);
    if (it == acceptedActivePointers_.end()) {
        resolvePointer(pointer, GestureDisposition::rejected);
    }
    moveDeltaBeforeFrame_.erase(pointer);
    if (activePointer_.has_value() && activePointer_.value() == pointer) {
        activePointer_ =
            acceptedActivePointers_.empty()
                ? std::nullopt
                : std::make_optional(acceptedActivePointers_.front());
    }
}

double DragGestureRecognizer::resolveDelta(int64_t pointer,
                                           const DragDirection &axis,
                                           const Offset &localDelta) {
    bool positive = (axis == DragDirection::HORIZONTAL) ? (localDelta.dx() > 0)
                                                        : (localDelta.dy() > 0);
    double delta =
        (axis == DragDirection::HORIZONTAL) ? localDelta.dx() : localDelta.dy();

    auto maxSumDeltaPointer = getMaxSumDeltaPointer(positive, axis);
    assert(maxSumDeltaPointer.has_value());
    if (maxSumDeltaPointer.value() == pointer) {
        return delta;
    }
    double maxSumDelta =
        getSumDelta(maxSumDeltaPointer.value(), positive, axis);
    double curPointerSumDelta = getSumDelta(pointer, positive, axis);
    if (positive) {
        return (curPointerSumDelta + delta > maxSumDelta)
                   ? (curPointerSumDelta + delta - maxSumDelta)
                   : 0.0;
    } else {
        return (curPointerSumDelta + delta < maxSumDelta)
                   ? (curPointerSumDelta + delta - maxSumDelta)
                   : 0.0;
    }
}

void DragGestureRecognizer::recordMoveDeltaForMultitouch(
    int pointer, const Offset &localDelta) {
    if (multitouchDragStrategy !=
        MultitouchDragStrategy::averageBoundaryPointers) {
        assert(frameTimeStamp_ == std::nullopt);
        assert(moveDeltaBeforeFrame_.empty());
        return;
    }
    // assert(frameTimeStamp_ ==
    // SchedulerBinding.instance.currentSystemFrameTimeStamp);
    if (state_ != DragState::ACCEPTED || localDelta == Offset::zero) {
        return;
    }
    if (moveDeltaBeforeFrame_.find(pointer) != moveDeltaBeforeFrame_.end()) {
        moveDeltaBeforeFrame_[pointer] =
            moveDeltaBeforeFrame_[pointer] + localDelta;
    } else {
        moveDeltaBeforeFrame_[pointer] = localDelta;
    }
}

double
DragGestureRecognizer::resolveDeltaForPanGesture(const DragDirection &axis,
                                                 const Offset &localDelta) {
    double delta =
        (axis == DragDirection::HORIZONTAL) ? localDelta.dx() : localDelta.dy();
    size_t pointerCount = acceptedActivePointers_.size();
    assert(pointerCount >= 1);
    double sum = delta;
    for (const auto &[_, offset] : moveDeltaBeforeFrame_) {
        sum += (axis == DragDirection::HORIZONTAL) ? offset.dx() : offset.dy();
    }

    return sum / static_cast<double>(pointerCount);
}

Offset DragGestureRecognizer::resolveLocalDeltaForMultitouch(
    int pointer, const Offset &localDelta) {
    if (multitouchDragStrategy !=
        MultitouchDragStrategy::averageBoundaryPointers) {
        if (frameTimeStamp_.has_value()) {
            moveDeltaBeforeFrame_.clear();
            frameTimeStamp_.reset();
            lastUpdatedDeltaForPan_ = Offset::zero;
        }
        return localDelta;
    }

    Duration currentFrameTime;
    // TODO: Requires implementations from other files
    // Duration currentFrameTime =
    // SchedulerBinding.instance.currentSystemFrameTimeStamp;
    if (frameTimeStamp_ != currentFrameTime) {
        moveDeltaBeforeFrame_.clear();
        lastUpdatedDeltaForPan_ = Offset::zero;
        frameTimeStamp_ = currentFrameTime;
    }
    // assert(frameTimeStamp_ == currentFrameTime);
    auto axis = getPrimaryDragAxis();
    if (state_ != DragState::ACCEPTED || localDelta == Offset::zero ||
        (moveDeltaBeforeFrame_.empty() && axis.has_value())) {
        return localDelta;
    }
    double dx = 0, dy = 0;
    if (axis == DragDirection::HORIZONTAL) {
        dx = resolveDelta(pointer, DragDirection::HORIZONTAL, localDelta);
        assert(std::abs(dx) <= std::abs(localDelta.dx()));
        dy = 0;
    } else if (axis == DragDirection::VERTICAL) {
        dx = 0;
        dy = resolveDelta(pointer, DragDirection::VERTICAL, localDelta);
        assert(std::abs(dy) <= std::abs(localDelta.dy()));
    } else {
        double averageX =
            resolveDeltaForPanGesture(DragDirection::HORIZONTAL, localDelta);
        double averageY =
            resolveDeltaForPanGesture(DragDirection::VERTICAL, localDelta);
        Offset updatedDelta =
            Offset(averageX, averageY) - lastUpdatedDeltaForPan_;
        lastUpdatedDeltaForPan_ = {averageX, averageY};
        dx = updatedDelta.dx();
        dy = updatedDelta.dy();
    }
    return Offset(dx, dy);
}

bool DragGestureRecognizer::shouldTrackMoveEvent(int pointer) {
    bool result = false;
    switch (multitouchDragStrategy) {
    case MultitouchDragStrategy::sumAllPointers:
    case MultitouchDragStrategy::averageBoundaryPointers:
        result = true;
        break;
    case MultitouchDragStrategy::latestPointer:
        result = activePointer_.has_value() ? activePointer_.value() == pointer
                                            : true;
        break;
    default:
        assert(false);
    }
    return result;
}

std::string VerticalDragGestureRecognizer::debugDescription() const {
    return "vertical drag";
}

Offset VerticalDragGestureRecognizer::getDeltaForDetails(const Offset &value) {
    return Offset(0.0, value.dy());
}

std::optional<DragDirection>
VerticalDragGestureRecognizer::getPrimaryDragAxis() {
    return DragDirection::VERTICAL;
}

std::optional<double>
VerticalDragGestureRecognizer::getPrimaryValueFromOffset(const Offset &value) {
    return value.dy();
}

bool VerticalDragGestureRecognizer::hasSufficientGlobalDistanceToAccept(
    const PointerDeviceKind &pointerDeviceKind,
    std::optional<double> deviceTouchSlop) {
    return std::abs(globalDistanceMoved_) >
           computeHitSlop(pointerDeviceKind, gestureSettings);
}

bool VerticalDragGestureRecognizer::isFlingGesture(
    const VelocityEstimate &estimate, const PointerDeviceKind &kind) {
    double minVelocity = minFlingVelocity.has_value() ? minFlingVelocity.value()
                                                      : kMinFlingVelocity;
    double minDistance = minFlingDistance.has_value()
                             ? minFlingDistance.value()
                             : computeHitSlop(kind, gestureSettings);
    return std::abs(estimate.pixelsPerSecond.dy()) > minVelocity &&
           std::abs(estimate.offset.dy()) > minDistance;
}

std::shared_ptr<DragEndDetails> VerticalDragGestureRecognizer::considerFling(
    std::shared_ptr<VelocityEstimate> &estimate,
    const PointerDeviceKind &kind) {
    if (!isFlingGesture(*estimate.get(), kind)) {
        return nullptr;
    }
    double maxVelocity = maxFlingVelocity.has_value() ? maxFlingVelocity.value()
                                                      : kMaxFlingVelocity;
    double dy =
        clampDouble(estimate->pixelsPerSecond.dy(), -maxVelocity, maxVelocity);
    return std::make_shared<DragEndDetails>(Velocity(Offset(0.0, dy)), dy,
                                            finalPosition_.global,
                                            finalPosition_.local);
}

std::string HorizontalDragGestureRecognizer::debugDescription() const {
    return "horizontal drag";
}

Offset
HorizontalDragGestureRecognizer::getDeltaForDetails(const Offset &value) {
    return Offset(value.dx(), 0.0);
}

std::optional<DragDirection>
HorizontalDragGestureRecognizer::getPrimaryDragAxis() {
    return DragDirection::HORIZONTAL;
}

std::optional<double>
HorizontalDragGestureRecognizer::getPrimaryValueFromOffset(
    const Offset &value) {
    return value.dx();
}

bool HorizontalDragGestureRecognizer::hasSufficientGlobalDistanceToAccept(
    const PointerDeviceKind &pointerDeviceKind,
    std::optional<double> deviceTouchSlop) {
    return std::abs(globalDistanceMoved_) >
           computeHitSlop(pointerDeviceKind, gestureSettings);
}

bool HorizontalDragGestureRecognizer::isFlingGesture(
    const VelocityEstimate &estimate, const PointerDeviceKind &kind) {
    double minVelocity = minFlingVelocity.has_value() ? minFlingVelocity.value()
                                                      : kMinFlingVelocity;
    double minDistance = minFlingDistance.has_value()
                             ? minFlingDistance.value()
                             : computeHitSlop(kind, gestureSettings);
    return std::abs(estimate.pixelsPerSecond.dx()) > minVelocity &&
           std::abs(estimate.offset.dx()) > minDistance;
}

std::shared_ptr<DragEndDetails> HorizontalDragGestureRecognizer::considerFling(
    std::shared_ptr<VelocityEstimate> &estimate,
    const PointerDeviceKind &kind) {
    if (!isFlingGesture(*estimate.get(), kind)) {
        return nullptr;
    }
    double maxVelocity = maxFlingVelocity.has_value() ? maxFlingVelocity.value()
                                                      : kMaxFlingVelocity;
    double dx =
        clampDouble(estimate->pixelsPerSecond.dx(), -maxVelocity, maxVelocity);
    return std::make_shared<DragEndDetails>(Velocity(Offset(0.0, dx)), dx,
                                            finalPosition_.global,
                                            finalPosition_.local);
}

std::string PanGestureRecognizer::debugDescription() const { return "pan"; }

Offset PanGestureRecognizer::getDeltaForDetails(const Offset &value) {
    return Offset(value.dx(), value.dy());
}

std::optional<double>
PanGestureRecognizer::getPrimaryValueFromOffset(const Offset &value) {
    return std::nullopt;
}

bool PanGestureRecognizer::hasSufficientGlobalDistanceToAccept(
    const PointerDeviceKind &pointerDeviceKind,
    std::optional<double> deviceTouchSlop) {
    return std::abs(globalDistanceMoved_) >
           computeHitSlop(pointerDeviceKind, gestureSettings);
}

bool PanGestureRecognizer::isFlingGesture(const VelocityEstimate &estimate,
                                          const PointerDeviceKind &kind) {
    double minVelocity = minFlingVelocity.has_value() ? minFlingVelocity.value()
                                                      : kMinFlingVelocity;
    double minDistance = minFlingDistance.has_value()
                             ? minFlingDistance.value()
                             : computeHitSlop(kind, gestureSettings);
    return std::abs(estimate.pixelsPerSecond.distanceSquared()) >
               minVelocity * minVelocity &&
           std::abs(estimate.offset.distanceSquared()) >
               minDistance * minDistance;
}

std::shared_ptr<DragEndDetails>
PanGestureRecognizer::considerFling(std::shared_ptr<VelocityEstimate> &estimate,
                                    const PointerDeviceKind &kind) {
    if (!isFlingGesture(*estimate.get(), kind)) {
        return nullptr;
    }
    Velocity velocity = Velocity(estimate->pixelsPerSecond)
                            .clampMagnitude(minFlingVelocity.has_value()
                                                ? minFlingVelocity.value()
                                                : kMinFlingVelocity,
                                            maxFlingVelocity.has_value()
                                                ? maxFlingVelocity.value()
                                                : kMaxFlingVelocity);
    return std::make_shared<DragEndDetails>(
        velocity, std::nullopt, finalPosition_.global, finalPosition_.local);
}
} // namespace keels