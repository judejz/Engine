#ifndef FLUTTER_LIB_FOUNDATION_PLATFORM_H_
#define FLUTTER_LIB_FOUNDATION_PLATFORM_H_

#include <string>
#include <unordered_map>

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

    extern std::optional<TargetPlatform> debugDefaultTargetPlatformOverride_;
} // namespace keels
#endif // FLUTTER_LIB_FOUNDATION_PLATFORM_H_