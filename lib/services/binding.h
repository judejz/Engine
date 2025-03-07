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
#include "flutter/lib/foundation/binding.h"
#include "flutter/lib/scheduler/binding.h"
#include "flutter/lib/base/future.h"

namespace keels {
class ServicesBinding : public virtual SchedulerBinding{
public:
    ServicesBinding();
    virtual ~ServicesBinding() = default;

    static ServicesBinding& getInstance();
    void initInstances() override;
    void initServiceExtensions() override;
    void initializationComplete();

    HardwareKeyboard* getKeyboard() const;
    KeyEventManager* getKeyEventManager() const;
    virtual BinaryMessenger* getDefaultBinaryMessenger() const;
    // [TODO] createBinaryMessenger
    virtual std::shared_ptr<BinaryMessenger> createBinaryMessenger() {
        return std::make_shared<BinaryMessenger>();
    }
    RestorationManager* getRestorationManager() const;

    static bool getRootIsolateToken() {
        // TODO 待适配dart源码： static ui.RootIsolateToken? get rootIsolateToken => ui.RootIsolateToken.instance;
        return true;
    }

    virtual void evict(const std::string& asset) {}
    virtual void handleMemoryPressure() {}

protected:
    virtual std::future<void> handleSystemMessage(const std::string& systemMessage);
    virtual Future<void> handleSystemMessage(const std::map<std::string, std::string>& systemMessage);

    void initLicenses();
    void readInitialLifecycleStateFromNativeWindow();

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
