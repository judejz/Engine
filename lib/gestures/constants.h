#ifndef FLUTTER_LIB_GESTURES_CONSTANTS_H_
#define FLUTTER_LIB_GESTURES_CONSTANTS_H_

#include "flutter/lib/base/duration.h"

namespace keels {

/// The time that must elapse before a tap gesture sends onTapDown, if there's
/// any doubt that the gesture is a tap.
const Duration kPressTimeout = Duration(100);

/// Maximum length of time between a tap down and a tap up for the gesture to be
/// considered a tap. (Currently not honored by the TapGestureRecognizer.)
const Duration kHoverTapTimeout = Duration(150);

/// Maximum distance between the down and up pointers for a tap. (Currently not
/// honored by the [TapGestureRecognizer]; [PrimaryPointerGestureRecognizer],
/// which TapGestureRecognizer inherits from, uses [kTouchSlop].)
constexpr double kHoverTapSlop = 20.0;  // Logical pixels

/// The time before a long press gesture attempts to win.
const Duration kLongPressTimeout = Duration(500);

/// The maximum time from the start of the first tap to the start of the second
/// tap in a double-tap gesture.
// In Android, this is actually the time from the first's up event
// to the second's down event, according to the ViewConfiguration docs.
const Duration kDoubleTapTimeout = Duration(300);

/// The minimum time from the end of the first tap to the start of the second
/// tap in a double-tap gesture.
const Duration kDoubleTapMinTime = Duration(40);

/// Distance between the initial position of the first touch and the start
/// position of a potential second touch for the second touch to be considered
/// the second touch of a double-tap gesture.
constexpr double kDoubleTapSlop = 100.0;  // Logical pixels

/// The time for which zoom controls (e.g. in a map interface) are to be
/// displayed on the screen, from the moment they were last requested.
const Duration kZoomControlsTimeout = Duration(3000);

/// The distance a touch has to travel for the framework to be confident that
/// the gesture is a scroll gesture, or, inversely, the maximum distance that a
/// touch can travel before the framework becomes confident that it is not a
/// tap.
///
/// A total delta less than or equal to [kTouchSlop] is not considered to be a
/// drag, whereas if the delta is greater than [kTouchSlop] it is considered to
/// be a drag.
// This value was empirically derived. We started at 8.0 and increased it to
// 18.0 after getting complaints that it was too difficult to hit targets.
constexpr double kTouchSlop = 18.0;  // Logical pixels

/// The maximum distance that the first touch in a double-tap gesture can travel
/// before deciding that it is not part of a double-tap gesture.
/// DoubleTapGestureRecognizer also restricts the second touch to this distance.
constexpr double kDoubleTapTouchSlop = kTouchSlop;  // Logical pixels

/// The distance a touch has to travel for the framework to be confident that
/// the gesture is a paging gesture. (Currently not used, because paging uses a
/// regular drag gesture, which uses kTouchSlop.)
constexpr double kPagingTouchSlop = kTouchSlop * 2.0;  // Logical pixels

/// The distance a touch has to travel for the framework to be confident that
/// the gesture is a panning gesture.
constexpr double kPanSlop = kTouchSlop * 2.0;  // Logical pixels

/// The distance a touch has to travel for the framework to be confident that
/// the gesture is a scale gesture.
constexpr double kScaleSlop = kTouchSlop;  // Logical pixels

/// The margin around a dialog, popup menu, or other window-like widget inside
/// which we do not consider a tap to dismiss the widget. (Not currently used.)
constexpr double kWindowTouchSlop = 16.0;  // Logical pixels

/// The minimum velocity for a touch to consider that touch to trigger a fling
/// gesture.
constexpr double kMinFlingVelocity = 50.0;  // Logical pixels / second
// const Velocity kMinFlingVelocity = const Velocity(pixelsPerSecond: 50.0);

/// Drag gesture fling velocities are clipped to this value.
constexpr double kMaxFlingVelocity = 8000.0;  // Logical pixels / second

/// The maximum time from the start of the first tap to the start of the second
/// tap in a jump-tap gesture.
const Duration kJumpTapTimeout = Duration(500);

/// Like [kTouchSlop], but for more precise pointers like mice and trackpads.
constexpr double kPrecisePointerHitSlop = 1.0;  // Logical pixels;

/// Like [kPanSlop], but for more precise pointers like mice and trackpads.
constexpr double kPrecisePointerPanSlop =
    kPrecisePointerHitSlop * 2.0;  // Logical pixels

/// Like [kScaleSlop], but for more precise pointers like mice and trackpads.
constexpr double kPrecisePointerScaleSlop =
    kPrecisePointerHitSlop;  // Logical pixels

}  // namespace keels
#endif  // FLUTTER_LIB_GESTURES_CONSTANTS_H_
