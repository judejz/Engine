#include "pointer.h"

namespace keels {
std::string PointerData::toString() const {
  return "PointerData(viewId: " + std::to_string(viewId) +
         ", x: " + std::to_string(physicalX) +
         ", y: " + std::to_string(physicalY) + ")";
}

std::string PointerData::toStringFull() const {
  return std::string() + "PointerData(" + "embedderId: " + std::to_string(embedderId) +
         ", timeStamp: " + std::to_string(timeStamp.count()) +
         ", change: " + pointerChangeToString(change) +
         ", kind: " + pointerDeviceKindToString(kind) +
         ", signalKind: " + pointerSignalKindToString(signalKind) +
         ", device: " + std::to_string(device) +
         ", pointerIdentifier: " + std::to_string(pointerIdentifier) +
         ", physicalX: " + std::to_string(physicalX) +
         ", physicalY: " + std::to_string(physicalY) +
         ", physicalDeltaX: " + std::to_string(physicalDeltaX) +
         ", physicalDeltaY: " + std::to_string(physicalDeltaY) +
         ", buttons: " + std::to_string(buttons) +
         ", synthesized: " + std::to_string(synthesized) +
         ", pressure: " + std::to_string(pressure) +
         ", pressureMin: " + std::to_string(pressureMin) +
         ", pressureMax: " + std::to_string(pressureMax) +
         ", distance: " + std::to_string(distance) +
         ", distanceMax: " + std::to_string(distanceMax) +
         ", size: " + std::to_string(size) +
         ", radiusMajor: " + std::to_string(radiusMajor) +
         ", radiusMinor: " + std::to_string(radiusMinor) +
         ", radiusMin: " + std::to_string(radiusMin) +
         ", radiusMax: " + std::to_string(radiusMax) +
         ", orientation: " + std::to_string(orientation) +
         ", tilt: " + std::to_string(tilt) +
         ", platformData: " + std::to_string(platformData) +
         ", scrollDeltaX: " + std::to_string(scrollDeltaX) +
         ", scrollDeltaY: " + std::to_string(scrollDeltaY) +
         ", panX: " + std::to_string(panX) + ", panY: " + std::to_string(panY) +
         ", panDeltaX: " + std::to_string(panDeltaX) +
         ", panDeltaY: " + std::to_string(panDeltaY) +
         ", scale: " + std::to_string(scale) +
         ", rotation: " + std::to_string(rotation) +
         ", viewId: " + std::to_string(viewId) + ")";
}

std::string PointerData::pointerChangeToString(PointerChange change) const {
  switch (change) {
    case PointerChange::cancel:
      return "cancel";
    case PointerChange::add:
      return "add";
    case PointerChange::remove:
      return "remove";
    case PointerChange::hover:
      return "hover";
    case PointerChange::down:
      return "down";
    case PointerChange::move:
      return "move";
    case PointerChange::up:
      return "up";
    case PointerChange::panZoomStart:
      return "panZoomStart";
    case PointerChange::panZoomUpdate:
      return "panZoomUpdate";
    case PointerChange::panZoomEnd:
      return "panZoomEnd";
    default:
      return "unknown";
  }
}

std::string PointerData::pointerDeviceKindToString(
    PointerDeviceKind kind) const {
  switch (kind) {
    case PointerDeviceKind::touch:
      return "touch";
    case PointerDeviceKind::mouse:
      return "mouse";
    case PointerDeviceKind::stylus:
      return "stylus";
    case PointerDeviceKind::invertedStylus:
      return "invertedStylus";
    case PointerDeviceKind::trackpad:
      return "trackpad";
    case PointerDeviceKind::unknown:
      return "unknown";
    default:
      return "unknown";
  }
}

std::string PointerData::pointerSignalKindToString(
    PointerSignalKind signalKind) const {
  switch (signalKind) {
    case PointerSignalKind::none:
      return "none";
    case PointerSignalKind::scroll:
      return "scroll";
    case PointerSignalKind::scrollInertiaCancel:
      return "scrollInertiaCancel";
    case PointerSignalKind::scale:
      return "scale";
    case PointerSignalKind::unknown:
      return "unknown";
    default:
      return "unknown";
  }
}
}  // namespace keels