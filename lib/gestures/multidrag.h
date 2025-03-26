#ifndef FLUTTER_LIB_GESTURES_MULTIDRAG_H_
#define FLUTTER_LIB_GESTURES_MULTIDRAG_H_

#include <memory>
#include <unordered_map>
#include <functional>
#include "arena.h"
#include "drag.h"
#include "events.h"
#include "flutter/lib/base/geometry.h"
#include "recognizer.h"
#include "velocity_tracker.h"
#include "gesture_binding.h"

namespace keels {

// Signature for when [MultiDragGestureRecognizer] recognizes the start of a drag gesture.
using GestureMultiDragStartCallback = std::function<std::shared_ptr<Drag>(const Offset& position)>;

// Per-pointer state for a [MultiDragGestureRecognizer].
//
// A [MultiDragGestureRecognizer] tracks each pointer separately. The state for
// each pointer is a subclass of [MultiDragPointerState].
class MultiDragPointerState {
public:
  // Creates per-pointer state for a [MultiDragGestureRecognizer].
  MultiDragPointerState(const Offset& initialPosition,
                        const PointerDeviceKind& kind,
                        const std::optional<DeviceGestureSettings>& gestureSettings);
  virtual ~MultiDragPointerState() = default;
  // The global coordinates of the pointer when the pointer contacted the screen.
  Offset initialPosition;
  
  // The kind of pointer performing the multi-drag gesture.
  //
  // Used by subclasses to determine the appropriate hit slop, for example.
  PointerDeviceKind kind;

  // Device specific gesture configuration that should be preferred over
  // framework constants.
  //
  // These settings are commonly retrieved from a [MediaQuery].
  std::optional<DeviceGestureSettings> gestureSettings;

  // The offset of the pointer from the last position that was reported to the client.
  //
  // After the pointer contacts the screen, the pointer might move some
  // distance before this movement will be recognized as a drag. This field
  // accumulates that movement so that we can report it to the client after
  // the drag starts.
  std::shared_ptr<Offset> pendingDelta();

  // Resolve this pointer's entry in the [GestureArenaManager] with the given disposition.
  virtual void resolve(GestureDisposition disposition);

  void _move(std::shared_ptr<PointerMoveEvent> event);

  // Override this to call resolve() if the drag should be accepted or rejected.
  // This is called when a pointer movement is received, but only if the gesture
  // has not yet been resolved.
  virtual void checkForResolutionAfterMove() = 0;

  // Called when the gesture was accepted.
  //
  // Either immediately or at some future point before the gesture is disposed,
  // call starter(), passing it initialPosition, to start the drag.
  virtual void accepted(GestureMultiDragStartCallback starter) = 0;

  // Called when the gesture was rejected.
  //
  // The [dispose] method will be called immediately following this.
  virtual void rejected();

  void _startDrag(const std::shared_ptr<Drag>& client);

  void _up();

  void _cancel();

  // Releases any resources used by the object.
  virtual void dispose();
  
  void _setArenaEntry(const std::shared_ptr<GestureArenaEntry>& entry);

private:
  std::unique_ptr<VelocityTracker> _velocityTracker;
  std::shared_ptr<Drag> _client;
  std::shared_ptr<Offset> _pendingDelta;
  std::shared_ptr<Duration> _lastPendingEventTimestamp;
  std::shared_ptr<GestureArenaEntry> _arenaEntry;
};

// Recognizes movement on a per-pointer basis.
//
// In contrast to [DragGestureRecognizer], [MultiDragGestureRecognizer] watches
// each pointer separately, which means multiple drags can be recognized
// concurrently if multiple pointers are in contact with the screen.
//
// [MultiDragGestureRecognizer] is not intended to be used directly. Instead,
// consider using one of its subclasses to recognize specific types for drag
// gestures.
//
// See also:
//
//  * [ImmediateMultiDragGestureRecognizer], the most straight-forward variant
//    of multi-pointer drag gesture recognizer.
//  * [HorizontalMultiDragGestureRecognizer], which only recognizes drags that
//    start horizontally.
//  * [VerticalMultiDragGestureRecognizer], which only recognizes drags that
//    start vertically.
//  * [DelayedMultiDragGestureRecognizer], which only recognizes drags that
//    start after a long-press gesture.
class MultiDragGestureRecognizer : public GestureRecognizer {
public:
  // Initialize the object.
  //
  // {@macro flutter.gestures.GestureRecognizer.supportedDevices}
  MultiDragGestureRecognizer(std::optional<std::string> debugOwner,
                              std::optional<std::set<PointerDeviceKind>> supportedDevices,
                              std::optional<AllowedButtonsFilter> allowedButtonsFilter);
  virtual ~MultiDragGestureRecognizer() = default;

