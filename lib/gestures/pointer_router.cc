#include "pointer_router.h"
#include <iostream>

namespace keels {
std::atomic<int64_t> PointerRoute::gPointerRouteId{0};

void PointerRouter::addRoute(int pointer, const PointerRoute& route, std::shared_ptr<Matrix4> transform) {
    if (_routeMap.find(pointer) == _routeMap.end()) {
        _routeMap[pointer] = OrderedMap<PointerRoute, std::shared_ptr<Matrix4>>();
    }
    assert(!_routeMap[pointer].hasKey(route));
    _routeMap[pointer][route] = transform;
}

void PointerRouter::removeRoute(int pointer, const PointerRoute& route) {
    assert(_routeMap.find(pointer) != _routeMap.end());
    auto& routes = _routeMap[pointer];
    assert(routes.hasKey(route));
    routes.erase(route);
    if (routes.empty()) {
        _routeMap.erase(pointer);
    }
}

void PointerRouter::addGlobalRoute(const PointerRoute& route, std::shared_ptr<Matrix4> transform) {
    assert(!_globalRoutes.hasKey(route));
    _globalRoutes[route] = transform;
}

void PointerRouter::removeGlobalRoute(const PointerRoute& route) {
    assert(_globalRoutes.hasKey(route));
    _globalRoutes.erase(route);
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
    route.route(transformedEvent);
}

void PointerRouter::route(const std::shared_ptr<PointerEvent> event) {
    OrderedMap<PointerRoute, std::shared_ptr<Matrix4>> copiedRoutes;
    OrderedMap<PointerRoute, std::shared_ptr<Matrix4>> copiedGlobalRoutes;
    for (auto& [route, transform] : _globalRoutes.items()) {
        copiedGlobalRoutes[route] = transform;
    }
    auto it = _routeMap.find(event->getPointer());
    if (it != _routeMap.end()) {
        for (auto& [route, transform] : (it->second).items()) {
            copiedRoutes[route] = transform;
        }
        _dispatchEventToRoutes(event, it->second, copiedRoutes);
    }
    _dispatchEventToRoutes(event, _globalRoutes, copiedGlobalRoutes);
}

void PointerRouter::_dispatchEventToRoutes(
    const std::shared_ptr<PointerEvent> event,
    OrderedMap<PointerRoute, std::shared_ptr<Matrix4>>& referenceRoutes,
    OrderedMap<PointerRoute, std::shared_ptr<Matrix4>>& copiedRoutes
) {
    for (auto& [route, transform] : copiedRoutes.items()) {
        if (referenceRoutes.hasKey(route)) {
            _dispatch(event, route, transform);
        }
    }
}

} // namespace keels
