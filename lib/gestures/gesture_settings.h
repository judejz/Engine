#ifndef FLUTTER_LIB_GESTURES_GESTURES_SETTINGS_H_
#define FLUTTER_LIB_GESTURES_GESTURES_SETTINGS_H_

#include <memory>
#include <optional>
#include <string>
#include "flutter/lib/ui/window/viewport_metrics.h"

namespace keels {

class DeviceGestureSettings {
public:
    // Default constructor
    DeviceGestureSettings(std::optional<double> touchSlop = std::nullopt);

    // Factory method from view
    static DeviceGestureSettings FromView(const flutter::ViewportMetrics& view);

    // Getters
    std::optional<double> GetTouchSlop() const { return touch_slop_; }
    std::optional<double> GetPanSlop() const;

    // Operators
    bool operator==(const DeviceGestureSettings& other) const;
    bool operator!=(const DeviceGestureSettings& other) const;

    // ToString method
    std::string toString() const;

private:
    std::optional<double> touch_slop_;
};
} // namespace keels

namespace std {
    template<>
    struct hash<keels::DeviceGestureSettings> {
        size_t operator()(const keels::DeviceGestureSettings& settings) const {
            size_t h = 23;
            if (settings.GetTouchSlop().has_value()) {
                h = h * 31 + std::hash<double>{}(settings.GetTouchSlop().value());
            }
            return h;
        }
    };
}
#endif // FLUTTER_LIB_GESTURES_GESTURES_SETTINGS_H_