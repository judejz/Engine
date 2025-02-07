#include "restoration.h"
#include "system_channels.h"

namespace keels {
RestorationManager::RestorationManager() {
    // TODO kFlutterMemoryAllocationsEnabled：foundation/memory_allocations.dart 适配
    // TODO maybeDispatchObjectCreation：foundation/memory_allocations.dart 适配
//    if (kFlutterMemoryAllocationsEnabled) {
//      ChangeNotifier.maybeDispatchObjectCreation(this);
//    }

    InitChannels();
}

void RestorationManager::InitChannels() {
    SystemChannels::restoration->setMethodCallHandler(
    [this](MethodCall call) -> std::future<std::any> {
        auto future_void = methodHandler(std::move(call));

        return std::async(std::launch::async, [](std::future<void> f) -> std::any {
            f.get();
            return {};
        }, std::move(future_void));
    }
);
}

std::future<void> RestorationManager::methodHandler(MethodCall call) {
    return std::async(std::launch::async, &RestorationManager::handleMethod, this, std::move(call));
}

void RestorationManager::handleMethod(MethodCall call) {}

}