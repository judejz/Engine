#include "gesture_binding.h"
#include "stopwatch.h"
#include "converter.h"

namespace keels {

std::shared_ptr<GestureBinding> GestureBinding::_instance = GestureBinding::getInstance();

void _Resampler::addOrDispatch(std::shared_ptr<PointerEvent> event) {
    if (event->getKind() == PointerDeviceKind::TOUCH) {
        _lastEventTime = event->getTimeStamp();

        auto it = _resamplers.find(event->getDevice());
        if (it == _resamplers.end()) {
            _resamplers[event->getDevice()] = std::make_unique<PointerEventResampler>();
        }
        _resamplers[event->getDevice()]->addEvent(event);
    } else {
        _handlePointerEvent(event);
    }
}

void _Resampler::sample(const Duration& samplingOffset, const SamplingClock& clock) {
    // [TODO] SchedulerBinding instance
    // SchedulerBinding scheduler;
    // Initialize `_frameTime` if needed. This will be used for periodic
    // sampling when frame callbacks are not received.
    if (_frameTime == Duration::Zero()) {
        auto duration = clock.now().time_since_epoch();
        auto millisecondsSinceEpoch = std::chrono::duration_cast<std::chrono::milliseconds>(duration).count();
        _frameTime = Duration(millisecondsSinceEpoch);
        _frameTimeAge = Stopwatch();
    }
    // Schedule periodic resampling if `_timer` is not already active.
    if (_timer && _timer->isActive) {
        // TODO: Implement periodic resampling.
        // _timer = Timer.periodic(_samplingInterval, (_) => _onSampleTimeChanged());
    }
    // Calculate the effective frame time by taking the number
    // of sampling intervals since last time `_frameTime` was
    // updated into account. This allows us to advance sample
    // time without having to receive frame callbacks.
    int64_t samplingIntervalUs = _samplingInterval.inMicroseconds();
    int64_t elapsedIntervals = _frameTimeAge.elapsedMicroseconds() / samplingIntervalUs;
    int64_t elapsedUs = elapsedIntervals * samplingIntervalUs;
    Duration frameTime = _frameTime + Duration(elapsedUs);


    // Determine sample time by adding the offset to the current
    // frame time. This is expected to be in the past and not
    // result in any dispatched events unless we're actively
    // resampling events.
    Duration sampleTime = frameTime + samplingOffset;

    // Determine next sample time by adding the sampling interval
    // to the current sample time.
    Duration nextSampleTime = sampleTime + _samplingInterval;

    // Iterate over active resamplers and sample pointer events for
    // current sample time.
    for (auto& it : _resamplers) {
        it.second->sample(sampleTime, nextSampleTime, _handlePointerEvent);
    }

    // Remove inactive resamplers.
    for (auto it = _resamplers.begin(); it!= _resamplers.end();) {
        if (!it->second->hasPendingEvents() && !it->second->IsDown()) {
            it = _resamplers.erase(it);
        } else {
            ++it;
        }
    }
    // Save last sample time for debugPrint of resampling margin.
    _lastSampleTime = sampleTime;

    // Early out if another call to `sample` isn't needed.
    if (_resamplers.empty() and _timer != nullptr) {
        _timer->stop();
        return;
    }
    // Schedule a frame callback if another call to `sample` is needed.
    if (!_frameCallbackScheduled) {
        _frameCallbackScheduled = true;
        // TODO: Implement frame callback.
        // scheduler.scheduleFrame();
    }
}

void _Resampler::stop() {
    for (const auto& pair : _resamplers) {
        auto& resampler = pair.second;
        resampler->stop(_handlePointerEvent);
    }
    _resamplers.clear();
    _frameTime = Duration::Zero();
    if (_timer) {
        _timer->stop();
    }
}

GestureBinding::GestureBinding() 
    : _resampler([this](std::shared_ptr<PointerEvent> event) { _handlePointerEventImmediately(event); }, 
                 [this]() { _handleSampleTimeChanged(); }, Duration(16667)),
      samplingOffset(Duration(std::chrono::milliseconds(-38))) {}

void GestureBinding::initInstances() {
    BindingBase::initInstances();
    // platformDispatcher.onPointerDataPacket = [this](const flutter::PointerDataPacket& packet) {
    //     _handlePointerDataPacket(packet);
    // };
}

void GestureBinding::unlocked() {
    BindingBase::unlocked();
    _flushPointerEventQueue();
}

void GestureBinding::cancelPointer(int pointer) {
    if (_pendingPointerEvents.empty() && !locked()) {
        // [TODO]
        // scheduleMicrotask(_flushPointerEventQueue);
    }
    _pendingPointerEvents.push(std::make_shared<PointerCancelEvent>(pointer));
}

double GestureBinding::_devicePixelRatioForView(int viewId) {
    // [TODO] return platformDispatcher.view(id: viewId)?.devicePixelRatio;
    return 0.0;
}

void GestureBinding::_handlePointerDataPacket(const flutter::PointerDataPacket& packet) {
    // [TODO]
}

void GestureBinding::_flushPointerEventQueue() {
    assert(!locked());

    while (!_pendingPointerEvents.empty()) {
        handlePointerEvent(_pendingPointerEvents.front());
        _pendingPointerEvents.pop();
    }
}

void GestureBinding::handlePointerEvent(std::shared_ptr<PointerEvent> event) {
    assert(!locked());

    if (resamplingEnabled) {
        _resampler.addOrDispatch(event);
        _resampler.sample(samplingOffset, _samplingClock);
        return;
    }

    _resampler.stop();
    _handlePointerEventImmediately(event);
}

void GestureBinding::_handlePointerEventImmediately(std::shared_ptr<PointerEvent> event) {
    // [TODO]
}

void GestureBinding::hitTestInView(HitTestResult& result, const Offset& position, int64_t viewId) {
    // [TODO]
}

void GestureBinding::dispatchEvent(std::shared_ptr<PointerEvent> event, const HitTestResult& hitTestResult) {
    // [TODO]
}

void GestureBinding::handleEvent(std::shared_ptr<PointerEvent> event, const HitTestEntry& entry) {
    // [TODO]
}

void GestureBinding::resetGestureBinding() {
    _hitTests.clear();
}

void GestureBinding::_handleSampleTimeChanged() {
    if (!locked()) {
        if (resamplingEnabled) {
            _resampler.sample(samplingOffset, _samplingClock);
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
    resamplingEnabled = enabled;
}

void GestureBinding::setSamplingOffset(const Duration& offset) {
    samplingOffset = offset;
}
} // namespace keels