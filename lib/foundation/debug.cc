#include "debug.h"

namespace keels {
// Define global variables
std::unordered_map<int, DebugPrintCallback> callbackRegistry;
int nextId = 0; // Counter for generating unique IDs

std::unordered_map<Brightness, std::string> brightnessName = {
    {Brightness::light, "light"},
    {Brightness::dark, "dark"}
};

std::string brightnessToString(Brightness brightness) {
    return brightnessName[brightness];
}

DebugPrintWrapper debugPrintWrapper = registerDebugPrintCallback(
    [](const std::optional<std::string>& message, const std::optional<int64_t>& wrapWidth = std::nullopt) {
        if (message.has_value()) {
            std::cout << message.value() << std::endl; 
        }
    }
);
std::shared_ptr<Brightness> debugBrightnessOverride = nullptr;
int* debugDoublePrecision = nullptr;
bool debugInstrumentationEnabled = false;
std::shared_ptr<std::string> activeDevToolsServerAddress = nullptr;
std::shared_ptr<std::string> connectedVmServiceUri = nullptr;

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
        debugPrintWrapper.callback(message, std::nullopt);
        lastPrintTime = now;
    }
}

// Assertion function
bool debugAssertAllFoundationVarsUnset(const std::string& reason, DebugPrintWrapper debugPrintOverride) {
    assert((debugPrintWrapper == debugPrintOverride &&
            debugBrightnessOverride == nullptr &&
            debugDoublePrecision == nullptr) && reason.c_str());
    return true;
}

// Double formatting function
std::string debugFormatDouble(const std::optional<double>& value) {
    if (!value.has_value()) {
        return "null";
    }
    if (debugDoublePrecision != nullptr) {
        char buffer[50];
        snprintf(buffer, sizeof(buffer), "%.*f", *debugDoublePrecision, value.value());
        return std::string(buffer);
    } else {
        char buffer[50];
        snprintf(buffer, sizeof(buffer), "%.1f", value.value());
        return std::string(buffer);
    }
}
} // namespace keels