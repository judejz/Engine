#ifndef POINTER_SIGNAL_RESOLVER_H
#define POINTER_SIGNAL_RESOLVER_H

#include <functional>
#include <memory>
#include <optional>
#include <cassert>

#include "pointer_event.h"

namespace flutter {

/// 回调函数类型，用于处理 PointerSignalEvent
using PointerSignalResolvedCallback = std::function<void(const PointerSignalEvent&)>;

/// 用于解决多个监听器对 PointerSignalEvent 的争用问题。
/// 类似于 Dart 中的 PointerSignalResolver 类。
class PointerSignalResolver {
public:
    PointerSignalResolver() = default;

    /// 注册对处理 [event] 的兴趣。
    /// 如果已经注册了回调，则忽略后续注册。
    void registerCallback(const PointerSignalEvent& event, PointerSignalResolvedCallback callback);

    /// 解析事件，调用第一个注册的回调（如果有）。
    void resolve(const PointerSignalEvent& event);

private:
    /// 检查两个事件是否相同
    bool _isSameEvent(const PointerSignalEvent& event1, const PointerSignalEvent& event2) const;

    std::optional<PointerSignalResolvedCallback> _firstRegisteredCallback;
    std::optional<PointerSignalEvent> _currentEvent;
};

} // namespace flutter

#endif // POINTER_SIGNAL_RESOLVER_H