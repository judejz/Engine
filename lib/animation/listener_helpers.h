// listener_helpers.h
#ifndef FLUTTER_LIB_ANIMATION_ANIMATION_LISTENERS_H
#define FLUTTER_LIB_ANIMATION_ANIMATION_LISTENERS_H

#include <vector>
#include <functional>
#include <cassert>
#include <algorithm>

#include "animation.h"

namespace keels{
/// A class that helps listen to another object only when this object has registered listeners.
///
/// This class provides implementations of [didRegisterListener] and [didUnregisterListener],
/// and therefore can be used in conjunction with classes that require these methods,
/// [AnimationLocalListeners] and [AnimationLocalStatusListeners].
class AnimationLazyListener {
protected:
    /// Called when the number of listeners changes from zero to one.
    void didStartListening() {};

    /// Called when the number of listeners changes from one to zero.
    void didStopListening() {};

public:
    /// Calls [didStartListening] every time a registration of a listener causes
    /// an empty list of listeners to become non-empty.
    void didRegisterListener();

    /// Calls [didStopListening] when an only remaining listener is unregistered,
    /// thus making the list empty.
    void didUnregisterListener();

    /// Whether there are any listeners.
    bool isListening() const;

private:
    int64_t listenerCounter = 0;
};

/// A class that replaces the [didRegisterListener]/[didUnregisterListener] contract
/// with a dispose contract.
///
/// This class provides implementations of [didRegisterListener] and [didUnregisterListener],
/// and therefore can be used in conjunction with classes that require these methods,
/// [AnimationLocalListeners] and [AnimationLocalStatusListeners].
class AnimationEagerListener {
protected:
    /// This implementation ignores listener registrations.
    void didRegisterListener();

    /// This implementation ignores listener registrations.
    void didUnregisterListener();

    /// Release the resources used by this object. The object is no longer usable
    /// after this method is called.
    virtual void dispose();
};

/// A class that implements the [addListener]/[removeListener] protocol and notifies
/// all the registered listeners when [notifyListeners] is called.
///
/// This class requires that the derived class provide methods [didRegisterListener]
/// and [didUnregisterListener]. Implementations of these methods can be obtained
/// by inheriting from another class, such as [AnimationLazyListener].
class AnimationLocalListeners {
public:
    using VoidCallback = std::function<void()>;

    /// Called immediately before a listener is added via [addListener].
    void didRegisterListener();

    /// Called immediately after a listener is removed via [removeListener].
    void didUnregisterListener();

    /// Calls the listener every time the value of the animation changes.
    void addListener(VoidCallback listener);

    /// Stop calling the listener every time the value of the animation changes.
    void removeListener(VoidCallback listener);

    /// Removes all listeners added with [addListener].
    void clearListeners();

    /// Calls all the listeners.
    void notifyListeners();

protected:
    std::vector<VoidCallback> _listeners;
};

/// A class that implements the addStatusListener/removeStatusListener protocol
/// and notifies all the registered listeners when notifyStatusListeners is called.
///
/// This class requires that the derived class provide methods [didRegisterListener]
/// and [didUnregisterListener]. Implementations of these methods can be obtained
/// by inheriting from another class, such as [AnimationLazyListener].
class AnimationLocalStatusListeners {
public:
    /// Called immediately before a status listener is added via [addStatusListener].
    void didRegisterListener();

    /// Called immediately after a status listener is removed via [removeStatusListener].
    void didUnregisterListener();

    /// Calls listener every time the status of the animation changes.
    void addStatusListener(AnimationStatusListener listener);

    /// Stops calling the listener every time the status of the animation changes.
    void removeStatusListener(AnimationStatusListener listener);

    /// Removes all listeners added with [addStatusListener].
    void clearStatusListeners();

    /// Calls all the status listeners.
    void notifyStatusListeners(AnimationStatus status);

protected:
    std::vector<AnimationStatusListener> _statusListeners;
};
}   // namespace keels
#endif // ANIMATION_LISTENERS_H