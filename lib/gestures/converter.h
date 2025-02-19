#ifndef FLUTTER_LIB_GESTURES_CONVERTER_H_
#define FLUTTER_LIB_GESTURES_CONVERTER_H_

#include <functional>
#include <optional>
#include "constants.h"
#include "events.h"
#include "flutter/lib/ui/pointer.h"

namespace keels {
/// Signature for a callback that returns the device pixel ratio of a
/// [FlutterView] identified by the provided `viewId`.
///
/// Returns null if no view with the provided ID exists.
using DevicePixelRatioGetter = std::function<std::optional<double>(int32_t viewId)>;

/// Converts from engine pointer data to framework pointer events.
///
/// This takes [PointerDataPacket] objects, as received from the engine via
/// [dart:ui.PlatformDispatcher.onPointerDataPacket], and converts them to
/// [PointerEvent] objects.
class PointerEventConverter final {
public:
    PointerEventConverter() = delete;
    /// Expand the given packet of pointer data into a sequence of framework
    /// pointer events.
    ///
    /// The `devicePixelRatioForView` is used to obtain the device pixel ratio for
    /// the view a particular event occurred in to convert its data from physical
    /// coordinates to logical pixels. See the discussion at [PointerEvent] for
    /// more details on the [PointerEvent] coordinate space.
    static std::vector<std::unique_ptr<PointerEvent>> expand(
        const std::vector<std::shared_ptr<PointerData>>& data,
        const DevicePixelRatioGetter& devicePixelRatioForView);

private:
    static double toLogicalPixels(double physicalPixels, double devicePixelRatio);
};
} // namespace keels
#endif  // FLUTTER_LIB_GESTURES_CONVERTER_H_