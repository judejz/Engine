#ifndef FLUTTER_LIB_GESTURES_POINTER_SIGNAL_RESOLVER_H_
#define FLUTTER_LIB_GESTURES_POINTER_SIGNAL_RESOLVER_H_

#include <functional>
#include <memory>
#include <optional>
#include <cassert>

#include "events.h"

namespace keels {

/// Callback function type for handling PointerSignalEvent
using PointerSignalResolvedCallback = std::function<void(const std::shared_ptr<PointerSignalEvent>)>;
/// Check if two events are the same
bool _isSameEvent(std::shared_ptr<PointerSignalEvent> event1, std::shared_ptr<PointerSignalEvent> event2);

/// Used to resolve contention among multiple listeners for PointerSignalEvent.
/// Similar to the PointerSignalResolver class in Dart.
class PointerSignalResolver {
public:
    PointerSignalResolver() = default;

    /// Register interest in handling [event].
    /// If a callback is already registered, ignore subsequent registrations.
    void registerCallback(std::shared_ptr<PointerSignalEvent> event, std::shared_ptr<PointerSignalResolvedCallback> callback);

    /// Resolve the event by calling the first registered callback (if any).
    void resolve(std::shared_ptr<PointerSignalEvent> event);

private:
    std::shared_ptr<PointerSignalResolvedCallback> _firstRegisteredCallback;
    std::shared_ptr<PointerSignalEvent> _currentEvent;
};

} // namespace keels

#endif // FLUTTER_LIB_GESTURES_POINTER_SIGNAL_RESOLVER_H_