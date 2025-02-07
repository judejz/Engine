#ifndef RESTORATION_H
#define RESTORATION_H

#include <memory>
#include <functional>
#include <future>
#include "message_codec.h"

namespace keels {

// 定义 RestorationManager 类
class RestorationManager {
public:
    // 构造函数，初始化恢复管理器并设置通道
    RestorationManager();

    // 设置恢复系统的方法调用处理器
    void InitChannels();

    // 异步方法
    std::future<void> methodHandler(MethodCall call);

private:
    // 处理方法
    void handleMethod(MethodCall call);
};
}

#endif  // RESTORATION_H
