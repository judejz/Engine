#ifndef FLUTTER_LIB_FRONTEND_UTILS_H
#define FLUTTER_LIB_FRONTEND_UTILS_H

#include <stdint.h>

#include "flutter/lib/rendering/flex.h"

namespace keels::Utils {
/// Flex layout alignment options with axis constraints and code conversion 
enum class FlexAlign : uint8_t {
    AUTO,

    // align to the start of the axis, can be both used in MainAxisAlign and CrossAxisAlign.
    FLEX_START,

    // align to the center of the axis, can be both used in MainAxisAlign and CrossAxisAlign.
    CENTER,

    // align to the end of the axis, can be both used in MainAxisAlign and CrossAxisAlign.
    FLEX_END,

    // stretch the cross size, only used in CrossAxisAlign.
    STRETCH,

    // adjust the cross position according to the textBaseline, only used in CrossAxisAlign.
    BASELINE,

    // align the children on both ends, only used in MainAxisAlign.
    SPACE_BETWEEN,

    // align the child with equivalent space, only used in MainAxisAlign.
    SPACE_AROUND,

    // align the child with space evenly, only used in MainAxisAlign.
    SPACE_EVENLY,

    // User-defined space, only used in MainAxisAlign.
    SPACE_CUSTOMIZATION,
};

inline keels::MainAxisAlignment ConvertToMainAxisAlign(uint8_t flexAlignType)
{
  auto flexAlign = static_cast<FlexAlign>(flexAlignType);
  switch (flexAlign) {
    case FlexAlign::FLEX_START:
        return MainAxisAlignment::START;
    case FlexAlign::CENTER:
        return MainAxisAlignment::CENTER;
    case FlexAlign::FLEX_END:
        return MainAxisAlignment::END;
    case FlexAlign::SPACE_BETWEEN:
        return MainAxisAlignment::SPACEBETWEEN;
    case FlexAlign::SPACE_AROUND:
        return MainAxisAlignment::SPACEAROUND;
    case FlexAlign::SPACE_EVENLY:
        return MainAxisAlignment::SPACEEVENLY;
    default:
        // [TODO] unreachable
        return MainAxisAlignment::CENTER;
  }
}
} // namespace keels::Utils

#endif // FLUTTER_LIB_FRONTEND_UTILS_H