#include "system_chrome.h"
#include <iostream>
#include <functional>

namespace keels {
std::optional<SystemUiOverlayStyle> SystemChrome::pendingStyle = std::nullopt;
std::optional<SystemUiOverlayStyle> SystemChrome::latestStyle = std::nullopt;

SystemUiOverlayStyle::SystemUiOverlayStyle(
    const std::optional<Color>& systemNavigationBarColor,
    const std::optional<Color>& systemNavigationBarDividerColor,
    const std::optional<Brightness>& systemNavigationBarIconBrightness,
    const std::optional<bool>& systemNavigationBarContrastEnforced,
    const std::optional<Color>& statusBarColor,
    const std::optional<Brightness>& statusBarBrightness,
    const std::optional<Brightness>& statusBarIconBrightness,
    const std::optional<bool>& systemStatusBarContrastEnforced
)
    : systemNavigationBarColor(systemNavigationBarColor),
      systemNavigationBarDividerColor(systemNavigationBarDividerColor),
      systemNavigationBarIconBrightness(systemNavigationBarIconBrightness),
      systemNavigationBarContrastEnforced(systemNavigationBarContrastEnforced),
      statusBarColor(statusBarColor),
      statusBarBrightness(statusBarBrightness),
      statusBarIconBrightness(statusBarIconBrightness),
      systemStatusBarContrastEnforced(systemStatusBarContrastEnforced)
{}

SystemUiOverlayStyle SystemUiOverlayStyle::copyWith(
    const std::optional<Color>& newSystemNavigationBarColor,
    const std::optional<Color>& newSystemNavigationBarDividerColor,
    const std::optional<bool>& newSystemNavigationBarContrastEnforced,
    const std::optional<Color>& newStatusBarColor,
    const std::optional<Brightness>& newStatusBarBrightness,
    const std::optional<Brightness>& newStatusBarIconBrightness,
    const std::optional<bool>& newSystemStatusBarContrastEnforced,
    const std::optional<Brightness>& newSystemNavigationBarIconBrightness
) const {
    return SystemUiOverlayStyle(
        newSystemNavigationBarColor.value_or(this->systemNavigationBarColor.value_or(Color())),
        newSystemNavigationBarDividerColor.value_or(this->systemNavigationBarDividerColor.value_or(Color())),
        newSystemNavigationBarIconBrightness.value_or(this->systemNavigationBarIconBrightness.value_or(Brightness())),
        newSystemNavigationBarContrastEnforced.value_or(this->systemNavigationBarContrastEnforced.value_or(false)),
        newStatusBarColor.value_or(this->statusBarColor.value_or(Color())),
        newStatusBarBrightness.value_or(this->statusBarBrightness.value_or(Brightness())),
        newStatusBarIconBrightness.value_or(this->statusBarIconBrightness.value_or(Brightness())),
        newSystemStatusBarContrastEnforced.value_or(this->systemStatusBarContrastEnforced.value_or(false))
    );
}


bool SystemUiOverlayStyle::operator==(const SystemUiOverlayStyle& other) const {
    return false;
}

void SystemChrome::setSystemUIOverlayStyle(const SystemUiOverlayStyle& style) {
    if (pendingStyle.has_value()) {
        pendingStyle = style;
        return;
    }

    if (latestStyle == style) {
        return;
    }

    pendingStyle = style;

    std::function<void()> task = []() {
        pendingStyle = std::nullopt;
        std::cout << "The system UI style has been applied" << std::endl;
    };

    task();
}

SystemUiOverlayStyle SystemChrome::getLatestStyle() {
    return latestStyle.value_or(SystemUiOverlayStyle());
}
}