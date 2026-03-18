#ifndef POINTER_STYLE_H
#define POINTER_STYLE_H

#include <cstdint>
#include <vector>

#include "pointer_event.h"

namespace Keels {
namespace MMI {

struct PointerStyle {
    int32_t size { 0 };
    uint32_t color { 0 };
    int32_t id { 0 };
    int32_t options { 0 };
};

struct ExtraData {
    static constexpr size_t MAX_BUFFER_SIZE { 512 };

    std::vector<uint8_t> buffer;
    int32_t sourceType { -1 };
    int32_t pointerId { -1 };
    bool appended { false };
    int32_t pullId { -1 };
    bool drawCursor { false };
    int32_t eventId { -1 };
};

} // namespace MMI
} // namespace Keels

#endif // POINTER_STYLE_H
