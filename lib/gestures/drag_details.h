#ifndef FLUTTER_LIB_GESTURES_DRAG_DETAILS_H_
#define FLUTTER_LIB_GESTURES_DRAG_DETAILS_H_

#include <cstdint>
#include <optional>
#include <string>
#include "flutter/lib/base/duration.h"
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/ui/pointer.h"
#include "velocity_tracker.h"

namespace keels {
/// Details object for callbacks that use [GestureDragDownCallback].
///
/// See also:
///
///  * [DragGestureRecognizer.onDown], which uses [GestureDragDownCallback].
///  * [DragStartDetails], the details for [GestureDragStartCallback].
///  * [DragUpdateDetails], the details for [GestureDragUpdateCallback].
///  * [DragEndDetails], the details for [GestureDragEndCallback].
class DragDownDetails {
 public:
  explicit DragDownDetails(const Offset& globalPosition = Offset::zero,
                           std::optional<Offset> localPosition = std::nullopt);

  std::string toString() const;

  /// The global position at which the pointer contacted the screen.
  ///
  /// Defaults to the origin if not specified in the constructor.
  ///
  /// See also:
  ///
  ///  * [localPosition], which is the [globalPosition] transformed to the
  ///    coordinate space of the event receiver.
  const Offset& getGlobalPosition() const;
  /// The local position in the coordinate system of the event receiver at
  /// which the pointer contacted the screen.
  ///
  /// Defaults to [globalPosition] if not specified in the constructor.
  const Offset& getLocalPosition() const;

 private:
  const Offset globalPosition_;
  const Offset localPosition_;
};

/// Details object for callbacks that use [GestureDragStartCallback].
///
/// See also:
///
///  * [DragGestureRecognizer.onStart], which uses [GestureDragStartCallback].
///  * [DragDownDetails], the details for [GestureDragDownCallback].
///  * [DragUpdateDetails], the details for [GestureDragUpdateCallback].
///  * [DragEndDetails], the details for [GestureDragEndCallback].
class DragStartDetails {
 public:
  /// Creates details for a [GestureDragStartCallback].
  explicit DragStartDetails(
      std::optional<Duration> sourceTimeStamp = std::nullopt,
      const Offset& globalPosition = Offset::zero,
      std::optional<Offset> localPosition = std::nullopt,
      std::optional<PointerDeviceKind> kind = std::nullopt);

  std::string toString() const;
  /// Recorded timestamp of the source pointer event that triggered the drag
  /// event.
  ///
  /// Could be null if triggered from proxied events such as accessibility.
  const std::optional<Duration>& getSourceTimeStamp() const;
  /// The global position at which the pointer contacted the screen.
  ///
  /// Defaults to the origin if not specified in the constructor.
  ///
  /// See also:
  ///
  ///  * [localPosition], which is the [globalPosition] transformed to the
  ///    coordinate space of the event receiver.
  const Offset& getGlobalPosition() const;
  /// The local position in the coordinate system of the event receiver at
  /// which the pointer contacted the screen.
  ///
  /// Defaults to [globalPosition] if not specified in the constructor.
  const Offset& getLocalPosition() const;
  /// The kind of the device that initiated the event.
  std::optional<PointerDeviceKind> getKind() const;

 private:
  const std::optional<Duration> sourceTimeStamp_;
  const Offset globalPosition_;
  const Offset localPosition_;
  const std::optional<PointerDeviceKind> kind_;
};

/// Details object for callbacks that use [GestureDragUpdateCallback].
///
/// See also:
///
///  * [DragGestureRecognizer.onUpdate], which uses [GestureDragUpdateCallback].
///  * [DragDownDetails], the details for [GestureDragDownCallback].
///  * [DragStartDetails], the details for [GestureDragStartCallback].
///  * [DragEndDetails], the details for [GestureDragEndCallback].
class DragUpdateDetails {
 public:
  /// Creates details for a [GestureDragUpdateCallback].
  ///
  /// If [primaryDelta] is non-null, then its value must match one of the
  /// coordinates of [delta] and the other coordinate must be zero.
  explicit DragUpdateDetails(
      std::optional<Duration> sourceTimeStamp = std::nullopt,
      const Offset& delta = Offset::zero,
      std::optional<double> primaryDelta = std::nullopt,
      const Offset& globalPosition = Offset::zero,
      std::optional<Offset> localPosition = std::nullopt);
  std::string toString() const;
  /// Recorded timestamp of the source pointer event that triggered the drag
  /// event.
  ///
  /// Could be null if triggered from proxied events such as accessibility.
  const std::optional<Duration>& getSourceTimeStamp() const;
  /// The amount the pointer has moved in the coordinate space of the event
  /// receiver since the previous update.
  ///
  /// If the [GestureDragUpdateCallback] is for a one-dimensional drag (e.g.,
  /// a horizontal or vertical drag), then this offset contains only the delta
  /// in that direction (i.e., the coordinate in the other direction is zero).
  ///
  /// Defaults to zero if not specified in the constructor.
  const Offset& getDelta() const;
  /// The amount the pointer has moved along the primary axis in the coordinate
  /// space of the event receiver since the previous
  /// update.
  ///
  /// If the [GestureDragUpdateCallback] is for a one-dimensional drag (e.g.,
  /// a horizontal or vertical drag), then this value contains the component of
  /// [delta] along the primary axis (e.g., horizontal or vertical,
  /// respectively). Otherwise, if the [GestureDragUpdateCallback] is for a
  /// two-dimensional drag (e.g., a pan), then this value is null.
  ///
  /// Defaults to null if not specified in the constructor.
  const std::optional<double>& getPrimaryDelta() const;
  /// The pointer's global position when it triggered this update.
  ///
  /// See also:
  ///
  ///  * [localPosition], which is the [globalPosition] transformed to the
  ///    coordinate space of the event receiver.
  const Offset& getGlobalPosition() const;
  /// The local position in the coordinate system of the event receiver at
  /// which the pointer contacted the screen.
  ///
  /// Defaults to [globalPosition] if not specified in the constructor.
  const Offset& getLocalPosition() const;

