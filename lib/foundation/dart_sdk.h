#ifndef DART_SDK_H
#define DART_SDK_H

#include <any>
#include <optional>
#include <map>
#include <string>

namespace keels {
//    template<typename K, typename V>
//    void postEvent(
//        const std::string& eventKind,
//        const std::map<K, V>& eventData,
//        const std::string& stream = "Extension"
//    ){
//        // 源码位置：dart-sdk/lib/developer/extension.dart
//        // TODO 基础方法，暂不改写
//        return;
//    }

    class Flow final {
    public:
        Flow() = default;
    };

    class Timeline final {
    public:
        static void StartSync(
            std::string name, 
            std::optional<std::map<std::string, std::any>> arguments= std::nullopt,
            std::optional<Flow> flow = std::nullopt
        );

        static void FinishSync();
    };

    class Zone {
    // TODO 不在覆盖范围，暂不实现
    // 源代码：dart-sdk/lib/async/zone.dart
    public:
        Zone() = default;
        // current;
    };


    enum class TargetPlatform {
        android,
        fuchsia,
        iOS,
        linux,
        macOS,
        windows,
        ohos
    };

    inline const std::string operatingSystem() {
#ifdef __ANDROID__
        return "android";
#elif __Fuchsia__
        return "fuchsia";
#elif __APPLE__
#include "TargetConditionals.h"
#if TARGET_OS_IPHONE
        return "ios";
#else
        return "macos";
#endif
#elif __linux__ 
        return "linux";
#elif _WIN32
        return "windows";
#else      
        return "unknown";  
#endif
    };

    const bool isAndroid = (operatingSystem() == "android");

    const bool isIOS = (operatingSystem() == "ios");

    const bool isLinux = (operatingSystem() == "linux");

    const bool isMacOS = (operatingSystem() == "macos");

    const bool isWindows = (operatingSystem() == "windows");

    const bool isFuchsia = (operatingSystem() == "fuchsia");
}

#endif // DART_SDK_H