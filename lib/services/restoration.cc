#include "restoration.h"
#include "system_channels.h"

namespace keels {
// 构造函数，初始化恢复管理器并设置通道
RestorationManager::RestorationManager() {
    // TODO kFlutterMemoryAllocationsEnabled：foundation/memory_allocations.dart 适配
    // TODO maybeDispatchObjectCreation：foundation/memory_allocations.dart 适配
//    if (kFlutterMemoryAllocationsEnabled) {
//      ChangeNotifier.maybeDispatchObjectCreation(this);
//    }

    // 初始化通信通道
    InitChannels();
}

// 设置恢复系统的方法调用处理器
void RestorationManager::InitChannels() {
    SystemChannels::restoration->setMethodCallHandler(
    [this](MethodCall call) -> std::future<std::any> {
        // 调用 methodHandler，返回 std::future<void>
        auto future_void = methodHandler(std::move(call));

        // 无法直接返回 std::future<void>，需要将其包装成 std::future<std::any>
        return std::async(std::launch::async, [](std::future<void> f) -> std::any {
            f.get();  // 等待 future 完成，并丢弃结果（因为它是 void）
            return {}; // 返回一个空的 std::any（或根据需求返回其他值）
        }, std::move(future_void));
    }
);
}

// 异步方法处理
std::future<void> RestorationManager::methodHandler(MethodCall call) {
    // 使用 std::async 启动异步任务
    return std::async(std::launch::async, &RestorationManager::handleMethod, this, std::move(call));
}

// 实际处理方法
void RestorationManager::handleMethod(MethodCall call) {}

}