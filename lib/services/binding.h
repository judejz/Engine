#ifndef BINDING_H
#define BINDING_H

#include <memory>
#include <string>
#include <future>
#include <any>
#include <optional>
#include "hardware_keyboard.h"
#include "binary_messenger.h"
#include "restoration.h"
#include "tmpclass.h"

namespace keels {
// TODO 基类暂时设置为tmpclass， 待适配 SchedulerBinding:scheduler\binding.dart中; BindingBase：foundation\binding.dart中，
//class ServicesBinding : public BindingBase, public SchedulerBinding {
class ServicesBinding : public tmpclass {
public:
    ServicesBinding();
    virtual ~ServicesBinding();

    static ServicesBinding* getInstance();
    void initInstances() override;
    void initServiceExtensions();
    void initializationComplete() override;

    // 获取硬件键盘和二进制消息传递器
    HardwareKeyboard* getKeyboard() const;
    KeyEventManager* getKeyEventManager() const;
    BinaryMessenger* getDefaultBinaryMessenger() const;
    RestorationManager* getRestorationManager() const;
    static bool getRootIsolateToken() {
        // TODO 待适配dart源码： static ui.RootIsolateToken? get rootIsolateToken => ui.RootIsolateToken.instance;
        return true;
    }

protected:
    static std::future<void> handleSystemMessage(const std::any& systemMessage);

    void initLicenses();
    void readInitialLifecycleStateFromNativeWindow();

private:
    static ServicesBinding* instance_;
    std::unique_ptr<HardwareKeyboard> keyboard_;
    std::unique_ptr<KeyEventManager> keyEventManager_;
    std::unique_ptr<BinaryMessenger> defaultBinaryMessenger_;
    std::unique_ptr<RestorationManager> restorationManager_;


    static std::future<void> handleAccessibilityMessage(const std::any& accessibilityMessage);
    static std::future<std::string> handleLifecycleMessage(const std::optional<std::string>& message);
    static std::future<std::any> handlePlatformMessage(const MethodCall& methodCall);

    void initKeyboard();
};

class DefaultBinaryMessenger : public BinaryMessenger {
public:
    DefaultBinaryMessenger();
    // 实现 send 函数
    std::future<std::optional<ByteData>> send(const std::string& channel, std::optional<ByteData> message) override;

    // 实现 setMessageHandler 函数
    void setMessageHandler(const std::string& channel, std::optional<MessageHandler> handler) override;
};
}

#endif // BINDING_H
