#ifndef FLUTTER_LIB_SERVICES_BINDING_H
#define FLUTTER_LIB_SERVICES_BINDING_H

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
    virtual ~ServicesBinding() = default;

    static ServicesBinding* getInstance();
    void initInstances() override;
    void initServiceExtensions();
    void initializationComplete() override;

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

    // [TODO] below virtual interface are used in subclass of PaintingBinding
    virtual void evict(const std::string& asset) {}
    virtual void handleMemoryPressure() {}
    virtual std::future<void> handleSystemMessage(const std::string& systemMessage) { return std::async(std::launch::async, []() {}); }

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
    std::future<std::optional<ByteData>> send(const std::string& channel, std::optional<ByteData> message) override;

    void setMessageHandler(const std::string& channel, std::optional<MessageHandler> handler) override;
};
}

#endif // FLUTTER_LIB_SERVICES_BINDING_H
