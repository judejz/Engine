#include "gesture_binding.h"
#include "converter.h"
#include "stopwatch.h"
#include "flutter/lib/foundation/binding.h"
#include "flutter/lib/ui/platform_dispatcher.h"

namespace keels {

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
      samplingOffset(Duration(std::chrono::milliseconds(-38))) {
        initInstances();
      }

void GestureBinding::initInstances() {
    // [TODO] init instance
    // BindingBase::initInstances();
    GestureBinding::getPlatformDispatcher().setOnPointerDataPacket(
        [this](const PointerDataPacket& packet) {
            _handlePointerDataPacket(packet);
        });
}

void GestureBinding::unlocked() {
    BindingBase::unlocked();
    _flushPointerEventQueue();
}

GestureBinding& GestureBinding::getInstance() {
    static std::unique_ptr<GestureBinding> instance = nullptr;
    if (!instance) {
        instance = std::make_unique<GestureBinding>();
        instance->initInstances();
        instance->initServiceExtensions();
        BindingBase::checkInstance(instance);
    }
    return *instance;
}


void GestureBinding::cancelPointer(int pointer) {
    if (_pendingPointerEvents.empty() && !locked()) {
        // [TODO]
        // scheduleMicrotask(_flushPointerEventQueue);
        _flushPointerEventQueue();
    }
    _pendingPointerEvents.push_front(std::make_shared<PointerCancelEvent>(pointer));
}

std::optional<double> GestureBinding::_devicePixelRatioForView(int32_t viewId) {
    auto flutterView = platformDispatcher.view(viewId);
    if (flutterView) {
        return flutterView->devicePixelRatio();
    }
    return std::nullopt;
}

void GestureBinding::_handlePointerDataPacket(const PointerDataPacket& packet) {
    // We convert pointer data to logical pixels so that e.g. the touch slop can be
    // defined in a device-independent manner.
    // TODO try catch
    // try {
    auto cb = [this](int32_t viewId) -> std::optional<double> {
        return _devicePixelRatioForView(viewId);
    };
    std::vector<std::shared_ptr<PointerData>> data;
    for (auto const& d: packet.getData()) {
        data.emplace_back(std::make_shared<PointerData>(d));
    }

    for (auto& event: PointerEventConverter::expand(data, cb)) {
        _pendingPointerEvents.push_back(event);
    }
    if (!locked()) {
        _flushPointerEventQueue();
    }
    // } catch (...) {
    // }
}

void GestureBinding::_flushPointerEventQueue() {
    assert(!locked());
    while (!_pendingPointerEvents.empty()) {
        auto front = _pendingPointerEvents.front();
        // std::cout << "1_pendingPointerEvents.size: " << _pendingPointerEvents.size() << std::endl;
        _pendingPointerEvents.pop_front();
        // std::cout << "2_pendingPointerEvents.size: " << _pendingPointerEvents.size() << std::endl;
        handlePointerEvent(front);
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
    std::shared_ptr<HitTestResult> hitTestResult;
    if (event->getType() == PointerEventType::kPointerDown || event->getType() == PointerEventType::kTransPointerDown ||
        event->getType() == PointerEventType::kPointerSignal || event->getType() == PointerEventType::kPointerHover ||
        event->getType() == PointerEventType::kTransPointerHover || event->getType() == PointerEventType::kPointerPanZoomStart ||
        event->getType() == PointerEventType::kTransPointerPanZoomStart) {
        assert(_hitTests.find(event->getPointer()) == _hitTests.end());
        hitTestResult = std::make_shared<HitTestResult>();
        hitTestInView(*hitTestResult, event->getPosition(), event->getViewId());
        if (event->getType() == PointerEventType::kPointerDown || event->getType() == PointerEventType::kTransPointerDown ||
            event->getType() == PointerEventType::kPointerPanZoomStart || event->getType() == PointerEventType::kTransPointerPanZoomStart) {
            _hitTests[event->getPointer()] = *hitTestResult;
        }
        // TODO debug print
    } else if (event->getType() == PointerEventType::kPointerUp || event->getType() == PointerEventType::kTransPointerUp ||
               event->getType() == PointerEventType::kPointerCancel || event->getType() == PointerEventType::kTransPointerCancel ||
               event->getType() == PointerEventType::kPointerPanZoomEnd || event->getType() == PointerEventType::kTransPointerPanZoomEnd) {
               auto it = _hitTests.find(event->getPointer());
               if (it != _hitTests.end()) {
                   hitTestResult = std::make_shared<HitTestResult>(it->second);
                   _hitTests.erase(event->getPointer());
               } else {
                   hitTestResult = nullptr;
               }
    } else if (event->isDown() || event->getType() == PointerEventType::kPointerPanZoomUpdate || event->getType() == PointerEventType::kTransPointerPanZoomUpdate) {
        // Because events that occur with the pointer down (like
        // [PointerMoveEvent]s) should be dispatched to the same place that their
        // initial PointerDownEvent was, we want to re-use the path we found when
        // the pointer went down, rather than do hit detection each time we get
        // such an event.
        hitTestResult = std::make_shared<HitTestResult>(_hitTests[event->getPointer()]);
    }
    // TODO debug print
    if (hitTestResult || event->getType() == PointerEventType::kPointerAdded || event->getType() == PointerEventType::kPointerRemoved) {
        dispatchEvent(event, hitTestResult);
    }
}

void GestureBinding::hitTestInView(HitTestResult& result, const Offset& position, int64_t viewId) {
    // debug print
    auto weak_this = weak_from_this(); // C++17
    if (weak_this.expired()) {
        std::cerr << "this object has been expired!" << std::endl;
    }
    auto entry = HitTestEntry<HitTestTarget>(shared_from_this());
    result.add(entry);
}

void GestureBinding::dispatchEvent(std::shared_ptr<PointerEvent> event, std::shared_ptr<HitTestResult> hitTestResult) {
    assert(!locked());
    // No hit test information implies that this is a [PointerAddedEvent] or
    // [PointerRemovedEvent]. These events are specially routed here; other
    // events will be routed through the `handleEvent` below.
    // TODO debug print and try catch
    if (!hitTestResult) {
        assert(event->getType() == PointerEventType::kPointerAdded || event->getType() == PointerEventType::kPointerRemoved);
        pointerRouter.route(event);
        return;
    }
    for (HitTestEntry<HitTestTarget> entry : hitTestResult->path()) {
        auto matrix = std::make_shared<Matrix4>(entry.transform());
        entry.target()->handleEvent(event->transformed(matrix), entry);
    }
}

void GestureBinding::handleEvent(std::shared_ptr<PointerEvent> event, const HitTestEntry<HitTestTarget>& entry) {
    pointerRouter.route(event);
    if (event->getType() == PointerEventType::kPointerDown || event->getType() == PointerEventType::kPointerPanZoomStart ||
        event->getType() == PointerEventType::kTransPointerPanZoomStart) {
        gestureArena.close(event->getPointer());
    } else if (event->getType() == PointerEventType::kPointerUp || event->getType() == PointerEventType::kTransPointerUp ||
               event->getType() == PointerEventType::kPointerPanZoomEnd || event->getType() == PointerEventType::kTransPointerPanZoomEnd) {
        gestureArena.sweep(event->getPointer());
    } else if (event->getType() == PointerEventType::kPointerSignal) {
        pointerSignalResolver.resolve(std::static_pointer_cast<PointerSignalEvent>(event));
    }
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