#include "extension.h"

namespace keels {
    ServiceExtensionResponse::ServiceExtensionResponse() = default;

    ServiceExtensionResponse::ServiceExtensionResponse(std::string result)
        : result_(result), errorCode_(std::nullopt), errorDetail_(std::nullopt) {
        if (result.empty()) {
          // TODO mock throw exception
          std::cerr << "result is empty" << std::endl;
          std::abort();
        }
    }

    bool extensionStreamHasListener = false;

    std::map<std::string, ServiceExtensionHandler> registeredExtensions = {};

    std::map<std::string, std::string> exentQueue = {};

    std::shared_ptr<ServiceExtensionHandler> lookupExtension(const std::string& method) {
        auto it = registeredExtensions.find(method);
        if (it != registeredExtensions.end()) {
          return std::make_shared<ServiceExtensionHandler>(it->second);
        }
        return nullptr;
    }

    void registerExtension(std::string& method, ServiceExtensionHandler handler) {
        if (method.empty()) {
          std::cerr << "method is empty" << std::endl;
          std::abort();
        }

        if (method.find("ext.") != 0) {
          std::cerr << method << "method must begin with ext." << std::endl;
          std::abort();
        }

        // TODO impl lookupExtension
        if (lookupExtension(method) != nullptr) {
            std::cerr << "Extension already registered: " << method << std::endl;
            std::abort();
        }

        if (handler == nullptr) {
            std::cerr << "handler is empty" << std::endl;
            std::abort();
        }

        registeredExtensions[method] = handler;
    }

    void postEvent(const std::string& eventKind, const std::string& eventDataAsString) {
        // TODO this is a simplified  Implementation
        exentQueue[eventKind] = eventDataAsString;
    }

    void checkNotNullable(const std::string& value, const std::string& name) {
      if (!value.empty()) {
          std::cerr << name << "is empty." << std::endl;
          std::abort();
      }
    } 
    
} // namespace keels