#ifndef FLUTTER_LIB_GESTURES_DRAG_H_
#define FLUTTER_LIB_GESTURES_DRAG_H_

#include "drag_details.h"

namespace keels {
class Drag {
 public:
  virtual ~Drag() = default;

  /// The pointer has moved.
  virtual void update(const DragUpdateDetails& details) = 0;

  /// The pointer is no longer in contact with the screen.
  ///
  /// The velocity at which the pointer was moving when it stopped contacting
  /// the screen is available in the `details`.
  virtual void end(const DragEndDetails& details) = 0;

  /// The input from the pointer is no longer directed towards this receiver.
  ///
  /// For example, the user might have been interrupted by a system-modal dialog
  /// in the middle of the drag.
  virtual void cancel() = 0;
};
}  // namespace keels
#endif  // FLUTTER_LIB_GESTURES_DRAG_H_