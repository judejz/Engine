#ifndef FLUTTER_LIB_GESTURES_CONVERTER_H_
#define FLUTTER_LIB_GESTURES_CONVERTER_H_

#include <functional>
#include <optional>
#include "constants.h"
#include "events.h"
#include "flutter/lib/ui/pointer.h"

namespace keels {
using DevicePixelRatioGetter = std::function<std::optional<double>(int32_t viewId)>;

class PointerEventConverter final {
public:
    PointerEventConverter() = delete;
    
    static std::vector<std::unique_ptr<PointerEvent>> expand(
        const std::vector<std::shared_ptr<PointerData>>& data,
        const DevicePixelRatioGetter& devicePixelRatioForView);

private:
    static double toLogicalPixels(double physicalPixels, double devicePixelRatio);
};
} // namespace keels
#endif  // FLUTTER_LIB_GESTURES_CONVERTER_H_