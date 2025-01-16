// gesture_detector.cc
#include "gesture_detector.h"
#include <algorithm>
#include <cmath>
#include <memory>
#include <iostream>

namespace flutter {

GestureDetector::GestureDetector() = default;
GestureDetector::~GestureDetector() = default;

// 主要事件处理入口
void GestureDetector::HandlePointerEvent(const PointerData& pointer_data) {
    switch (pointer_data.change) {
        case PointerData::Change::kDown:
            HandlePointerDown(pointer_data);
            break;
        case PointerData::Change::kMove:
            HandlePointerMove(pointer_data);
            break;
        case PointerData::Change::kUp:
            HandlePointerUp(pointer_data);
            break;
        case PointerData::Change::kCancel:
            HandlePointerCancel(pointer_data);
            break;
        default:
            break;
    }
}

// 处理按下事件
void GestureDetector::HandlePointerDown(const PointerData& event) {
    auto& tracker = gesture_trackers_[event.pointer_identifier];
    tracker.state = GestureState::kDown;
    tracker.start_x = tracker.current_x = event.physical_x;
    tracker.start_y = tracker.current_y = event.physical_y;
    tracker.start_time = event.time_stamp;
    tracker.is_primary = (event.buttons & 1) != 0;
    tracker.is_secondary = (event.buttons & 2) != 0;
    tracker.is_tertiary = (event.buttons & 4) != 0;
    tracker.last_event_x = event.physical_x;  // 初始化 last_event 位置
    tracker.last_event_y = event.physical_y;

    // 检查是否应该开始 Scale 手势（当有两个触摸点时）
    if (gesture_trackers_.size() == 2) {
        // 将所有触摸点状态改为缩放状态
        for (auto& [_, t] : gesture_trackers_) {
            t.state = GestureState::kScaling;
        }
        
        // 触发 scale start 回调
        if (on_scale_start_) {
            ScaleStartDetails details;
            // 计算焦点（两个触摸点的中点）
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
        details.pointer_id =event.pointer_identifier;
        details.timestamp = event.time_stamp;
        on_tap_down_(details);
    } else if (tracker.is_secondary && on_secondary_tap_down_) {
        SecondaryTapDownDetails details;
        details.global_position_x = event.physical_x;
        details.global_position_y = event.physical_y;
        details.pointer_id =event.pointer_identifier;
        details.timestamp = event.time_stamp;
        on_secondary_tap_down_(details);
    } else if (tracker.is_tertiary && on_tertiary_tap_down_) {
        TertiaryTapDownDetails details;
        details.global_position_x = event.physical_x;
        details.global_position_y = event.physical_y;
        details.pointer_id =event.pointer_identifier;
        details.timestamp = event.time_stamp;
        on_tertiary_tap_down_(details);
    }

    // Start long press detection
    StartLongPressTimer(event.pointer_identifier);
}
void GestureDetector::HandlePointerMove(const PointerData& event) {
    auto it = gesture_trackers_.find(event.pointer_identifier);
    if (it == gesture_trackers_.end()) {
        return;
    }

    auto& tracker = it->second;
     // 保存上一次位置用于计算delta
    // double last_x = tracker.current_x;
    // double last_y = tracker.current_y;

    tracker.current_x = event.physical_x;
    tracker.current_y = event.physical_y;

    // 如果有两个或更多触摸点，优先处理缩放手势
    if (gesture_trackers_.size() >= 2) {
        // 确保所有触摸点都处于缩放状态
        for (auto& [_, t] : gesture_trackers_) {
            if (t.state != GestureState::kScaling) {
                t.state = GestureState::kScaling;
            }
        }
        ProcessScaleGesture(event);
        return;  // 不处理其他手势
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
                details.pointer_id =event.pointer_identifier;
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

// void GestureDetector::ProcessForcePressGesture(const PointerData& event, GestureTracker& tracker) {
//     if (!IsForcePressEnabled()) {
//         return;
//     }

//     ForcePressDetails details;
//     details.global_position_x = event.physical_x;
//     details.global_position_y = event.physical_y;
//     details.pressure = event.pressure;
//     details.pointer_id = event.pointer_id;
//     details.timestamp = event.timestamp;

//     // 检查是否达到压力阈值
//     if (event.pressure >= kMinForcePressure && !tracker.force_press_started) {
//         tracker.force_press_started = true;
//         if (on_force_press_start_) {
//             on_force_press_start_(details);
//         }
//     }

//     // 检查是否达到峰值压力
//     if (event.pressure >= kPeakForcePressure && !tracker.force_press_peaked) {
//         tracker.force_press_peaked = true;
//         if (on_force_press_peak_) {
//             on_force_press_peak_(details);
//         }
//     }

//     // 压力值更新
//     if (tracker.force_press_started && on_force_press_update_) {
//         on_force_press_update_(details);
//     }
// }

void GestureDetector::StartDragGesture(const PointerData& event, GestureTracker& tracker) {
    double dx = event.physical_x - tracker.start_x;
    double dy = event.physical_y - tracker.start_y;
    
    tracker.state = GestureState::kDragging;
    tracker.current_x = event.physical_x;  // 更新当前位置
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


void GestureDetector::HandlePointerUp(const PointerData& event) {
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
                        details.pointer_id =event.pointer_identifier;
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
                        details.pointer_id =event.pointer_identifier;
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
                    details.pointer_id =event.pointer_identifier;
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

void GestureDetector::HandlePointerCancel(const PointerData& event) {
    auto it = gesture_trackers_.find(event.pointer_identifier);
    if (it == gesture_trackers_.end()) {
        return;
    }

    auto& tracker = it->second;

    // Cancel long press timer
    CancelLongPressTimer(event.pointer_identifier);

    // 无论当前状态如何，都触发所有相关的取消回调
    if (tracker.is_primary) {
        // 触发 tap cancel
        if (on_tap_cancel_) {
            on_tap_cancel_();
        }
        
        // 触发 drag cancel
        if (on_horizontal_drag_cancel_) {
            on_horizontal_drag_cancel_();
        }
        if (on_vertical_drag_cancel_) {
            on_vertical_drag_cancel_();
        }
        
        // 如果需要，还可以触发其他取消回调
        if (on_scale_end_ && tracker.state == GestureState::kScaling) {
            ScaleEndDetails details;
            details.velocity = 0.0;  // Cancel 时速度为 0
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

// 速度追踪相关方法
void GestureDetector::UpdateVelocity(GestureTracker& tracker, const PointerData& event) {
    const int64_t now = event.time_stamp;
    const int64_t dt = now - tracker.start_time;

    if (dt > 0) {  // 避免除以零
        // 计算瞬时速度
        double dx = event.physical_x - tracker.current_x;
        double dy = event.physical_y - tracker.current_y;
        double dt_seconds = dt / 1000000.0;  // 转换为秒

        // 使用指数移动平均来平滑速度
        const double alpha = 0.1;
        tracker.velocity_x = alpha * (dx / dt_seconds) + (1.0 - alpha) * tracker.velocity_x;
        tracker.velocity_y = alpha * (dy / dt_seconds) + (1.0 - alpha) * tracker.velocity_y;

        // 限制速度范围
        tracker.velocity_x = std::clamp(tracker.velocity_x, -kMaxVelocity, kMaxVelocity);
        tracker.velocity_y = std::clamp(tracker.velocity_y, -kMaxVelocity, kMaxVelocity);
    }
}

void GestureDetector::ResetVelocity(GestureTracker& tracker) {
    tracker.velocity_x = 0.0;
    tracker.velocity_y = 0.0;
}

// 手势判定辅助方法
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

// 长按定时器相关方法
void GestureDetector::StartLongPressTimer(int32_t pointer_id) {
    auto it = gesture_trackers_.find(pointer_id);
    if (it == gesture_trackers_.end()) {
        return;
    }

    // 使用 weak_ptr 避免在定时器回调时访问已经销毁的对象
    std::weak_ptr<GestureDetector> weak_this(shared_from_this());

    // 使用 TaskRunner (假设我们在构造函数中已经存储了 TaskRunner)
    if (!task_runner_) {
        return;
    }

    // 创建延时任务
    auto delayed_task = [weak_this, pointer_id]() {
        if (auto strong_this = weak_this.lock()) {
            strong_this->HandleLongPressTimeout(pointer_id);
        }
    };

    // 直接调用 PostDelayedTask，不保存返回值
    task_runner_->PostDelayedTask(
        delayed_task,
        fml::TimeDelta::FromMilliseconds(kLongPressTimeout));
}

void GestureDetector::CancelLongPressTimer(int32_t pointer_id) {
    // 取消对应指针的长按定时器任务
    auto it = gesture_trackers_.find(pointer_id);
    if (it != gesture_trackers_.end()) {
        // 清理定时器相关资源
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

void GestureDetector::ProcessDragGesture(const PointerData& event, GestureTracker& tracker) {
   if (!tracker.is_primary) {
        return;
    }

    // 使用 last_event 位置计算 delta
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
    // 更新当前位置
    tracker.current_x = event.physical_x;
    tracker.current_y = event.physical_y;
}

void GestureDetector::ProcessPanGesture(const PointerData& event, GestureTracker& tracker) {
    if (!tracker.is_primary) {
        return;
    }

    if (tracker.state == GestureState::kDown && CheckDragSlop(tracker)) {
        // 开始平移手势
        tracker.state = GestureState::kPanning;
        if (on_pan_start_) {
            DragStartDetails details;
            details.global_position_x = event.physical_x;
            details.global_position_y = event.physical_y;
            details.pointer_id =event.pointer_identifier;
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
        details.pointer_id =event.pointer_identifier;
        details.timestamp = event.time_stamp;
        on_pan_update_(details);
    }
}

void GestureDetector::ProcessScaleGesture(const PointerData& event) {
    // 需要至少两个触摸点才能进行缩放
    if (gesture_trackers_.size() < 2) {
        return;
    }

    // 计算焦点和缩放比例
    double focal_x = 0.0;
    double focal_y = 0.0;
    for (const auto& [_, tracker] : gesture_trackers_) {
        focal_x += tracker.current_x;
        focal_y += tracker.current_y;
    }
    focal_x /= gesture_trackers_.size();
    focal_y /= gesture_trackers_.size();

    // 计算当前和初始的触摸点之间的距离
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

    // 计算缩放比例
    double scale = initial_span > 0 ? current_span / initial_span : 1.0;

    // 计算旋转角度（如果需要）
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
        details.horizontal_scale = scale;  // 可以根据需要计算独立的水平和垂直缩放
        details.vertical_scale = scale;
        details.pointer_id =event.pointer_identifier;
        details.timestamp = event.time_stamp;
        on_scale_update_(details);
    }
}
}
