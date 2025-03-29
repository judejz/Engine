#include "binding.h"

#include <cmath>

namespace keels {
const StackTrace* _FrameCallbackEntry::debugCurrentCallbackStack_ = nullptr;

_FrameCallbackEntry::_FrameCallbackEntry(const FrameCallback& callback, bool rescheduling) : callback_(callback) {
    assert(([rescheduling, this]() {
        if (rescheduling) {
            assert([]() {
                if (debugCurrentCallbackStack_ == nullptr) {
                    // [TODO] support throw
                    // throw FlutterError.fromParts(<DiagnosticsNode>[
                    //     ErrorSummary('scheduleFrameCallback called with rescheduling true, but no callback is in scope.'),
                    //     ErrorDescription(
                    //         'The "rescheduling" argument should only be set to true if the '
                    //         'callback is being reregistered from within the callback itself, '
                    //         'and only then if the callback itself is entirely synchronous.',
                    //     ),
                    //     ErrorHint(
                    //         'If this is the initial registration of the callback, or if the '
                    //         'callback is asynchronous, then do not use the "rescheduling" '
                    //         'argument.',
                    //     ),
                    // ]);
                    return false; // [TODO] remove after throw supported
                }
                return true;
            }());
            debugStack_ = debugCurrentCallbackStack_;
        } else {
            // TODO(ianh): trim the frames from this library, so that the call to scheduleFrameCallback is the top one
            debugStack_ = StackTrace::getCurrent().get(); // [TODO] notice the risk of shard_ptr --> raw ptr
        }
        return true;
    }()));
}

const StackTrace* _FrameCallbackEntry::getDebugCurrentCallbackStack() {
    return debugCurrentCallbackStack_;
}

void _FrameCallbackEntry::setDebugCurrentCallbackStack(const StackTrace* stackTrace) {
    debugCurrentCallbackStack_ = stackTrace;
}

void SchedulerBinding::initInstances() {
    // [TODO]
    // BindingBase::initInstances();
    // _instance = this;
}

SchedulerBinding& SchedulerBinding::getInstance() {
    static std::unique_ptr<SchedulerBinding> instance;
    if (!instance) {
        instance = std::make_unique<SchedulerBinding>();
        instance->initInstances();
        instance->initServiceExtensions();
        BindingBase::checkInstance(instance);
    }
    return *instance;
}

bool SchedulerBinding::getFramesEnabled() const {
    return _framesEnabled;
}

void SchedulerBinding::_setFramesEnabledState(bool enabled) {
    if (_framesEnabled == enabled) {
        return;
    }
    _framesEnabled = enabled;
    if (enabled) {
        scheduleFrame();
    }
}

void SchedulerBinding::ensureFrameCallbacksRegistered() {
    auto& dispatcher = PlatformDispatcher::instance();
    if (dispatcher.onBeginFrame() == nullptr) {
        auto bind = std::bind(&SchedulerBinding::_handleBeginFrame, this, std::placeholders::_1);
        dispatcher.setOnBeginFrame(bind);
    }
    if (dispatcher.onDrawFrame() == nullptr) {
        auto bind = std::bind(&SchedulerBinding::_handleDrawFrame, this);
        dispatcher.setOnDrawFrame(bind);
    }
}

void SchedulerBinding::scheduleFrame() {
    if (_hasScheduledFrame || !_framesEnabled) {
        return;
    }
    assert([]() {
        // [TODO] support debug
        // if (debugPrintScheduleFrameStacks) {
        //     debugPrintStack(label: 'scheduleFrame() called. Current phase is $schedulerPhase.');
        // }
        return true;
    }());
    ensureFrameCallbacksRegistered();
    PlatformDispatcher::instance().scheduleFrame();
    _hasScheduledFrame = true;
}

int SchedulerBinding::scheduleFrameCallback(const FrameCallback& callback, bool rescheduling) {
    scheduleFrame();
    _nextFrameCallbackId += 1;
    _transientCallbacks.insert({_nextFrameCallbackId, _FrameCallbackEntry(callback, rescheduling)});
    return _nextFrameCallbackId;
}

void SchedulerBinding::cancelFrameCallbackWithId(int id) {
    _transientCallbacks.erase(id);
    _removedIds.insert(id);
}

int SchedulerBinding::getTransientCallbackCount() const {
    return _transientCallbacks.size();
}

bool SchedulerBinding::getHasScheduledFrame() const {
    return _hasScheduledFrame;
}

SchedulerPhase SchedulerBinding::getSchedulerPhase() const {
    return _schedulerPhase;
}

const Duration& SchedulerBinding::getCurrentFrameTimeStamp() const {
    assert(_currentFrameTimeStamp.isValid());
    return _currentFrameTimeStamp;
}

double SchedulerBinding::getTimeDilation() const {
    return _timeDilation;
}

void SchedulerBinding::addPersistentFrameCallback(const FrameCallback& callback) {
    _persistentCallbacks.push_back(callback);
}

void SchedulerBinding::addPostFrameCallback(const FrameCallback& callback, const std::string& debugLabel) {
    assert([]() {
        // [TODO] support debug
        // if (debugTracePostFrameCallbacks) {
        //     final FrameCallback originalCallback = callback;
        //     callback = (Duration timeStamp) {
        //         Timeline.startSync(debugLabel);
        //             try {
        //                 originalCallback(timeStamp);
        //             } finally {
        //                 Timeline.finishSync();
        //             }
        //     };
        // }
        return true;
    }());
    _postFrameCallbacks.emplace_back(callback);
}

void SchedulerBinding::ensureVisualUpdate() {
    // TODO
}
void SchedulerBinding::scheduleForcedFrame() {
    // TODO
}
void SchedulerBinding::scheduleWarmUpFrame() {
    // TODO
}

void SchedulerBinding::_handleBeginFrame(const Duration& rawTimeStamp) {
    if (_warmUpFrame) {
        // "begin frame" and "draw frame" must strictly alternate. Therefore
        // _rescheduleAfterWarmUpFrame cannot possibly be true here as it is
        // reset by _handleDrawFrame.
        assert(!_rescheduleAfterWarmUpFrame);
        _rescheduleAfterWarmUpFrame = true;
        return;
    }
    handleBeginFrame(rawTimeStamp);
}

void SchedulerBinding::_handleDrawFrame() {
    if (_rescheduleAfterWarmUpFrame) {
      _rescheduleAfterWarmUpFrame = false;
      // Reschedule in a post-frame callback to allow the draw-frame phase of
      // the warm-up frame to finish.
      addPostFrameCallback([this](Duration timeStamp) {
        // Force an engine frame.
        //
        // We need to reset _hasScheduledFrame here because we cancelled the
        // original engine frame, and therefore did not run handleBeginFrame
        // who is responsible for resetting it. So if a frame callback set this
        // to true in the "begin frame" part of the warm-up frame, it will
        // still be true here and cause us to skip scheduling an engine frame.
        _hasScheduledFrame = false;
        scheduleFrame();
      }, "SchedulerBinding.scheduleFrame");
      return;
    }
    handleDrawFrame();
}

Duration SchedulerBinding::_adjustForEpoch(const Duration& rawTimeStamp) {
    Duration rawDurationSinceEpoch = _firstRawTimeStampInEpoch.isValid()
        ? rawTimeStamp - _firstRawTimeStampInEpoch
        : Duration::Zero();
    return Duration(std::round(rawDurationSinceEpoch.inMicroseconds() / _timeDilation) + _epochStart.inMicroseconds());
}
 
void SchedulerBinding::handleBeginFrame(const Duration& rawTimeStamp) {
    // [TODO] _frameTimelineTask?.start('Frame');
    if (!_firstRawTimeStampInEpoch.isValid()) {
        _firstRawTimeStampInEpoch = rawTimeStamp;
    }
    _currentFrameTimeStamp = _adjustForEpoch(rawTimeStamp.isValid() ? rawTimeStamp : _lastRawTimeStamp);
    if (rawTimeStamp.isValid()) {
        _lastRawTimeStamp = rawTimeStamp;
    }

    assert([]() {
        // [TODO] support debug
        // _debugFrameNumber += 1;

        // if (debugPrintBeginFrameBanner || debugPrintEndFrameBanner) {
        //     final StringBuffer frameTimeStampDescription = StringBuffer();
        //     if (rawTimeStamp != null) {
        //     _debugDescribeTimeStamp(_currentFrameTimeStamp!, frameTimeStampDescription);
        //     } else {
        //     frameTimeStampDescription.write('(warm-up frame)');
        //     }
        //     _debugBanner = '▄▄▄▄▄▄▄▄ Frame ${_debugFrameNumber.toString().padRight(7)}   ${frameTimeStampDescription.toString().padLeft(18)} ▄▄▄▄▄▄▄▄';
        //     if (debugPrintBeginFrameBanner) {
        //     debugPrint(_debugBanner);
        //     }
        // }
        return true;
    }());

    assert(_schedulerPhase == SchedulerPhase::IDLE);
    _hasScheduledFrame = false;
    // [TODO] support try catch
    // try {
        // TRANSIENT FRAME CALLBACKS
        // [TODO] _frameTimelineTask?.start('Animate');
        _schedulerPhase = SchedulerPhase::TRANSIENTCALLBACKS;
        auto callbacks = _transientCallbacks;
        _transientCallbacks.clear();
        for (const auto& [id, callback] : callbacks) {
            if (_removedIds.find(id) == _removedIds.end()) {    // if not find in _removeIds then invoke
                _invokeFrameCallback(callback.callback_, _currentFrameTimeStamp, callback.debugStack_);
            }
        }
        _removedIds.clear();
    // } finally {
        _schedulerPhase = SchedulerPhase::MIDFRAMEMICROTASKS;
    // }
}

void SchedulerBinding::handleDrawFrame() {
    assert(_schedulerPhase == SchedulerPhase::MIDFRAMEMICROTASKS);
    // _frameTimelineTask?.finish(); // [TODO] end the "Animate" phase
    // [TODO] support try catch
    // try {
        // PERSISTENT FRAME CALLBACKS
        _schedulerPhase = SchedulerPhase::PERSISTENTCALLBACKS;
        for (const auto& callback : _persistentCallbacks) {
            _invokeFrameCallback(callback, getCurrentFrameTimeStamp());
        }

        // POST-FRAME CALLBACKS
        _schedulerPhase = SchedulerPhase::POSTFRAMECALLBACKS;
        auto localPostFrameCallbacks = _postFrameCallbacks;
        _postFrameCallbacks.clear();
        if (!kReleaseMode) {
            FlutterTimeline::startSync("POST_FRAME");
        }
        // [TODO] support try catch
        // try {
            for (const auto& callback : localPostFrameCallbacks) {
                _invokeFrameCallback(callback, getCurrentFrameTimeStamp());
            }
        // } finally {
            if (!kReleaseMode) {
                FlutterTimeline::finishSync();
            }
        // }
    // } finally {
        _schedulerPhase = SchedulerPhase::IDLE;
        // _frameTimelineTask?.finish(); // [TODO] end the Frame
        assert([]() {
            // [TODO] suuport debug
            // if (debugPrintEndFrameBanner) {
            //     debugPrint('▀' * _debugBanner!.length);
            // }
            // _debugBanner = null;
            return true;
        }());
        _currentFrameTimeStamp = Duration::Invalid();
    // }
}

void SchedulerBinding::_invokeFrameCallback(const FrameCallback& callback, const Duration& timeStamp,
    const StackTrace* callbackStack) {
    assert(_FrameCallbackEntry::getDebugCurrentCallbackStack() == nullptr);
    assert([callbackStack]() {
        _FrameCallbackEntry::setDebugCurrentCallbackStack(callbackStack);
        return true;
    }());
    // [TODO] support try catch
    // try {
        callback(timeStamp);
    // } catch (exception, exceptionStack) {
    //     FlutterError.reportError(FlutterErrorDetails(
    //         exception: exception,
    //         stack: exceptionStack,
    //         library: 'scheduler library',
    //         context: ErrorDescription('during a scheduler callback'),
    //         informationCollector: (callbackStack == null) ? null : () {
    //             return <DiagnosticsNode>[
    //                 DiagnosticsStackTrace(
    //                     '\nThis exception was thrown in the context of a scheduler callback. '
    //                     'When the scheduler callback was _registered_ (as opposed to when the '
    //                     'exception was thrown), this was the stack',
    //                     callbackStack,
    //                 ),
    //             ];
    //         },
    //     ));
    // }
    assert([]() {
        _FrameCallbackEntry::setDebugCurrentCallbackStack(nullptr);
        return true;
    }());
}
} // namespace keels