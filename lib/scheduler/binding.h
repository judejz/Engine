#ifndef FLUTTER_LIB_SCHEDULER_BINDING_H
#define FLUTTER_LIB_SCHEDULER_BINDING_H

#include <functional>
#include <string>
#include "flutter/lib/foundation/binding.h"
#include "flutter/lib/base/duration.h"

namespace keels {
using FrameCallback = std::function<void(const Duration &duration)>;

class _FrameCallbackEntry {
public:
  _FrameCallbackEntry(const FrameCallback& callback, bool rescheduling = false);
  
  static const StackTrace* getDebugCurrentCallbackStack();
  static void setDebugCurrentCallbackStack(const StackTrace* stackTrace);

  const FrameCallback callback_{};
  static const StackTrace* debugCurrentCallbackStack_;
  const StackTrace* debugStack_ = nullptr;
};

enum class SchedulerPhase {
    IDLE,
    TRANSIENTCALLBACKS,
    MIDFRAMEMICROTASKS,
    PERSISTENTCALLBACKS,
    POSTFRAMECALLBACKS
};
class SchedulerBinding : public virtual BindingBase {
public:
    void initInstances() override;

    static SchedulerBinding& getInstance();

    void ensureFrameCallbacksRegistered();

    void scheduleFrame();
    int scheduleFrameCallback(const FrameCallback& callback, bool rescheduling = false);
    void cancelFrameCallbackWithId(int id);

    bool getHasScheduledFrame() const;
    SchedulerPhase getSchedulerPhase() const;
    bool getFramesEnabled() const;
    /// The time stamp for the frame currently being processed.
    ///
    /// This is only valid while between the start of [handleBeginFrame] and the
    /// end of the corresponding [handleDrawFrame], i.e. while a frame is being
    /// produced.
    const Duration& getCurrentFrameTimeStamp() const;
    double getTimeDilation() const;

    void addPersistentFrameCallback(const FrameCallback& callback);

    /// Schedule a callback for the end of this frame.
    ///
    /// The provided callback is run immediately after a frame, just after the
    /// persistent frame callbacks (which is when the main rendering pipeline has
    /// been flushed).
    ///
    /// This method does *not* request a new frame. If a frame is already in
    /// progress and the execution of post-frame callbacks has not yet begun, then
    /// the registered callback is executed at the end of the current frame.
    /// Otherwise, the registered callback is executed after the next frame
    /// (whenever that may be, if ever).
    ///
    /// The callbacks are executed in the order in which they have been
    /// added.
    ///
    /// Post-frame callbacks cannot be unregistered. They are called exactly once.
    ///
    /// In debug mode, if [debugTracePostFrameCallbacks] is set to true, then the
    /// registered callback will show up in the timeline events chart, which can
    /// be viewed in [DevTools](https://docs.flutter.dev/tools/devtools/overview).
    /// In that case, the `debugLabel` argument specifies the name of the callback
    /// as it will appear in the timeline. In profile and release builds,
    /// post-frame are never traced, and the `debugLabel` argument is ignored.
    ///
    /// See also:
    ///
    ///  * [scheduleFrameCallback], which registers a callback for the start of
    ///    the next frame.
    ///  * [WidgetsBinding.drawFrame], which explains the phases of each frame
    ///    for those apps that use Flutter widgets (and where post frame
    ///    callbacks fit into those phases).
    void addPostFrameCallback(const FrameCallback& callback, const std::string& debugLabel = "callback");
    void ensureVisualUpdate();
    void scheduleForcedFrame();
    void scheduleWarmUpFrame();

