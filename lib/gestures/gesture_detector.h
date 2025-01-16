// gesture_detector.h
#pragma once
#include <functional>
#include <memory>
#include <unordered_map>
#include "flutter/fml/macros.h"
#include "flutter/lib/ui/window/pointer_data.h"
#include "flutter/fml/message_loop.h"
#include "flutter/fml/task_runner.h"
#include "flutter/fml/time/time_delta.h"

namespace flutter {
// 基础事件详情结构体
struct PointerDetails {
  double global_position_x = 0.0;
  double global_position_y = 0.0;
  int64_t timestamp = 0;
  int32_t pointer_id = 0;
};

// Tap 相关详情
struct TapDownDetails : PointerDetails {};
struct TapUpDetails : PointerDetails {};
struct SecondaryTapDownDetails : PointerDetails {};
struct SecondaryTapUpDetails : PointerDetails {};
struct TertiaryTapDownDetails : PointerDetails {};
struct TertiaryTapUpDetails : PointerDetails {};

// Double Tap 相关详情
struct DoubleTapDownDetails : PointerDetails {};

// Long Press 相关详情
struct LongPressDownDetails : PointerDetails {};
struct LongPressStartDetails : PointerDetails {};
struct LongPressMoveUpdateDetails : PointerDetails {
  double offset_x = 0.0;
  double offset_y = 0.0;
};
struct LongPressEndDetails : PointerDetails {
  double velocity_x = 0.0;
  double velocity_y = 0.0;
};

// Drag 相关详情
struct DragDownDetails : PointerDetails {};
struct DragStartDetails : PointerDetails {};
struct DragUpdateDetails : PointerDetails {
  double delta_x = 0.0;
  double delta_y = 0.0;
};
struct DragEndDetails {
  double velocity_x = 0.0;
  double velocity_y = 0.0;
  double primary_velocity = 0.0;
};

// Scale 相关详情
struct ScaleStartDetails : PointerDetails {
  double focal_point_x = 0.0;
  double focal_point_y = 0.0;
};
struct ScaleUpdateDetails : ScaleStartDetails {
  double scale = 1.0;
  double rotation = 0.0;
  double horizontal_scale = 1.0;
  double vertical_scale = 1.0;
};
struct ScaleEndDetails {
  double velocity = 0.0;
};

// Force Press 相关详情
struct ForcePressDetails : PointerDetails {
  double pressure = 0.0;
};

// 回调函数类型定义
// Tap callbacks
using GestureTapCallback = std::function<void()>;
using GestureTapDownCallback = std::function<void(const TapDownDetails&)>;
using GestureTapUpCallback = std::function<void(const TapUpDetails&)>;
using GestureTapCancelCallback = std::function<void()>;
using GestureSecondaryTapCallback = std::function<void()>;
using GestureSecondaryTapDownCallback = std::function<void(const SecondaryTapDownDetails&)>;
using GestureSecondaryTapUpCallback = std::function<void(const SecondaryTapUpDetails&)>;
using GestureSecondaryTapCancelCallback = std::function<void()>;
using GestureTertiaryTapDownCallback = std::function<void(const TertiaryTapDownDetails&)>;
using GestureTertiaryTapUpCallback = std::function<void(const TertiaryTapUpDetails&)>;
using GestureTertiaryTapCancelCallback = std::function<void()>;

// Double tap callbacks
using GestureDoubleTapCallback = std::function<void()>;
using GestureDoubleTapDownCallback = std::function<void(const DoubleTapDownDetails&)>;
using GestureDoubleTapCancelCallback = std::function<void()>;

// Long press callbacks
using GestureLongPressCallback = std::function<void()>;
using GestureLongPressDownCallback = std::function<void(const LongPressDownDetails&)>;
using GestureLongPressCancelCallback = std::function<void()>;
using GestureLongPressStartCallback = std::function<void(const LongPressStartDetails&)>;
using GestureLongPressMoveUpdateCallback = std::function<void(const LongPressMoveUpdateDetails&)>;
using GestureLongPressUpCallback = std::function<void()>;
using GestureLongPressEndCallback = std::function<void(const LongPressEndDetails&)>;

// Secondary long press callbacks
using GestureSecondaryLongPressCallback = std::function<void()>;
using GestureSecondaryLongPressDownCallback = std::function<void(const LongPressDownDetails&)>;
using GestureSecondaryLongPressCancelCallback = std::function<void()>;
using GestureSecondaryLongPressStartCallback = std::function<void(const LongPressStartDetails&)>;
using GestureSecondaryLongPressMoveUpdateCallback = std::function<void(const LongPressMoveUpdateDetails&)>;
using GestureSecondaryLongPressUpCallback = std::function<void()>;
using GestureSecondaryLongPressEndCallback = std::function<void(const LongPressEndDetails&)>;

// Tertiary long press callbacks
using GestureTertiaryLongPressCallback = std::function<void()>;
using GestureTertiaryLongPressDownCallback = std::function<void(const LongPressDownDetails&)>;
using GestureTertiaryLongPressCancelCallback = std::function<void()>;
using GestureTertiaryLongPressStartCallback = std::function<void(const LongPressStartDetails&)>;
using GestureTertiaryLongPressMoveUpdateCallback = std::function<void(const LongPressMoveUpdateDetails&)>;
using GestureTertiaryLongPressUpCallback = std::function<void()>;
using GestureTertiaryLongPressEndCallback = std::function<void(const LongPressEndDetails&)>;

// Drag callbacks
using GestureDragDownCallback = std::function<void(const DragDownDetails&)>;
using GestureDragStartCallback = std::function<void(const DragStartDetails&)>;
using GestureDragUpdateCallback = std::function<void(const DragUpdateDetails&)>;
using GestureDragEndCallback = std::function<void(const DragEndDetails&)>;
using GestureDragCancelCallback = std::function<void()>;

// Scale callbacks
using GestureScaleStartCallback = std::function<void(const ScaleStartDetails&)>;
using GestureScaleUpdateCallback = std::function<void(const ScaleUpdateDetails&)>;
using GestureScaleEndCallback = std::function<void(const ScaleEndDetails&)>;

// Force press callbacks
using GestureForcePressStartCallback = std::function<void(const ForcePressDetails&)>;
using GestureForcePressPeakCallback = std::function<void(const ForcePressDetails&)>;
using GestureForcePressUpdateCallback = std::function<void(const ForcePressDetails&)>;
using GestureForcePressEndCallback = std::function<void(const ForcePressDetails&)>;

class GestureDetector : public std::enable_shared_from_this<GestureDetector> {
public:
    GestureDetector();
    ~GestureDetector();
    GestureDetector(fml::RefPtr<fml::TaskRunner> task_runner)
        : task_runner_(std::move(task_runner)) {
    }

