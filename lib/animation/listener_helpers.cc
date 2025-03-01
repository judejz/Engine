// listener_helpers.cc
#include "listener_helpers.h"

namespace keels {
// AnimationLazyListener implementation
void AnimationLazyListener::didRegisterListener() {
    assert(listenerCounter >= 0);
    if (listenerCounter == 0) {
        didStartListening();
    }
    listenerCounter += 1;
}

void AnimationLazyListener::didUnregisterListener() {
    assert(listenerCounter >= 1);
    listenerCounter -= 1;
    if (listenerCounter == 0) {
        didStopListening();
    }
}

bool AnimationLazyListener::isListening() const {
    return listenerCounter > 0;
}

// AnimationEagerListener implementation
void AnimationEagerListener::didRegisterListener() {}

void AnimationEagerListener::didUnregisterListener() {}

void AnimationEagerListener::dispose() {}

// AnimationLocalListeners implementation
void AnimationLocalListeners::didRegisterListener() {
    AnimationLazyListener animationLazyListener = AnimationLazyListener();
    animationLazyListener.didRegisterListener();
}

void AnimationLocalListeners::didUnregisterListener() {
    AnimationLazyListener animationLazyListener = AnimationLazyListener();
    animationLazyListener.didUnregisterListener();
}

void AnimationLocalListeners::addListener(const VoidCallback& listener) {
    didRegisterListener();
    _listeners.push_back(listener);
}

void AnimationLocalListeners::removeListener(const VoidCallback& listener) {
    // TODO: verify remove_if
    auto it = std::remove_if(_listeners.begin(), _listeners.end(), [&listener](const VoidCallback &func){
        return &func == &listener;
    });
    if (it != _listeners.end()) {
        _listeners.erase(it, _listeners.end());
        didUnregisterListener();
    }
}

void AnimationLocalListeners::clearListeners() {
    _listeners.clear();
}

void AnimationLocalListeners::notifyListeners() {
    auto localListeners = _listeners; // Copy to avoid modification during iteration
    for (const auto& listener : localListeners) {
        // TODO: 1. find_if is not verified; 2. try_catch
        // try {
            // if (std::find(_listeners.begin(), _listeners.end(), listener) != _listeners.end()) {
            //     listener();
            // }
            auto it = std::find_if(_listeners.begin(), _listeners.end(), [&listener](VoidCallback& func) {
                return &func == &listener;
            });
            if (it != _listeners.end()) {
                listener();
            }
        // } catch (const std::exception& e) {
        //     // Handle exception (e.g., log or report)
        // }
    }
}

// AnimationLocalStatusListeners implementation
void AnimationLocalStatusListeners::didRegisterListener() {
    AnimationLazyListener animationLazyListener = AnimationLazyListener();
    animationLazyListener.didRegisterListener();
}

void AnimationLocalStatusListeners::didUnregisterListener() {
    AnimationLazyListener animationLazyListener = AnimationLazyListener();
    animationLazyListener.didUnregisterListener();
}

void AnimationLocalStatusListeners::addStatusListener(AnimationStatusListener listener) {
    didRegisterListener();
    _statusListeners.push_back(listener);
}

void AnimationLocalStatusListeners::removeStatusListener(AnimationStatusListener listener) {
    // TODO: verify remove_if
    auto it = std::remove_if(_statusListeners.begin(), _statusListeners.end(), [&listener](AnimationStatusListener& func) {
        return &func == &listener;
    });
    if (it != _statusListeners.end()) {
        _statusListeners.erase(it, _statusListeners.end());
        didUnregisterListener();
    }
}

void AnimationLocalStatusListeners::clearStatusListeners() {
    _statusListeners.clear();
}

void AnimationLocalStatusListeners::notifyStatusListeners(AnimationStatus status) {
    auto localListeners = _statusListeners; // Copy to avoid modification during iteration
    for (const auto& listener : localListeners) {
        // TODO: 1. find_if is not verified; 2. try_catch
        // try {
            // if (std::find(_statusListeners.begin(), _statusListeners.end(), listener) != _statusListeners.end()) {
            //     listener(status);
            // }
            auto it = std::find_if(_statusListeners.begin(), _statusListeners.end(), [&listener](const AnimationStatusListener& func) {
                return &func == &listener;
            });
            if (it != _statusListeners.end()) {
                listener(status);
            }
        // } catch (const std::exception& e) {
            // Handle exception (e.g., log or report)
        // }
    }
}
}   // namespace keels