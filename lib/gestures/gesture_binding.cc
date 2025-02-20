#include "gesture_binding.h"

namespace keels {

std::shared_ptr<GestureBinding> GestureBinding::_instance = GestureBinding::getInstance();

void _Resampler::addOrDispatch(const PointerEvent& event) {
    // [TODO]
}

void _Resampler::sample(const Duration& offset, const SamplingClock& clock) {
    // [TODO]
}

void _Resampler::stop() {
    // [TODO]
}

GestureBinding::GestureBinding() 
    : _resampler([this](const PointerEvent& event) { this->_handlePointerEventImmediately(event); },
                 [this]() { this->_handleSampleTimeChanged(); }, Duration(16667)),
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
    // [TODO]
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

void GestureBinding::handlePointerEvent(const PointerEvent& event) {
    assert(!locked());

    if (resamplingEnabled) {
        _resampler.addOrDispatch(event);
        _resampler.sample(samplingOffset, _samplingClock);
        return;
    }

    _resampler.stop();
    _handlePointerEventImmediately(event);
}

void GestureBinding::_handlePointerEventImmediately(const PointerEvent& event) {
    //TODO
}

void GestureBinding::hitTestInView(HitTestResult& result, const Offset& position, int64_t viewId) {
    // [TODO]
}

void GestureBinding::dispatchEvent(const PointerEvent& event, const HitTestResult& hitTestResult) {
    // [TODO]
}

void GestureBinding::handleEvent(const PointerEvent& event, const HitTestEntry& entry) {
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