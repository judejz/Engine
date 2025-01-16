#ifndef PLATFORM_DISPATCHER_H
#define PLATFORM_DISPATCHER_H

#include <functional>
#include "flutter/lib/ui/window/pointer_data_packet.h"

namespace flutter {

class PlatformDispatcher {
public:
    // 指针数据包回调
    std::function<void(const PointerDataPacket&)> onPointerDataPacket;

    // 模拟接收到指针数据包
    void dispatchPointerDataPacket(const PointerDataPacket& packet);

    // 获取单例实例
    static PlatformDispatcher& GetInstance();

private:
    // 私有构造函数，确保单例模式
    PlatformDispatcher() = default;

    // 单例实例
    static PlatformDispatcher* instance;
};

} // namespace flutter

#endif // PLATFORM_DISPATCHER_H