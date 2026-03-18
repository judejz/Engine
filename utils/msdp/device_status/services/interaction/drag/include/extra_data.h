#ifndef EXTRA_DATA_H
#define EXTRA_DATA_H

#include <cstdint>
#include <vector>

namespace Keels {
namespace MMI {

struct ExtraData {
    static constexpr int32_t MAX_BUFFER_SIZE = 1024;

    bool appended { false };
    std::vector<uint8_t> buffer;
    int32_t sourceType { -1 };
    int32_t pointerId { -1 };
    int32_t pullId { -1 };
    int32_t eventId { -1 };
    bool drawCursor { false };
};

} // namespace MMI
} // namespace Keels

#endif // EXTRA_DATA_H
