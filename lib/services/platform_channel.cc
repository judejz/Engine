#include "platform_channel.h"
#include "binding.h"
#include <iostream>  // 只在源文件中包含

namespace keels {
// TODO 待适配， foundation/contants.dart 的 kReleaseMode
const bool kReleaseMode = false;

const bool kProfilePlatformChannels = false;

bool debugProfilePlatformChannels = false;

bool shouldProfilePlatformChannels() {
    return kProfilePlatformChannels || (!kReleaseMode && debugProfilePlatformChannels);
}

ProfiledBinaryMessenger::ProfiledBinaryMessenger(std::shared_ptr<BinaryMessenger> proxy, const std::string& channelTypeName, const std::string& codecTypeName)
    : proxy(proxy), channelTypeName(channelTypeName), codecTypeName(codecTypeName) {}

std::future<std::optional<ByteData>> ProfiledBinaryMessenger::sendWithPostfix(
    const std::string& channel, const std::string& postfix, std::optional<ByteData> message) {
	return std::async(std::launch::async, [channel, postfix, message]() {
        return message ? std::optional<ByteData>(message.value()) : std::optional<ByteData>{};
    });
}

std::future<std::optional<ByteData>> ProfiledBinaryMessenger::send(const std::string& channel, std::optional<ByteData> message) {
    return sendWithPostfix(channel, "", message);
}

void ProfiledBinaryMessenger::setMessageHandler(const std::string& channel, std::optional<MessageHandler> handler) {
    if (handler) {
        proxy->setMessageHandler(channel, *handler);
    } else {
        proxy->setMessageHandler(channel, nullptr);
    }
}

// TODO 后续适配为 foundation\constans.dart
const bool kIsWeb = false;


std::shared_ptr<BinaryMessenger> findBinaryMessenger() {
    if (!kIsWeb && ServicesBinding::getRootIsolateToken()){

    } else {
        ServicesBinding* servicesBinding = ServicesBinding::getInstance();
        BinaryMessenger* messenger = servicesBinding->getDefaultBinaryMessenger();
        if (messenger) {
            return std::shared_ptr<BinaryMessenger>(messenger);
        }
    }
    return nullptr;
}


MethodChannel::MethodChannel(const std::string& name, std::shared_ptr<MethodCodec> codec,
                             std::shared_ptr<BinaryMessenger> binaryMessenger)
    : name(name), codec(codec), binaryMessenger_(binaryMessenger) {}

std::shared_ptr<BinaryMessenger> MethodChannel::getBinaryMessenger() {
    std::shared_ptr<BinaryMessenger> result = binaryMessenger_ ? binaryMessenger_ : findBinaryMessenger();
    if (shouldProfilePlatformChannels()) {
        if (profiledBinaryMessengers_[this]) {
            return std::make_shared<ProfiledBinaryMessenger>(result,
            // TODO runtimeType.toString() 在object.dart中，待适配
            // Dart源码  result, runtimeType.toString(), codec.runtimeType.toString())
                "", "");
        }
	return std::shared_ptr<BinaryMessenger>(profiledBinaryMessengers_[this]);
    }
    return result;
}

void MethodChannel::setMethodCallHandler(std::function<std::future<std::any>(MethodCall)> handler) {
    // TODO 待适配 || BindingBase.debugBindingType() != null,位于foundation\binding.dart
    if (!binaryMessenger_)  {
        std::cout << "invalid BinaryMessenger";
    }
	binaryMessenger_->setMessageHandler(name,
    	handler ? [this, handler](std::optional<ByteData> message) -> std::future<std::optional<ByteData>> {
        	handleAsMethodCall(message, handler);
        	return std::async(std::launch::deferred, []() {
            	return std::optional<ByteData>();
        	});
    	} : std::optional<MessageHandler>()
    );
}

std::future<std::shared_ptr<ByteData>> MethodChannel::handleAsMethodCall(
    std::optional<ByteData> message,
    std::function<std::future<std::any>(MethodCall)> handler) {

    std::shared_ptr<ByteData> result = std::make_shared<ByteData>();

    return std::async(std::launch::async, [result]() {
        return result;
    });
}


template <typename T>
std::future<std::shared_ptr<T>> OptionalMethodChannel::invokeMethod(const std::string& method, const std::any& arguments) {
    return _invokeMethod<T>(method, true, arguments);
}
}