    // Tap
    void OnTapDown(GestureTapDownCallback callback) { on_tap_down_ = std::move(callback); }
    void OnTapUp(GestureTapUpCallback callback) { on_tap_up_ = std::move(callback); }
    void OnTap(GestureTapCallback callback) { on_tap_ = std::move(callback); }
    void OnTapCancel(GestureTapCancelCallback callback) { on_tap_cancel_ = std::move(callback); }

    // Secondary Tap
    void OnSecondaryTapDown(GestureSecondaryTapDownCallback callback) { on_secondary_tap_down_ = std::move(callback); }
    void OnSecondaryTapUp(GestureSecondaryTapUpCallback callback) { on_secondary_tap_up_ = std::move(callback); }
    void OnSecondaryTap(GestureSecondaryTapCallback callback) { on_secondary_tap_ = std::move(callback); }
    void OnSecondaryTapCancel(GestureSecondaryTapCancelCallback callback) { on_secondary_tap_cancel_ = std::move(callback); }

    // Tertiary Tap
    void OnTertiaryTapDown(GestureTertiaryTapDownCallback callback) { on_tertiary_tap_down_ = std::move(callback); }
    void OnTertiaryTapUp(GestureTertiaryTapUpCallback callback) { on_tertiary_tap_up_ = std::move(callback); }
    void OnTertiaryTapCancel(GestureTertiaryTapCancelCallback callback) { on_tertiary_tap_cancel_ = std::move(callback); }

    // Double Tap
    void OnDoubleTapDown(GestureDoubleTapDownCallback callback) { on_double_tap_down_ = std::move(callback); }
    void OnDoubleTap(GestureDoubleTapCallback callback) { on_double_tap_ = std::move(callback); }
    void OnDoubleTapCancel(GestureDoubleTapCancelCallback callback) { on_double_tap_cancel_ = std::move(callback); }

