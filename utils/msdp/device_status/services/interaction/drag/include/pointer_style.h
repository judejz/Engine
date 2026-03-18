#ifndef POINTER_STYLE_H
#define POINTER_STYLE_H

#include <cstdint>

namespace Keels {
namespace MMI {

struct PointerStyle {
    int32_t size { -1 };
    int32_t color { 0 };
    int32_t id { 0 };
    int32_t options { 0 };
};

} // namespace MMI
} // namespace Keels

#endif // POINTER_STYLE_H
