#ifndef GESTURE_BINDING_H
#define GESTURE_BINDING_H

#include <queue>
#include <unordered_map>
#include <memory>
#include <functional>
#include <optional>
#include <iostream>
#include <chrono>
#include <map>
#include <vector>
#include <future>

#include "flutter/lib/ui/window/pointer_data_packet.h"
#include "pointer_event.h"
#include "pointer_router.h"
#include "arena.h"
#include "pointer_signal_resolver.h"
#include "hit_test.h"
#include "duration.h"
#include "platform_dispatcher.h"

namespace flutter {

class BindingBase {
public:
    BindingBase() {
        if (!kReleaseMode) {
            std::cout << "Framework initialization started" << std::endl;
        }

        initInstances();
        initServiceExtensions();

        if (!kReleaseMode) {
            std::cout << "Framework initialization finished" << std::endl;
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
        future.wait(); // 等待 future 完成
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
            std::cout << "Performing reassemble..." << std::endl;
        });
    }

    std::future<void> _exitApplication() {
        return std::async(std::launch::async, []() {
            std::cout << "Exiting application..." << std::endl;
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

    std::chrono::steady_clock::time_point stopwatch() const {
        return std::chrono::steady_clock::now();
    }
};

class _Resampler {
public:
    _Resampler(std::function<void(const PointerEvent&)> eventHandler,
               std::function<void()> timeChangedHandler,
               Duration sampleInterval)
        : _eventHandler(eventHandler),
          _timeChangedHandler(timeChangedHandler),
          _sampleInterval(sampleInterval) {}

    void addOrDispatch(const PointerEvent& event) {
        // 实现事件处理逻辑
    }

    void sample(const Duration& offset, const SamplingClock& clock) {
        // 实现采样逻辑
    }

    void stop() {
        // 实现停止逻辑
    }

private:
    std::function<void(const PointerEvent&)> _eventHandler;
    std::function<void()> _timeChangedHandler;
    Duration _sampleInterval;
};

class GestureBinding : public BindingBase, public flutter::HitTestable, public HitTestDispatcher, public HitTestTarget {
public:
    static GestureBinding& instance() {
        static GestureBinding instance;
        return instance;
    }

    void initInstances() override;
    void unlocked() override;
    void cancelPointer(int pointer);
    void handlePointerEvent(const PointerEvent& event);
    void resetGestureBinding();
    SamplingClock getSamplingClock() const;
    void setResamplingEnabled(bool enabled);
    void setSamplingOffset(const Duration& offset);
    void hitTest(HitTestResult& result, const Offset& position) override {}

protected:
    virtual SamplingClock* getDebugSamplingClock() const { return nullptr; }

private:
    GestureBinding();
    void _handlePointerDataPacket(const flutter::PointerDataPacket& packet);
    void _flushPointerEventQueue();
    void _handlePointerEventImmediately(const PointerEvent& event);
    void _handleSampleTimeChanged();
    void hitTestInView(HitTestResult& result, const Offset& position, int viewId) override;
    void dispatchEvent(const PointerEvent& event, const HitTestResult& hitTestResult) override;
    void handleEvent(const PointerEvent& event, const HitTestEntry& entry) override;

    std::queue<PointerEvent> _pendingPointerEvents;
    PointerRouter _pointerRouter;
    GestureArenaManager _gestureArena;
    PointerSignalResolver _pointerSignalResolver;
    std::unordered_map<int, HitTestResult> _hitTests;
    _Resampler _resampler;
    bool _resamplingEnabled = false;
    Duration _samplingOffset;
    SamplingClock _samplingClock;
    PlatformDispatcher platformDispatcher = PlatformDispatcher::GetInstance();
    
};

} // namespace flutter
#endif // GESTURE_BINDING_H