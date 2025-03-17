#ifndef FLUTTER_LIB_WIDGETS_SCROLL_NOTIFICATION_H
#define FLUTTER_LIB_WIDGETS_SCROLL_NOTIFICATION_H

#include "flutter/lib/widgets/notification_listener.h"

namespace keels {
/// Mixin for [Notification]s that track how many [RenderAbstractViewport] they
/// have bubbled through.
///
/// This is used by [ScrollNotification] and [OverscrollIndicatorNotification].
template<typename SuperClass>
class ViewportNotificationMixin : public SuperClass {
public:
    /// The number of viewports that this notification has bubbled through.
    ///
    /// Typically listeners only respond to notifications with a [depth] of zero.
    ///
    /// Specifically, this is the number of [Widget]s representing
    /// [RenderAbstractViewport] render objects through which this notification
    /// has bubbled.
    int depth() const noexcept { return _depth; }

    void debugFillDescription(std::vector<std::string>& description) const override {
        SuperClass::debugFillDescription(description);
        description.push_back("depth: " + std::to_string(_depth) + 
            (_depth == 0 ? " (local)" : " (remote)"));
    }

protected:
    int _depth = 0;
    void incrementDepth() noexcept { ++_depth; }
};
} // namespace keels
#endif // FLUTTER_LIB_WIDGETS_SCROLL_NOTIFICATION_H