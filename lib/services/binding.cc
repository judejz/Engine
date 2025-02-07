#include <iostream>
#include <thread>
#include <chrono>
#include <future>
#include <memory>

#include "binding.h"
#include "binary_messenger.h"
#include "restoration.h"
#include "text_input.h"
#include "system_channels.h"

namespace keels {
#include "hardware_keyboard.h"
ServicesBinding* ServicesBinding::instance_ = nullptr;

ServicesBinding::ServicesBinding() {
    initInstances();
}

ServicesBinding::~ServicesBinding() = default;

ServicesBinding* ServicesBinding::getInstance() {
    // TODO 直接调用 foundation\binding.dart中  BindingBase.checkInstance(_instance)
    return instance_;
}

void ServicesBinding::initInstances() {
    instance_ = this;
    defaultBinaryMessenger_ = std::make_unique<CommonBinaryMessenger>(); // 直接创建 BinaryMessenger
    restorationManager_ = std::make_unique<RestorationManager>();  // 直接创建 RestorationManager
    initKeyboard();
    initLicenses();

    SystemChannels::system->setMessageHandler([](std::optional<std::any> message) -> std::future<std::any> {
        if (message.has_value()) {
            handleSystemMessage(message.value());
            return std::future<std::any>{};
        } else {
            // 如果没有消息，返回一个空的 future
            return std::async(std::launch::async, []() { return std::any(); });
        }
    });


    SystemChannels::accessibility->setMessageHandler([](std::optional<std::any> message) -> std::future<std::any> {
        if (message.has_value()) {
            handleSystemMessage(message.value());
            return std::future<std::any>{};
        } else {
            // 如果没有消息，返回一个空的 future
            return std::async(std::launch::async, []() { return std::any(); });
        }
    });
    SystemChannels::lifecycle->setMessageHandler(handleLifecycleMessage);
    SystemChannels::platform->setMethodCallHandler(handlePlatformMessage);

    TextInput::ensureInitialized();
    readInitialLifecycleStateFromNativeWindow();
    initializationComplete();
}

void ServicesBinding::initServiceExtensions() {
    // TODO 待适配foundation中的binding.dart
}

void ServicesBinding::initializationComplete() {
    // 系统初始化完成的占位符
    SystemChannels::platform->invokeMethod<bool>("System.initializationComplete");
}

HardwareKeyboard* ServicesBinding::getKeyboard() const {
    return keyboard_.get();
}

KeyEventManager* ServicesBinding::getKeyEventManager() const {
    return keyEventManager_.get();
}

BinaryMessenger* ServicesBinding::getDefaultBinaryMessenger() const {
    return defaultBinaryMessenger_.get();
}

RestorationManager* ServicesBinding::getRestorationManager() const {
    return restorationManager_.get();
}

void ServicesBinding::initLicenses() {
    // TODO 适配foundation\licenses.dart
    // LicenseRegistry.addLicense(_addLicenses);
}

void ServicesBinding::readInitialLifecycleStateFromNativeWindow() {
    // TODO lifecycleState:scheduler\binding.dart中，platformDispatcher：foundation\binding.dart中，待适配
    handleLifecycleMessage("todo");
}


void ServicesBinding::initKeyboard() {
    // TODO 编译报错，找不到KeyEventManager构造器，暂未解决，待整改
//    keyboard_ = std::make_unique<HardwareKeyboard>();
//    auto rawKeyboard = RawKeyboard::getInstance();
//    keyEventManager_ = KeyEventManager(keyboard_, rawKeyboard);
    // TODO 同步键盘状态（待实现） _keyboard.syncKeyboardState().then((_) {}
    keyboard_->syncKeyboardState();
}

// 重写父类的 handleSystemMessage 方法
std::future<void> handleSystemMessage(const std::any& systemMessage) {
    return std::async(std::launch::async, []() {});
}

void handleAccessibilityMsg(const std::any& accessibilityMessage) {
    auto message = std::any_cast<std::string>(accessibilityMessage);
    std::cout << "Received message: " << message << std::endl;
}

std::future<void> handleAccessibilityMessage(const std::any& accessibilityMessage) {
    return std::async(std::launch::async, handleAccessibilityMsg, accessibilityMessage);

}

std::future<std::optional<std::string>> handleLifecycleMessage(const std::optional<std::string>& message) {
    return std::async(std::launch::async, [message]() -> std::optional<std::string> {
        return std::nullopt;
    });
}

std::future<std::any> handlePlatformMessage(const MethodCall& methodCall) {
    return std::async(std::launch::async, [methodCall]() -> std::any {
        return std::any();
    });
}



// 模拟发送消息的操作
DefaultBinaryMessenger::DefaultBinaryMessenger() {
    // 构造函数中可以初始化一些资源
}

std::future<std::optional<ByteData>> DefaultBinaryMessenger::send(
    const std::string& channel, std::optional<ByteData> message) {
    // TODO 待适配lib\async\future.dart 和ui\platform_dispatcher.dart
    return std::future<std::optional<ByteData>>{};
}

void DefaultBinaryMessenger::setMessageHandler(
    const std::string& channel,
    std::optional<MessageHandler> handler) {

    // 设置消息处理器
    if (!handler) {
        // 处理null handler的情况
        std::cout << "Handler is null, no action taken." << std::endl;
    } else {
        // TODO 适配 ui\channel_buffers.dart
    }
}
}