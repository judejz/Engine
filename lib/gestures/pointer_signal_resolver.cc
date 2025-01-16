#include "pointer_signal_resolver.h"

namespace flutter {

void PointerSignalResolver::registerCallback(const PointerSignalEvent& event, PointerSignalResolvedCallback callback) {
    // 确保当前事件为空或与传入的事件相同
    assert(!_currentEvent.has_value() || _isSameEvent(_currentEvent.value(), event));

    // 如果已经注册了回调，则忽略后续注册
    if (_firstRegisteredCallback.has_value()) {
        return;
    }

    // 记录当前事件和回调
    _currentEvent = event;
    _firstRegisteredCallback = callback;
}

void PointerSignalResolver::resolve(const PointerSignalEvent& event) {
    // 如果没有注册回调，直接返回
    if (!_firstRegisteredCallback.has_value()) {
        assert(!_currentEvent.has_value());
        return;
    }

    // 确保当前事件与传入的事件相同
    assert(_isSameEvent(_currentEvent.value(), event));

    if (_firstRegisteredCallback.has_value() && !_currentEvent.has_value()) {
        // 调用第一个注册的回调
        _firstRegisteredCallback.value()(_currentEvent.value());
    } else {
        std::cerr << "Error while resolving a PointerSignalEvent. "  << std::endl;
    }

    // 重置状态
    _firstRegisteredCallback.reset();
    _currentEvent.reset();
}

bool PointerSignalResolver::_isSameEvent(const PointerSignalEvent& event1, const PointerSignalEvent& event2) const {
    // 比较两个事件是否相同
    return event1.pointer == event2.pointer &&
           event1.timeStamp == event2.timeStamp;
}

} // namespace flutter