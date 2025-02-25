#include "flutter/lib/ui/pointer.h"

namespace keels {
std::string PointerData::toString() const {
  return "PointerData( viewId: " + std::to_string(viewId) +
         ", x: " + std::to_string(physicalX) +
         ", y: " + std::to_string(physicalY) + ")";
}

std::string PointerData::toStringFull() const {
  return "PointerData( embedderId: " + std::to_string(embedderId) +
         ", timeStamp: " + timeStamp.toString() +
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
    case PointerChange::CANCEL:
      return "cancel";
    case PointerChange::ADD:
      return "add";
    case PointerChange::REMOVE:
      return "remove";
    case PointerChange::HOVER:
      return "hover";
    case PointerChange::DOWN:
      return "down";
    case PointerChange::MOVE:
      return "move";
    case PointerChange::UP:
      return "up";
    case PointerChange::PANZOOMSTART:
      return "panZoomStart";
    case PointerChange::PANZOOMUPDATE:
      return "panZoomUpdate";
    case PointerChange::PANZOOMEND:
      return "panZoomEnd";
    default:
      return "unknown";
  }
}

std::string PointerData::pointerDeviceKindToString(
    PointerDeviceKind kind) const {
  switch (kind) {
    case PointerDeviceKind::TOUCH:
      return "touch";
    case PointerDeviceKind::MOUSE:
      return "mouse";
    case PointerDeviceKind::STYLUS:
      return "stylus";
    case PointerDeviceKind::INVERTEDSTYLUS:
      return "invertedStylus";
    case PointerDeviceKind::TRACKPAD:
      return "trackpad";
    case PointerDeviceKind::UNKNOWN:
      return "unknown";
    default:
      return "unknown";
  }
}

std::string PointerData::pointerSignalKindToString(
    PointerSignalKind signalKind) const {
  switch (signalKind) {
    case PointerSignalKind::NONE:
      return "none";
    case PointerSignalKind::SCROLL:
      return "scroll";
    case PointerSignalKind::SCROLLINERTIACANCEL:
      return "scrollInertiaCancel";
    case PointerSignalKind::SCALE:
      return "scale";
    case PointerSignalKind::UNKNOWN:
      return "unknown";
    default:
      return "unknown";
  }
}
}  // namespace keels
