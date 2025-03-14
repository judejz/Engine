#ifndef FLUTTER_LIB_WIDGETS_SCROLL_ACTIVITY_H
#define FLUTTER_LIB_WIDGETS_SCROLL_ACTIVITY_H

#include <memory>
#include <string>
#include <unordered_set>
#include <optional>
#include "flutter/lib/painting/basic_types.h"

namespace keels {
/// Base class for scrolling activities like dragging and flinging.
///
/// See also:
///
///  * [ScrollPosition], which uses [ScrollActivity] objects to manage the
///    [ScrollPosition] of a [Scrollable].
// [TODO]
class ScrollActivity {
public:
    ScrollActivity() = default;

    virtual ~ScrollActivity() = default;
};
} // namespace keels
#endif // FLUTTER_LIB_WIDGETS_SCROLL_ACTIVITY_H