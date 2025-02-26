#ifndef FLUTTER_LIB_GESTURES_POINTER_ROUTER_H_
#define FLUTTER_LIB_GESTURES_POINTER_ROUTER_H_

#include <unordered_map>
#include <functional>
#include <memory>
#include <vector>
#include <cassert>
#include <optional>
#include <stdexcept>

#include "events.h"
#include "flutter/lib/base/matrix4.h"

namespace keels {

// Define PointerRoute wrapper
struct PointerRoute {
    int id{0};  // Unique identifier
    std::function<void(const std::shared_ptr<PointerEvent>)> route;  // Actual function pointer

    // Overload == operator
    bool operator==(const PointerRoute& other) const {
        return id == other.id;
    }
};

// Custom hash function
struct PointerRouteHash {
    size_t operator()(const PointerRoute& route) const {
        return std::hash<int>()(route.id);
    }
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
        const std::vector<std::pair<PointerRoute, std::shared_ptr<Matrix4>>>& rawRoutes,
        const std::vector<std::pair<PointerRoute, std::shared_ptr<Matrix4>>>& copyRoutes
    );

    // Route map
    std::unordered_map<int, std::vector<std::pair<PointerRoute, std::shared_ptr<Matrix4>>>> _routeMap;

    // Global route list
    std::vector<std::pair<PointerRoute, std::shared_ptr<Matrix4>>> _globalRoutes;

    // Flag indicating if events are being dispatched
    bool _isDispatching = false;

    // Pending global routes queue
    std::vector<std::pair<PointerRoute, std::shared_ptr<Matrix4>>> _pendingGlobalRoutes;
};

} // namespace keels

#endif // FLUTTER_LIB_GESTURES_POINTER_ROUTER_H_
