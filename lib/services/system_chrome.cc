#include "system_chrome.h"
#include <iostream>
#include <functional>

namespace keels {
// 初始化静态成员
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
    return false;  // 默认总是返回 false
}

void SystemChrome::setSystemUIOverlayStyle(const SystemUiOverlayStyle& style) {
    if (pendingStyle.has_value()) {
        // 如果待处理样式已存在，则直接更新
        pendingStyle = style;
        return;
    }

    if (latestStyle == style) {
        // 如果当前样式已经与最新样式相同，则不做处理
        return;
    }

    pendingStyle = style;

    // 模拟微任务处理
    // 这里可以通过定时器或其他机制模拟微任务队列
    std::function<void()> task = []() {
        pendingStyle = std::nullopt;
        // 这里可以添加实际的样式应用代码
        std::cout << "系统 UI 样式已应用" << std::endl;
    };

    // 执行微任务
    task();
}

SystemUiOverlayStyle SystemChrome::getLatestStyle() {
    return latestStyle.value_or(SystemUiOverlayStyle());
}
}