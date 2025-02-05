#ifndef PLATFORM_DISPATCHER_H
#define PLATFORM_DISPATCHER_H

#include <functional>
#include "flutter/lib/ui/window/pointer_data_packet.h"

namespace keels {

class PlatformDispatcher {
public:
    std::function<void(const flutter::PointerDataPacket&)> onPointerDataPacket;
    void dispatchPointerDataPacket(const flutter::PointerDataPacket& packet);
    static PlatformDispatcher& GetInstance();

private:
    PlatformDispatcher() = default;
    static PlatformDispatcher* instance;
};

} // namespace keels

#endif // PLATFORM_DISPATCHER_H