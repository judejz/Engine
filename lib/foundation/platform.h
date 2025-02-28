#ifndef FLUTTER_LIB_FOUNDATION_PLATFORM_H_
#define FLUTTER_LIB_FOUNDATION_PLATFORM_H_

#include "constants.h"

#include <string>
#include <unordered_map>
#include <iostream>
#include <cassert>
#include <optional>

namespace keels {
    enum class TargetPlatform {
        // Android: <https://www.android.com/>
        Android,

        // Fuchsia: <https://fuchsia.dev/fuchsia-src/concepts>
        Fuchsia,

        // iOS: <https://www.apple.com/ios/>
        IOS,

        // Linux: <https://www.linux.org>
        Linux,

        // macOS: <https://www.apple.com/macos>
        MacOS,

        // Windows: <https://www.windows.com>
        Windows,

        // Ohos
        Ohos,
    };

    extern std::unordered_map<TargetPlatform, std::string> targetPlatformName;

    std::string targetPlatformToString(TargetPlatform platform);

    TargetPlatform getDefaultTargetPlatform();

    std::string getOperationSystem();

    extern std::optional<TargetPlatform> debugDefaultTargetPlatformOverride_;

    void setDebugDefaultTargetPlatformOverride();

    class Platform {
    public:
        static std::string getOperationSystem();

        static bool isLinux();
        static bool isMacOS();
        static bool isWindows();
        static bool isAndroid();
        static bool isIOS();
        static bool isFuchsia();
        static bool isOhos();
    };
} // namespace keels
#endif // FLUTTER_LIB_FOUNDATION_PLATFORM_H_