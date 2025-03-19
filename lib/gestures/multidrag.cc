#include "multidrag.h"
#include <cassert>
#include <cmath>

namespace keels {

// MultiDragPointerState implementation
MultiDragPointerState::MultiDragPointerState(const Offset& initialPosition,
                                             const PointerDeviceKind& kind,
                                             const std::shared_ptr<DeviceGestureSettings>& gestureSettings)
    : initialPosition(initialPosition),
      kind(kind),
      gestureSettings(gestureSettings),
      _velocityTracker(std::make_unique<VelocityTracker>(kind)),
      _pendingDelta(std::make_shared<Offset>(Offset::zero)) {
    // TODO(polina-c): stop duplicating code across disposables
    // https://github.com/flutter/flutter/issues/137435
    if (kFlutterMemoryAllocationsEnabled) {
        // TODO
        // FlutterMemoryAllocations::instance().dispatchObjectCreated(
        //     "package:flutter/gestures.dart",
        //     "MultiDragPointerState",
        //     this);
    }
}

std::shared_ptr<Offset> MultiDragPointerState::pendingDelta() {
    return _pendingDelta;
}

void MultiDragPointerState::_setArenaEntry(const std::shared_ptr<GestureArenaEntry>& entry) {
    assert(_arenaEntry == nullptr);
    assert(_pendingDelta != nullptr);
    assert(_client == nullptr);
    _arenaEntry = entry;
}

void MultiDragPointerState::resolve(GestureDisposition disposition) {
    assert(_arenaEntry != nullptr);
    _arenaEntry->resolve(disposition);
}

void MultiDragPointerState::_move(std::shared_ptr<PointerMoveEvent> event) {
    assert(_arenaEntry != nullptr);
    if (!event->isSynthesized()) {
        _velocityTracker->addPosition(event->getTimeStamp(),
                                      event->getPosition());
    }
    if (_client != nullptr) {
        assert(_pendingDelta == nullptr);
        _client->update(DragUpdateDetails(event->getTimeStamp(),
                                          event->getDelta(), std::nullopt,
                                          event->getPosition(), std::nullopt));
    } else {
        assert(_pendingDelta != nullptr);
        *_pendingDelta = *_pendingDelta + event->getDelta();
        _lastPendingEventTimestamp =
            std::make_shared<Duration>(event->getTimeStamp());
        checkForResolutionAfterMove();
    }
}

void MultiDragPointerState::rejected() {
    assert(_arenaEntry != nullptr);
    assert(_client == nullptr);
    assert(_pendingDelta != nullptr);
    _pendingDelta = nullptr;
    _lastPendingEventTimestamp = nullptr;
    _arenaEntry = nullptr;
}

void MultiDragPointerState::_startDrag(const std::shared_ptr<Drag>& client) {
    assert(_arenaEntry != nullptr);
    assert(_client == nullptr);
    assert(_pendingDelta != nullptr);
    _client = client;
    DragUpdateDetails details(
        *_lastPendingEventTimestamp,
        *_pendingDelta,
        std::nullopt,
        initialPosition,
        std::nullopt
    );
    _pendingDelta = nullptr;
    _lastPendingEventTimestamp = nullptr;
    // Call client last to avoid reentrancy.
    _client->update(details);
}

void MultiDragPointerState::_up() {
    assert(_arenaEntry != nullptr);
    if (_client != nullptr) {
        assert(_pendingDelta == nullptr);
        DragEndDetails details(_velocityTracker->getVelocity());
        auto client = _client;
        _client = nullptr;
        // Call client last to avoid reentrancy.
        client->end(details);
    } else {
        assert(_pendingDelta != nullptr);
        _pendingDelta = nullptr;
        _lastPendingEventTimestamp = nullptr;
    }
}

void MultiDragPointerState::_cancel() {
    assert(_arenaEntry != nullptr);
    if (_client != nullptr) {
        assert(_pendingDelta == nullptr);
        auto client = _client;
        _client = nullptr;
        // Call client last to avoid reentrancy.
        client->cancel();
    } else {
        assert(_pendingDelta != nullptr);
        _pendingDelta = nullptr;
        _lastPendingEventTimestamp = nullptr;
    }
}

void MultiDragPointerState::dispose() {
    // TODO(polina-c): stop duplicating code across disposables
    // https://github.com/flutter/flutter/issues/137435
    if (kFlutterMemoryAllocationsEnabled) {
        // TODO
        // FlutterMemoryAllocations::instance().dispatchObjectDisposed(this);
    }
    if (_arenaEntry) {
        _arenaEntry->resolve(GestureDisposition::rejected);
    }
    _arenaEntry = nullptr;
    _pendingDelta = nullptr;
}

// MultiDragGestureRecognizer implementation
bool MultiDragGestureRecognizer::_defaultButtonAcceptBehavior(int64_t buttons) {
    return buttons == kPrimaryButton;
}

MultiDragGestureRecognizer::MultiDragGestureRecognizer(std::optional<std::string> debugOwner,
                                                       std::optional<std::set<PointerDeviceKind>> supportedDevices,
                                                       std::optional<AllowedButtonsFilter> allowedButtonsFilter)
    : GestureRecognizer(debugOwner, supportedDevices, allowedButtonsFilter.value_or(_defaultButtonAcceptBehavior)) {}

void MultiDragGestureRecognizer::addAllowedPointer(
    std::shared_ptr<PointerDownEvent> &event) {
    assert(_pointers != nullptr);
    assert(_pointers->find(event->getPointer()) == _pointers->end());
    auto state = createNewPointerState(event);
    (*_pointers)[event->getPointer()] = state;
    PointerRoute route([this](const std::shared_ptr<PointerEvent>& pEvent) {
        this->_handleEvent(pEvent);
    });
    GestureBinding::getInstance().pointerRouter.addRoute(event->getPointer(),
                                                         route);
    state->_setArenaEntry(GestureBinding::getInstance().gestureArena.add(
        event->getPointer(), this));
}

void MultiDragGestureRecognizer::_handleEvent(const std::shared_ptr<PointerEvent>& event) {
    assert(_pointers != nullptr);
    auto it = _pointers->find(event->getPointer());
    assert(it != _pointers->end());
    auto state = it->second;
    if (event->getType() == PointerEventType::kPointerMove || event->getType() == PointerEventType::kTransPointerMove) {
        auto moveEvent = std::static_pointer_cast<PointerMoveEvent>(event);
        state->_move(moveEvent);
        // We might be disposed here.
    } else if (event->getType() == PointerEventType::kPointerUp || event->getType() == PointerEventType::kTransPointerUp) {
        assert(event->getDelta() == Offset::zero);
        state->_up();
        // We might be disposed here.
        _removeState(event->getPointer());
    } else if (event->getType() == PointerEventType::kPointerCancel || event->getType() == PointerEventType::kTransPointerCancel) {
        assert(event->getDelta() == Offset::zero);
        state->_cancel();
        // We might be disposed here.
        _removeState(event->getPointer());
    } else if (event->getType() == PointerEventType::kPointerDown || event->getType() == PointerEventType::kTransPointerDown) {
        // we get the PointerDownEvent that resulted in our addPointer getting called since we
        // add ourselves to the pointer router then (before the pointer router has heard of
        // the event).
        assert(false);
    }
}

void MultiDragGestureRecognizer::acceptGesture(int pointer) {
    assert(_pointers != nullptr);
    auto it = _pointers->find(pointer);
    if (it == _pointers->end()) {
        return;
    }
    auto state = it->second;
    state->accepted([this, pointer](const Offset& initialPosition) {
        return this->_startDrag(initialPosition, pointer);
    });
}

std::shared_ptr<Drag> MultiDragGestureRecognizer::_startDrag(const Offset& initialPosition, int64_t pointer) {
    assert(_pointers != nullptr);
    auto it = _pointers->find(pointer);
    assert(it != _pointers->end());
    auto state = it->second;
    assert(state->pendingDelta() != nullptr);
    std::shared_ptr<Drag> drag;
    if (onStart) {
        auto res = invokeCallback<std::shared_ptr<Drag>>("onStart", [this, initialPosition]() {
            return onStart(initialPosition);
        });
        drag = res.value_or(nullptr);
    }
    if (drag) {
        state->_startDrag(drag);
    } else {
        _removeState(pointer);
    }
    return drag;
}

void MultiDragGestureRecognizer::rejectGesture(int pointer) {
    assert(_pointers != nullptr);
    auto it = _pointers->find(pointer);
    if (it != _pointers->end()) {
        auto state = it->second;
        state->rejected();
        _removeState(pointer);
    } // else we already preemptively forgot about it (e.g. we got an up event)
}

void MultiDragGestureRecognizer::_removeState(int64_t pointer) {
    if (!_pointers) {
        // We've already been disposed. It's harmless to skip removing the state
        // for the given pointer because dispose() has already removed it.
        return;
    }
    auto it = _pointers->find(pointer);
    assert(it != _pointers->end());
    PointerRoute route([this](const std::shared_ptr<PointerEvent>& pEvent) {
        this->_handleEvent(pEvent);
    });
    GestureBinding::getInstance().pointerRouter.removeRoute(pointer, route);
    auto state = it->second;
    _pointers->erase(it);
    state->dispose();
}

void MultiDragGestureRecognizer::dispose() {
    auto keys = std::vector<int64_t>();
    for (const auto& pair : *_pointers) {
        keys.push_back(pair.first);
    }
    for (int64_t key : keys) {
        _removeState(key);
    }
    assert(_pointers->empty());
    _pointers = nullptr;
    GestureRecognizer::dispose();
}

// _ImmediatePointerState implementation

_ImmediatePointerState::_ImmediatePointerState(const Offset& initialPosition,
                                               const PointerDeviceKind& kind,
                                               const std::shared_ptr<DeviceGestureSettings>& gestureSettings)
    : MultiDragPointerState(initialPosition, kind, gestureSettings) {}

_ImmediatePointerState::~_ImmediatePointerState() {}

void _ImmediatePointerState::checkForResolutionAfterMove() {
    assert(pendingDelta() != nullptr);
    if (pendingDelta()->distance() > computeHitSlop(kind, *gestureSettings)) {
        resolve(GestureDisposition::accepted);
    }
}

void _ImmediatePointerState::accepted(GestureMultiDragStartCallback starter) {
    starter(initialPosition);
}

// ImmediateMultiDragGestureRecognizer implementation

ImmediateMultiDragGestureRecognizer::ImmediateMultiDragGestureRecognizer(std::optional<std::string> debugOwner,
                                                                        std::optional<std::set<PointerDeviceKind>> supportedDevices,
                                                                        std::optional<AllowedButtonsFilter> allowedButtonsFilter)
    : MultiDragGestureRecognizer(debugOwner, supportedDevices, allowedButtonsFilter) {}

ImmediateMultiDragGestureRecognizer::~ImmediateMultiDragGestureRecognizer() {}

std::shared_ptr<MultiDragPointerState>
ImmediateMultiDragGestureRecognizer::createNewPointerState(
    std::shared_ptr<PointerDownEvent> event) {
    std::shared_ptr<DeviceGestureSettings> setting;
    if (gestureSettings.has_value()) {
        setting = std::make_shared<DeviceGestureSettings>(gestureSettings.value());
    }
    return std::make_shared<_ImmediatePointerState>(event->getPosition(),
                                                    event->getKind(), setting);
}

std::string ImmediateMultiDragGestureRecognizer::debugDescription() const {
    return "multidrag";
}

// _HorizontalPointerState implementation
_HorizontalPointerState::_HorizontalPointerState(const Offset& initialPosition,
                                                 const PointerDeviceKind& kind,
                                                 const std::shared_ptr<DeviceGestureSettings>& gestureSettings)
    : MultiDragPointerState(initialPosition, kind, gestureSettings) {}

_HorizontalPointerState::~_HorizontalPointerState() {}

void _HorizontalPointerState::checkForResolutionAfterMove() {
    assert(pendingDelta() != nullptr);
    if (std::abs(pendingDelta()->dx()) > computeHitSlop(kind, *gestureSettings)) {
        resolve(GestureDisposition::accepted);
    }
}

void _HorizontalPointerState::accepted(GestureMultiDragStartCallback starter) {
    starter(initialPosition);
}

// HorizontalMultiDragGestureRecognizer implementation
HorizontalMultiDragGestureRecognizer::HorizontalMultiDragGestureRecognizer(
    std::optional<std::string> debugOwner,
    std::optional<std::set<PointerDeviceKind>> supportedDevices,
    std::optional<AllowedButtonsFilter> allowedButtonsFilter)
    : MultiDragGestureRecognizer(debugOwner, supportedDevices, allowedButtonsFilter) {}

HorizontalMultiDragGestureRecognizer::~HorizontalMultiDragGestureRecognizer() {}

std::shared_ptr<MultiDragPointerState>
HorizontalMultiDragGestureRecognizer::createNewPointerState(
    std::shared_ptr<PointerDownEvent> event) {
    std::shared_ptr<DeviceGestureSettings> setting;
    if (gestureSettings.has_value()) {
        setting = std::make_shared<DeviceGestureSettings>(gestureSettings.value());
    }
    return std::make_shared<_HorizontalPointerState>(event->getPosition(),
                                                     event->getKind(), setting);
}

std::string HorizontalMultiDragGestureRecognizer::debugDescription() const {
    return "horizontal multidrag";
}

// _VerticalPointerState implementation

_VerticalPointerState::_VerticalPointerState(const Offset& initialPosition,
                                             const PointerDeviceKind& kind,
                                             const std::shared_ptr<DeviceGestureSettings>& gestureSettings)
    : MultiDragPointerState(initialPosition, kind, gestureSettings) {}

_VerticalPointerState::~_VerticalPointerState() {}

void _VerticalPointerState::checkForResolutionAfterMove() {
    assert(pendingDelta() != nullptr);
    if (std::abs(pendingDelta()->dy()) > computeHitSlop(kind, *gestureSettings)) {
        resolve(GestureDisposition::accepted);
    }
}

void _VerticalPointerState::accepted(GestureMultiDragStartCallback starter) {
    starter(initialPosition);
}

// VerticalMultiDragGestureRecognizer implementation
VerticalMultiDragGestureRecognizer::VerticalMultiDragGestureRecognizer(
    std::optional<std::string> debugOwner,
    std::optional<std::set<PointerDeviceKind>> supportedDevices,
    std::optional<AllowedButtonsFilter> allowedButtonsFilter)
    : MultiDragGestureRecognizer(debugOwner, supportedDevices, allowedButtonsFilter) {}

VerticalMultiDragGestureRecognizer::~VerticalMultiDragGestureRecognizer() {}

std::shared_ptr<MultiDragPointerState>
VerticalMultiDragGestureRecognizer::createNewPointerState(
    std::shared_ptr<PointerDownEvent> event) {
    std::shared_ptr<DeviceGestureSettings> setting;
    if (gestureSettings.has_value()) {
        setting = std::make_shared<DeviceGestureSettings>(gestureSettings.value());
    }
    return std::make_shared<_VerticalPointerState>(event->getPosition(),
                                                   event->getKind(), setting);
}

std::string VerticalMultiDragGestureRecognizer::debugDescription() const {
    return "vertical multidrag";
}

// _DelayedPointerState implementation
_DelayedPointerState::_DelayedPointerState(const Offset& initialPosition,
                                           const Duration& delay,
                                           const PointerDeviceKind& kind,
                                           const std::shared_ptr<DeviceGestureSettings>& gestureSettings)
    : MultiDragPointerState(initialPosition, kind, gestureSettings) {
    // TODO Timer needs to be created on the platform thread.
    _timer = std::make_unique<Timer>();
}

void _DelayedPointerState::_delayPassed() {
    assert(_timer != nullptr);
    assert(pendingDelta() != nullptr);
    assert(pendingDelta()->distance() <= computeHitSlop(kind, *gestureSettings));
    _timer = nullptr;
    if (_starter) {
        _starter(initialPosition);
        _starter = nullptr;
    } else {
        resolve(GestureDisposition::accepted);
    }
    assert(!_starter);
}

void _DelayedPointerState::_ensureTimerStopped() {
    // TODO Timer needs to be stopped on the platform thread.
    // if (_timer) {
    //     _timer->cancel();
    //     _timer = nullptr;
    // }
}

void _DelayedPointerState::accepted(GestureMultiDragStartCallback starter) {
    assert(!_starter);
    if (!_timer) {
        starter(initialPosition);
    } else {
        _starter = starter;
    }
}

void _DelayedPointerState::checkForResolutionAfterMove() {
    if (!_timer) {
        // If we've been accepted by the gesture arena but the pointer moves too
        // much before the timer fires, we end up a state where the timer is
        // stopped but we keep getting calls to this function because we never
        // actually started the drag. In this case, _starter will be non-null
        // because we're essentially waiting forever to start the drag.
        assert(_starter);
        return;
    }
    assert(pendingDelta() != nullptr);
    if (pendingDelta()->distance() > computeHitSlop(kind, *gestureSettings)) {
        resolve(GestureDisposition::rejected);
        _ensureTimerStopped();
    }
}

void _DelayedPointerState::dispose() {
    _ensureTimerStopped();
    MultiDragPointerState::dispose();
}

// DelayedMultiDragGestureRecognizer implementation
DelayedMultiDragGestureRecognizer::DelayedMultiDragGestureRecognizer(
    const Duration& delay,
    std::optional<std::string> debugOwner,
    std::optional<std::set<PointerDeviceKind>> supportedDevices,
    std::optional<AllowedButtonsFilter> allowedButtonsFilter)
    : MultiDragGestureRecognizer(debugOwner, supportedDevices, allowedButtonsFilter),
      delay(delay) {}

DelayedMultiDragGestureRecognizer::~DelayedMultiDragGestureRecognizer() {}

std::shared_ptr<MultiDragPointerState>
DelayedMultiDragGestureRecognizer::createNewPointerState(
    std::shared_ptr<PointerDownEvent> event) {
    std::shared_ptr<DeviceGestureSettings> setting;
    if (gestureSettings.has_value()) {
        setting = std::make_shared<DeviceGestureSettings>(gestureSettings.value());
    }
    return std::make_shared<_DelayedPointerState>(event->getPosition(), delay,
                                                  event->getKind(), setting);
}

std::string DelayedMultiDragGestureRecognizer::debugDescription() const {
    return "long multidrag";
}

} // namespace flutter