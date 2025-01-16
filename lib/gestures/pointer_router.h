#ifndef POINTER_ROUTER_H
#define POINTER_ROUTER_H

#include <unordered_map>
#include <functional>
#include <memory>
#include <vector>
#include <cassert>
#include <optional>
#include <stdexcept>

#include "pointer_event.h"
#include "matrix4.h"

namespace flutter {

// 定义 PointerRoute 包装器
struct PointerRoute {
    int id;  // 唯一标识符
    std::function<void(const PointerEvent&)> route;  // 实际的函数指针

    // 重载 == 运算符
    bool operator==(const PointerRoute& other) const {
        return id == other.id;
    }
};

// 自定义哈希函数
struct PointerRouteHash {
    size_t operator()(const PointerRoute& route) const {
        return std::hash<int>()(route.id);
    }
};

class PointerRouter {
public:
    // 添加路由
    void addRoute(int pointer, const PointerRoute& route, std::shared_ptr<Matrix4> transform = nullptr);

    // 移除路由
    void removeRoute(int pointer, const PointerRoute& route);

    // 添加全局路由
    void addGlobalRoute(const PointerRoute& route, std::shared_ptr<Matrix4> transform = nullptr);

    // 移除全局路由
    void removeGlobalRoute(const PointerRoute& route);

    // 获取全局路由数量（仅调试模式）
    int debugGlobalRouteCount() const;

    // 路由事件
    void route(const PointerEvent& event);

private:
    // 分发事件到路由
    void _dispatch(const PointerEvent& event, const PointerRoute& route, std::shared_ptr<Matrix4> transform);

    // 分发事件到多个路由
    void _dispatchEventToRoutes(
        const PointerEvent& event,
        const std::vector<std::pair<PointerRoute, std::shared_ptr<Matrix4>>>& routes
    );

    // 路由表
    std::unordered_map<int, std::vector<std::pair<PointerRoute, std::shared_ptr<Matrix4>>>> _routeMap;

    // 全局路由表
    std::vector<std::pair<PointerRoute, std::shared_ptr<Matrix4>>> _globalRoutes;

    // 标志位，表示是否正在分发事件
    bool _isDispatching = false;

    // 待添加的全局路由队列
    std::vector<std::pair<PointerRoute, std::shared_ptr<Matrix4>>> _pendingGlobalRoutes;
};

} // namespace flutter

#endif // POINTER_ROUTER_H