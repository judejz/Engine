#ifndef KEELS_LIB_UI_POINTER_H_
#define KEELS_LIB_UI_POINTER_H_

#include <chrono>
#include <string>
#include <vector>
#include "flutter/lib/base/duration.h"

namespace keels {
enum class PointerChange {
  CANCEL,  // The input from the pointer is no longer directed towards this
           // receiver.
  ADD,     // The device has started tracking the pointer.
  REMOVE,  // The device is no longer tracking the pointer.
  HOVER,   // The pointer has moved with respect to the device while not in
           // contact.
  DOWN,    // The pointer has made contact with the device.
  MOVE,    // The pointer has moved with respect to the device while in contact.
  UP,      // The pointer has stopped making contact with the device.
  PANZOOMSTART,   // A pan/zoom has started on this pointer.
  PANZOOMUPDATE,  // The pan/zoom on this pointer has updated.
  PANZOOMEND      // The pan/zoom on this pointer has ended.
};

enum class PointerDeviceKind {
  TOUCH,           // A touch-based pointer device.
  MOUSE,           // A mouse-based pointer device.
  STYLUS,          // A pointer device with a stylus.
  INVERTEDSTYLUS,  // A pointer device with a stylus that has been inverted.
  TRACKPAD,        // Gestures from a trackpad.
  UNKNOWN          // An unknown pointer device.
};

enum class PointerSignalKind {
  NONE,    // The event is not associated with a pointer signal.
  SCROLL,  // A pointer-generated scroll (e.g., mouse wheel or trackpad scroll).
  SCROLLINERTIACANCEL,  // A pointer-generated scroll-inertia cancel.
  SCALE,   // A pointer-generated scale event (e.g. trackpad pinch).
  UNKNOWN  // An unknown pointer signal kind.
};

class PointerData {
 public:
  PointerData(int64_t viewId = 0,
              int64_t embedderId = 0,
              Duration timeStamp = Duration::Zero(),
              PointerChange change = PointerChange::CANCEL,
              PointerDeviceKind kind = PointerDeviceKind::TOUCH,
              PointerSignalKind signalKind = PointerSignalKind::NONE,
              int64_t device = 0,
              int64_t pointerIdentifier = 0,
              double physicalX = 0.0,
              double physicalY = 0.0,
              double physicalDeltaX = 0.0,
              double physicalDeltaY = 0.0,
              int64_t buttons = 0,
              bool obscured = false,
              bool synthesized = false,
              double pressure = 0.0,
              double pressureMin = 0.0,
              double pressureMax = 0.0,
              double distance = 0.0,
              double distanceMax = 0.0,
              double size = 0.0,
              double radiusMajor = 0.0,
              double radiusMinor = 0.0,
              double radiusMin = 0.0,
              double radiusMax = 0.0,
              double orientation = 0.0,
              double tilt = 0.0,
              int64_t platformData = 0,
              double scrollDeltaX = 0.0,
              double scrollDeltaY = 0.0,
              double panX = 0.0,
              double panY = 0.0,
              double panDeltaX = 0.0,
              double panDeltaY = 0.0,
              double scale = 0.0,
              double rotation = 0.0)
      : viewId(viewId),
        embedderId(embedderId),
        timeStamp(timeStamp),
        change(change),
        kind(kind),
        signalKind(signalKind),
        device(device),
        pointerIdentifier(pointerIdentifier),
        physicalX(physicalX),
        physicalY(physicalY),
        physicalDeltaX(physicalDeltaX),
        physicalDeltaY(physicalDeltaY),
        buttons(buttons),
        obscured(obscured),
        synthesized(synthesized),
        pressure(pressure),
        pressureMin(pressureMin),
        pressureMax(pressureMax),
        distance(distance),
        distanceMax(distanceMax),
        size(size),
        radiusMajor(radiusMajor),
        radiusMinor(radiusMinor),
        radiusMin(radiusMin),
        radiusMax(radiusMax),
        orientation(orientation),
        tilt(tilt),
        platformData(platformData),
        scrollDeltaX(scrollDeltaX),
        scrollDeltaY(scrollDeltaY),
        panX(panX),
        panY(panY),
        panDeltaX(panDeltaX),
        panDeltaY(panDeltaY),
        scale(scale),
        rotation(rotation) {}

  std::string toString() const;
  std::string toStringFull() const;

  int64_t viewId;
  int64_t embedderId;
  Duration timeStamp;
  PointerChange change;
  PointerDeviceKind kind;
  PointerSignalKind signalKind;
  int64_t device;
  int64_t pointerIdentifier;
  double physicalX;
  double physicalY;
  double physicalDeltaX;
  double physicalDeltaY;
  int64_t buttons;
  bool obscured;
  bool synthesized;
  double pressure;
  double pressureMin;
  double pressureMax;
  double distance;
  double distanceMax;
  double size;
  double radiusMajor;
  double radiusMinor;
  double radiusMin;
  double radiusMax;
  double orientation;
  double tilt;
  int64_t platformData;
  double scrollDeltaX;
  double scrollDeltaY;
  double panX;
  double panY;
  double panDeltaX;
  double panDeltaY;
  double scale;
  double rotation;

 private:
  std::string pointerChangeToString(PointerChange change) const;
  std::string pointerDeviceKindToString(PointerDeviceKind kind) const;
  std::string pointerSignalKindToString(PointerSignalKind signalKind) const;
};

class PointerDataPacket {
 public:
  PointerDataPacket(const std::vector<PointerData>& data = {}) : data(data) {}
  PointerDataPacket(std::vector<PointerData>&& data) : data(std::move(data)) {}
  const std::vector<PointerData>& getData() const { return data; }

 private:
  std::vector<PointerData> data;
};
}  // namespace keels

#endif
