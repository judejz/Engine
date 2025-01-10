#ifndef DEBUG_H
#define DEBUG_H

#include <iostream>
#include <string>
#include <chrono>
#include <functional>
#include <memory>
#include <cassert>
#include <optional> // 用于替代异常

// Define types and constants
enum class Brightness { light, dark };

using DebugPrintCallback = std::function<void(const std::string&)>;

// Declare global variables
extern DebugPrintCallback debugPrint;
extern Brightness* debugBrightnessOverride;
extern int* debugDoublePrecision;
extern bool debugInstrumentationEnabled;
extern std::string* activeDevToolsServerAddress;
extern std::string* connectedVmServiceUri;

// Declare functions
void debugPrintThrottled(const std::string& message);
bool debugAssertAllFoundationVarsUnset(const std::string& reason, DebugPrintCallback debugPrintOverride = debugPrintThrottled);

// 将模板函数的定义放在头文件中
template <typename T>
std::optional<T> debugInstrumentAction(const std::string& description, std::function<std::optional<T>()> action) {
    bool instrument = false;
    assert((instrument = debugInstrumentationEnabled, true));

    if (instrument) {
        auto start = std::chrono::high_resolution_clock::now();
        std::optional<T> result = action(); // Call the action
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed = end - start;

        if (result.has_value()) {
            debugPrint("Action \"" + description + "\" took " + std::to_string(elapsed.count()) + " seconds");
        } else {
            debugPrint("Action \"" + description + "\" failed");
        }
        return result;
    } else {
        return action(); // Call the action without instrumentation
    }
}

std::string debugFormatDouble(double value);

#endif // DEBUG_H
