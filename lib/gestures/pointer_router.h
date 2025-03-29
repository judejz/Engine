#ifndef FLUTTER_LIB_GESTURES_POINTER_ROUTER_H_
#define FLUTTER_LIB_GESTURES_POINTER_ROUTER_H_

#include <unordered_map>
#include <functional>
#include <memory>
#include <map>
#include <cassert>
#include <optional>
#include <stdexcept>

#include "events.h"
#include "flutter/lib/base/matrix4.h"
#include "flutter/lib/base/ordered_map.h"

namespace keels {

// Define PointerRoute wrapper
struct PointerRoute {
public:
    PointerRoute(std::function<void(const std::shared_ptr<PointerEvent>)> route) : route(route) {
        id_ = ++gPointerRouteId;
    }
    PointerRoute(const PointerRoute& other) : route(other.route), id_(other.id_) {}

    std::function<void(const std::shared_ptr<PointerEvent>)> route;  // Actual function pointer
    
    int64_t id() const { return id_; }
    
    bool operator==(const PointerRoute& other) const { 
        return id_ == other.id_;
    }
    bool operator<(const PointerRoute& other) const {
        return id_ < other.id_;
    }

private:
    static std::atomic<int64_t> gPointerRouteId;
    int64_t id_{0};
};

class PointerRouter {
public:
    // Add route
    void addRoute(int pointer, const PointerRoute& route, std::shared_ptr<Matrix4> transform = nullptr);

    // Remove route
    void removeRoute(int pointer, const PointerRoute& route);

    // Add global route
    void addGlobalRoute(const PointerRoute& route, std::shared_ptr<Matrix4> transform = nullptr);

    // Remove global route
    void removeGlobalRoute(const PointerRoute& route);

    // Get global route count (debug mode only)
    int debugGlobalRouteCount() const;

    // Route event
    void route(const std::shared_ptr<PointerEvent> event);

private:
    // Dispatch event to route
    void _dispatch(const std::shared_ptr<PointerEvent> event, const PointerRoute& route, std::shared_ptr<Matrix4> transform);

    // Dispatch event to multiple routes
    void _dispatchEventToRoutes(
        const std::shared_ptr<PointerEvent> event,
        OrderedMap<PointerRoute, std::shared_ptr<Matrix4>>& referenceRoutes,
        OrderedMap<PointerRoute, std::shared_ptr<Matrix4>>& copiedRoutes
    );

    // Route map
    // std::map<int, OrderedMap<PointerRoute, std::shared_ptr<Matrix4>>> _routeMap;
    std::map<int, OrderedMap<PointerRoute, std::shared_ptr<Matrix4>>> _routeMap;

    // Global route list
    OrderedMap<PointerRoute, std::shared_ptr<Matrix4>> _globalRoutes;

};
} // namespace keels

#endif // FLUTTER_LIB_GESTURES_POINTER_ROUTER_H_