    // Long Press
    void OnLongPressDown(GestureLongPressDownCallback callback) { on_long_press_down_ = std::move(callback); }
    void OnLongPressCancel(GestureLongPressCancelCallback callback) { on_long_press_cancel_ = std::move(callback); }
    void OnLongPress(GestureLongPressCallback callback) { on_long_press_ = std::move(callback); }
    void OnLongPressStart(GestureLongPressStartCallback callback) { on_long_press_start_ = std::move(callback); }
    void OnLongPressMoveUpdate(GestureLongPressMoveUpdateCallback callback) { on_long_press_move_update_ = std::move(callback); }
    void OnLongPressUp(GestureLongPressUpCallback callback) { on_long_press_up_ = std::move(callback); }
    void OnLongPressEnd(GestureLongPressEndCallback callback) { on_long_press_end_ = std::move(callback); }

    // Secondary Long Press
    void OnSecondaryLongPressDown(GestureSecondaryLongPressDownCallback callback) { on_secondary_long_press_down_ = std::move(callback); }
    void OnSecondaryLongPressCancel(GestureSecondaryLongPressCancelCallback callback) { on_secondary_long_press_cancel_ = std::move(callback); }
    void OnSecondaryLongPress(GestureSecondaryLongPressCallback callback) { on_secondary_long_press_ = std::move(callback); }
    void OnSecondaryLongPressStart(GestureSecondaryLongPressStartCallback callback) { on_secondary_long_press_start_ = std::move(callback); }
    void OnSecondaryLongPressMoveUpdate(GestureSecondaryLongPressMoveUpdateCallback callback) { on_secondary_long_press_move_update_ = std::move(callback); }
    void OnSecondaryLongPressUp(GestureSecondaryLongPressUpCallback callback) { on_secondary_long_press_up_ = std::move(callback); }
    void OnSecondaryLongPressEnd(GestureSecondaryLongPressEndCallback callback) { on_secondary_long_press_end_ = std::move(callback); }
    // Tertiary Long Press
    void OnTertiaryLongPressDown(GestureTertiaryLongPressDownCallback callback) { on_tertiary_long_press_down_ = std::move(callback); }
    void OnTertiaryLongPressCancel(GestureTertiaryLongPressCancelCallback callback) { on_tertiary_long_press_cancel_ = std::move(callback); }
    void OnTertiaryLongPress(GestureTertiaryLongPressCallback callback) { on_tertiary_long_press_ = std::move(callback); }
    void OnTertiaryLongPressStart(GestureTertiaryLongPressStartCallback callback) { on_tertiary_long_press_start_ = std::move(callback); }
    void OnTertiaryLongPressMoveUpdate(GestureTertiaryLongPressMoveUpdateCallback callback) { on_tertiary_long_press_move_update_ = std::move(callback); }
    void OnTertiaryLongPressUp(GestureTertiaryLongPressUpCallback callback) { on_tertiary_long_press_up_ = std::move(callback); }
    void OnTertiaryLongPressEnd(GestureTertiaryLongPressEndCallback callback) { on_tertiary_long_press_end_ = std::move(callback); }

    // Vertical Drag
    void OnVerticalDragDown(GestureDragDownCallback callback) { on_vertical_drag_down_ = std::move(callback); }
    void OnVerticalDragStart(GestureDragStartCallback callback) { on_vertical_drag_start_ = std::move(callback); }
    void OnVerticalDragUpdate(GestureDragUpdateCallback callback) { on_vertical_drag_update_ = std::move(callback); }
    void OnVerticalDragEnd(GestureDragEndCallback callback) { on_vertical_drag_end_ = std::move(callback); }
    void OnVerticalDragCancel(GestureDragCancelCallback callback) { on_vertical_drag_cancel_ = std::move(callback); }

    // Horizontal Drag
    void OnHorizontalDragDown(GestureDragDownCallback callback) { on_horizontal_drag_down_ = std::move(callback); }
    void OnHorizontalDragStart(GestureDragStartCallback callback) { on_horizontal_drag_start_ = std::move(callback); }
    void OnHorizontalDragUpdate(GestureDragUpdateCallback callback) { on_horizontal_drag_update_ = std::move(callback); }
    void OnHorizontalDragEnd(GestureDragEndCallback callback) { on_horizontal_drag_end_ = std::move(callback); }
    void OnHorizontalDragCancel(GestureDragCancelCallback callback) { on_horizontal_drag_cancel_ = std::move(callback); }

    // Pan
    void OnPanDown(GestureDragDownCallback callback) { on_pan_down_ = std::move(callback); }
    void OnPanStart(GestureDragStartCallback callback) { on_pan_start_ = std::move(callback); }
    void OnPanUpdate(GestureDragUpdateCallback callback) { on_pan_update_ = std::move(callback); }
    void OnPanEnd(GestureDragEndCallback callback) { on_pan_end_ = std::move(callback); }
    void OnPanCancel(GestureDragCancelCallback callback) { on_pan_cancel_ = std::move(callback); }

