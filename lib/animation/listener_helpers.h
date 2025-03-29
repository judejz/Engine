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
    virtual void didStartListening() {};

    /// Called when the number of listeners changes from one to zero.
    virtual void didStopListening() {};

public:
    /// Calls [didStartListening] every time a registration of a listener causes
    /// an empty list of listeners to become non-empty.
    virtual void didRegisterListener();

    /// Calls [didStopListening] when an only remaining listener is unregistered,
    /// thus making the list empty.
    virtual void didUnregisterListener();

    /// Whether there are any listeners.
    bool isListening() const;

private:
    int64_t allListenerCounter = 0;
};

/// A class that implements the addStatusListener/removeStatusListener protocol
/// and notifies all the registered listeners when notifyStatusListeners is called.
///
/// This class requires that the derived class provide methods [didRegisterListener]
/// and [didUnregisterListener]. Implementations of these methods can be obtained
/// by inheriting from another class, such as [AnimationLazyListener].
class AnimationLocalStatusListeners: public AnimationLazyListener {
public:
    /// Calls listener every time the status of the animation changes.
    virtual void addStatusListener(const std::shared_ptr<AnimationStatusListener>& listener);

    /// Stops calling the listener every time the status of the animation changes.
    void removeStatusListenerAt(int64_t index);
    virtual void removeStatusListener(const std::shared_ptr<AnimationStatusListener>& listener);

    /// Removes all listeners added with [addStatusListener].
    void clearStatusListeners();

    /// Calls all the status listeners.
    void notifyStatusListeners(AnimationStatus status);

protected:
    std::vector<std::shared_ptr<AnimationStatusListener>> _statusListeners;
    int64_t statusListenerCounter = 0;
};

/// A class that implements the [addListener]/[removeListener] protocol and notifies
/// all the registered listeners when [notifyListeners] is called.
///
/// This class requires that the derived class provide methods [didRegisterListener]
/// and [didUnregisterListener]. Implementations of these methods can be obtained
/// by inheriting from another class, such as [AnimationLazyListener].
class AnimationLocalListeners: public AnimationLocalStatusListeners {
public:
    /// Calls the listener every time the value of the animation changes.
    virtual void addListener(const std::shared_ptr<VoidCallback>& listener);

    /// Stop calling the listener every time the value of the animation changes.
    void removeListenerAt(int64_t index);
    virtual void removeListener(const std::shared_ptr<VoidCallback>& listener);

    /// Removes all listeners added with [addListener].
    void clearListeners();

    /// Calls all the listeners.
    void notifyListeners();

protected:
    std::vector<std::shared_ptr<VoidCallback>> _listeners;
    int64_t listenerCounter = 0;
};

}   // namespace keels
#endif // ANIMATION_LISTENERS_H