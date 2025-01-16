#include "pointer_signal_resolver.h"

namespace flutter {

void PointerSignalResolver::registerCallback(const PointerSignalEvent& event, PointerSignalResolvedCallback callback) {
    // Ensure the current event is empty or the same as the incoming event
    assert(!_currentEvent.has_value() || _isSameEvent(_currentEvent.value(), event));

    // If a callback is already registered, ignore subsequent registrations
    if (_firstRegisteredCallback.has_value()) {
        return;
    }

    // Record the current event and callback
    _currentEvent = event;
    _firstRegisteredCallback = callback;
}

void PointerSignalResolver::resolve(const PointerSignalEvent& event) {
    // If no callback is registered, return immediately
    if (!_firstRegisteredCallback.has_value()) {
        assert(!_currentEvent.has_value());
        return;
    }

    // Ensure the current event is the same as the incoming event
    assert(_isSameEvent(_currentEvent.value(), event));

    if (_firstRegisteredCallback.has_value() && !_currentEvent.has_value()) {
        // Call the first registered callback
        _firstRegisteredCallback.value()(_currentEvent.value());
    } else {
        std::cerr << "Error while resolving a PointerSignalEvent. "  << std::endl;
    }

    // Reset the state
    _firstRegisteredCallback.reset();
    _currentEvent.reset();
}

bool PointerSignalResolver::_isSameEvent(const PointerSignalEvent& event1, const PointerSignalEvent& event2) const {
    // Compare if two events are the same
    return event1.pointer == event2.pointer &&
           event1.timeStamp == event2.timeStamp;
}

} // namespace flutter