    // Scale
    void OnScaleStart(GestureScaleStartCallback callback) { on_scale_start_ = std::move(callback); }
    void OnScaleUpdate(GestureScaleUpdateCallback callback) { on_scale_update_ = std::move(callback); }
    void OnScaleEnd(GestureScaleEndCallback callback) { on_scale_end_ = std::move(callback); }

    // Force Press
    void OnForcePressStart(GestureForcePressStartCallback callback) { on_force_press_start_ = std::move(callback); }
    void OnForcePressPeak(GestureForcePressPeakCallback callback) { on_force_press_peak_ = std::move(callback); }
    void OnForcePressUpdate(GestureForcePressUpdateCallback callback) { on_force_press_update_ = std::move(callback); }
    void OnForcePressEnd(GestureForcePressEndCallback callback) { on_force_press_end_ = std::move(callback); }

    // 主要事件处理入口
    void HandlePointerEvent(const PointerData& pointer_data);

private:
    fml::RefPtr<fml::TaskRunner> task_runner_;
    // 状态追踪
    enum class GestureState {
        kNone,
        kDown,
        kTapDown,
        kPossibleTap,
        kDoubleTapDown,
        kPossibleDoubleTap,
        kLongPressDown,
        kLongPress,
        kDragDown,
        kDragging,
        kPanDown,
        kPanning,
        kScaling,
        kForcePress
    };

    // 手势跟踪器
    struct GestureTracker {
        GestureState state = GestureState::kNone;
        double start_x = 0.0;
        double start_y = 0.0;
        double current_x = 0.0;
        double current_y = 0.0;
        double velocity_x = 0.0;
        double velocity_y = 0.0;
        int64_t start_time = 0;
        int64_t last_tap_time = 0;
        double scale = 1.0;
        double rotation = 0.0;
        double force = 0.0;
        bool is_primary = true;
        bool is_secondary = false;
        bool is_tertiary = false;
        double last_event_x = 0.0;
        double last_event_y = 0.0;
    };
    private:
    // 所有回调函数成员
    // Tap callbacks
    GestureTapDownCallback on_tap_down_;
    GestureTapUpCallback on_tap_up_;
    GestureTapCallback on_tap_;
    GestureTapCancelCallback on_tap_cancel_;

    // Secondary Tap callbacks
    GestureSecondaryTapDownCallback on_secondary_tap_down_;
    GestureSecondaryTapUpCallback on_secondary_tap_up_;
    GestureSecondaryTapCallback on_secondary_tap_;
    GestureSecondaryTapCancelCallback on_secondary_tap_cancel_;

    // Tertiary Tap callbacks
    GestureTertiaryTapDownCallback on_tertiary_tap_down_;
    GestureTertiaryTapUpCallback on_tertiary_tap_up_;
    GestureTertiaryTapCancelCallback on_tertiary_tap_cancel_;

    // Double Tap callbacks
    GestureDoubleTapCallback on_double_tap_;
    GestureDoubleTapDownCallback on_double_tap_down_;
    GestureDoubleTapCancelCallback on_double_tap_cancel_;

    // Long Press callbacks
    GestureLongPressCallback on_long_press_;
    GestureLongPressDownCallback on_long_press_down_;
    GestureLongPressCancelCallback on_long_press_cancel_;
    GestureLongPressStartCallback on_long_press_start_;
    GestureLongPressMoveUpdateCallback on_long_press_move_update_;
    GestureLongPressUpCallback on_long_press_up_;
    GestureLongPressEndCallback on_long_press_end_;

    // Secondary Long Press callbacks
    GestureSecondaryLongPressCallback on_secondary_long_press_;
    GestureSecondaryLongPressDownCallback on_secondary_long_press_down_;
    GestureSecondaryLongPressCancelCallback on_secondary_long_press_cancel_;
    GestureSecondaryLongPressStartCallback on_secondary_long_press_start_;
    GestureSecondaryLongPressMoveUpdateCallback on_secondary_long_press_move_update_;
    GestureSecondaryLongPressUpCallback on_secondary_long_press_up_;
    GestureSecondaryLongPressEndCallback on_secondary_long_press_end_;

