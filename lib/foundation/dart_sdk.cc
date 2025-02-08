#include "dart_sdk.h"

namespace keels {
    void Timeline::StartSync(
        std::string name, 
        std::optional<std::map<std::string, std::any>> arguments,
        std::optional<Flow> flow
    ) {
        // 源码位置：dart-sdk/lib/developer/timeline.dart
        // TODO 基础方法，暂不改写
        return;
    }

    void Timeline::FinishSync() {
        // 源码位置：dart-sdk/lib/developer/timeline.dart
        // TODO 基础方法，暂不改写
        return;
    }
}

// namespace Platform {
//     std::string operatingSystem() {
// #ifdef __ANDROID__
//         return "android";
// #elif __Fuchsia__
//         return "fuchsia";
// #elif __APPLE__
// #include "TargetConditionals.h"
// #if TARGET_OS_IPHONE
//         return "ios";
// #else
//         return "macos";
// #elif __linux__ 
//         return "linux";
// #elif _WIN32
//         return "windows";
// #else      
//         return "unknown";  
// #endif
//     }

//     inline const bool isAndroid = (operatingSystem() == "android");

//     const bool isIOS = (operatingSystem() == "ios");

//     const bool isLinux = (operatingSystem() == "linux");

//     const bool isMacOS = (operatingSystem() == "macos");

//     const bool isWindows = (operatingSystem() == "windows");

//     const bool isFuchsia = (operatingSystem() == "fuchsia");
// }