  // Called when this class recognizes the start of a drag gesture.
  //
  // The remaining notifications for this drag gesture are delivered to the
  // [Drag] object returned by this callback.
  GestureMultiDragStartCallback onStart;

  virtual void
  addAllowedPointer(std::shared_ptr<PointerDownEvent> &event) override;

  // Subclasses should override this method to create per-pointer state
  // objects to track the pointer associated with the given event.
  virtual std::shared_ptr<MultiDragPointerState>
  createNewPointerState(std::shared_ptr<PointerDownEvent>& event) = 0;

  virtual void acceptGesture(int pointer) override;

  virtual void rejectGesture(int pointer) override;

  virtual void dispose() override;

  std::string getType() override {
    return "MultiDragGestureRecognizer";
  }

private:
  static bool _defaultButtonAcceptBehavior(int64_t buttons);
  std::shared_ptr<std::unordered_map<int64_t, std::shared_ptr<MultiDragPointerState>>> _pointers;
  void _handleEvent(const std::shared_ptr<PointerEvent>& event);
  std::shared_ptr<Drag> _startDrag(const Offset& initialPosition, int64_t pointer);
  void _removeState(int64_t pointer);
  PointerRoute _route;
};

class _ImmediatePointerState : public MultiDragPointerState {
 public:
  _ImmediatePointerState(const Offset& initialPosition,
                         const PointerDeviceKind& kind,
                         const std::optional<DeviceGestureSettings>& gestureSettings);
  ~_ImmediatePointerState() override;

  void checkForResolutionAfterMove() override;
  void accepted(GestureMultiDragStartCallback starter) override;
};

// Recognizes movement both horizontally and vertically on a per-pointer basis.
//
// In contrast to [PanGestureRecognizer], [ImmediateMultiDragGestureRecognizer]
// watches each pointer separately, which means multiple drags can be
// recognized concurrently if multiple pointers are in contact with the screen.
//
// See also:
//
//  * [PanGestureRecognizer], which recognizes only one drag gesture at a time,
//    regardless of how many fingers are involved.
//  * [HorizontalMultiDragGestureRecognizer], which only recognizes drags that
//    start horizontally.
//  * [VerticalMultiDragGestureRecognizer], which only recognizes drags that
//    start vertically.
//  * [DelayedMultiDragGestureRecognizer], which only recognizes drags that
//    start after a long-press gesture.
class ImmediateMultiDragGestureRecognizer : public MultiDragGestureRecognizer {
 public:
  // Create a gesture recognizer for tracking multiple pointers at once.
  //
  // {@macro flutter.gestures.GestureRecognizer.supportedDevices}
  ImmediateMultiDragGestureRecognizer(std::optional<std::string> debugOwner = std::nullopt,
                                      std::optional<std::set<PointerDeviceKind>> supportedDevices = std::nullopt,
                                      std::optional<AllowedButtonsFilter> allowedButtonsFilter = std::nullopt);
  ~ImmediateMultiDragGestureRecognizer() override;

  std::shared_ptr<MultiDragPointerState>
  createNewPointerState(std::shared_ptr<PointerDownEvent>& event) override;
  std::string debugDescription() const override;
};

class _HorizontalPointerState : public MultiDragPointerState {
 public:
  _HorizontalPointerState(const Offset& initialPosition,
                          const PointerDeviceKind& kind,
                          const std::optional<DeviceGestureSettings>& gestureSettings);
  ~_HorizontalPointerState() override;

  void checkForResolutionAfterMove() override;
  void accepted(GestureMultiDragStartCallback starter) override;
};

// Recognizes movement in the horizontal direction on a per-pointer basis.
//
// In contrast to [HorizontalDragGestureRecognizer],
// [HorizontalMultiDragGestureRecognizer] watches each pointer separately,
// which means multiple drags can be recognized concurrently if multiple
// pointers are in contact with the screen.
//
// See also:
//
//  * [HorizontalDragGestureRecognizer], a gesture recognizer that just
//    looks at horizontal movement.
//  * [ImmediateMultiDragGestureRecognizer], a similar recognizer, but without
//    the limitation that the drag must start horizontally.
//  * [VerticalMultiDragGestureRecognizer], which only recognizes drags that
//    start vertically.
class HorizontalMultiDragGestureRecognizer : public MultiDragGestureRecognizer {
 public:
  // Create a gesture recognizer for tracking multiple pointers at once
  // but only if they first move horizontally.
  //
  // {@macro flutter.gestures.GestureRecognizer.supportedDevices}
  HorizontalMultiDragGestureRecognizer(std::optional<std::string> debugOwner,
                                      std::optional<std::set<PointerDeviceKind>> supportedDevices,
                                      std::optional<AllowedButtonsFilter> allowedButtonsFilter);
  ~HorizontalMultiDragGestureRecognizer() override;