    // Tertiary Long Press callbacks
    GestureTertiaryLongPressCallback on_tertiary_long_press_;
    GestureTertiaryLongPressDownCallback on_tertiary_long_press_down_;
    GestureTertiaryLongPressCancelCallback on_tertiary_long_press_cancel_;
    GestureTertiaryLongPressStartCallback on_tertiary_long_press_start_;
    GestureTertiaryLongPressMoveUpdateCallback on_tertiary_long_press_move_update_;
    GestureTertiaryLongPressUpCallback on_tertiary_long_press_up_;
    GestureTertiaryLongPressEndCallback on_tertiary_long_press_end_;

    // Drag callbacks
    GestureDragDownCallback on_vertical_drag_down_;
    GestureDragStartCallback on_vertical_drag_start_;
    GestureDragUpdateCallback on_vertical_drag_update_;
    GestureDragEndCallback on_vertical_drag_end_;
    GestureDragCancelCallback on_vertical_drag_cancel_;

    GestureDragDownCallback on_horizontal_drag_down_;
    GestureDragStartCallback on_horizontal_drag_start_;
    GestureDragUpdateCallback on_horizontal_drag_update_;
    GestureDragEndCallback on_horizontal_drag_end_;
    GestureDragCancelCallback on_horizontal_drag_cancel_;

    // Pan callbacks
    GestureDragDownCallback on_pan_down_;
    GestureDragStartCallback on_pan_start_;
    GestureDragUpdateCallback on_pan_update_;
    GestureDragEndCallback on_pan_end_;
    GestureDragCancelCallback on_pan_cancel_;

    // Scale callbacks
    GestureScaleStartCallback on_scale_start_;
    GestureScaleUpdateCallback on_scale_update_;
    GestureScaleEndCallback on_scale_end_;

    // Force Press callbacks
    GestureForcePressStartCallback on_force_press_start_;
    GestureForcePressPeakCallback on_force_press_peak_;
    GestureForcePressUpdateCallback on_force_press_update_;
    GestureForcePressEndCallback on_force_press_end_;
    private:
    // 手势状态管理
    std::unordered_map<int32_t, GestureTracker> gesture_trackers_;

    // 私有辅助方法
    void HandlePointerDown(const PointerData& event);
    void HandlePointerMove(const PointerData& event);
    void HandlePointerUp(const PointerData& event);
    void HandlePointerCancel(const PointerData& event);

    // 手势处理方法
    void ProcessTapGesture(const PointerData& event, GestureTracker& tracker);
    void ProcessDoubleTapGesture(const PointerData& event, GestureTracker& tracker);
    void ProcessLongPressGesture(const PointerData& event, GestureTracker& tracker);
    void ProcessDragGesture(const PointerData& event, GestureTracker& tracker);
    void ProcessPanGesture(const PointerData& event, GestureTracker& tracker);
    void ProcessScaleGesture(const PointerData& event);
    void ProcessForcePressGesture(const PointerData& event, GestureTracker& tracker);

    // 手势判定辅助方法
    bool CheckTapSlop(const GestureTracker& tracker) const;
    bool CheckDragSlop(const GestureTracker& tracker) const;
    bool IsWithinDoubleTapTolerance(int64_t current_time, const GestureTracker& tracker) const;
    bool IsForcePressEnabled() const;

    // 定时器相关
    void StartLongPressTimer(int32_t pointer_id);
    void CancelLongPressTimer(int32_t pointer_id);
    void HandleLongPressTimeout(int32_t pointer_id);

    // 速度追踪相关
    void UpdateVelocity(GestureTracker& tracker, const PointerData& event);
    void ResetVelocity(GestureTracker& tracker);

    void StartDragGesture(const PointerData& event, GestureTracker& tracker);

    // 常量定义
    static constexpr double kTouchSlop = 8.0;           // 触摸抖动阈值
    static constexpr double kPanSlop = 32.0;           // 平移抖动阈值
    static constexpr double kScaleSlop = 0.0;          // 缩放抖动阈值
    static constexpr double kMinForcePressure = 0.4;    // 最小压力值
    static constexpr double kPeakForcePressure = 0.85;  // 峰值压力值
    static constexpr int64_t kLongPressTimeout = 500;   // 长按超时时间(毫秒)
    static constexpr int64_t kDoubleTapTimeout = 300;   // 双击超时时间(毫秒)
    static constexpr double kMinVelocity = 50.0;        // 最小速度阈值
    static constexpr double kMaxVelocity = 8000.0;      // 最大速度阈值

    FML_DISALLOW_COPY_AND_ASSIGN(GestureDetector);
};

}  // namespace flutter
