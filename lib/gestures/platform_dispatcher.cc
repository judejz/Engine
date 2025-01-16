#include "platform_dispatcher.h"

namespace flutter {

// 初始化单例实例
PlatformDispatcher* PlatformDispatcher::instance = nullptr;

void PlatformDispatcher::dispatchPointerDataPacket(const PointerDataPacket& packet) {
    if (onPointerDataPacket) {
        onPointerDataPacket(packet);
    }
}

PlatformDispatcher& PlatformDispatcher::GetInstance() {
    if (!instance) {
        instance = new PlatformDispatcher();
    }
    return *instance;
}

} // namespace flutter