#ifndef FLUTTER_LIB_WIDGETS_NOTIFICATION_LISTENER_H
#define FLUTTER_LIB_WIDGETS_NOTIFICATION_LISTENER_H

#include <vector>
#include <string>
#include <memory>

namespace keels {
/// A notification that can bubble up the widget tree.
///
/// To listen for notifications in a subtree, use a [NotificationListener].
///
/// To send a notification, call [dispatch] on the notification you wish to
/// send. The notification will be delivered to any [NotificationListener]
/// widgets with the appropriate type parameters that are ancestors of the given
/// [BuildContext].
class Notification {
public:
    virtual ~Notification() = default;

    /// Start bubbling this notification at the given build context.
    ///
    /// The notification will be delivered to any [NotificationListener] widgets
    /// with the appropriate type parameters that are ancestors of the given
    /// [BuildContext]. If the [BuildContext] is null, the notification is not
    /// dispatched.
    // [TODO] support BuildContext
    // void dispatch(BuildContext* target);

    /// Returns a string representation of this notification.
    ///
    /// Collects debug information through [debugFillDescription].
    virtual std::string toString() const;

protected:
    /// Add additional information to the given description for use by [toString].
    ///
    /// Implementations should call the base class method first.
    virtual void debugFillDescription(std::vector<std::string>& description) const {};

    virtual const char* getTypeName() const noexcept = 0;

    /// Constructs a base Notification object
    Notification() = default;
};
} // namespace keels
#endif // FLUTTER_LIB_WIDGETS_NOTIFICATION_LISTENER_H