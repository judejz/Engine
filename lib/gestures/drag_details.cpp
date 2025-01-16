// drag_details.cpp
#include "drag_details.h"

namespace flutter {

DragDownDetails::DragDownDetails(
    const Offset& global_position,
    const Offset& local_position)
    : global_position(global_position),
      local_position(local_position) {}

DragStartDetails::DragStartDetails(
    const Offset& global_position,
    const Offset& local_position,
    int64_t source_timestamp)
    : global_position(global_position),
      local_position(local_position),
      source_timestamp(source_timestamp) {}

DragUpdateDetails::DragUpdateDetails(
    const Offset& global_position,
    const Offset& local_position,
    const Offset& delta,
    double primary_delta,
    int64_t source_timestamp)
    : global_position(global_position),
      local_position(local_position),
      delta(delta),
      primary_delta(primary_delta),
      source_timestamp(source_timestamp) {}

DragEndDetails::DragEndDetails(
    const VelocityEstimate& velocity,
    double primary_velocity)
    : velocity(velocity),
      primary_velocity(primary_velocity) {}

} // namespace flutter