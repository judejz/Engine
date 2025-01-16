#include "pointer_router.h"
#include <iostream>  // 用于日志记录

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
        // 如果正在分发事件，则将全局路由添加到待处理队列中
        _pendingGlobalRoutes.emplace_back(route, transform);
    } else {
        // 否则直接添加全局路由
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
    std::cout << "Dispatching event with transform: " << transform.get() << std::endl;  // 调试输出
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
    // 设置标志位，表示正在分发事件
    _isDispatching = true;

    // 分发事件到路由
    auto it = _routeMap.find(event.pointer);
    if (it != _routeMap.end()) {
        _dispatchEventToRoutes(event, it->second);
    }

    // 分发事件到全局路由
    _dispatchEventToRoutes(event, _globalRoutes);

    // 清除标志位
    _isDispatching = false;

    // 处理待添加的全局路由
    for (const auto& [route, transform] : _pendingGlobalRoutes) {
        addGlobalRoute(route, transform);
    }
    _pendingGlobalRoutes.clear();
}

} // namespace flutter