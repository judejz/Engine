#ifndef BINARY_MESSENGER_H
#define BINARY_MESSENGER_H

#include <memory>
#include <future>
#include <optional>
#include <functional>
#include "message_codec.h"

namespace keels {
using MessageHandler = std::function<std::future<std::optional<ByteData>>(std::optional<ByteData>)>;


class BinaryMessenger {
public:

    virtual ~BinaryMessenger() = default;

    virtual std::future<std::optional<ByteData>> send(const std::string& channel, std::optional<ByteData> message) {
        std::promise<std::optional<ByteData>> promise;
        promise.set_value(std::nullopt);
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

class CommonBinaryMessenger : public BinaryMessenger {
public:
    std::future<std::optional<ByteData>> send(const std::string& channel, std::optional<ByteData> message) override{
    	return std::future<std::optional<ByteData>>{};
    };

    void setMessageHandler(const std::string& channel, std::optional<MessageHandler> handler) override {}
};
}

#endif // BINARY_MESSENGER_H
