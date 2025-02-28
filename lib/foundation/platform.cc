#include "platform.h"

namespace keels {
    std::optional<TargetPlatform> debugDefaultTargetPlatformOverride_ = std::nullopt;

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
        std::optional<TargetPlatform> result = std::nullopt;
        if (Platform::isAndroid()){
            result = TargetPlatform::Android;
        } else if (Platform::isIOS()) {
            result = TargetPlatform::IOS;
        } else if (Platform::isFuchsia()) {
            result = TargetPlatform::Fuchsia;
        } else if (Platform::isLinux()) {
            result = TargetPlatform::Linux;
        } else if (Platform::isMacOS()) {
            result = TargetPlatform::MacOS;
        } else if (Platform::isWindows()) {
            result = TargetPlatform::Windows;
        } else if (Platform::isOhos()) {
            result = TargetPlatform::Ohos;
        }
        
        assert([&](){
            if (std::getenv("FLUTTER_TEST") != nullptr) {
                result = TargetPlatform::Android;
            }
            return true;
        }());
        if (kDebugMode && debugDefaultTargetPlatformOverride_.has_value()) {
            result = debugDefaultTargetPlatformOverride_.value();
        }
        if (!result.has_value()) {
            // TODO replace with throw error
            std::cerr << "Unknown platform.\n"
                << Platform::getOperationSystem() << " was not recognized as a target platform. "
                << "Consider updating the list of TargetPlatforms to include this platform."
                << std::endl;
            std::abort();
        }
        return result.value();
    }

    void setDebugDefaultTargetPlatformOverride(const std::optional<TargetPlatform>& value) {
        if (!kDebugMode) {
            std::cerr << "Cannot modify debugDefaultTargetPlatformOverride in non-debug builds." << std::endl;
        }
        debugDefaultTargetPlatformOverride_ = value;
    }

    // Platform
    std::string Platform::getOperationSystem() {
        #if defined(_WIN32) || defined(_WIN64)
        return "windows";
        #elif defined(__APPLE__) && defined(__MACH__)
        return "macos";
        #elif defined(__linux__)
        return "linux";
        #elif defined(__unix__)
        return "unix";
        #elif defined(__OHOS__)
        return "ohos";
        #elif defined(__Fuchsia__)
        return "fuchsia";
        #elif defined(TARGET_OS_IOS)
        return "ios";
        #else
        return "unknown";
        #endif
    }

    bool Platform::isLinux() {
        return getOperationSystem() == "linux";
    }

    bool Platform::isMacOS() {
        return getOperationSystem() == "macos";
    }

    bool Platform::isWindows() {
        return getOperationSystem() == "windows";
    }
    
    bool Platform::isAndroid() {
        return getOperationSystem() == "android";
    }
    
    bool Platform::isIOS() {
        return getOperationSystem() == "ios";
    }
    
    bool Platform::isFuchsia() {
        return getOperationSystem() == "fuchsia";
    }
    
    bool Platform::isOhos() {
        return getOperationSystem() == "ohos";
    }
} // namespace keels
