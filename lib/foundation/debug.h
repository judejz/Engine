#ifndef DEBUG_H
#define DEBUG_H

#include <iostream>
#include <string>
#include <chrono>
#include <functional>
#include <optional>
#include <cassert>
#include <unordered_map>

// Define types and constants
enum class Brightness { light, dark };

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
extern Brightness* debugBrightnessOverride;
extern int* debugDoublePrecision;
extern bool debugInstrumentationEnabled;
extern std::string* activeDevToolsServerAddress;
extern std::string* connectedVmServiceUri;

// Declare functions
void debugPrintThrottled(const std::string& message);
bool debugAssertAllFoundationVarsUnset(const std::string& reason, DebugPrintWrapper debugPrintOverride = DebugPrintWrapper(nullptr, -1));

// 将模板函数的定义放在头文件中
template <typename T>
std::optional<T> debugInstrumentAction(const std::string& description, std::function<std::optional<T>()> action) {
    if (debugInstrumentationEnabled) {
        auto start = std::chrono::high_resolution_clock::now();
        std::optional<T> result = action(); // Call the action
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed = end - start;
        if (result.has_value()) {
            debugPrint.call("Action \"" + description + "\" took " + std::to_string(elapsed.count()) + " seconds");
        } else {
            debugPrint.call("Action \"" + description + "\" failed");
        }
        return result;
    } else {
        return action(); // Call the action without instrumentation
    }
}

std::string debugFormatDouble(double value);

#endif // DEBUG_H