    /// Called by the engine to prepare the framework to produce a new frame.
    ///
    /// This function calls all the transient frame callbacks registered by
    /// [scheduleFrameCallback]. It then returns, any scheduled microtasks are run
    /// (e.g. handlers for any [Future]s resolved by transient frame callbacks),
    /// and [handleDrawFrame] is called to continue the frame.
    ///
    /// If the given time stamp is null, the time stamp from the last frame is
    /// reused.
    ///
    /// To have a banner shown at the start of every frame in debug mode, set
    /// [debugPrintBeginFrameBanner] to true. The banner will be printed to the
    /// console using [debugPrint] and will contain the frame number (which
    /// increments by one for each frame), and the time stamp of the frame. If the
    /// given time stamp was null, then the string "warm-up frame" is shown
    /// instead of the time stamp. This allows frames eagerly pushed by the
    /// framework to be distinguished from those requested by the engine in
    /// response to the "Vsync" signal from the operating system.
    ///
    /// You can also show a banner at the end of every frame by setting
    /// [debugPrintEndFrameBanner] to true. This allows you to distinguish log
    /// statements printed during a frame from those printed between frames (e.g.
    /// in response to events or timers).
    void handleBeginFrame(const Duration& rawTimeStamp = Duration::Invalid());

    /// Called by the engine to produce a new frame.
    ///
    /// This method is called immediately after [handleBeginFrame]. It calls all
    /// the callbacks registered by [addPersistentFrameCallback], which typically
    /// drive the rendering pipeline, and then calls the callbacks registered by
    /// [addPostFrameCallback].
    ///
    /// See [handleBeginFrame] for a discussion about debugging hooks that may be
    /// useful when working with frame callbacks.
    void handleDrawFrame();

private:
    void _handleBeginFrame(const Duration& rawTimeStamp);
    void _handleDrawFrame();
    void _setFramesEnabledState(bool enabled);

    /// Adjusts the given time stamp into the current epoch.
    ///
    /// This both offsets the time stamp to account for when the epoch started
    /// (both in raw time and in the epoch's own time line) and scales the time
    /// stamp to reflect the time dilation in the current epoch.
    ///
    /// These mechanisms together combine to ensure that the durations we give
    /// during frame callbacks are monotonically increasing.
    Duration _adjustForEpoch(const Duration& rawTimeStamp);

    // Calls the given [callback] with [timestamp] as argument.
    //
    // Wraps the callback in a try/catch and forwards any error to
    // [debugSchedulerExceptionHandler], if set. If not set, prints
    // the error.
    void _invokeFrameCallback(const FrameCallback& callback, const Duration& timeStamp,
        const StackTrace* callbackStack = nullptr);

    /// The phase that the scheduler is currently operating under.
    SchedulerPhase _schedulerPhase = SchedulerPhase::IDLE;
    /// Whether this scheduler has requested that [handleBeginFrame] be called soon.
    bool _hasScheduledFrame = false;
    /// Whether frames are currently being scheduled when [scheduleFrame] is called.
    ///
    /// This value depends on the value of the [lifecycleState].
    bool _framesEnabled = true;
    bool _warmUpFrame = false;
    // Whether the current engine frame needs to be postponed till after the
    // warm-up frame.
    //
    // Engine may begin a frame in the middle of the warm-up frame because the
    // warm-up frame is scheduled by timers while the engine frame is scheduled
    // by platform specific frame scheduler (e.g. `requestAnimationFrame` on the
    // web). When this happens, we let the warm-up frame finish, and postpone the
    // engine frame.
    bool _rescheduleAfterWarmUpFrame = false;
    std::list<FrameCallback> _persistentCallbacks{};
    std::list<FrameCallback> _postFrameCallbacks{};
    int _nextFrameCallbackId = 0;
    std::map<int, _FrameCallbackEntry> _transientCallbacks{};
    std::set<int> _removedIds{};
    /// The time stamp for the frame currently being processed.
    ///
    /// This is only valid while between the start of [handleBeginFrame] and the
    /// end of the corresponding [handleDrawFrame], i.e. while a frame is being
    /// produced.
    Duration _currentFrameTimeStamp{Duration::Invalid()};
    Duration _firstRawTimeStampInEpoch{Duration::Invalid()};
    Duration _epochStart{};
    Duration _lastRawTimeStamp{};
    /// Slows down animations by this factor to help in development.
    double _timeDilation = 1.0;
};

}

#endif  // FLUTTER_LIB_SCHEDULER_BINDING_H
