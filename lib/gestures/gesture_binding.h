#ifndef FLUTTER_LIB_GESTURES_GESTURE_BINDING_H_
#define FLUTTER_LIB_GESTURES_GESTURE_BINDING_H_

#include <queue>
#include <unordered_map>
#include <memory>
#include <functional>
#include <optional>
#include <iostream>
#include <chrono>
#include <map>
#include <vector>
#include <chrono>
#include <future>

#include "flutter/lib/ui/platform_dispatcher.h"
#include "flutter/lib/ui/window/pointer_data_packet.h"
#include "flutter/lib/ui/window/pointer_data.h"
#include "flutter/lib/base/stopwatch.h"
#include "events.h"
#include "pointer_router.h"
#include "arena.h"
#include "utils.h"
#include "pointer_signal_resolver.h"
#include "resampler.h"
#include "hit_test.h"
#include "duration.h"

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

class BindingBase {
public:
    BindingBase() {
        if (!kReleaseMode) {
            // [TODO]: Add debug print
        }

        initInstances();
        initServiceExtensions();

        if (!kReleaseMode) {
             // [TODO]: Add debug print
        }
    }

    virtual ~BindingBase() = default;

    virtual void initInstances() {
        assert(!_debugInitialized);
        _debugInitialized = true;
    }

    virtual void initServiceExtensions() {
        assert(!_debugServiceExtensionsRegistered);

        registerSignalServiceExtension("reassemble", [this]() {
            return reassembleApplication();
        });

        if (!kReleaseMode) {
            registerSignalServiceExtension("exit", [this]() {
                return _exitApplication();
            });
        }

        _debugServiceExtensionsRegistered = true;
    }

    void registerSignalServiceExtension(const std::string& name, std::function<void()> callback) {
        registerServiceExtension(name, [callback](const std::map<std::string, std::string>& parameters) {
            callback();
            return std::map<std::string, std::string>{};
        });
    }

    void registerServiceExtension(const std::string& name, std::function<std::map<std::string, std::string>(const std::map<std::string, std::string>&)> callback) {
        _serviceExtensions[name] = callback;
    }

    std::future<void> lockEvents(std::function<std::future<void>()> callback) {
        _lockCount++;
        auto future = callback();
        future.wait();
        _lockCount--;
        if (!locked()) {
            unlocked();
        }
        return future;
    }

    bool locked() const {
        return _lockCount > 0;
    }

    virtual void unlocked() {
        assert(!locked());
    }

    std::future<void> reassembleApplication() {
        return lockEvents([this]() {
            return performReassemble();
        });
    }

    virtual std::future<void> performReassemble() {
        return std::async(std::launch::async, []() {
            // [TODO]: Add debug print
        });
    }

    std::future<void> _exitApplication() {
        return std::async(std::launch::async, []() {
            // [TODO]: Add debug print
            std::exit(0);
        });
    }

    static void checkInstance(bool initialized) {
        if (!initialized) {
            std::cerr << "Binding has not yet been initialized." << std::endl;
        }
    }

protected:
    bool _debugInitialized = false;
    bool _debugServiceExtensionsRegistered = false;
    int _lockCount = 0;
    std::map<std::string, std::function<std::map<std::string, std::string>(const std::map<std::string, std::string>&)>> _serviceExtensions;

    static constexpr bool kReleaseMode = false;
};

class SamplingClock {
public:
    std::chrono::system_clock::time_point now() const {
        return std::chrono::system_clock::now();
    }

    std::shared_ptr<Stopwatch> stopwatch() const {
        return std::make_shared<Stopwatch>(); // flutter_ignore: stopwatch (see analyze.dart)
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

    void sample(const Duration& offset, const SamplingClock& clock);

    void stop();

private:
    void _onSampleTimeChanged();

    // Flag to track if a frame callback has been scheduled.
    bool _frameCallbackScheduled = false;
    // Last frame time for resampling.
    Duration _frameTime = Duration::Zero();
    // Time since `_frameTime` was updated.
    Stopwatch _frameTimeAge = Stopwatch(); // flutter_ignore: stopwatch (see analyze.dart)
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

    std::function<void()> _timeChangedHandler;

    // Interval used for sampling.
    Duration _samplingInterval;

    // Resamplers used to filter incoming pointer events.
    std::unordered_map<int, std::unique_ptr<PointerEventResampler>> _resamplers;
};

class GestureBinding : public BindingBase, public HitTestable, public HitTestDispatcher, public HitTestTarget {
public:
    static std::shared_ptr<GestureBinding> getInstance() {
        // [TODO] Check if instance is initialized
        // if (!_instance) {
        //     _instance = std::shared_ptr<GestureBinding>(new GestureBinding());
        // }
        return _instance;
    }

    void initInstances() override;
    void unlocked() override;
    void cancelPointer(int pointer);
    void handlePointerEvent(std::shared_ptr<PointerEvent> event);
    void resetGestureBinding();
    SamplingClock getSamplingClock() const;
    void setResamplingEnabled(bool enabled);
    void setSamplingOffset(const Duration& offset);
    void hitTest(HitTestResult& result, const Offset& position) override {}
    PointerRouter pointerRouter = PointerRouter();
    GestureArenaManager gestureArena = GestureArenaManager();

protected:
    virtual SamplingClock* getDebugSamplingClock() const { return nullptr; }
 
private:
    GestureBinding();
    // [TODO] 
    double _devicePixelRatioForView(int viewId);
    void _handlePointerDataPacket(const flutter::PointerDataPacket& packet);
    void _flushPointerEventQueue();
    void _handlePointerEventImmediately(std::shared_ptr<PointerEvent> event);
    void _handleSampleTimeChanged();
    void hitTestInView(HitTestResult& result, const Offset& position, int64_t viewId) override;
    void dispatchEvent(std::shared_ptr<PointerEvent> event, const HitTestResult& hitTestResult) override;
    void handleEvent(std::shared_ptr<PointerEvent> event, const HitTestEntry& entry) override;
    std::queue<std::shared_ptr<PointerEvent>> _pendingPointerEvents;

    PointerSignalResolver pointerSignalResolver = PointerSignalResolver();
    std::unordered_map<int, HitTestResult> _hitTests;
    _Resampler _resampler;
    bool resamplingEnabled = false;
    Duration samplingOffset;
    SamplingClock _samplingClock;
    PlatformDispatcher platformDispatcher = PlatformDispatcher::instance();
    static std::shared_ptr<GestureBinding> _instance;
};

} // namespace keels
#endif // FLUTTER_LIB_GESTURES_GESTURE_BINDING_H_
