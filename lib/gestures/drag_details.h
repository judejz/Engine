// drag_details.h
namespace flutter {

struct DragDownDetails {
  Offset global_position;
  Offset local_position;
};

struct DragStartDetails {
  Offset global_position;
  Offset local_position;
  int64_t source_timestamp;
};

struct DragUpdateDetails {
  Offset global_position;
  Offset local_position;
  Offset delta;
  double primary_delta;
  int64_t source_timestamp;
};

struct DragEndDetails {
  VelocityEstimate velocity;
  double primary_velocity;
};

} // namespace flutter