 private:
  const std::optional<Duration> sourceTimeStamp_;
  const Offset delta_;
  const std::optional<double> primaryDelta_;
  const Offset globalPosition_;
  const Offset localPosition_;
};

/// Details object for callbacks that use [GestureDragEndCallback].
///
/// See also:
///
///  * [DragGestureRecognizer.onEnd], which uses [GestureDragEndCallback].
///  * [DragDownDetails], the details for [GestureDragDownCallback].
///  * [DragStartDetails], the details for [GestureDragStartCallback].
///  * [DragUpdateDetails], the details for [GestureDragUpdateCallback].
class DragEndDetails {
 public:
  /// Creates details for a [GestureDragEndCallback].
  ///
  /// If [primaryVelocity] is non-null, its value must match one of the
  /// coordinates of `velocity.pixelsPerSecond` and the other coordinate
  /// must be zero.
  explicit DragEndDetails(const Velocity& velocity = Velocity::zero,
                          std::optional<double> primaryVelocity = std::nullopt,
                          const Offset& globalPosition = Offset::zero,
                          std::optional<Offset> localPosition = std::nullopt);

  std::string toString() const;
  /// The velocity the pointer was moving when it stopped contacting the screen.
  ///
  /// Defaults to zero if not specified in the constructor.
  const Velocity& getVelocity() const;
  /// The velocity the pointer was moving along the primary axis when it stopped
  /// contacting the screen, in logical pixels per second.
  ///
  /// If the [GestureDragEndCallback] is for a one-dimensional drag (e.g., a
  /// horizontal or vertical drag), then this value contains the component of
  /// [velocity] along the primary axis (e.g., horizontal or vertical,
  /// respectively). Otherwise, if the [GestureDragEndCallback] is for a
  /// two-dimensional drag (e.g., a pan), then this value is null.
  ///
  /// Defaults to null if not specified in the constructor.
  const std::optional<double>& getPrimaryVelocity() const;
  /// The global position the pointer is located at when the drag
  /// gesture has been completed.
  ///
  /// Defaults to the origin if not specified in the constructor.
  ///
  /// See also:
  ///
  ///  * [localPosition], which is the [globalPosition] transformed to the
  ///    coordinate space of the event receiver.
  const Offset& getGlobalPosition() const;
  /// The local position in the coordinate system of the event receiver when
  /// the drag gesture has been completed.
  ///
  /// Defaults to [globalPosition] if not specified in the constructor.
  const Offset& getLocalPosition() const;

 private:
  const Velocity velocity_;
  const std::optional<double> primaryVelocity_;
  const Offset globalPosition_;
  const Offset localPosition_;
};
/// Signature for when a pointer has contacted the screen and might begin to
/// move.
///
/// The `details` object provides the position of the touch.
///
/// See [DragGestureRecognizer.onDown].
using GestureDragDownCallback = std::function<void(const DragDownDetails&)>;
/// {@template flutter.gestures.dragdetails.GestureDragStartCallback}
/// Signature for when a pointer has contacted the screen and has begun to move.
///
/// The `details` object provides the position of the touch when it first
/// touched the surface.
/// {@endtemplate}
///
/// See [DragGestureRecognizer.onStart].
using GestureDragStartCallback = std::function<void(const DragStartDetails&)>;
/// {@template flutter.gestures.dragdetails.GestureDragUpdateCallback}
/// Signature for when a pointer that is in contact with the screen and moving
/// has moved again.
///
/// The `details` object provides the position of the touch and the distance it
/// has traveled since the last update.
/// {@endtemplate}
///
/// See [DragGestureRecognizer.onUpdate].
using GestureDragUpdateCallback = std::function<void(const DragUpdateDetails&)>;
}  // namespace keels
#endif  // FLUTTER_LIB_GESTURES_DRAG_DETAILS_H_