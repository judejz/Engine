#include "platform_dispatcher.h"

namespace keels {

PlatformDispatcher* PlatformDispatcher::instance = nullptr;

void PlatformDispatcher::dispatchPointerDataPacket(const flutter::PointerDataPacket& packet) {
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

} // namespace keels