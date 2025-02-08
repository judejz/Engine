#include "gesture_settings.h"
#include <sstream>
#include <string>
namespace keels {

DeviceGestureSettings::DeviceGestureSettings(std::optional<double> touchSlop)
    : touch_slop_(touchSlop) {}

DeviceGestureSettings DeviceGestureSettings::FromView(const flutter::ViewportMetrics& view) {
    auto physical_touch_slop = view.physical_touch_slop;
    if (physical_touch_slop < 0) {
        return DeviceGestureSettings();
    }
    return DeviceGestureSettings(
        physical_touch_slop / view.device_pixel_ratio
    );
}

std::optional<double> DeviceGestureSettings::GetPanSlop() const {
    if (!touch_slop_.has_value()) {
        return std::nullopt;
    }
    return touch_slop_.value() * 2;
}

bool DeviceGestureSettings::operator==(const DeviceGestureSettings& other) const {
    return touch_slop_ == other.touch_slop_;
}

bool DeviceGestureSettings::operator!=(const DeviceGestureSettings& other) const {
    return !(*this == other);
}
std::string DeviceGestureSettings::toString() const {
    return "DeviceGestureSettings(touchSlop: " +
            std::to_string(touch_slop_.has_value() ? touch_slop_.value() : 0.0) +
            ")";
}
} // namespace keels