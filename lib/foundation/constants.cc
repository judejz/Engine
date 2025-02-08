#include "constants.h"

namespace keels{
const bool kIsWeb = []() {
    const char* env = std::getenv("dart.library.js_util");
    return env && std::string(env) == "true";
}();

const bool kReleaseMode = []() {
    const char* env = std::getenv("dart.vm.product");
    return env && std::string(env) == "true";
}();

const bool kProfileMode = []() {
    const char* env = std::getenv("dart.vm.profile");
    return env && std::string(env) == "true";
}();

const bool kMemoryAllocations = []() {
    const char* env = std::getenv("flutter.memory_allocations");
    return env && std::string(env) == "true";
}();

const bool kDebugMode = !kReleaseMode && !kProfileMode;

const bool kFlutterMemoryAllocationsEnabled = kMemoryAllocations || kDebugMode;
}