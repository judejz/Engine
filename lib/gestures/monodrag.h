#ifndef FLUTTER_LIB_GESTURES_MONODRAG_H_
#define FLUTTER_LIB_GESTURES_MONODRAG_H_

#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <vector>
#include "constants.h"
#include "drag_details.h"
#include "events.h"
#include "flutter/lib/ui/pointer.h"
#include "recognizer.h"
#include "velocity_tracker.h"

namespace keels {
namespace {
enum class DragState {
  READY,
  POSSIBLE,
  ACCEPTED,
};

enum class DragDirection {
  HORIZONTAL,
  VERTICAL,
};
}  // namespace
/// {@template flutter.gestures.monodrag.GestureDragEndCallback}
/// Signature for when a pointer that was previously in contact with the screen
/// and moving is no longer in contact with the screen.
///
/// The velocity at which the pointer was moving when it stopped contacting
/// the screen is available in the `details`.
/// {@endtemplate}
///
/// Used by [DragGestureRecognizer.onEnd].
using GestureDragEndCallback =
    std::function<void(const DragEndDetails& details)>;
/// Signature for when the pointer that previously triggered a
/// [GestureDragDownCallback] did not complete.
///
/// Used by [DragGestureRecognizer.onCancel].
using GestureDragCancelCallback = std::function<void()>;
/// Signature for a function that builds a [VelocityTracker].
///
/// Used by [DragGestureRecognizer.velocityTrackerBuilder].
using GestureVelocityTrackerBuilder =
    std::function<VelocityTracker(const PointerEvent* event)>;

class DragGestureRecognizer : public OneSequenceGestureRecognizer {
 public:
  explicit DragGestureRecognizer(
      DragStartBehavior dragStartBehavior = DragStartBehavior::start,
      MultitouchDragStrategy multitouchDragStrategy =
          MultitouchDragStrategy::latestPointer,
      GestureVelocityTrackerBuilder velocityTrackerBuilder = defaultBuilder,
      bool onlyAcceptDragOnThreshold = false,
      std::optional<std::string> debugOwner = std::nullopt,
      std::optional<std::set<PointerDeviceKind>> supportedDevices =
          std::nullopt,
      std::optional<AllowedButtonsFilter> allowedButtonsFilter = std::nullopt);

  virtual ~DragGestureRecognizer() = default;

  void addAllowedPointer(const PointerDownEvent& event) override;
  void addAllowedPointerPanZoom(const PointerPanZoomStartEvent& event) override;
  bool isPointerAllowed(const PointerDownEvent& event) override;
  virtual bool isFlingGesture(const VelocityEstimate& estimate,
                              const PointerDeviceKind& kind) = 0;

  static VelocityTracker defaultBuilder(const PointerEvent* event);
  static bool defaultButtonAcceptBehavior(int buttons);

  DragStartBehavior dragStartBehavior;
  MultitouchDragStrategy multitouchDragStrategy;
  GestureDragDownCallback onDown;
  GestureDragStartCallback onStart;
  GestureDragUpdateCallback onUpdate;
  GestureDragEndCallback onEnd;
  GestureDragCancelCallback onCancel;
  std::optional<double> minFlingDistance;
  std::optional<double> minFlingVelocity;
  std::optional<double> maxFlingVelocity;
  bool onlyAcceptDragOnThreshold;
  GestureVelocityTrackerBuilder velocityTrackerBuilder;

 protected:
  virtual void handleEvent(std::shared_ptr<PointerEvent> event) override;
  virtual void acceptGesture(int pointer) override;
  virtual void rejectGesture(int pointer) override;
  virtual void didStopTrackingLastPointer(int pointer) override;
  virtual void dispose() override;

  virtual std::optional<double> getPrimaryValueFromOffset(
      const Offset& value) = 0;
  virtual std::shared_ptr<DragEndDetails> considerFling(
      std::shared_ptr<VelocityEstimate>& estimate,
      const PointerDeviceKind& kind) = 0;
  virtual bool hasSufficientGlobalDistanceToAccept(
      const PointerDeviceKind& pointerDeviceKind,
      std::optional<double> deviceTouchSlop) = 0;
  virtual Offset getDeltaForDetails(const Offset& value) = 0;
  void addPointer_(const PointerEvent* event);
  void checkDown();
  void checkDrag(int pointer);
  void checkStart(std::optional<Duration> timestamp, int pointer);
  void checkUpdate(std::optional<Duration> sourceTimeStamp,
                   const Offset& delta,
                   std::optional<double> primaryDelta,
                   const Offset& globalPosition,
                   std::optional<Offset> localPosition);
  void checkEnd(int pointer);
  void checkCancel();
  std::optional<int64_t> getMaxSumDeltaPointer(bool positive,
                                               const DragDirection& axis);
  virtual std::optional<DragDirection> getPrimaryDragAxis();

