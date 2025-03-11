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

ServicesBinding::ServicesBinding() {
    // [TODO]
    // initInstances();
}

ServicesBinding& ServicesBinding::getInstance() {
    static std::unique_ptr<ServicesBinding> instance = nullptr;
    if (!instance) {
        instance = std::make_unique<ServicesBinding>();
        instance->initInstances();
        instance->initServiceExtensions();
        *BindingBase::checkInstance(instance);
    }
    return *instance;
}

void ServicesBinding::initInstances() {
    // [TODO]
    // instance_ = this;
    // BindingBase::initInstances();
    defaultBinaryMessenger_ = std::make_unique<CommonBinaryMessenger>();
    restorationManager_ = std::make_unique<RestorationManager>();
    initKeyboard();
    initLicenses();

    // TODO
    // SystemChannels::system->setMessageHandler([](std::optional<std::any> message) -> std::future<std::any> {
    //     if (message.has_value()) {
    //         handleSystemMessage(message.value());
    //         return std::future<std::any>{};
    //     } else {
    //         return std::async(std::launch::async, []() { return std::any(); });
    //     }
    // });
    // SystemChannels::accessibility->setMessageHandler([](std::optional<std::any> message) -> std::future<std::any> {
    //     if (message.has_value()) {
    //         handleSystemMessage(message.value());
    //         return std::future<std::any>{};
    //     } else {
    //         return std::async(std::launch::async, []() { return std::any(); });
    //     }
    // });
    SystemChannels::lifecycle->setMessageHandler(handleLifecycleMessage);
    SystemChannels::platform->setMethodCallHandler(handlePlatformMessage);

    TextInput::ensureInitialized();
    readInitialLifecycleStateFromNativeWindow();
    initializationComplete();
}

void ServicesBinding::initServiceExtensions() {
    // TODO 待适配foundation中的binding.dart
    BindingBase::initServiceExtensions();
}

void ServicesBinding::initializationComplete() {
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

std::future<void> ServicesBinding::handleSystemMessage(const std::string& systemMessage) {
    return std::async(std::launch::async, []() {});
}

Future<void> ServicesBinding::handleSystemMessage(const std::map<std::string, std::string>& systemMessage) {
    return Future<void>::value().then<void>([&]() {
        auto it = systemMessage.find("type");
        if (it != systemMessage.end() && it->second == "memoryPressure") {
            handleMemoryPressure();
        }
    });
}

void handleAccessibilityMsg(const std::any& accessibilityMessage) {
    auto message = std::any_cast<std::string>(accessibilityMessage);
    std::cout << "Received message: " << message << std::endl;
}

std::future<void> ServicesBinding::handleAccessibilityMessage(const std::any& accessibilityMessage) {
    return std::async(std::launch::async, handleAccessibilityMsg, accessibilityMessage);

}

std::future<std::string> ServicesBinding::handleLifecycleMessage(const std::optional<std::string>& message) {
    return std::async(std::launch::async, [message]() -> std::string {
        if (message.has_value()) {
            return message.value();
        } else {
            return std::string();
        }
    });
}

std::future<std::any> ServicesBinding::handlePlatformMessage(const MethodCall& methodCall) {
    return std::async(std::launch::async, [methodCall]() -> std::any {
        return std::any();
    });
}

DefaultBinaryMessenger::DefaultBinaryMessenger() {}

std::future<std::optional<ByteData>> DefaultBinaryMessenger::send(
    const std::string& channel, std::optional<ByteData> message) {
    // TODO 待适配lib\async\future.dart 和ui\platform_dispatcher.dart
    return std::future<std::optional<ByteData>>{};
}

void DefaultBinaryMessenger::setMessageHandler(
    const std::string& channel,
    std::optional<MessageHandler> handler) {

    if (!handler) {
        std::cout << "Handler is null, no action taken." << std::endl;
    } else {
        // TODO 适配 ui\channel_buffers.dart
    }
}
}