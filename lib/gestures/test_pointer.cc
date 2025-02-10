#include "test_pointer.h"

namespace keels {

TestPointer::TestPointer(int64_t pointer, PointerDeviceKind kind, int64_t device, int64_t buttons)
  : _pointer(pointer), _kind(kind), _buttons(buttons) {
  switch (kind) {
    case PointerDeviceKind::MOUSE:
      _device = device ? device : 1;
      break;
    case PointerDeviceKind::STYLUS:
    case PointerDeviceKind::INVERTEDSTYLUS:
    case PointerDeviceKind::TOUCH:
    case PointerDeviceKind::TRACKPAD:
    case PointerDeviceKind::UNKNOWN:
      _device = device ? device : 0;
      break;
  }
}

int64_t TestPointer::getDevice() const {
  return _device;
}

int64_t TestPointer::getPointer() const {
  return _pointer;
}

PointerDeviceKind TestPointer::getKind() const {
  return _kind;
}

int64_t TestPointer::getButtons() const {
  return _buttons;
}

bool TestPointer::getIsDown() const {
  return _isDown;
}

bool TestPointer::getIsPanZoomActive() const {
  return _isPanZoomActive;
}

std::shared_ptr<Offset> TestPointer::getLocation() const {
  return _location;
}

std::shared_ptr<Offset> TestPointer::getPan() const {
  return _pan;
}

bool TestPointer::setDownInfo(const std::shared_ptr<PointerEvent>& event, const std::shared_ptr<Offset>& newLocation, std::optional<int64_t> buttons) {
  _location = newLocation;
  if (buttons != std::nullopt) {
    _buttons = buttons.value();
  }
  if (event->getType() == PointerEventType::kPointerDown || event->getType() == PointerEventType::kTransPointerDown) {
    assert(!_isDown);
    _isDown = true;
  } else if (event->getType() == PointerEventType::kPointerUp || event->getType() == PointerEventType::kTransPointerUp ||
             event->getType() == PointerEventType::kPointerCancel || event->getType() == PointerEventType::kTransPointerCancel) {
    assert(!_isDown);
    _isDown = false;
  }
  return _isDown;
}

PointerDownEvent TestPointer::down(const std::shared_ptr<Offset>& newLocation, Duration timestamp, std::optional<int64_t> buttons) const {
  assert(!_isDown);
  assert(!_isPanZoomActive);
  _isDown = true;
  _location = newLocation;
  if (buttons != std::nullopt) {
    _buttons = buttons.value();
  }
  // 创建并返回PointerDownEvent对象
  return PointerDownEvent(
    0,
    0,
    timestamp,
    _pointer,
    _kind,
    _device,
    *_location,
    _buttons
    // false,
    // 1.0,
    // 1.0,
    // 1.0,
    // 0.0,
    // 0.0,
    // 0.0,
    // 0.0,
    // 0.0,
    // 0.0,
    // 0.0,
    // 0.0
  );
}

PointerMoveEvent TestPointer::move(const std::shared_ptr<Offset> newLocation, Duration timestamp, std::optional<int64_t> buttons) const {
  assert(_isDown);
  assert(_location);
  assert(!_isPanZoomActive);
  Offset delta = *newLocation - *_location;
  _location = newLocation;
  if (buttons != std::nullopt) {
    _buttons = buttons.value();
  }
  // 创建并返回PointerMoveEvent对象
  return PointerMoveEvent(
    0,
    0,
    timestamp,
    _pointer,
    _kind,
    _device,
    *newLocation,
    delta,
    _buttons);
}

PointerUpEvent TestPointer::up(Duration timestamp) {
  assert(!_isPanZoomActive);
  assert(_isDown);
  _isDown = false;
  // 创建并返回PointerUpEvent对象
  return PointerUpEvent(
    0,
    0,
    timestamp,
    _pointer,
    _kind,
    _device,
    *_location);
}

PointerCancelEvent TestPointer::cancel(Duration timestamp) const {
  assert(_isDown);
  _isDown = false;
  assert(_location);
  // 创建并返回PointerCancelEvent对象
  return PointerCancelEvent(
    0,
    0,
    timestamp,
    _pointer,
    _kind,
    _device,
    *_location,
    0
  );
}

PointerAddedEvent TestPointer::addPointer(Duration timeStamp, const std::shared_ptr<Offset>& location) const {
  _location = location ? location : _location;
  // 创建并返回PointerAddedEvent对象
  return PointerAddedEvent(
    0,
    timeStamp,
    0,
    _kind,
    _device,
    _location ? *_location : Offset::zero
  );
}

PointerRemovedEvent TestPointer::removePointer(Duration timeStamp, const std::shared_ptr<Offset>& location) const {
  _location = location ? location : _location;
  // 创建并返回PointerRemovedEvent对象
  return PointerRemovedEvent(
    0,
    timeStamp,
    _pointer,
    _kind,
    _device,
    _location ? *_location : Offset::zero
  );
}

PointerHoverEvent TestPointer::hover(const std::shared_ptr<Offset>& newLocation, Duration timeStamp) const {
  assert(!_isDown);
  Offset delta = _location ? *newLocation - *_location : Offset::zero;
  _location = newLocation;
  // 创建并返回PointerHoverEvent对象
  return PointerHoverEvent(
    0,
    0,
    timeStamp,
    _pointer,
    _kind,
    _device,
    newLocation ? *newLocation : Offset::zero,
    delta
  );
}

PointerScrollEvent TestPointer::scroll(const std::shared_ptr<Offset>& scrollDelta, Duration timeStamp) const {
  assert(_kind != PointerDeviceKind::TOUCH);
  assert(_location);
  // 创建并返回PointerScrollEvent对象
  return PointerScrollEvent(
    0,
    0,
    timeStamp,
    0,
    _kind,
    _device,
    *_location,
    *scrollDelta
  );
}

PointerScrollInertiaCancelEvent TestPointer::scrollInertiaCancel(Duration timeStamp) const {
  assert(_kind != PointerDeviceKind::TOUCH);
  assert(_location);
  // 创建并返回PointerScrollInertiaCancelEvent对象
  return PointerScrollInertiaCancelEvent(
    0,
    0,
    timeStamp,
    _kind,
    _device,
    *_location
  );
}

PointerScaleEvent TestPointer::scale(double scale, Duration timeStamp) const {
  assert(_kind != PointerDeviceKind::TOUCH);
  assert(_location);
  // 创建并返回PointerScaleEvent对象
  return PointerScaleEvent(
    0,
    0,
    timeStamp,
    _kind,
    _device,
    *_location,
    scale
  );
}

PointerPanZoomStartEvent TestPointer::panZoomStart(const std::shared_ptr<Offset>& location, Duration timeStamp) const {
  assert(!_isPanZoomActive);
  assert(_kind == PointerDeviceKind::TRACKPAD);
  _location = location;
  _pan = std::make_shared<Offset>(Offset::zero);
  _isPanZoomActive = true;
  // 创建并返回PointerPanZoomStartEvent对象
  return PointerPanZoomStartEvent(
    0,
    0,
    timeStamp,
    _pointer,
    _device,
    *location
  );
}

PointerPanZoomUpdateEvent TestPointer::panZoomUpdate(const std::shared_ptr<Offset>& location, const std::shared_ptr<Offset>& pan, double scale, double rotation, Duration timeStamp) const {
  assert(_isPanZoomActive);
  assert(_kind == PointerDeviceKind::TRACKPAD);
  _location = location;
  Offset panDelta = pan ? *pan - *_pan : Offset::zero;
  _pan = pan ? pan : std::make_shared<Offset>(0, 0);
  // 创建并返回PointerPanZoomUpdateEvent对象
  return PointerPanZoomUpdateEvent(
    0,
    0,
    timeStamp,
    _pointer,
    _device,
    *_location,
    *pan,
    panDelta,
    scale,
    rotation
  );
}

PointerPanZoomEndEvent TestPointer::panZoomEnd(Duration timeStamp) const {
  assert(_isPanZoomActive);
  assert(_kind == PointerDeviceKind::TRACKPAD);
  assert(_location);
  _isPanZoomActive = false;
  _pan = nullptr;
  // 创建并返回PointerPanZoomEndEvent对象
  return PointerPanZoomEndEvent(
    0,
    0,
    timeStamp,
    _device,
    _pointer,
    *_location
  );
}

}  // namespace keels