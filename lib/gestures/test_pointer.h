#ifndef FLUTTER_LIB_GESTURES_TEST_POINTER_H_
#define FLUTTER_LIB_GESTURES_TEST_POINTER_H_

#include <memory>
#include <cassert>
#include <utility>
#include <functional>
#include <future>
#include "events.h"
#include "hit_test.h"
#include "flutter/lib/base/duration.h"
#include "flutter/lib/base/geometry.h"

namespace keels {
class TestPointer {
public:
  TestPointer(int64_t pointer = 1, PointerDeviceKind kind = PointerDeviceKind::TOUCH, int64_t device = 0, int64_t buttons = kPrimaryButton);

  int64_t getDevice() const;
  int64_t getPointer() const;
  PointerDeviceKind getKind() const;
  int64_t getButtons() const;
  bool getIsDown() const;
  bool getIsPanZoomActive() const;
  std::shared_ptr<Offset> getLocation() const;
  std::shared_ptr<Offset> getPan() const;

  bool setDownInfo(const std::shared_ptr<PointerEvent>& event, const std::shared_ptr<Offset>& newLocation, std::optional<int64_t> buttons = std::nullopt);
  PointerDownEvent down(const std::shared_ptr<Offset>& newLocation, Duration timestamp = Duration::Zero(), std::optional<int64_t> buttons = std::nullopt) const;
  PointerMoveEvent move(const std::shared_ptr<Offset> newLocation, Duration timestamp = Duration::Zero(), std::optional<int64_t> buttons = std::nullopt) const;
  PointerUpEvent up(Duration timestamp = Duration::Zero());
  PointerCancelEvent cancel(Duration timestamp = Duration::Zero()) const;
  PointerAddedEvent addPointer(Duration timeStamp = Duration::Zero(), const std::shared_ptr<Offset>& location = nullptr) const;
  PointerRemovedEvent removePointer(Duration timeStamp = Duration::Zero(), const std::shared_ptr<Offset>& location = nullptr) const;
  PointerHoverEvent hover(const std::shared_ptr<Offset>& newLocation, Duration timeStamp = Duration::Zero()) const;
  PointerScrollEvent scroll(const std::shared_ptr<Offset>& scrollDelta, Duration timeStamp = Duration::Zero()) const;
  PointerScrollInertiaCancelEvent scrollInertiaCancel(Duration timeStamp = Duration::Zero()) const;
  PointerScaleEvent scale(double scale, Duration timeStamp = Duration::Zero()) const;
  PointerPanZoomStartEvent panZoomStart(const std::shared_ptr<Offset>& location, Duration timeStamp = Duration::Zero()) const;
  PointerPanZoomUpdateEvent panZoomUpdate(const std::shared_ptr<Offset>& location, const std::shared_ptr<Offset>& pan = nullptr, double scale = 1, double rotation = 0, Duration timeStamp = Duration::Zero()) const;
  PointerPanZoomEndEvent panZoomEnd(Duration timeStamp = Duration::Zero()) const;

private:
  int64_t _device;
  int64_t _pointer;
  PointerDeviceKind _kind;
  mutable int64_t _buttons;
  mutable bool _isDown{false};
  mutable bool _isPanZoomActive{false};
  mutable std::shared_ptr<Offset> _location;
  mutable std::shared_ptr<Offset> _pan;
};

// TODO 异步操作
using EventDispatcher = std::function<std::future<void>(std::shared_ptr<PointerEvent>)>;


using HitTester = std::function<HitTestResult(std::shared_ptr<Offset>)>;

} // namespace keels
#endif // FLUTTER_LIB_GESTURES_TEST_POINTER_H_
