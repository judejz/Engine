#include "converter.h"

namespace keels {
// Add `kPrimaryButton` to [buttons] when a pointer of certain devices is down.
static int64_t synthesiseDownButtons(int64_t buttons, PointerDeviceKind kind) {
    switch (kind) {
        case PointerDeviceKind::MOUSE:
        case PointerDeviceKind::TRACKPAD:
            return buttons;
        case PointerDeviceKind::TOUCH:
        case PointerDeviceKind::STYLUS:
        case PointerDeviceKind::INVERTEDSTYLUS:
        case PointerDeviceKind::UNKNOWN:
            return buttons == 0 ? kPrimaryButton : buttons;
        default:
            // throw std::runtime_error("Unreachable code");
            assert(false);
            return 0;
    }
}

std::vector<std::unique_ptr<PointerEvent>> PointerEventConverter::expand(
    const std::vector<std::shared_ptr<PointerData>>& data,
    const DevicePixelRatioGetter& devicePixelRatioForView) 
{
    std::vector<std::unique_ptr<PointerEvent>> result;
    result.reserve(data.size()); 
    
    for (const auto& datum : data) {
        if (datum->signalKind == PointerSignalKind::UNKNOWN) {
            continue;
        }
        std::optional<double> devicePixelRatio = devicePixelRatioForView(datum->viewId);
        if (devicePixelRatio == std::nullopt || devicePixelRatio.value() <=0) {
            continue;
        }
        const double ratio = devicePixelRatio.value();
        const Offset position = Offset(datum->physicalX / ratio, datum->physicalY / ratio);
        const Offset delta = Offset(datum->physicalDeltaX / ratio, datum->physicalDeltaY / ratio);
        const double radiusMinor = toLogicalPixels(datum->radiusMinor, ratio);
        const double radiusMajor = toLogicalPixels(datum->radiusMajor, ratio);
        double radiusMin = toLogicalPixels(datum->radiusMin, ratio);
        double radiusMax = toLogicalPixels(datum->radiusMax, ratio);
        const Duration timeStamp = Duration(datum->timeStamp.count());
        const PointerDeviceKind kind = datum->kind;

        switch (datum->signalKind) {
            case PointerSignalKind::NONE: {
              switch (datum->change) {
                case PointerChange::CANCEL: {
                  result.emplace_back(std::make_unique<PointerCancelEvent>(
                      datum->viewId,             // viewId
                      datum->embedderId,         // embedderId
                      timeStamp,                 // timeStamp
                      datum->pointerIdentifier,  // pointer
                      kind,                      // kind
                      datum->device,             // device
                      position,                  // position
                      datum->buttons,            // buttons
                      datum->obscured,           // obscured
                      datum->pressureMin,        // pressureMin
                      datum->pressureMax,        // pressureMax
                      datum->distance,           // distance
                      datum->distanceMax,        // distanceMax
                      datum->size,               // size
                      radiusMajor,               // radiusMajor
                      radiusMinor,               // radiusMinor
                      radiusMin,                 // radiusMin
                      radiusMax,                 // radiusMax
                      datum->orientation,        // orientation
                      datum->tilt                // tilt
                      ));
                  break;
                }
                case PointerChange::ADD: {
                  result.emplace_back(std::make_unique<PointerAddedEvent>(
                      datum->viewId,  // viewId
                      timeStamp,     // timeStamp
                      0,     // pointer
                      kind,  // kind
                      datum->device,       // device
                      position,           // position
                      datum->obscured,     // obscured
                      datum->pressureMin,  // pressureMin
                      datum->pressureMax,  // pressureMax
                      datum->distance,     // distance
                      datum->distanceMax,  // distanceMax
                      radiusMin,          // radiusMin
                      radiusMax,          // radiusMax
                      datum->orientation,  // orientation
                      datum->tilt,         // tilt
                      datum->embedderId    // embedderId
                      ));
                  break;
                }
                case PointerChange::REMOVE: {
                  result.emplace_back(std::make_unique<PointerRemovedEvent>(
                      datum->viewId,  // viewId
                      timeStamp,      // timeStamp
                      0,     // pointer
                      kind,  // kind
                      datum->device,       // device
                      position,            // position
                      datum->obscured,     // obscured
                      datum->pressureMin,  // pressureMin
                      datum->pressureMax,  // pressureMax
                      datum->distanceMax,  // distanceMax
                      radiusMin,           // radiusMin
                      radiusMax,           // radiusMax
                      datum->embedderId,   // embedderId
                      nullptr  // original
                      ));
                  break;
                }
                case PointerChange::HOVER: {
                  result.emplace_back(std::make_unique<PointerHoverEvent>(
                      datum->viewId,      // viewId
                      datum->embedderId,  // embedderId
                      timeStamp,         // timeStamp
                      0,     // pointer
                      kind,  // kind
                      datum->device,       // device
                      position,           // position
                      delta,              // delta
                      datum->buttons,      // buttons
                      datum->obscured,     // obscured
                      datum->pressureMin,  // pressureMin
                      datum->pressureMax,  // pressureMax
                      datum->distance,     // distance
                      datum->distanceMax,  // distanceMax
                      datum->size,         // size
                      radiusMajor,        // radiusMajor
                      radiusMinor,        // radiusMinor
                      radiusMin,          // radiusMin
                      radiusMax,          // radiusMax
                      datum->orientation,  // orientation
                      datum->tilt,         // tilt
                      datum->synthesized   // synthesized
                      ));
                     break;
                }
                case PointerChange::DOWN: {
                  result.emplace_back(std::make_unique<PointerDownEvent>(
                      datum->viewId,             // viewId
                      datum->embedderId,         // embedderId
                      timeStamp,                // timeStamp
                      datum->pointerIdentifier,  // pointer
                      kind,                     // kind
                      datum->device,             // device
                      position,                 // position
                      synthesiseDownButtons(datum->buttons, kind),  // buttons
                      datum->obscured,                               // obscured
                      datum->pressure,                               // pressure
                      datum->pressureMin,  // pressureMin
                      datum->pressureMax,  // pressureMax
                      datum->distanceMax,  // distanceMax
                      datum->size,         // size
                      radiusMajor,        // radiusMajor
                      radiusMinor,        // radiusMinor
                      radiusMin,          // radiusMin
                      radiusMax,          // radiusMax
                      datum->orientation,  // orientation
                      datum->tilt          // tilt
                      ));
                  break;
                }
                case PointerChange::MOVE: {
                  result.emplace_back(std::make_unique<PointerMoveEvent>(
                      datum->viewId,             // viewId
                      datum->embedderId,         // embedderId
                      timeStamp,                 // timeStamp
                      datum->pointerIdentifier,  // pointer
                      kind,                      // kind
                      datum->device,             // device
                      position,                  // position
                      delta,                     // delta
                      synthesiseDownButtons(datum->buttons, kind),  // buttons
                      datum->obscured,                              // obscured
                      datum->pressure,                              // pressure
                      datum->pressureMin,   // pressureMin
                      datum->pressureMax,   // pressureMax
                      datum->distanceMax,   // distanceMax
                      datum->size,          // size
                      radiusMajor,          // radiusMajor
                      radiusMinor,          // radiusMinor
                      radiusMin,            // radiusMin
                      radiusMax,            // radiusMax
                      datum->orientation,   // orientation
                      datum->tilt,          // tilt
                      datum->platformData,  // platformData
                      datum->synthesized    // synthesized
                      ));
                  break;
                }
                case PointerChange::UP: {
                  result.emplace_back(std::make_unique<PointerUpEvent>(
                      datum->viewId,             // viewId
                      datum->embedderId,         // embedderId
                      timeStamp,                // timeStamp
                      datum->pointerIdentifier,  // pointer
                      kind,                     // kind
                      datum->device,             // device
                      position,                 // position
                      datum->buttons,            // buttons
                      datum->obscured,           // obscured
                      datum->pressure,           // pressure
                      datum->pressureMin,        // pressureMin
                      datum->pressureMax,        // pressureMax
                      datum->distance,           // distance
                      datum->distanceMax,        // distanceMax
                      datum->size,               // size
                      radiusMajor,              // radiusMajor
                      radiusMinor,              // radiusMinor
                      radiusMin,                // radiusMin
                      radiusMax,                // radiusMax
                      datum->orientation,        // orientation
                      datum->tilt                // tilt
                      ));
                  break;
                }
                case PointerChange::PANZOOMSTART: {
                  result.emplace_back(
                      std::make_unique<PointerPanZoomStartEvent>(
                          datum->viewId,             // viewId
                          datum->embedderId,         // embedderId
                          timeStamp,                 // timeStamp
                          datum->pointerIdentifier,  // pointer
                          datum->device,             // device
                          position,                  // position
                          datum->synthesized         // synthesized
                          ));
                  break;
                }
                case PointerChange::PANZOOMUPDATE: {
                  const Offset pan =
                      Offset(datum->panX / ratio, datum->panY / ratio);
                  const Offset panDelta = Offset(datum->panDeltaX / ratio,
                                                 datum->panDeltaY / ratio);
                  result.emplace_back(
                      std::make_unique<PointerPanZoomUpdateEvent>(
                          datum->viewId,             // viewId
                          datum->embedderId,         // embedderId
                          timeStamp,                 // timeStamp
                          datum->pointerIdentifier,  // pointer
                          datum->device,             // device
                          position,                  // position
                          pan,                       // pan
                          panDelta,                  // panDelta
                          datum->scale,              // scale
                          datum->rotation,           // rotation
                          datum->synthesized         // synthesized
                          ));
                  break;
                }
                case PointerChange::PANZOOMEND: {
                  result.emplace_back(std::make_unique<PointerPanZoomEndEvent>(
                      datum->viewId,             // viewId
                      datum->embedderId,         // embedderId
                      timeStamp,                // timeStamp
                      datum->pointerIdentifier,  // pointer
                      datum->device,             // device
                      position,                 // position
                      datum->synthesized         // synthesized
                      ));
                  break;
                }
                default:
                  assert(false);
              }
                break;
            }
            case PointerSignalKind::SCROLLINERTIACANCEL:{
              result.emplace_back(
                  std::make_unique<PointerScrollInertiaCancelEvent>(
                      datum->viewId,      // viewId
                      datum->embedderId,  // embedderId
                      timeStamp,          // timeStamp
                      kind,               // kind
                      datum->device,      // device
                      position            // position
                      ));
              break;
            }
            case PointerSignalKind::SCALE:{
              result.emplace_back(std::make_unique<PointerScaleEvent>(
                  datum->viewId,      // viewId
                  datum->embedderId,  // embedderId
                  timeStamp,         // timeStamp
                  kind,              // kind
                  datum->device,      // device
                  position,          // position
                  datum->scale        // scale
                  ));
              break;
            }
            case PointerSignalKind::SCROLL: {
              if (!std::isfinite(datum->scrollDeltaX) ||
                  !std::isfinite(datum->scrollDeltaY)) {
                continue;
              }
              const Offset scrollDelta = Offset(datum->scrollDeltaX / ratio,
                                                datum->scrollDeltaY / ratio);
              result.emplace_back(std::make_unique<PointerScrollEvent>(
                  datum->viewId,      // viewId
                  datum->embedderId,  // embedderId
                  timeStamp,         // timeStamp
                  0,             // pointer
                  kind,          // kind
                  datum->device,  // device
                  position,      // position
                  scrollDelta    // scrollDelta
                  ));
              break;
            }
            case PointerSignalKind::UNKNOWN:
            default:
                assert(false);
        }
    }
    
    return result;
}

double PointerEventConverter::toLogicalPixels(double physicalPixels, double devicePixelRatio) {
    return physicalPixels / devicePixelRatio;
}
} // namespace keels