#include "gesture_detector.h"
#include <algorithm>
#include <cmath>
#include <memory>
#include <iostream>

namespace keels {

GestureDetector::GestureDetector() = default;
GestureDetector::~GestureDetector() = default;

// Main event handling entry point
void GestureDetector::HandlePointerEvent(const flutter::PointerData& pointer_data) {
    switch (pointer_data.change) {
        case flutter::PointerData::Change::kDown:
            HandlePointerDown(pointer_data);
            break;
        case flutter::PointerData::Change::kMove:
            HandlePointerMove(pointer_data);
            break;
        case flutter::PointerData::Change::kUp:
            HandlePointerUp(pointer_data);
            break;
        case flutter::PointerData::Change::kCancel:
            HandlePointerCancel(pointer_data);
            break;
        default:
            break;
    }
}

// Handle down event
void GestureDetector::HandlePointerDown(const flutter::PointerData& event) {
    auto& tracker = gesture_trackers_[event.pointer_identifier];
    tracker.state = GestureState::kDown;
    tracker.start_x = tracker.current_x = event.physical_x;
    tracker.start_y = tracker.current_y = event.physical_y;
    tracker.start_time = event.time_stamp;
    tracker.is_primary = (event.buttons & 1) != 0;
    tracker.is_secondary = (event.buttons & 2) != 0;
    tracker.is_tertiary = (event.buttons & 4) != 0;
    tracker.last_event_x = event.physical_x;  // Initialize last event position
    tracker.last_event_y = event.physical_y;

    // Check if should start Scale gesture (when there are two touch points)
    if (gesture_trackers_.size() == 2) {
        // Change all touch points to scaling state
        for (auto& [_, t] : gesture_trackers_) {
            t.state = GestureState::kScaling;
        }

        // Trigger scale start callback
        if (on_scale_start_) {
            ScaleStartDetails details;
            // Calculate focus (midpoint of two touch points)
            auto it = gesture_trackers_.begin();
            const auto& t1 = it->second;
            const auto& t2 = (++it)->second;

            details.focal_point_x = (t1.current_x + t2.current_x) / 2.0;
            details.focal_point_y = (t1.current_y + t2.current_y) / 2.0;
            details.pointer_id = event.pointer_identifier;
            details.timestamp = event.time_stamp;

            on_scale_start_(details);
        }
    }

    // Reset velocity tracking
    ResetVelocity(tracker);

    // Handle initial touch down callbacks
    if (tracker.is_primary && on_tap_down_) {
        TapDownDetails details;
        details.global_position_x = event.physical_x;
        details.global_position_y = event.physical_y;
        details.pointer_id = event.pointer_identifier;
        details.timestamp = event.time_stamp;
        on_tap_down_(details);
    } else if (tracker.is_secondary && on_secondary_tap_down_) {
        SecondaryTapDownDetails details;
        details.global_position_x = event.physical_x;
        details.global_position_y = event.physical_y;
        details.pointer_id = event.pointer_identifier;
        details.timestamp = event.time_stamp;
        on_secondary_tap_down_(details);
    } else if (tracker.is_tertiary && on_tertiary_tap_down_) {
        TertiaryTapDownDetails details;
        details.global_position_x = event.physical_x;
        details.global_position_y = event.physical_y;
        details.pointer_id = event.pointer_identifier;
        details.timestamp = event.time_stamp;
        on_tertiary_tap_down_(details);
    }

    // Start long press detection
    StartLongPressTimer(event.pointer_identifier);
}

void GestureDetector::HandlePointerMove(const flutter::PointerData& event) {
    auto it = gesture_trackers_.find(event.pointer_identifier);
    if (it == gesture_trackers_.end()) {
        return;
    }

    auto& tracker = it->second;
    // Save last position for delta calculation
    // double last_x = tracker.current_x;
    // double last_y = tracker.current_y;

    tracker.current_x = event.physical_x;
    tracker.current_y = event.physical_y;

    // If there are two or more touch points, prioritize scale gesture
    if (gesture_trackers_.size() >= 2) {
        // Ensure all touch points are in scaling state
        for (auto& [_, t] : gesture_trackers_) {
            if (t.state != GestureState::kScaling) {
                t.state = GestureState::kScaling;
            }
        }
        ProcessScaleGesture(event);
        return;  // Do not process other gestures
    }

    // Update velocity
    UpdateVelocity(tracker, event);

    switch (tracker.state) {
        case GestureState::kDown:
        case GestureState::kTapDown: {
            // Check if movement exceeds tap slop
            if (CheckDragSlop(tracker)) {
                // Cancel tap and start drag
                if (tracker.is_primary) {
                    if (on_tap_cancel_) {
                        on_tap_cancel_();
                    }
                    // Start vertical or horizontal drag based on movement
                    StartDragGesture(event, tracker);

                } else if (tracker.is_secondary && on_secondary_tap_cancel_) {
                    on_secondary_tap_cancel_();
                } else if (tracker.is_tertiary && on_tertiary_tap_cancel_) {
                    on_tertiary_tap_cancel_();
                }
            }
            break;
        }

        case GestureState::kDragging: {
            ProcessDragGesture(event, tracker);
            break;
        }

        case GestureState::kPanning: {
            ProcessPanGesture(event, tracker);
            break;
        }

        case GestureState::kScaling: {
            ProcessScaleGesture(event);
            break;
        }

        case GestureState::kLongPress: {
            if (tracker.is_primary && on_long_press_move_update_) {
                LongPressMoveUpdateDetails details;
                details.global_position_x = event.physical_x;
                details.global_position_y = event.physical_y;
                details.offset_x = event.physical_x - tracker.start_x;
                details.offset_y = event.physical_y - tracker.start_y;
                details.pointer_id = event.pointer_identifier;
                details.timestamp = event.time_stamp;
                on_long_press_move_update_(details);
            }
            break;
        }

        default:
            break;
    }

    // Force press handling
    // if (IsForcePressEnabled() && event.pressure > 0) {
    //     ProcessForcePressGesture(event, tracker);
    // }
}

// void GestureDetector::ProcessForcePressGesture(const flutter::PointerData& event, GestureTracker& tracker) {
//     if (!IsForcePressEnabled()) {
//         return;
//     }

//     ForcePressDetails details;
//     details.global_position_x = event.physical_x;
//     details.global_position_y = event.physical_y;
//     details.pressure = event.pressure;
//     details.pointer_id = event.pointer_id;
//     details.timestamp = event.timestamp;

//     // Check if pressure threshold is reached
//     if (event.pressure >= kMinForcePressure && !tracker.force_press_started) {
//         tracker.force_press_started = true;
//         if (on_force_press_start_) {
//             on_force_press_start_(details);
//         }
//     }

//     // Check if peak pressure is reached
//     if (event.pressure >= kPeakForcePressure && !tracker.force_press_peaked) {
//         tracker.force_press_peaked = true;
//         if (on_force_press_peak_) {
//             on_force_press_peak_(details);
//         }
//     }

//     // Pressure value update
//     if (tracker.force_press_started && on_force_press_update_) {
//         on_force_press_update_(details);
//     }
// }

void GestureDetector::StartDragGesture(const flutter::PointerData& event, GestureTracker& tracker) {
    double dx = event.physical_x - tracker.start_x;
    double dy = event.physical_y - tracker.start_y;

    tracker.state = GestureState::kDragging;
    tracker.current_x = event.physical_x;  // Update current position
    tracker.current_y = event.physical_y;

    DragStartDetails details;
    details.global_position_x = tracker.start_x;
    details.global_position_y = tracker.start_y;
    details.pointer_id = event.pointer_identifier;
    details.timestamp = event.time_stamp;

    if (std::abs(dx) > std::abs(dy)) {
        if (on_horizontal_drag_start_) {
            on_horizontal_drag_start_(details);
        }
    } else {
        if (on_vertical_drag_start_) {
            on_vertical_drag_start_(details);
        }
    }
}

void GestureDetector::HandlePointerUp(const flutter::PointerData& event) {
    auto it = gesture_trackers_.find(event.pointer_identifier);
    if (it == gesture_trackers_.end()) {
        return;
    }

    auto& tracker = it->second;

    // Cancel long press timer
    CancelLongPressTimer(event.pointer_identifier);

    switch (tracker.state) {
        case GestureState::kDown:
        case GestureState::kTapDown: {
            // Check if this could be a tap
            if (!CheckTapSlop(tracker)) {
                if (tracker.is_primary) {
                    if (on_tap_up_) {
                        TapUpDetails details;
                        details.global_position_x = event.physical_x;
                        details.global_position_y = event.physical_y;
                        details.pointer_id = event.pointer_identifier;
                        details.timestamp = event.time_stamp;
                        on_tap_up_(details);
                    }
                    if (on_tap_) {
                        on_tap_();
                    }
                } else if (tracker.is_secondary) {
                    if (on_secondary_tap_up_) {
                        SecondaryTapUpDetails details;
                        details.global_position_x = event.physical_x;
                        details.global_position_y = event.physical_y;
                        details.pointer_id = event.pointer_identifier;
                        details.timestamp = event.time_stamp;
                        on_secondary_tap_up_(details);
                    }
                    if (on_secondary_tap_) {
                        on_secondary_tap_();
                    }
                } else if (tracker.is_tertiary && on_tertiary_tap_up_) {
                    TertiaryTapUpDetails details;
                    details.global_position_x = event.physical_x;
                    details.global_position_y = event.physical_y;
                    details.pointer_id = event.pointer_identifier;
                    details.timestamp = event.time_stamp;
                    on_tertiary_tap_up_(details);
                }
            }
            break;
        }

        case GestureState::kDragging: {
            if (tracker.is_primary) {
                // End vertical or horizontal drag based on initial direction
                double dx = std::abs(event.physical_x - tracker.start_x);
                double dy = std::abs(event.physical_y - tracker.start_y);

                DragEndDetails details;
                details.velocity_x = tracker.velocity_x;
                details.velocity_y = tracker.velocity_y;
                details.primary_velocity = dx > dy ? tracker.velocity_x : tracker.velocity_y;

                if (dx > dy) {
                    if (on_horizontal_drag_end_) {
                        on_horizontal_drag_end_(details);
                    }
                } else {
                    if (on_vertical_drag_end_) {
                        on_vertical_drag_end_(details);
                    }
                }
            }
            break;
        }

        case GestureState::kLongPress: {
            if (tracker.is_primary) {
                if (on_long_press_up_) {
                    on_long_press_up_();
                }
                if (on_long_press_end_) {
                    LongPressEndDetails details;
                    details.velocity_x = tracker.velocity_x;
                    details.velocity_y = tracker.velocity_y;
                    on_long_press_end_(details);
                }
            }
            break;
        }

        case GestureState::kScaling: {
            if (on_scale_end_) {
                ScaleEndDetails details;
                details.velocity = std::hypot(tracker.velocity_x, tracker.velocity_y);
                on_scale_end_(details);
            }
            break;
        }

        default:
            break;
    }

    // Remove the tracker
    gesture_trackers_.erase(it);
}

void GestureDetector::HandlePointerCancel(const flutter::PointerData& event) {
    auto it = gesture_trackers_.find(event.pointer_identifier);
    if (it == gesture_trackers_.end()) {
        return;
    }

    auto& tracker = it->second;

    // Cancel long press timer
    CancelLongPressTimer(event.pointer_identifier);

    // Trigger all relevant cancel callbacks regardless of current state
    if (tracker.is_primary) {
        // Trigger tap cancel
        if (on_tap_cancel_) {
            on_tap_cancel_();
        }

        // Trigger drag cancel
        if (on_horizontal_drag_cancel_) {
            on_horizontal_drag_cancel_();
        }
        if (on_vertical_drag_cancel_) {
            on_vertical_drag_cancel_();
        }

        // Trigger other cancel callbacks if needed
        if (on_scale_end_ && tracker.state == GestureState::kScaling) {
            ScaleEndDetails details;
            details.velocity = 0.0;  // Velocity is 0 on cancel
            on_scale_end_(details);
        }

        if (on_long_press_cancel_ && tracker.state == GestureState::kLongPress) {
            on_long_press_cancel_();
        }
    } else if (tracker.is_secondary && on_secondary_tap_cancel_) {
        on_secondary_tap_cancel_();
    } else if (tracker.is_tertiary && on_tertiary_tap_cancel_) {
        on_tertiary_tap_cancel_();
    }

    // Remove the tracker
    gesture_trackers_.erase(it);
}

// Velocity tracking related methods
void GestureDetector::UpdateVelocity(GestureTracker& tracker, const flutter::PointerData& event) {
    const int64_t now = event.time_stamp;
    const int64_t dt = now - tracker.start_time;

    if (dt > 0) {  // Avoid division by zero
        // Calculate instantaneous velocity
        double dx = event.physical_x - tracker.current_x;
        double dy = event.physical_y - tracker.current_y;
        double dt_seconds = dt / 1000000.0;  // Convert to seconds

        // Use exponential moving average to smooth velocity
        const double alpha = 0.1;
        tracker.velocity_x = alpha * (dx / dt_seconds) + (1.0 - alpha) * tracker.velocity_x;
        tracker.velocity_y = alpha * (dy / dt_seconds) + (1.0 - alpha) * tracker.velocity_y;

        // Clamp velocity range
        tracker.velocity_x = std::clamp(tracker.velocity_x, -kMaxVelocity, kMaxVelocity);
        tracker.velocity_y = std::clamp(tracker.velocity_y, -kMaxVelocity, kMaxVelocity);
    }
}

void GestureDetector::ResetVelocity(GestureTracker& tracker) {
    tracker.velocity_x = 0.0;
    tracker.velocity_y = 0.0;
}

// Gesture determination helper methods
bool GestureDetector::CheckTapSlop(const GestureTracker& tracker) const {
    double dx = tracker.current_x - tracker.start_x;
    double dy = tracker.current_y - tracker.start_y;
    return (dx * dx + dy * dy) > (kTouchSlop * kTouchSlop);
}

bool GestureDetector::CheckDragSlop(const GestureTracker& tracker) const {
    double dx = tracker.current_x - tracker.start_x;
    double dy = tracker.current_y - tracker.start_y;
    return (dx * dx + dy * dy) > (kPanSlop * kPanSlop);
}

bool GestureDetector::IsWithinDoubleTapTolerance(int64_t current_time, const GestureTracker& tracker) const {
    return (current_time - tracker.last_tap_time) <= kDoubleTapTimeout;
}

bool GestureDetector::IsForcePressEnabled() const {
    return on_force_press_start_ || on_force_press_peak_ ||
           on_force_press_update_ || on_force_press_end_;
}

// Long press timer related methods
void GestureDetector::StartLongPressTimer(int32_t pointer_id) {
    auto it = gesture_trackers_.find(pointer_id);
    if (it == gesture_trackers_.end()) {
        return;
    }

    // Use weak_ptr to avoid accessing destroyed object in timer callback
    std::weak_ptr<GestureDetector> weak_this(shared_from_this());

    // Use TaskRunner (assume we have stored TaskRunner in the constructor)
    if (!task_runner_) {
        return;
    }

    // Create delayed task
    auto delayed_task = [weak_this, pointer_id]() {
        if (auto strong_this = weak_this.lock()) {
            strong_this->HandleLongPressTimeout(pointer_id);
        }
    };

    // Directly call PostDelayedTask, do not store return value
    task_runner_->PostDelayedTask(
        delayed_task,
        fml::TimeDelta::FromMilliseconds(kLongPressTimeout));
}

void GestureDetector::CancelLongPressTimer(int32_t pointer_id) {
    // Cancel long press timer task for the corresponding pointer
    auto it = gesture_trackers_.find(pointer_id);
    if (it != gesture_trackers_.end()) {
        // Clean up timer-related resources
    }
}

void GestureDetector::HandleLongPressTimeout(int32_t pointer_id) {
    auto it = gesture_trackers_.find(pointer_id);
    if (it == gesture_trackers_.end()) {
        return;
    }

    auto& tracker = it->second;
    if (tracker.state == GestureState::kDown || tracker.state == GestureState::kTapDown) {
        tracker.state = GestureState::kLongPress;

        if (tracker.is_primary) {
            if (on_long_press_) {
                on_long_press_();
            }
            if (on_long_press_start_) {
                LongPressStartDetails details;
                details.global_position_x = tracker.current_x;
                details.global_position_y = tracker.current_y;
                details.pointer_id = pointer_id;
                details.timestamp = fml::TimePoint::Now().ToEpochDelta().ToMicroseconds();
                on_long_press_start_(details);
            }
        }
    }
}

void GestureDetector::ProcessDragGesture(const flutter::PointerData& event, GestureTracker& tracker) {
    if (!tracker.is_primary) {
        return;
    }

    // Use last_event position to calculate delta
    double dx = event.physical_x - tracker.last_event_x;
    double dy = event.physical_y - tracker.last_event_y;

    DragUpdateDetails details;
    details.delta_x = dx;
    details.delta_y = dy;
    details.global_position_x = event.physical_x;
    details.global_position_y = event.physical_y;
    details.pointer_id = event.pointer_identifier;
    details.timestamp = event.time_stamp;

    bool is_horizontal = std::abs(event.physical_x - tracker.start_x) >
                        std::abs(event.physical_y - tracker.start_y);

    if (is_horizontal && on_horizontal_drag_update_) {
        on_horizontal_drag_update_(details);
    } else if (!is_horizontal && on_vertical_drag_update_) {
        on_vertical_drag_update_(details);
    }
    // Update current position
    tracker.current_x = event.physical_x;
    tracker.current_y = event.physical_y;
}

void GestureDetector::ProcessPanGesture(const flutter::PointerData& event, GestureTracker& tracker) {
    if (!tracker.is_primary) {
        return;
    }

    if (tracker.state == GestureState::kDown && CheckDragSlop(tracker)) {
        // Start panning gesture
        tracker.state = GestureState::kPanning;
        if (on_pan_start_) {
            DragStartDetails details;
            details.global_position_x = event.physical_x;
            details.global_position_y = event.physical_y;
            details.pointer_id = event.pointer_identifier;
            details.timestamp = event.time_stamp;
            on_pan_start_(details);
        }
    }

    if (tracker.state == GestureState::kPanning && on_pan_update_) {
        DragUpdateDetails details;
        details.global_position_x = event.physical_x;
        details.global_position_y = event.physical_y;
        details.delta_x = event.physical_x - tracker.current_x;
        details.delta_y = event.physical_y - tracker.current_y;
        details.pointer_id = event.pointer_identifier;
        details.timestamp = event.time_stamp;
        on_pan_update_(details);
    }
}

void GestureDetector::ProcessScaleGesture(const flutter::PointerData& event) {
    // Require at least two touch points for scaling
    if (gesture_trackers_.size() < 2) {
        return;
    }

    // Calculate focus and scale factor
    double focal_x = 0.0;
    double focal_y = 0.0;
    for (const auto& [_, tracker] : gesture_trackers_) {
        focal_x += tracker.current_x;
        focal_y += tracker.current_y;
    }
    focal_x /= gesture_trackers_.size();
    focal_y /= gesture_trackers_.size();

    // Calculate distance between current and initial touch points
    double current_span = 0.0;
    double initial_span = 0.0;
    for (const auto& [_, tracker] : gesture_trackers_) {
        current_span += std::hypot(tracker.current_x - focal_x,
                                 tracker.current_y - focal_y);
        initial_span += std::hypot(tracker.start_x - focal_x,
                                 tracker.start_y - focal_y);
    }
    current_span /= gesture_trackers_.size();
    initial_span /= gesture_trackers_.size();

    // Calculate scale factor
    double scale = initial_span > 0 ? current_span / initial_span : 1.0;

    // Calculate rotation angle (if needed)
    double rotation = 0.0;
    if (gesture_trackers_.size() == 2) {
        auto it = gesture_trackers_.begin();
        const auto& t1 = it->second;
        const auto& t2 = (++it)->second;

        double initial_angle = std::atan2(t2.start_y - t1.start_y,
                                        t2.start_x - t1.start_x);
        double current_angle = std::atan2(t2.current_y - t1.current_y,
                                        t2.current_x - t1.current_x);
        rotation = current_angle - initial_angle;
    }

    if (on_scale_update_) {
        ScaleUpdateDetails details;
        details.focal_point_x = focal_x;
        details.focal_point_y = focal_y;
        details.scale = scale;
        details.rotation = rotation;
        details.horizontal_scale = scale;  // Can calculate independent horizontal and vertical scales if needed
        details.vertical_scale = scale;
        details.pointer_id = event.pointer_identifier;
        details.timestamp = event.time_stamp;
        on_scale_update_(details);
    }
}
}