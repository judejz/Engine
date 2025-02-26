#include "tap_and_drag.h"
#include <cmath>
#include <cassert>

// 发布版删除
#include "../base/duration.h"

namespace keels {
//====================== BaseTapAndDragGestureRecognizer ======================//
BaseTapAndDragGestureRecognizer::BaseTapAndDragGestureRecognizer(
    Duration deadline,
    DragStartBehavior start_behavior,
    const std::set<PointerDeviceKind>& supported_devices
) : OneSequenceGestureRecognizer(debugOwner, supported_devices, _allowedButtonsFilter),
    drag_state_(DragState::Ready),
    deadline_duration_(deadline),
    drag_behavior_(start_behavior) {
        // TODO: delete the line below.
        drag_behavior_ = DragStartBehavior::start;
    }

void BaseTapAndDragGestureRecognizer::addAllowedPointer(const PointerDownEvent& event) {
    if (drag_state_ != DragState::Ready) return;

    initial_event_ = std::make_unique<PointerDownEvent>(event);
    tracked_pointers_.insert(event.getPointer());
    drag_state_ = DragState::Possible;
    
    
    // TODO: related to Timer
    // // start DeadlineTimer
    // deadline_timer_ = std::make_unique<Timer>(deadline_duration_, [this] {
    //     if (drag_state_ == DragState::Possible) {
    //         triggerTapDown_();
    //     }
    // });
}

void BaseTapAndDragGestureRecognizer::handleEvent(std::shared_ptr<PointerEvent> event) {
    if (!tracked_pointers_.count(event->getPointer())) return;

    switch (event->getType()) {
        case PointerEventType::kPointerDown:
            handleDownEvent_(static_cast<const PointerDownEvent&>(*event));
            break;
        case PointerEventType::kPointerMove:
            handleMoveEvent_(static_cast<const PointerMoveEvent&>(*event));
            break;
        case PointerEventType::kPointerUp:
            handleUpEvent_(static_cast<const PointerUpEvent&>(*event));
            break;
        case PointerEventType::kPointerCancel:
            resetState_();
            if (on_cancel_) on_cancel_();
            break;
        default:
            break;
    }
}

void BaseTapAndDragGestureRecognizer::acceptGesture(int pointer) {
    if (drag_state_ == DragState::Possible) {
        drag_state_ = DragState::Accepted;
        triggerDragStart_(*initial_event_);
    }
}

void BaseTapAndDragGestureRecognizer::rejectGesture(int pointer) {
    resetState_();
    if (on_cancel_) on_cancel_();
}

void BaseTapAndDragGestureRecognizer::didStopTrackingLastPointer(int pointer) {
    if (drag_state_ == DragState::Accepted) {
        triggerDragEnd_();
    }
    resetState_();
}

void BaseTapAndDragGestureRecognizer::stopDeadlineTimer() {
//     TODO: related to Timer
//     if (deadline_timer_) {
//         deadline_timer_->stop();
//         deadline_timer_.reset();
//     }
}

void BaseTapAndDragGestureRecognizer::handleMoveEvent_(const PointerMoveEvent& event) {
    if (drag_state_ == DragState::Possible) {
        if (hasSufficientDrag(event)) {
            drag_state_ = DragState::Accepted;
            resolve(GestureDisposition::accepted);
            triggerDragStart_(event);
        }
    } else if (drag_state_ == DragState::Accepted) {
        triggerDragUpdate_(event);
    }
}

void BaseTapAndDragGestureRecognizer::triggerTapDown_() {
    if (on_tap_down_ && initial_event_) {
        TapDragDownDetails details{
            initial_event_->getPosition(),
            initial_event_->getLocalPosition(),
            initial_event_->getKind(),
            1 // tap count
        };
        on_tap_down_(details);
    }
}

void BaseTapAndDragGestureRecognizer::triggerDragStart_(const PointerEvent& event) {
    if (on_drag_start_) {
        TapDragStartDetails details{
            event.getTimeStamp(),
            event.getPosition(),
            event.getLocalPosition(),
            event.getKind(),
            1
        };
        on_drag_start_(details);
    }
}

void BaseTapAndDragGestureRecognizer::triggerDragUpdate_(const PointerMoveEvent& event) {
    if (on_drag_update_) {
        const Offset delta = computeDelta(event.getDelta());
        TapDragUpdateDetails details{
            event.getTimeStamp(), 
            delta,
            getPrimaryValue(delta),
            event.getKind(),
            event.getPosition(),
            event.getLocalPosition(),
            event.getPosition() - initial_event_->getPosition(),
            event.getLocalPosition() - initial_event_->getLocalPosition(),
            1
        };
        on_drag_update_(details);
    }
}

void BaseTapAndDragGestureRecognizer::triggerDragEnd_() {
    if (on_drag_end_) {
        TapDragEndDetails details{Velocity(Offset()), 0.0, 1};
        on_drag_end_(details);
    }
}

void BaseTapAndDragGestureRecognizer::resetState_() {
    stopDeadlineTimer();
    initial_event_.reset();
    tracked_pointers_.clear();
    drag_state_ = DragState::Ready;
}

//====================== TapAndHorizontalDragRecognizer ======================//
bool TapAndHorizontalDragRecognizer::hasSufficientDrag(const PointerEvent& event) const {
    const double move_x = std::abs(event.getDelta().dx());
    return move_x > computeHitSlop(event.getKind(), DeviceGestureSettings(kTouchSlop)); // TODO: check: Threshold = kTouchSlop?
}

Offset TapAndHorizontalDragRecognizer::computeDelta(const Offset& delta) const {
    return {delta.dx(), 0.0};
}

double TapAndHorizontalDragRecognizer::getPrimaryValue(const Offset& value) const {
    return value.dx();
}

//====================== TapAndPanGestureRecognizer ======================//
bool TapAndPanGestureRecognizer::hasSufficientDrag(const PointerEvent& event) const {
    return event.getDelta().distance() > computePanSlop(event.getKind(), DeviceGestureSettings(kPanSlop)); // TODO: check: Threshold = kPanSlop?
    return true;
}

Offset TapAndPanGestureRecognizer::computeDelta(const Offset& delta) const {
    return delta;
}

double TapAndPanGestureRecognizer::getPrimaryValue(const Offset&) const {
    return 0.0; // no main direction
}

}   // namespace keels