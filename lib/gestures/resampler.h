#ifndef FLUTTER_LIB_GESTURES_RESAMPLER_H_
#define FLUTTER_LIB_GESTURES_RESAMPLER_H_

#include <functional>
#include <memory>
#include <optional>
#include <queue>
#include "events.h"
#include "flutter/lib/base/geometry.h"

namespace keels {
/// A callback used by [PointerEventResampler.sample] and
/// [PointerEventResampler.stop] to process a resampled `event`.
using HandleEventCallback = std::function<void(std::shared_ptr<PointerEvent> event)>;

/// Class for pointer event resampling.
///
/// An instance of this class can be used to resample one sequence
/// of pointer events. Multiple instances are expected to be used for
/// multi-touch support. The sampling frequency and the sampling
/// offset is determined by the caller.
///
/// This can be used to get smooth touch event processing at the cost
/// of adding some latency. Devices with low frequency sensors or when
/// the frequency is not a multiple of the display frequency
/// (e.g., 120Hz input and 90Hz display) benefit from this.
///
/// The following pointer event types are supported:
/// [PointerAddedEvent], [PointerHoverEvent], [PointerDownEvent],
/// [PointerMoveEvent], [PointerCancelEvent], [PointerUpEvent],
/// [PointerRemovedEvent].
///
/// Resampling is currently limited to event position and delta. All
/// pointer event types except [PointerAddedEvent] will be resampled.
/// [PointerHoverEvent] and [PointerMoveEvent] will only be generated
/// when the position has changed.
class PointerEventResampler {
 public:
  /// Enqueue pointer `event` for resampling.
  void addEvent(std::shared_ptr<PointerEvent> event);
  /// Dispatch resampled pointer events for the specified `sampleTime`
  /// by calling [callback].
  ///
  /// This may dispatch multiple events if position is not the only
  /// state that has changed since last sample.
  ///
  /// Calling [callback] must not add or sample events.
  ///
  /// Positive value for `nextSampleTime` allow early processing of
  /// up and removed events. This improves resampling of these events,
  /// which is important for fling animations.
  void sample(const Duration& sampleTime,
              const Duration& nextSampleTime,
              HandleEventCallback callback);
  /// Stop resampling.
  ///
  /// This will dispatch pending events by calling [callback] and reset
  /// internal state.
  void stop(HandleEventCallback callback);
  bool IsDown() const;
  bool IsTracked() const;
  bool hasPendingEvents() const;

 private:
  std::shared_ptr<PointerEvent> toMoveEvent(std::shared_ptr<PointerEvent> event,
                                            const Offset& position,
                                            const Offset& delta,
                                            int64_t pointerIdentifier,
                                            const Duration& timeStamp,
                                            int64_t buttons);

  std::shared_ptr<PointerEvent> toHoverEvent(
      std::shared_ptr<PointerEvent> event,
      const Offset& position,
      const Offset& delta,
      const Duration& timeStamp,
      int64_t buttons);

  std::shared_ptr<PointerEvent> toMoveOrHoverEvent(
      std::shared_ptr<PointerEvent> event,
      const Offset& position,
      const Offset& delta,
      int64_t pointerIdentifier,
      const Duration& timeStamp,
      bool isdown,
      int64_t buttons);

  Offset positionAt(const Duration& sampleTime);
  void processPointerEvents(const Duration& sampleTime);
  void samplePointerPosition(const Duration& sampleTime,
                             HandleEventCallback callback);
  void dequeueAndSampleNonHoverOrMovePointerEventsUntil(
      const Duration& sampleTime,
      const Duration& nextSampleTime,
      HandleEventCallback callback);

  std::deque<std::shared_ptr<PointerEvent>> queuedEvents_{};
  std::shared_ptr<PointerEvent> last_{};
  std::shared_ptr<PointerEvent> next_{};
  Offset position_ = Offset::zero;
  bool isTracked_ = false;
  bool isDown_ = false;
  int64_t pointerIdentifier_ = 0;
  int64_t hasButtons_ = 0;
};
}  // namespace keels
#endif  // FLUTTER_LIB_GESTURES_RESAMPLER_H_