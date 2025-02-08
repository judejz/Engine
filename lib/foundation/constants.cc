#include "constants.h"

char* getEnv(std::string key, std::string value) {
    const char* env = std::getenv(key);
    return std::string(env);
}

// 模拟 Dart 中的kIsWeb常量
const bool kIsWeb = []() {
    const char* env = std::getenv("FLUTTER_IS_WEB");
    return env && std::string(env) == "true";
}();