#include "platform.h"

namespace keels {
    std::unordered_map<TargetPlatform, std::string> targetPlatformName = {
        {TargetPlatform::Android, "android"},
        {TargetPlatform::Fuchsia, "fuchsia"},
        {TargetPlatform::IOS, "iOS"},
        {TargetPlatform::Linux, "linux"},
        {TargetPlatform::MacOS, "macOS"},
        {TargetPlatform::Windows, "windows"},
        {TargetPlatform::Ohos, "ohos"}
    };

    std::string targetPlatformToString(TargetPlatform platform) {
        return targetPlatformName[platform];
    }

    TargetPlatform getDefaultTargetPlatform() {
        return TargetPlatform::Android;
    }

    std::optional<TargetPlatform> debugDefaultTargetPlatformOverride_ = std::nullopt;


} // namespace keels
