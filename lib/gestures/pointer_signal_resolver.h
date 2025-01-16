#ifndef POINTER_SIGNAL_RESOLVER_H
#define POINTER_SIGNAL_RESOLVER_H

#include <functional>
#include <memory>
#include <optional>
#include <cassert>

#include "pointer_event.h"

namespace flutter {

/// Callback function type for handling PointerSignalEvent
using PointerSignalResolvedCallback = std::function<void(const PointerSignalEvent&)>;

/// Used to resolve contention among multiple listeners for PointerSignalEvent.
/// Similar to the PointerSignalResolver class in Dart.
class PointerSignalResolver {
public:
    PointerSignalResolver() = default;

    /// Register interest in handling [event].
    /// If a callback is already registered, ignore subsequent registrations.
    void registerCallback(const PointerSignalEvent& event, PointerSignalResolvedCallback callback);

    /// Resolve the event by calling the first registered callback (if any).
    void resolve(const PointerSignalEvent& event);

private:
    /// Check if two events are the same
    bool _isSameEvent(const PointerSignalEvent& event1, const PointerSignalEvent& event2) const;

    std::optional<PointerSignalResolvedCallback> _firstRegisteredCallback;
    std::optional<PointerSignalEvent> _currentEvent;
};

} // namespace flutter

#endif // POINTER_SIGNAL_RESOLVER_H