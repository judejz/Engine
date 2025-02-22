#include "drag_details.h"

namespace keels {
// DragDownDetails implementation
DragDownDetails::DragDownDetails(const Offset& globalPosition,
                                 std::optional<Offset> localPosition)
    : globalPosition_(globalPosition),
      localPosition_(localPosition != std::nullopt ? localPosition.value()
                                                   : globalPosition) {}

std::string DragDownDetails::toString() const {
  return "DragDownDetails(" + globalPosition_.toString() + ")";
}

const Offset& DragDownDetails::getGlobalPosition() const {
  return globalPosition_;
}

const Offset& DragDownDetails::getLocalPosition() const {
  return localPosition_;
}

// DragStartDetails implementation
DragStartDetails::DragStartDetails(std::optional<Duration> sourceTimeStamp,
                                   const Offset& globalPosition,
                                   std::optional<Offset> localPosition,
                                   std::optional<PointerDeviceKind> kind)
    : sourceTimeStamp_(sourceTimeStamp),
      globalPosition_(globalPosition),
      localPosition_(localPosition != std::nullopt ? localPosition.value()
                                                   : globalPosition),
      kind_(kind) {}

std::string DragStartDetails::toString() const {
  return "DragStartDetails(" + globalPosition_.toString() + ")";
}

const std::optional<Duration>& DragStartDetails::getSourceTimeStamp() const {
  return sourceTimeStamp_;
}

const Offset& DragStartDetails::getGlobalPosition() const {
  return globalPosition_;
}

const Offset& DragStartDetails::getLocalPosition() const {
  return localPosition_;
}

std::optional<PointerDeviceKind> DragStartDetails::getKind() const {
  return kind_;
}

// DragUpdateDetails implementation
DragUpdateDetails::DragUpdateDetails(std::optional<Duration> sourceTimeStamp,
                                     const Offset& delta,
                                     std::optional<double> primaryDelta,
                                     const Offset& globalPosition,
                                     std::optional<Offset> localPosition)
    : sourceTimeStamp_(sourceTimeStamp),
      delta_(delta),
      primaryDelta_(primaryDelta),
      globalPosition_(globalPosition),
      localPosition_(localPosition != std::nullopt ? localPosition.value()
                                                   : globalPosition) {
  assert(!primaryDelta.has_value() ||
         (*primaryDelta == delta.dx() && delta.dy() == 0.0) ||
         (*primaryDelta == delta.dy() && delta.dx() == 0.0));
}

std::string DragUpdateDetails::toString() const {
  return "DragUpdateDetails(" + delta_.toString() + ")";
}

const std::optional<Duration>& DragUpdateDetails::getSourceTimeStamp() const {
  return sourceTimeStamp_;
}

const Offset& DragUpdateDetails::getDelta() const {
  return delta_;
}

const std::optional<double>& DragUpdateDetails::getPrimaryDelta() const {
  return primaryDelta_;
}

const Offset& DragUpdateDetails::getGlobalPosition() const {
  return globalPosition_;
}

const Offset& DragUpdateDetails::getLocalPosition() const {
  return localPosition_;
}

// DragEndDetails implementation
DragEndDetails::DragEndDetails(const Velocity& velocity,
                               std::optional<double> primaryVelocity,
                               const Offset& globalPosition,
                               std::optional<Offset> localPosition)
    : velocity_(velocity),
      primaryVelocity_(primaryVelocity),
      globalPosition_(globalPosition),
      localPosition_(localPosition != std::nullopt ? localPosition.value()
                                                   : globalPosition) {
  // FIXME: Velocity比较操作可能涉及浮点数精度问题
  assert(!primaryVelocity.has_value() ||
         (*primaryVelocity == velocity.pixelsPerSecond.dx() &&
          velocity.pixelsPerSecond.dy() == 0) ||
         (*primaryVelocity == velocity.pixelsPerSecond.dy() &&
          velocity.pixelsPerSecond.dx() == 0));
}

std::string DragEndDetails::toString() const {
  return "DragEndDetails(" + velocity_.toString() + ")";
}

const Velocity& DragEndDetails::getVelocity() const {
  return velocity_;
}

const std::optional<double>& DragEndDetails::getPrimaryVelocity() const {
  return primaryVelocity_;
}

const Offset& DragEndDetails::getGlobalPosition() const {
  return globalPosition_;
}

const Offset& DragEndDetails::getLocalPosition() const {
  return localPosition_;
}
}  // namespace keels