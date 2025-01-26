#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <string>

std::string getEnv(const std::string& name);

// 模拟 Dart 中的kIsWeb常量
const bool kIsWeb = []() {
    const char* env = std::getenv("dart.library.js_util");
    return env && std::string(env) == "true";
}();

// 模拟 Dart 中的kReleaseMode常量
const bool kReleaseMode = []() {
    const char* env = std::getenv("dart.vm.product");
    return env && std::string(env) == "true";
}();

// 模拟 Dart 中的kProfileMode常量
const bool kProfileMode = []() {
    const char* env = std::getenv("dart.vm.profile");
    return env && std::string(env) == "true";
}();

const bool kDebugMode = !kReleaseMode && !kProfileMode;
#endif // CONSTANTS_H