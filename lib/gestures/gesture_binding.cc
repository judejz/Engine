#include "gesture_binding.h"

namespace flutter {
GestureBinding::GestureBinding() 
    : _resampler([this](const PointerEvent& event) { this->_handlePointerEventImmediately(event); },
                 [this]() { this->_handleSampleTimeChanged(); }, Duration(16667)),
      _samplingOffset(Duration(std::chrono::milliseconds(-38))) {}

void GestureBinding::initInstances() {
    BindingBase::initInstances();
    platformDispatcher.onPointerDataPacket = [this](const flutter::PointerDataPacket& packet) {
        _handlePointerDataPacket(packet);
    };
}

void GestureBinding::unlocked() {
    BindingBase::unlocked();
    _flushPointerEventQueue();
}

void GestureBinding::cancelPointer(int pointer) {
    // if (_pendingPointerEvents.empty() && !locked()) {
    //     scheduleMicrotask([this]() { _flushPointerEventQueue(); });
    // }
    // _pendingPointerEvents.push(PointerCancelEvent(pointer));
}

void GestureBinding::_handlePointerDataPacket(const flutter::PointerDataPacket& packet) {
    // for (const auto& data : packet.data()) {
    //     _pendingPointerEvents.push(PointerEventConverter::expand(data, _devicePixelRatioForView(data.viewId)));
    // }
    // if (!locked()) {
    //     _flushPointerEventQueue();
    // }
}

void GestureBinding::_flushPointerEventQueue() {
    assert(!locked());

    while (!_pendingPointerEvents.empty()) {
        handlePointerEvent(_pendingPointerEvents.front());
        _pendingPointerEvents.pop();
    }
}

void GestureBinding::handlePointerEvent(const PointerEvent& event) {
    assert(!locked());

    if (_resamplingEnabled) {
        _resampler.addOrDispatch(event);
        _resampler.sample(_samplingOffset, _samplingClock);
        return;
    }

    _resampler.stop();
    _handlePointerEventImmediately(event);
}

void GestureBinding::_handlePointerEventImmediately(const PointerEvent& event) {
    // HitTestResult* hitTestResult = nullptr;
    // if (event.isPointerDownEvent() || event.isPointerSignalEvent() || event.isPointerHoverEvent() || event.isPointerPanZoomStartEvent()) {
    //     assert(_hitTests.find(event.pointer) == _hitTests.end());
    //     hitTestResult = new HitTestResult();
    //     hitTestInView(*hitTestResult, event.position, event.viewId);
    //     if (event.isPointerDownEvent() || event.isPointerPanZoomStartEvent()) {
    //         _hitTests[event.pointer] = *hitTestResult;
    //     }
    // } else if (event.isPointerUpEvent() || event.isPointerCancelEvent() || event.isPointerPanZoomEndEvent()) {
    //     hitTestResult = &_hitTests[event.pointer];
    //     _hitTests.erase(event.pointer);
    // } else if (event.down || event.isPointerPanZoomUpdateEvent()) {
    //     hitTestResult = &_hitTests[event.pointer];
    // }

    // if (hitTestResult != nullptr || event.isPointerAddedEvent() || event.isPointerRemovedEvent()) {
    //     dispatchEvent(event, *hitTestResult);
    // }
}

void GestureBinding::hitTestInView(HitTestResult& result, const Offset& position, int viewId) {
    // result.add(HitTestEntry(this));
}

void GestureBinding::dispatchEvent(const PointerEvent& event, const HitTestResult& hitTestResult) {
    // assert(!locked());

    // if (hitTestResult.path().empty()) {
    //     assert(event.isPointerAddedEvent() || event.isPointerRemovedEvent());
    //     _pointerRouter.route(event);
    //     return;
    // }

    // for (const auto& entry : hitTestResult.path()) {
    //     entry.target()->handleEvent(event.transformed(entry.transform()), entry);
    // }
}

void GestureBinding::handleEvent(const PointerEvent& event, const HitTestEntry& entry) {
    // _pointerRouter.route(event);
    // if (event.isPointerDownEvent() || event.isPointerPanZoomStartEvent()) {
    //     _gestureArena.close(event.pointer);
    // } else if (event.isPointerUpEvent() || event.isPointerPanZoomEndEvent()) {
    //     _gestureArena.sweep(event.pointer);
    // } else if (event.isPointerSignalEvent()) {
    //     _pointerSignalResolver.resolve(event);
    // }
}

void GestureBinding::resetGestureBinding() {
    _hitTests.clear();
}

void GestureBinding::_handleSampleTimeChanged() {
    if (!locked()) {
        if (_resamplingEnabled) {
            _resampler.sample(_samplingOffset, _samplingClock);
        } else {
            _resampler.stop();
        }
    }
}

SamplingClock GestureBinding::getSamplingClock() const {
    SamplingClock value = SamplingClock();
    if (getDebugSamplingClock() != nullptr) {
        value = *getDebugSamplingClock();
    }
    return value;
}

void GestureBinding::setResamplingEnabled(bool enabled) {
    _resamplingEnabled = enabled;
}

void GestureBinding::setSamplingOffset(const Duration& offset) {
    _samplingOffset = offset;
}
} // namespace flutter