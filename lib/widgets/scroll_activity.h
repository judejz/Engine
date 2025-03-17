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

/// Interface for holding a [Scrollable] stationary.
///
/// An object that implements this interface is returned by
/// [ScrollPosition.hold]. It holds the scrollable stationary until an activity
/// is started or the [cancel] method is called.
class ScrollHoldController {
    public:
        /// Release the [Scrollable], potentially letting it go ballistic if
        /// necessary.
        virtual void cancel() = 0;
    
        /// Virtual destructor to ensure proper cleanup of derived classes
        virtual ~ScrollHoldController() = default;
    };
} // namespace keels
#endif // FLUTTER_LIB_WIDGETS_SCROLL_ACTIVITY_H