#ifndef FLUTTER_LIB_GESTURES_GESTURE_BINDING_H_
#define FLUTTER_LIB_GESTURES_GESTURE_BINDING_H_

#include <chrono>
#include <deque>
#include <functional>
#include <future>
#include <iostream>
#include <map>
#include <memory>
#include <optional>
#include <unordered_map>
#include <vector>

#include "flutter/lib/base/duration.h"
#include "flutter/lib/base/stopwatch.h"
#include "flutter/lib/foundation/binding.h"
#include "flutter/lib/gestures/arena.h"
#include "flutter/lib/gestures/events.h"
#include "flutter/lib/gestures/hit_test.h"
#include "flutter/lib/gestures/pointer_router.h"
#include "flutter/lib/gestures/pointer_signal_resolver.h"
#include "flutter/lib/gestures/resampler.h"
#include "flutter/lib/gestures/utils.h"
#include "flutter/lib/ui/platform_dispatcher.h"
#include "flutter/lib/ui/window/pointer_data.h"
#include "flutter/lib/ui/window/pointer_data_packet.h"

namespace keels {

// The default sampling offset.
//
// Sampling offset is relative to presentation time. If we produce frames
// 16.667 ms before presentation and input rate is ~60hz, worst case latency
// is 33.334 ms. This however assumes zero latency from the input driver.
// 4.666 ms margin is added for this.
const Duration _defaultSamplingOffset = Duration(-38000);

// The sampling interval.
//
// Sampling interval is used to determine the approximate time for subsequent
// sampling. This is used to sample events when frame callbacks are not
// being received and decide if early processing of up and removed events
// is appropriate. 16667 us for 60hz sampling interval.
const Duration _samplingInterval = Duration(16667);

using _HandleSampleTimeChangedCallback = std::function<void()>;

class SamplingClock {
public:
    std::chrono::system_clock::time_point now() const {
        return std::chrono::system_clock::now();
    }

    std::shared_ptr<Stopwatch> stopwatch() const {
        return std::make_shared<Stopwatch>(); // flutter_ignore: stopwatch (see
                                              // analyze.dart)
    }
};

class _Resampler {
public:
    _Resampler(HandleEventCallback handlePointerEvent,
               _HandleSampleTimeChangedCallback handleSampleTimeChanged,
               Duration sampleInterval)
        : _handlePointerEvent(handlePointerEvent),
          _handleSampleTimeChanged(handleSampleTimeChanged),
          _samplingInterval(sampleInterval) {}

    void addOrDispatch(std::shared_ptr<PointerEvent> event);

    void sample(const Duration &offset, const SamplingClock &clock);

    void stop();

private:
    void _onSampleTimeChanged();

    // Flag to track if a frame callback has been scheduled.
    bool _frameCallbackScheduled = false;
    // Last frame time for resampling.
    Duration _frameTime = Duration::Zero();
    // Time since `_frameTime` was updated.
    Stopwatch _frameTimeAge =
        Stopwatch(); // flutter_ignore: stopwatch (see analyze.dart)
    // Last sample time and time stamp of last event.
    //
    // Only used for debugPrint of resampling margin.
    Duration _lastSampleTime = Duration::Zero();
    Duration _lastEventTime = Duration::Zero();

    // Callback used to handle pointer events.
    HandleEventCallback _handlePointerEvent;

    // Callback used to handle sample time changes.
    _HandleSampleTimeChangedCallback _handleSampleTimeChanged;

    // Timer used to schedule resampling.
    std::unique_ptr<Timer> _timer = std::make_unique<Timer>();

    // Interval used for sampling.
    Duration _samplingInterval;

    // Resamplers used to filter incoming pointer events.
    std::unordered_map<int, std::unique_ptr<PointerEventResampler>> _resamplers;
};

class GestureBinding : public virtual BindingBase,
                       public HitTestable,
                       public HitTestDispatcher,
                       public HitTestTarget,
                       public std::enable_shared_from_this<GestureBinding> {
public:
    GestureBinding(const GestureBinding &) = delete;
    GestureBinding &operator=(const GestureBinding &) = delete;
    GestureBinding(GestureBinding &&) = delete;
    GestureBinding &operator=(GestureBinding &&) = delete;

    static GestureBinding &getInstance();

    void initInstances() override;
    void unlocked() override;
    void cancelPointer(int pointer);
    virtual void handlePointerEvent(std::shared_ptr<PointerEvent> event);
    virtual void handleEvent(std::shared_ptr<PointerEvent> event,
                             const HitTestEntry<HitTestTarget> &entry) override;
    void resetGestureBinding();
    SamplingClock getSamplingClock() const;
    void setResamplingEnabled(bool enabled);
    void setSamplingOffset(const Duration &offset);
    void hitTest(HitTestResult &result, const Offset &position) override {}
    PlatformDispatcher &platformDispatcher = PlatformDispatcher::instance();
    PointerRouter pointerRouter = PointerRouter();
    GestureArenaManager gestureArena = GestureArenaManager();

    GestureBinding();

protected:
    virtual SamplingClock *getDebugSamplingClock() const { return nullptr; }

private:
    std::optional<double> _devicePixelRatioForView(int32_t viewId);
    void _handlePointerDataPacket(const PointerDataPacket &packet);
    void _flushPointerEventQueue();
    void _handlePointerEventImmediately(std::shared_ptr<PointerEvent> event);
    void _handleSampleTimeChanged();
    void hitTestInView(HitTestResult &result, const Offset &position,
                       int64_t viewId) override;
    void dispatchEvent(std::shared_ptr<PointerEvent> event,
                       std::shared_ptr<HitTestResult> hitTestResult) override;
    std::deque<std::shared_ptr<PointerEvent>> _pendingPointerEvents;
    PointerSignalResolver pointerSignalResolver = PointerSignalResolver();
    std::unordered_map<int, HitTestResult> _hitTests;
    _Resampler _resampler;
    bool resamplingEnabled = false;
    Duration samplingOffset;
    SamplingClock _samplingClock;
    static std::shared_ptr<GestureBinding> _instance;
};

} // namespace keels
#endif // FLUTTER_LIB_GESTURES_GESTURE_BINDING_H_
