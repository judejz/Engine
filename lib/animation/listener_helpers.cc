// listener_helpers.cc
#include "listener_helpers.h"

namespace keels {
// AnimationLazyListener implementation
void AnimationLazyListener::didRegisterListener() {
    assert(allListenerCounter >= 0);
    if (allListenerCounter == 0) {
        didStartListening();
    }
    allListenerCounter += 1;
}

void AnimationLazyListener::didUnregisterListener() {
    assert(allListenerCounter >= 1);
    allListenerCounter -= 1;
    if (allListenerCounter == 0) {
        didStopListening();
    }
}

bool AnimationLazyListener::isListening() const {
    return allListenerCounter > 0;
}

void AnimationLocalListeners::addListener(const std::shared_ptr<VoidCallback>& listener) {
    didRegisterListener();
    if (listenerCounter == static_cast<int64_t>(_listeners.size())) {
        if (listenerCounter == 0) {
            _listeners = std::vector<std::shared_ptr<VoidCallback>>(1, nullptr);
        } else {
            if (_listeners.capacity() < _listeners.size() * 2) {
                _listeners.reserve(_listeners.size() * 2);
            }
            _listeners.resize(_listeners.size() * 2, nullptr);
        }
    }
    _listeners[listenerCounter++] = listener;
}

void AnimationLocalListeners::removeListenerAt(int64_t index) {
    listenerCounter -= 1;
    if (listenerCounter * 2 <= static_cast<int64_t>(_listeners.size())) {
        std::vector<std::shared_ptr<VoidCallback>> newListeners = std::vector<std::shared_ptr<VoidCallback>>(listenerCounter, nullptr);
        for (int64_t i = 0; i < index; i++) {
            newListeners[i] = _listeners[i];
        }
        for (int64_t i = index; i < listenerCounter; i++) {
            newListeners[i] = _listeners[i + 1];
        }
        _listeners = newListeners;
    } else {
        for (int64_t i = index; i < listenerCounter; i++) {
            _listeners[i] = _listeners[i + 1];
        }
        _listeners[listenerCounter] = nullptr;
    }
}

void AnimationLocalListeners::removeListener(const std::shared_ptr<VoidCallback>& listener) {
    for (int64_t i = 0; i < listenerCounter; i++) {
        std::shared_ptr<VoidCallback> listenerAtIndex = _listeners[i];
        if (listenerAtIndex && listener == listenerAtIndex) { // compare address
            removeListenerAt(i);
            didUnregisterListener();
            break;
        }
    }
}

void AnimationLocalListeners::clearListeners() {
    _listeners.clear();
    listenerCounter = 0;
}

bool isListenerInVector(const std::shared_ptr<VoidCallback>& target,
    const std::vector<std::shared_ptr<VoidCallback>>& vec)
{
    for (const auto& func : vec) {
        if (&target == &func) { // compare address
            return true;
        }
    }
    return false;
}

void AnimationLocalListeners::notifyListeners() {
    for (const auto& listener : _listeners) {
        // TODO: try_catch
        // try {
            if (isListenerInVector(listener, _listeners))
            {
                (*listener)();
            }
        // } catch (const std::exception& e) {
        //     // Handle exception (e.g., log or report)
        // }
    }
}

void AnimationLocalStatusListeners::addStatusListener(const std::shared_ptr<AnimationStatusListener>& listener) {
    didRegisterListener();
    if (statusListenerCounter == static_cast<int64_t>(_statusListeners.size())) {
        if (statusListenerCounter == 0) {
            _statusListeners = std::vector<std::shared_ptr<AnimationStatusListener>>(1, nullptr);
        } else {
            if (_statusListeners.capacity() < _statusListeners.size() * 2) {
                _statusListeners.reserve(_statusListeners.size() * 2);
            }
            _statusListeners.resize(_statusListeners.size() * 2, nullptr);
        }
    }
    _statusListeners[statusListenerCounter++] = listener;
}

void AnimationLocalStatusListeners::removeStatusListenerAt(int64_t index) {
    statusListenerCounter -= 1;
    if (statusListenerCounter * 2 <= static_cast<int64_t>(_statusListeners.size())) {
        std::vector<std::shared_ptr<AnimationStatusListener>> newListeners = std::vector<std::shared_ptr<AnimationStatusListener>>(statusListenerCounter, nullptr);
        for (int64_t i = 0; i < index; i++) {
            newListeners[i] = _statusListeners[i];
        }
        for (int64_t i = index; i < statusListenerCounter; i++) {
            newListeners[i] = _statusListeners[i + 1];
        }
        _statusListeners = newListeners;
    } else {
        for (int64_t i = index; i < statusListenerCounter; i++) {
            _statusListeners[i] = _statusListeners[i + 1];
        }
        _statusListeners[statusListenerCounter] = nullptr;
    }
}

void AnimationLocalStatusListeners::removeStatusListener(const std::shared_ptr<AnimationStatusListener>& listener) {
    for (int64_t i = 0; i < statusListenerCounter; i++) {
        std::shared_ptr<AnimationStatusListener> listenerAtIndex = _statusListeners[i];
        if (listenerAtIndex && listener == listenerAtIndex) { // compare address
            removeStatusListenerAt(i);
            didUnregisterListener();
            break;
        }
    }
}

void AnimationLocalStatusListeners::clearStatusListeners() {
    _statusListeners.clear();
    statusListenerCounter = 0;
}

bool isStatusListenerInVector(const std::shared_ptr<AnimationStatusListener>& target,
    const std::vector<std::shared_ptr<AnimationStatusListener>>& vec)
{
    for (const auto& func : vec) {
        if (&target == &func) { // compare address
            return true;
        }
    }
    return false;
}

void AnimationLocalStatusListeners::notifyStatusListeners(AnimationStatus status) {
    for (const auto& statusListener : _statusListeners) {
        // TODO: try_catch
        // try {
            if (isStatusListenerInVector(statusListener, _statusListeners)) {
                (*statusListener)(status);
            }
        // } catch (const std::exception& e) {
            // Handle exception (e.g., log or report)
        // }
    }
}
}   // namespace keels