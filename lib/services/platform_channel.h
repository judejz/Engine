#ifndef PLATFORM_CHANNEL_H
#define PLATFORM_CHANNEL_H

#include <string>
#include <memory>
#include <unordered_map>
#include <typeinfo>
#include <iostream>
#include <future>
#include <functional>
#include <any>
#include <map>
#include <vector>
#include <optional>


#include "binary_messenger.h"
#include "weak.h"
#include "message_codec.h"
#include "message_codecs.h" // 包含 StandardMethodCodec 的定义

namespace keels {
// 声明 kReleaseMode 常量
extern const bool kReleaseMode;

// 声明 kProfilePlatformChannels 常量
extern const bool kProfilePlatformChannels;

// 声明 shouldProfilePlatformChannels 函数
bool shouldProfilePlatformChannels();


static Expando<BinaryMessenger> profiledBinaryMessengers_("Binary Messenger Expando");


class ProfiledBinaryMessenger : public BinaryMessenger {
public:
    ProfiledBinaryMessenger(std::shared_ptr<BinaryMessenger> proxy, const std::string& channelTypeName, const std::string& codecTypeName);

    // 成员变量
    std::shared_ptr<BinaryMessenger> proxy;
    std::string channelTypeName;
    std::string codecTypeName;

    // 异步操作方法
    std::future<std::optional<ByteData>> sendWithPostfix(const std::string& channel, const std::string& postfix, std::optional<ByteData> message);

    // 发送消息
    std::future<std::optional<ByteData>> send(const std::string& channel, std::optional<ByteData> message) override;

    // 设置消息处理器
    void setMessageHandler(const std::string& channel, std::optional<MessageHandler> handler) override;
};



// _findBinaryMessenger function
std::shared_ptr<BinaryMessenger> findBinaryMessenger();


template <typename T>
class BasicMessageChannel {
public:
    // 构造函数
    BasicMessageChannel(const std::string& name, std::shared_ptr<MessageCodec<T>> codec,
    std::shared_ptr<BinaryMessenger> binaryMessenger = nullptr)
    : name(name), codec(codec), binaryMessenger_(binaryMessenger) {}

    // 公有成员变量
    std::string name;               // 通道的名称
    std::shared_ptr<MessageCodec<T>> codec;  // 消息编解码器

    // BinaryMessenger为抽象类，无法使用optional，dart源码：BinaryMessenger？
    std::shared_ptr<BinaryMessenger> getBinaryMessenger(){
        std::shared_ptr<BinaryMessenger> result = binaryMessenger_ ? binaryMessenger_ : findBinaryMessenger();
        if (shouldProfilePlatformChannels()) {
            if (profiledBinaryMessengers_[this]) {
                return std::make_shared<ProfiledBinaryMessenger>(result,
                // TODO runtimeType.toString() 在lib\core\object.dart中，待适配
                // Dart源码  result, runtimeType.toString(), codec.runtimeType.toString())
                    "", "");
            }
            return profiledBinaryMessengers_[this];
        }
        return result;
    }

    // 设置消息处理函数
    void setMessageHandler(std::function<std::future<T>(std::optional<T> message)> handler) {
        if (handler) {
            std::cout << "No handler provided" << std::endl;
        } else {

        }
    }

private:
    std::shared_ptr<BinaryMessenger> binaryMessenger_;  // 私有成员变量 BinaryMessenger
};


class MethodChannel {
public:
    MethodChannel(const std::string& name,
                  std::shared_ptr<MethodCodec> codec = std::make_shared<StandardMethodCodec>(),
                  std::shared_ptr<BinaryMessenger> binaryMessenger = nullptr);

    // 公有成员变量
    std::string name;
    std::shared_ptr<MethodCodec> codec; // 使用智能指针存储 MethodCodec

    std::shared_ptr<BinaryMessenger> getBinaryMessenger();

    void setMethodCallHandler(std::function<std::future<std::any>(MethodCall)> handler);

    std::future<std::shared_ptr<ByteData>> handleAsMethodCall(
        std::optional<ByteData> message,
        std::function<std::future<std::any>(MethodCall)> handler);

    template <typename T>
    std::future<std::shared_ptr<T>> _invokeMethod(
        const std::string& method, bool missingOk, const std::any& arguments = {}){
		MethodCall methodCall(method, arguments);
		auto input = codec->encodeMethodCall(methodCall);
		if (shouldProfilePlatformChannels()) {
		    // TODO 不支持rtti,编译时dynamic_cast不让用，先在BinaryMessenger中实现sendWithPostfix
//			auto profiledMessenger = std::dynamic_pointer_cast<ProfiledBinaryMessenger>(binaryMessenger_);
			auto profiledMessenger = binaryMessenger_;
			if (profiledMessenger) {
				return std::async(std::launch::async, [=]() {
					auto result = profiledMessenger->sendWithPostfix(name, "#" + method, input);
					auto resultValue = result.get();  // 获取 std::optional<ByteData>
					if (resultValue.has_value()) {
						return std::make_shared<T>();
					} else {
						return std::shared_ptr<T>(nullptr);
					}
				});
			}
		}
		// 默认发送消息的情况，使用 std::async 模拟回调
		return std::async(std::launch::async, [=]() {
			auto result = binaryMessenger_->send(name, input);
			auto resultValue = result.get();  // 获取 std::optional<ByteData>
			if (resultValue.has_value()) {
				return std::make_shared<T>();
			} else {
				return std::shared_ptr<T>(nullptr);
			}
		});
	}

    template <typename T>
    std::future<std::shared_ptr<T>> invokeMethod(const std::string& method, const std::any& arguments = {}){
        return _invokeMethod<T>(method, false, arguments);
    }

    template <typename K, typename V>
    std::future<std::shared_ptr<std::map<K, V>>> invokeMapMethod(const std::string& method, const std::any& arguments = {}){
	   auto future = invokeMethod<std::map<std::string, std::any>>(method, arguments);
		// 使用 std::async 来模拟 then()
		return std::async(std::launch::async, [future = std::move(future)]() mutable -> std::shared_ptr<std::map<K, V>> {
			auto result = future.get();
			// 如果 result 存在，则进行转换
			if (result) {
				auto newMap = std::make_shared<std::map<K, V>>();
				for (const auto& entry : *result) {
					newMap->insert({static_cast<K>(entry.first), std::any_cast<V>(entry.second)});
				}
				return newMap;
			}
			return nullptr;
		});
	}

private:
    std::shared_ptr<BinaryMessenger> binaryMessenger_;
};


class OptionalMethodChannel : public MethodChannel {
public:
    OptionalMethodChannel(const std::string& name,
                          std::shared_ptr<MethodCodec> codec = std::make_shared<StandardMethodCodec>(),
                          std::shared_ptr<BinaryMessenger> binaryMessenger = nullptr)
        : MethodChannel(name, codec, binaryMessenger) {}

    // 重写 invokeMethod，忽略缺失插件
    template <typename T>
    std::future<std::shared_ptr<T>> invokeMethod(const std::string& method, const std::any& arguments = {});
};
}

#endif // PLATFORM_CHANNEL_H

