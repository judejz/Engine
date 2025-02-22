#include "flutter/lib/gestures/platform_dispatcher.h"

namespace keels {

auto PlatformDispatcher::instance = &PlatformDispatcher::GetInstance();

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
