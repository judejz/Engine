#ifndef FLUTTER_LIB_FOUNDATION_DEBUG_H_
#define FLUTTER_LIB_FOUNDATION_DEBUG_H_

#include <iostream>
#include <string>
#include <chrono>
#include <functional>
#include <optional>
#include <cassert>
#include <unordered_map>
#include <memory>
#include <future>
#include "flutter/lib/ui/window.h"

#include "flutter/lib/ui/window.h"

namespace keels {
// Define types and constants
extern std::unordered_map<Brightness, std::string> brightnessName;
std::string brightnessToString(Brightness brightness);

using DebugPrintCallback = std::function<void(const std::string&)>;

// Custom wrapper for std::function with an ID
class DebugPrintWrapper {
public:
    DebugPrintWrapper() : callback(nullptr), id(-1) {} // 默认构造函数
    DebugPrintWrapper(DebugPrintCallback callback, int id)
        : callback(std::move(callback)), id(id) {}

    bool operator==(const DebugPrintWrapper& other) const {
        return id == other.id; // Compare by ID
    }

    void call(const std::string& message) const {
        if (callback) {
            callback(message);
        }
    }

    DebugPrintCallback callback;
    int id; // Unique identifier
};

// Global map to store registered callbacks
extern std::unordered_map<int, DebugPrintCallback> callbackRegistry;
extern int nextId; // Counter for generating unique IDs

// Register a callback and return a wrapper
DebugPrintWrapper registerDebugPrintCallback(DebugPrintCallback callback);

// Declare global variables
extern DebugPrintWrapper debugPrint;
extern std::shared_ptr<Brightness> debugBrightnessOverride;
extern int* debugDoublePrecision;
extern bool debugInstrumentationEnabled;
extern std::shared_ptr<std::string> activeDevToolsServerAddress;
extern std::shared_ptr<std::string> connectedVmServiceUri;

// Declare functions
void debugPrintThrottled(const std::string& message);
bool debugAssertAllFoundationVarsUnset(const std::string& reason, DebugPrintWrapper debugPrintOverride = DebugPrintWrapper(nullptr, -1));

template <typename T>
std::shared_future<std::optional<T>> debugInstrumentAction(const std::string& description, std::function<std::future<std::optional<T>>()> action) {
    if (debugInstrumentationEnabled) {
        auto start = std::chrono::high_resolution_clock::now();
        std::shared_future<std::optional<T>> future = action().share(); // Call the action
        std::optional<T> result = future.get();
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed = end - start;
        if (result.has_value()) {
            debugPrint.call("Action \"" + description + "\" took " + std::to_string(elapsed.count()) + " seconds");
        } else {
            debugPrint.call("Action \"" + description + "\" failed");
        }
        return future;
    } else {
        return action().share(); // Call the action without instrumentation
    }
}

std::string debugFormatDouble(const std::optional<double>& value);
} // namespace keels

#endif // FLUTTER_LIB_FOUNDATION_DEBUG_H_