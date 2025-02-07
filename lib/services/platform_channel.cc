#include "platform_channel.h"
#include "binding.h"
#include <iostream>  // 只在源文件中包含

namespace keels {
// TODO 待适配， foundation/contants.dart 的 kReleaseMode
const bool kReleaseMode = false; // 调试模式

// 定义 kProfilePlatformChannels 常量
const bool kProfilePlatformChannels = false;

// 定义 debugProfilePlatformChannels 变量
bool debugProfilePlatformChannels = false;

// 实现 shouldProfilePlatformChannels 函数
bool shouldProfilePlatformChannels() {
    return kProfilePlatformChannels || (!kReleaseMode && debugProfilePlatformChannels);
}


// 构造函数实现
ProfiledBinaryMessenger::ProfiledBinaryMessenger(std::shared_ptr<BinaryMessenger> proxy, const std::string& channelTypeName, const std::string& codecTypeName)
    : proxy(proxy), channelTypeName(channelTypeName), codecTypeName(codecTypeName) {}

// sendWithPostfix 实现（返回 std::future，表示异步操作）
std::future<std::optional<ByteData>> ProfiledBinaryMessenger::sendWithPostfix(
    const std::string& channel, const std::string& postfix, std::optional<ByteData> message) {
    // 假设这里做了异步的处理
	return std::async(std::launch::async, [channel, postfix, message]() {
        // 模拟处理逻辑，直接返回 std::optional<ByteData>
        return message ? std::optional<ByteData>(message.value()) : std::optional<ByteData>{};
    });
}

// send 实现（返回 std::future，表示异步操作）
std::future<std::optional<ByteData>> ProfiledBinaryMessenger::send(const std::string& channel, std::optional<ByteData> message) {
    // 调用 sendWithPostfix，返回异步任务的结果
    return sendWithPostfix(channel, "", message);
}

// setMessageHandler 实现
void ProfiledBinaryMessenger::setMessageHandler(const std::string& channel, std::optional<MessageHandler> handler) {
    if (handler) {
        proxy->setMessageHandler(channel, *handler);  // 解引用 optional
    } else {
        // 处理 handler 为空的情况（例如，可能要移除 handler）
        proxy->setMessageHandler(channel, nullptr);  // 或者其他合适的操作
    }
}

// TODO 后续适配为 foundation\constans.dart
const bool kIsWeb = false;


// dart返回的抽象类，C++不支持，使用智能指针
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


// ==============MethodChannel================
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
        std::cout << "无效的 BinaryMessenger";
    }
	binaryMessenger_->setMessageHandler(
		name,
    	handler ? [this, handler](std::optional<ByteData> message) -> std::future<std::optional<ByteData>> {
        	handleAsMethodCall(message, handler);
        	return std::async(std::launch::deferred, []() {
            	return std::optional<ByteData>();  // 返回空的 optional<ByteData>
        	});
    	} : std::optional<MessageHandler>()
);

}

std::future<std::shared_ptr<ByteData>> MethodChannel::handleAsMethodCall(
    std::optional<ByteData> message,
    std::function<std::future<std::any>(MethodCall)> handler) {

    // 假设你在这里做了一些处理...

    std::shared_ptr<ByteData> result = std::make_shared<ByteData>();  // 创建结果对象

    // 返回一个包含该结果的future
    return std::async(std::launch::async, [result]() {
        return result;
    });
}


// ==============OptionalMethodChannel================
// 重写 invokeMethod，增加 missingOk 功能
template <typename T>
std::future<std::shared_ptr<T>> OptionalMethodChannel::invokeMethod(const std::string& method, const std::any& arguments) {
    // 调用基类的 _invokeMethod，并设置 missingOk 为 true
    return _invokeMethod<T>(method, true, arguments);
}
}