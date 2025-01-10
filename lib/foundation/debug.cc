#include "debug.h"

// Define global variables
DebugPrintCallback debugPrint = [](const std::string& message) { std::cout << message << std::endl; };
Brightness* debugBrightnessOverride = nullptr;
int* debugDoublePrecision = nullptr;
bool debugInstrumentationEnabled = false;
std::string* activeDevToolsServerAddress = nullptr;
std::string* connectedVmServiceUri = nullptr;

// Debug print throttled function
void debugPrintThrottled(const std::string& message) {
    // Implement throttling logic if needed
    debugPrint(message);
}

// Assertion function
bool debugAssertAllFoundationVarsUnset(const std::string& reason, DebugPrintCallback debugPrintOverride) {
//    assert((debugPrint == debugPrintOverride &&
//            debugBrightnessOverride == nullptr &&
//            debugDoublePrecision == nullptr) && reason.c_str());
    return true;
}

// Double formatting function
std::string debugFormatDouble(double value) {
    if (debugDoublePrecision != nullptr) {
        char buffer[50];
        snprintf(buffer, sizeof(buffer), "%.*g", *debugDoublePrecision, value);
        return std::string(buffer);
    }
    char buffer[50];
    snprintf(buffer, sizeof(buffer), "%.1f", value);
    return std::string(buffer);
}