  double getSumDelta(int pointer, bool positive, const DragDirection& axis);
  void giveUpPointer(int pointer);
  double resolveDelta(int64_t pointer,
                      const DragDirection& axis,
                      const Offset& localDelta);
  void recordMoveDeltaForMultitouch(int pointer, const Offset& local_delta);
  double resolveDeltaForPanGesture(const DragDirection& axis,
                                   const Offset& localDelta);
  Offset resolveLocalDeltaForMultitouch(int pointer, const Offset& localDelta);
  bool shouldTrackMoveEvent(int pointer);

  // Internal state management
  bool hasDragThresholdBeenMet_{false};
  double globalDistanceMoved_{0.0};
  DragState state_ = DragState::READY;
  Offset lastUpdatedDeltaForPan_ = Offset::zero;
  OffsetPair initialPosition_ = OffsetPair::zero;
  OffsetPair pendingDragOffset_ = OffsetPair::zero;
  OffsetPair finalPosition_ = OffsetPair::zero;
  std::optional<Duration> frameTimeStamp_{};
  std::optional<Duration> lastPendingEventTimestamp_{};
  std::optional<int64_t> activePointer_{};
  std::optional<int64_t> initialButtons_{};
  std::optional<Matrix4> lastTransform_{};
  std::map<int64_t, std::shared_ptr<VelocityTracker>> velocityTrackers_{};
  std::map<int64_t, Offset> moveDeltaBeforeFrame_{};
  std::vector<int64_t> acceptedActivePointers_{};
};

class VerticalDragGestureRecognizer : public DragGestureRecognizer {
 public:
  VerticalDragGestureRecognizer() : DragGestureRecognizer() {}

  ~VerticalDragGestureRecognizer() = default;
  std::string debugDescription() const override;
  bool isFlingGesture(const VelocityEstimate& estimate,
                      const PointerDeviceKind& kind) override;

 private:
  Offset getDeltaForDetails(const Offset& value) override;

  std::optional<double> getPrimaryValueFromOffset(const Offset& value) override;

  std::shared_ptr<DragEndDetails> considerFling(
      std::shared_ptr<VelocityEstimate>& estimate,
      const PointerDeviceKind& kind) override;

  bool hasSufficientGlobalDistanceToAccept(
      const PointerDeviceKind& pointerDeviceKind,
      std::optional<double> deviceTouchSlop) override;

  std::optional<DragDirection> getPrimaryDragAxis() override;
};

class HorizontalDragGestureRecognizer : public DragGestureRecognizer {
 public:
  HorizontalDragGestureRecognizer() : DragGestureRecognizer() {}
  ~HorizontalDragGestureRecognizer() = default;
  std::string debugDescription() const override;
  bool isFlingGesture(const VelocityEstimate& estimate,
                      const PointerDeviceKind& kind) override;

 private:
  Offset getDeltaForDetails(const Offset& value) override;
  std::optional<double> getPrimaryValueFromOffset(const Offset& value) override;
  std::shared_ptr<DragEndDetails> considerFling(
      std::shared_ptr<VelocityEstimate>& estimate,
      const PointerDeviceKind& kind) override;
  bool hasSufficientGlobalDistanceToAccept(
      const PointerDeviceKind& pointerDeviceKind,
      std::optional<double> deviceTouchSlop) override;
  std::optional<DragDirection> getPrimaryDragAxis() override;
};

class PanGestureRecognizer : public DragGestureRecognizer {
 public:
  PanGestureRecognizer() : DragGestureRecognizer() {}
  ~PanGestureRecognizer() = default;
  std::string debugDescription() const override;
  bool isFlingGesture(const VelocityEstimate& estimate,
                      const PointerDeviceKind& kind) override;

 private:
  Offset getDeltaForDetails(const Offset& value) override;
  std::optional<double> getPrimaryValueFromOffset(const Offset& value) override;
  std::shared_ptr<DragEndDetails> considerFling(
      std::shared_ptr<VelocityEstimate>& estimate,
      const PointerDeviceKind& kind) override;
  bool hasSufficientGlobalDistanceToAccept(
      const PointerDeviceKind& pointerDeviceKind,
      std::optional<double> deviceTouchSlop) override;
};
}  // namespace keels
#endif  // FLUTTER_LIB_GESTURES_MONODRAG_H_