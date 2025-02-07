#ifndef BINARY_MESSENGER_H
#define BINARY_MESSENGER_H

#include <memory>
#include <future>
#include <optional>
#include <functional>
#include "message_codec.h"

namespace keels {
// 定义 MessageHandler 类型
using MessageHandler = std::function<std::future<std::optional<ByteData>>(std::optional<ByteData>)>;


class BinaryMessenger {
public:

    // 虚析构函数
    virtual ~BinaryMessenger() = default;

    virtual std::future<std::optional<ByteData>> send(const std::string& channel, std::optional<ByteData> message) {
        // 默认实现：可以返回一个已完成的空 future
        std::promise<std::optional<ByteData>> promise;
        promise.set_value(std::nullopt); // 假设没有实际发送消息
        return promise.get_future();
    }

    virtual void setMessageHandler(const std::string& channel, std::optional<MessageHandler> handler) {}

    std::future<std::optional<ByteData>> sendWithPostfix(const std::string& channel,
    const std::string& postfix, std::optional<ByteData> message){
        return std::async(std::launch::async, [channel, postfix, message]() {
            return message ? std::optional<ByteData>(message.value()) : std::optional<ByteData>{};
        });
    };

};

// CommonBinaryMessenger 类，继承自 BinaryMessenger 并实现虚函数
class CommonBinaryMessenger : public BinaryMessenger {
public:
    // 实现 send 函数
    std::future<std::optional<ByteData>> send(const std::string& channel, std::optional<ByteData> message) override{
    	return std::future<std::optional<ByteData>>{};
    };

    // 实现 setMessageHandler 函数
    void setMessageHandler(const std::string& channel, std::optional<MessageHandler> handler) override {}
};
}

#endif // BINARY_MESSENGER_H
