#include "pointer_router.h"
#include <iostream>

namespace keels {

void PointerRouter::addRoute(int pointer, const PointerRoute& route, std::shared_ptr<Matrix4> transform) {
    _routeMap[pointer].emplace_back(route, transform);
}

void PointerRouter::removeRoute(int pointer, const PointerRoute& route) {
    auto& routes = _routeMap[pointer];
    for (auto it = routes.begin(); it != routes.end(); ) {
        if (it->first == route) {
            it = routes.erase(it);
            continue;
        }
        ++it;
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
            continue;
        }
        ++it;
    }
}

int PointerRouter::debugGlobalRouteCount() const {
#ifndef NDEBUG
    return static_cast<int>(_globalRoutes.size());
#else
    return -1;
#endif
}

void PointerRouter::_dispatch(const std::shared_ptr<PointerEvent> event, const PointerRoute& route, std::shared_ptr<Matrix4> transform) {
    std::shared_ptr<PointerEvent> transformedEvent = transform ? event->transformed(transform) : event;
    std::cout << "Dispatching event to route " << route.id << std::endl;
    route.route(transformedEvent);
}

void PointerRouter::_dispatchEventToRoutes(
    const std::shared_ptr<PointerEvent> event,
    const std::vector<std::pair<PointerRoute, std::shared_ptr<Matrix4>>>& rawRoutes,
    const std::vector<std::pair<PointerRoute, std::shared_ptr<Matrix4>>>& copyRoutes
) {
    for (const auto& [route, transform] : copyRoutes) {
        for (const auto& [rawRoute, refTransform] : rawRoutes) {
            if (route.id == rawRoute.id) {
                _dispatch(event, route, transform);
            }
        }
    }   
}

void PointerRouter::route(const std::shared_ptr<PointerEvent> event) {
    // Set flag indicating that events are being dispatched
    _isDispatching = true;
    // Dispatch event to routes
    auto it = _routeMap.find(event->getPointer());
    
    if (it != _routeMap.end()) {
        auto copy = it->second;
        _dispatchEventToRoutes(event, it->second, copy);
    }

    // Dispatch event to global routes
    auto copy2 = _globalRoutes;
    _dispatchEventToRoutes(event, _globalRoutes, copy2);

    // Clear the flag
    _isDispatching = false;

    // Process pending global routes
    for (const auto& [route, transform] : _pendingGlobalRoutes) {
        addGlobalRoute(route, transform);
    }
    _pendingGlobalRoutes.clear();
}

} // namespace keels
