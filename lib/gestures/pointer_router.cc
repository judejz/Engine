#include "pointer_router.h"
#include <iostream>

namespace flutter {

void PointerRouter::addRoute(int pointer, const PointerRoute& route, std::shared_ptr<Matrix4> transform) {
    _routeMap[pointer].emplace_back(route, transform);
}

void PointerRouter::removeRoute(int pointer, const PointerRoute& route) {
    auto& routes = _routeMap[pointer];
    for (auto it = routes.begin(); it != routes.end(); ) {
        if (it->first == route) {
            it = routes.erase(it);
            break;
        } else {
            ++it;
        }
    }
}

void PointerRouter::addGlobalRoute(const PointerRoute& route, std::shared_ptr<Matrix4> transform) {
    if (_isDispatching) {
        // If dispatching events, add the global route to the pending queue
        _pendingGlobalRoutes.emplace_back(route, transform);
    } else {
        // Otherwise, add the global route directly
        _globalRoutes.emplace_back(route, transform);
    }
}

void PointerRouter::removeGlobalRoute(const PointerRoute& route) {
    for (auto it = _globalRoutes.begin(); it != _globalRoutes.end(); ) {
        if (it->first == route) {
            it = _globalRoutes.erase(it);
            break;
        } else {
            ++it;
        }
    }
}

int PointerRouter::debugGlobalRouteCount() const {
#ifndef NDEBUG
    return static_cast<int>(_globalRoutes.size());
#else
    return -1;
#endif
}

void PointerRouter::_dispatch(const PointerEvent& event, const PointerRoute& route, std::shared_ptr<Matrix4> transform) {
    std::cout << "Dispatching event with transform: " << transform.get() << std::endl;  // Debug output
    std::shared_ptr<PointerEvent> transformedEvent = transform ? event.transformed(transform) : nullptr;
    if (transformedEvent) {
        route.route(*transformedEvent);
    } else {
        route.route(event);
    }
}

void PointerRouter::_dispatchEventToRoutes(
    const PointerEvent& event,
    const std::vector<std::pair<PointerRoute, std::shared_ptr<Matrix4>>>& routes
) {
    for (const auto& [route, transform] : routes) {
        _dispatch(event, route, transform);
    }
}

void PointerRouter::route(const PointerEvent& event) {
    // Set flag indicating that events are being dispatched
    _isDispatching = true;

    // Dispatch event to routes
    auto it = _routeMap.find(event.pointer);
    if (it != _routeMap.end()) {
        _dispatchEventToRoutes(event, it->second);
    }

    // Dispatch event to global routes
    _dispatchEventToRoutes(event, _globalRoutes);

    // Clear the flag
    _isDispatching = false;

    // Process pending global routes
    for (const auto& [route, transform] : _pendingGlobalRoutes) {
        addGlobalRoute(route, transform);
    }
    _pendingGlobalRoutes.clear();
}

} // namespace flutter