#include "debug.h"

// Define global variables
std::unordered_map<int, DebugPrintCallback> callbackRegistry;
int nextId = 0; // Counter for generating unique IDs

DebugPrintWrapper debugPrint = registerDebugPrintCallback([](const std::string& message) { std::cout << message << std::endl; });
Brightness* debugBrightnessOverride = nullptr;
int* debugDoublePrecision = nullptr;
bool debugInstrumentationEnabled = false;
std::string* activeDevToolsServerAddress = nullptr;
std::string* connectedVmServiceUri = nullptr;

// Register a callback and return a wrapper
DebugPrintWrapper registerDebugPrintCallback(DebugPrintCallback callback) {
    int id = nextId++;
    callbackRegistry[id] = std::move(callback);
    return DebugPrintWrapper(callbackRegistry[id], id);
}

// Debug print throttled function
void debugPrintThrottled(const std::string& message) {
    static auto lastPrintTime = std::chrono::steady_clock::now();
    static const std::chrono::milliseconds throttleInterval(100); // 100ms 限流间隔

    auto now = std::chrono::steady_clock::now();
    if (now - lastPrintTime >= throttleInterval) {
        debugPrint.callback(message);
        lastPrintTime = now;
    }
}

// Assertion function
bool debugAssertAllFoundationVarsUnset(const std::string& reason, DebugPrintWrapper debugPrintOverride) {
    assert((debugPrint == debugPrintOverride &&
            debugBrightnessOverride == nullptr &&
            debugDoublePrecision == nullptr) && reason.c_str());
    return true;
}

// Double formatting function
std::string debugFormatDouble(double value) {
    if (debugDoublePrecision != nullptr) {
        char buffer[50];
        snprintf(buffer, sizeof(buffer), "%.*f", *debugDoublePrecision, value);
        return std::string(buffer);
    } else {
        char buffer[50];
        snprintf(buffer, sizeof(buffer), "%.1f", value);
        return std::string(buffer);
    }
}