#include "pointer_signal_resolver.h"

namespace keels {

void PointerSignalResolver::registerCallback(std::shared_ptr<PointerSignalEvent> event, std::shared_ptr<PointerSignalResolvedCallback> callback) {
    // Ensure the current event is empty or the same as the incoming event
    assert(!_currentEvent || _isSameEvent(_currentEvent, event));
    // If a callback is already registered, ignore subsequent registrations
    if (_firstRegisteredCallback) {
        return;
    }

    // Record the current event and callback
    _currentEvent = event;
    _firstRegisteredCallback = callback;
}

void PointerSignalResolver::resolve(std::shared_ptr<PointerSignalEvent> event) {
    // If no callback is registered, return immediately
    if (!_firstRegisteredCallback) {
        assert(!_currentEvent);
        return;
    }

    // Ensure the current event is the same as the incoming event
    assert(_isSameEvent(_currentEvent, event));

    if (_firstRegisteredCallback && _currentEvent) {
        // Call the first registered callback
        (*_firstRegisteredCallback)(_currentEvent);
    } else {
        std::cerr << "Error while resolving a PointerSignalEvent. "  << std::endl;
    }

    // Reset the state
    _firstRegisteredCallback.reset();
    _currentEvent.reset();
}

bool _isSameEvent(std::shared_ptr<PointerSignalEvent> event1, std::shared_ptr<PointerSignalEvent> event2) {
    // Compare if two events are the same
    std::cout << "Comparing two PointerSignalEvents: " << event1->getPointer() << " and " << event2->getPointer() << std::endl;
    std::shared_ptr<PointerEvent> original1 = event1->getOriginal() ? event1->getOriginal() : event1;
    std::shared_ptr<PointerEvent> original2 = event2->getOriginal() ? event2->getOriginal() : event2;
    return original1 == original2;
}

} // namespace keels