#include "constants.h"

// TODO remove dart env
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

const bool kDebugMode = !kReleaseMode && !kProfileMode;

const double precisionErrorTolerance = 1e-10;

const bool kMemoryAllocations = []() {
    const char* env = std::getenv("flutter.memory_allocations");
    return env && std::string(env) == "true";
}();

const bool kFlutterMemoryAllocationsEnabled = kMemoryAllocations || kDebugMode;

bool kIsFlutterTest = []() {
    const char* env = std::getenv("FLUTTER_TEST");
    return env && std::string(env) == "true";
}();
}