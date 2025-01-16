#ifndef PLATFORM_DISPATCHER_H
#define PLATFORM_DISPATCHER_H

#include <functional>
#include "flutter/lib/ui/window/pointer_data_packet.h"

namespace flutter {

class PlatformDispatcher {
public:
    std::function<void(const PointerDataPacket&)> onPointerDataPacket;
    void dispatchPointerDataPacket(const PointerDataPacket& packet);
    static PlatformDispatcher& GetInstance();

private:
    PlatformDispatcher() = default;
    static PlatformDispatcher* instance;
};

} // namespace flutter

#endif // PLATFORM_DISPATCHER_H