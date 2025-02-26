#ifndef EXTENSION_H
#define EXTENSION_H

#include <string>
#include <functional>
#include <map>
#include <future>
#include <iostream>
#include <memory>

#include "third_party/json/include/nlohmann/json.hpp"

namespace keels {
    // TODO simple ServiceExtensionResponse
    class ServiceExtensionResponse {
    public:
        ServiceExtensionResponse();

        ServiceExtensionResponse(std::string result);

        std::optional<std::string> result_;
        std::optional<int> errorCode_;
        std::optional<std::string> errorDetail_;
    };

    using ServiceExtensionHandler = std::function<std::future<ServiceExtensionResponse>(std::string& method, std::map<std::string, std::string>& parameters)>;

    extern bool extensionStreamHasListener;
    
    extern std::map<std::string, ServiceExtensionHandler> registeredExtensions;

    extern std::map<std::string, std::string> exentQueue;

    // TODO async
    std::shared_ptr<ServiceExtensionHandler> lookupExtension(const std::string& method);

    // TODO async
    void registerExtension(std::string& method, ServiceExtensionHandler handler);

    extern void postEvent(const std::string& eventKind, const std::string& eventDataAsString);

    extern void checkNotNullable(const std::string& value, const std::string& name);

    // TODO async
    template <typename K, typename V>
    void postEvent(
        const std::string &eventKind, 
        const std::map<K, V> &eventData, 
        const std::string& stream="Extension"
    ) {
        std::string destinationStreamKey = "__destinationStream";
        std::vector<std::string> protectedStreams = {
          "VM", "Isolate", "Debug", "GC", "_Echo", "HeapSnapshot", "Logging", "Timeline", "Profiler"
        };
        if (std::find(protectedStreams.begin(), protectedStreams.end(), stream) != protectedStreams.end()) {
            std::cerr << "stream: Cannot be a protected stream." << std::endl;
            std::abort();
        }

        if (!stream.empty() && stream[0] == '_') {
            std::cerr << "stream: Cannot start with an underscore." << std::endl;
            std::abort();
        }

        if (!extensionStreamHasListener) {
            return;
        }

        checkNotNullable(eventKind, "eventKind");
        checkNotNullable(stream, "stream");
        
        nlohmann::json mutableEventData = eventData;
        mutableEventData[destinationStreamKey] = stream;
        std::string eventDataAsString = mutableEventData.dump();
        postEvent(eventKind, eventDataAsString);
    }
} // namespace keels

#endif // EXTENSION_H