  std::shared_ptr<MultiDragPointerState>
  createNewPointerState(std::shared_ptr<PointerDownEvent>& event) override;
  std::string debugDescription() const override;
};

class _VerticalPointerState : public MultiDragPointerState {
 public:
  _VerticalPointerState(const Offset& initialPosition,
                        const PointerDeviceKind& kind,
                        const std::optional<DeviceGestureSettings>& gestureSettings);
  ~_VerticalPointerState() override;

  void checkForResolutionAfterMove() override;
  void accepted(GestureMultiDragStartCallback starter) override;
};

// Recognizes movement in the vertical direction on a per-pointer basis.
//
// In contrast to [VerticalDragGestureRecognizer],
// [VerticalMultiDragGestureRecognizer] watches each pointer separately,
// which means multiple drags can be recognized concurrently if multiple
// pointers are in contact with the screen.
//
// See also:
//
//  * [VerticalDragGestureRecognizer], a gesture recognizer that just
//    looks at vertical movement.
//  * [ImmediateMultiDragGestureRecognizer], a similar recognizer, but without
//    the limitation that the drag must start vertically.
//  * [HorizontalMultiDragGestureRecognizer], which only recognizes drags that
//    start horizontally.
class VerticalMultiDragGestureRecognizer : public MultiDragGestureRecognizer {
 public:
  // Create a gesture recognizer for tracking multiple pointers at once
  // but only if they first move vertically.
  //
  // {@macro flutter.gestures.GestureRecognizer.supportedDevices}
  VerticalMultiDragGestureRecognizer(
    std::optional<std::string> debugOwner,
    std::optional<std::set<PointerDeviceKind>> supportedDevices,
    std::optional<AllowedButtonsFilter> allowedButtonsFilter);
  ~VerticalMultiDragGestureRecognizer() override;

  std::shared_ptr<MultiDragPointerState>
  createNewPointerState(std::shared_ptr<PointerDownEvent>& event) override;
  std::string debugDescription() const override;
};

class _DelayedPointerState : public MultiDragPointerState {
 public:
  _DelayedPointerState(const Offset& initialPosition,
                       const Duration& delay,
                       const PointerDeviceKind& kind,
                       const std::optional<DeviceGestureSettings>& gestureSettings);
  ~_DelayedPointerState() = default;

  void _delayPassed();
  void _ensureTimerStopped();
  void accepted(GestureMultiDragStartCallback starter) override;
  void checkForResolutionAfterMove() override;
  void dispose() override;

 private:
     std::shared_ptr<FakeTimer> _timer;
     GestureMultiDragStartCallback _starter;
};

// Recognizes movement both horizontally and vertically on a per-pointer basis
// after a delay.
//
// In contrast to [ImmediateMultiDragGestureRecognizer],
// [DelayedMultiDragGestureRecognizer] waits for a [delay] before recognizing
// the drag. If the pointer moves more than [kTouchSlop] before the delay
// expires, the gesture is not recognized.
//
// In contrast to [PanGestureRecognizer], [DelayedMultiDragGestureRecognizer]
// watches each pointer separately, which means multiple drags can be
// recognized concurrently if multiple pointers are in contact with the screen.
//
// See also:
//
//  * [ImmediateMultiDragGestureRecognizer], a similar recognizer but without
//    the delay.
//  * [PanGestureRecognizer], which recognizes only one drag gesture at a time,
//    regardless of how many fingers are involved.
class DelayedMultiDragGestureRecognizer : public MultiDragGestureRecognizer {
 public:
  // Creates a drag recognizer that works on a per-pointer basis after a delay.
  //
  // In order for a drag to be recognized by this recognizer, the pointer must
  // remain in the same place for [delay] (up to [kTouchSlop]). The [delay]
  // defaults to [kLongPressTimeout] to match [LongPressGestureRecognizer] but
  // can be changed for specific behaviors.
  //
  // {@macro flutter.gestures.GestureRecognizer.supportedDevices}
  DelayedMultiDragGestureRecognizer(
    const Duration& delay = Duration::Zero(),
    std::optional<std::string> debugOwner = std::nullopt,
    std::optional<std::set<PointerDeviceKind>> supportedDevices = std::nullopt,
    std::optional<AllowedButtonsFilter> allowedButtonsFilter = std::nullopt);
  ~DelayedMultiDragGestureRecognizer() override;

  // The amount of time the pointer must remain in the same place for the drag
  // to be recognized.
  Duration delay;

  std::shared_ptr<MultiDragPointerState>
  createNewPointerState(std::shared_ptr<PointerDownEvent>& event) override;
  std::string debugDescription() const override;
};
}  // namespace keels
#endif  // FLUTTER_LIB_GESTURES_MULTIDRAG_H_