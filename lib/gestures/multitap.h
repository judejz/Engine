#ifndef FLUTTER_LIB_GESTURES_MULTITAP_H_
#define FLUTTER_LIB_GESTURES_MULTITAP_H_

#include <functional>
#include <memory>
#include <unordered_map>
#include <vector>
#include "arena.h"
#include "events.h"
#include "recognizer.h"
#include "gesture_binding.h"
#include "tap.h"

namespace keels {

class SerialTapDownDetails;
class SerialTapUpDetails;
class SerialTapCancelDetails;
class MultiTapGestureRecognizer;

// 定义回调函数类型
using GestureDoubleTapCallback = std::function<void()>;
using GestureMultiTapDownCallback = std::function<void(int64_t, const TapDownDetails&)>;
using GestureMultiTapUpCallback = std::function<void(int64_t, const TapUpDetails&)>;
using GestureMultiTapCallback = std::function<void(int64_t)>;
using GestureMultiTapCancelCallback = std::function<void(int64_t)>;
using GestureSerialTapDownCallback = std::function<void(const SerialTapDownDetails&)>;
using GestureSerialTapCancelCallback = std::function<void(const SerialTapCancelDetails&)>;
using GestureSerialTapUpCallback = std::function<void(const SerialTapUpDetails&)>;

// 倒计时类
class _CountdownZoned {
public:
    _CountdownZoned(Duration duration);
    bool timeout() const;

private:
    void _onTimeout();
    bool _timeout = false;
};

// 点击追踪器类
class _TapTracker {
public:
    _TapTracker(const std::shared_ptr<PointerDownEvent>& event,
                std::shared_ptr<GestureArenaEntry> entry,
                Duration doubleTapMinTime,
                const std::optional<DeviceGestureSettings>& gestureSettings);
    virtual ~_TapTracker() = default;
    std::optional<DeviceGestureSettings> gestureSettings;
    int64_t pointer;
    std::shared_ptr<GestureArenaEntry> entry;
    Offset _initialGlobalPosition;
    int64_t initialButtons;
    std::unique_ptr<_CountdownZoned> _doubleTapMinTimeCountdown;

    void startTrackingPointer(const PointerRoute& route, std::shared_ptr<Matrix4> transform);
    virtual void stopTrackingPointer(const PointerRoute& route);
    bool isWithinGlobalTolerance(const std::shared_ptr<PointerEvent>& event, double tolerance) const;
    bool hasElapsedMinTime() const;
    bool hasSameButton(std::shared_ptr<PointerDownEvent> event) const;

private:
    bool _isTrackingPointer = false;
};

// 双击手势识别器类
class DoubleTapGestureRecognizer : public GestureRecognizer {
public:
    DoubleTapGestureRecognizer(
        std::optional<std::string> debugOwner = std::nullopt,
        std::optional<std::set<PointerDeviceKind>> supportedDevices = std::nullopt,
        std::optional<AllowedButtonsFilter> allowedButtonsFilter = std::nullopt);

    GestureTapDownCallback onDoubleTapDown;
    GestureDoubleTapCallback onDoubleTap;
    GestureTapCancelCallback onDoubleTapCancel;

    void addAllowedPointer(std::shared_ptr<PointerDownEvent> &event) override;
    void acceptGesture(int pointer) override;
    void rejectGesture(int pointer) override;
    void dispose() override;
    bool isPointerAllowed(std::shared_ptr<PointerDownEvent> &event) override;
    std::string debugDescription() const override;

    std::string getType() override {
        return "DoubleTapGestureRecognizer";
    }

private:
    void _trackTap(const std::shared_ptr<PointerDownEvent>& event);
    void _handleEvent(const std::shared_ptr<PointerEvent>& event);
    void _reject(const std::shared_ptr<_TapTracker>& tracker);
    void _reset();
    void _registerFirstTap(const std::shared_ptr<_TapTracker>& tracker);
    void _registerSecondTap(const std::shared_ptr<_TapTracker>& tracker);
    void _clearTrackers();
    static bool _defaultButtonAcceptBehavior(int buttons);
    void _freezeTracker(const std::shared_ptr<_TapTracker>& tracker);
    void _startDoubleTapTimer();
    void _stopDoubleTapTimer();
    void _checkUp(int64_t buttons);
    void _checkCancel();

    std::shared_ptr<FakeTimer> _doubleTapTimer;
    std::shared_ptr<_TapTracker> _firstTap;
    std::unordered_map<int64_t, std::shared_ptr<_TapTracker>> _trackers;
    PointerRoute _route;
};

// 多点击手势类
class _TapGesture : public _TapTracker {
public:
    _TapGesture(std::shared_ptr<MultiTapGestureRecognizer> gestureRecognizer,
                const std::shared_ptr<PointerEvent>& event,
                Duration longTapDelay,
                const std::optional<DeviceGestureSettings> gestureSettings);
    virtual ~_TapGesture() = default;
    void handleEvent(const std::shared_ptr<PointerEvent>& event);
    void stopTrackingPointer(const PointerRoute& route) override;
    void accept();
    void reject();
    void cancel();

private:
    void _check();

    std::shared_ptr<MultiTapGestureRecognizer> gestureRecognizer;
    bool _wonArena = false;
    std::shared_ptr<FakeTimer> _timer;
    OffsetPair _lastPosition;
    std::unique_ptr<OffsetPair> _finalPosition;
    PointerRoute _route;
};

class MultiTapGestureRecognizer : public GestureRecognizer, public std::enable_shared_from_this<MultiTapGestureRecognizer> {
public:
    MultiTapGestureRecognizer(
        Duration longTapDelay = Duration::Zero(),
        std::optional<std::string> debugOwner = std::nullopt,
        std::optional<std::set<PointerDeviceKind>> supportedDevices = std::nullopt,
        std::optional<AllowedButtonsFilter> allowedButtonsFilter = std::nullopt);

    GestureMultiTapDownCallback onTapDown;
    GestureMultiTapUpCallback onTapUp;
    GestureMultiTapCallback onTap;
    GestureMultiTapCancelCallback onTapCancel;
    Duration longTapDelay;
    GestureMultiTapDownCallback onLongTapDown;

    void addAllowedPointer(std::shared_ptr<PointerDownEvent> &event) override;
    void acceptGesture(int pointer) override;
    void rejectGesture(int pointer) override;
    void dispose() override;
    std::string debugDescription() const override;
    void _dispatchLongTap(int64_t pointer, const OffsetPair& lastPosition);
    void _dispatchCancel(int64_t pointer);
    void _dispatchTap(int64_t pointer, const OffsetPair& position);
    
    std::string getType() override {
        return "MultiTapGestureRecognizer";
    }
private:
    std::unordered_map<int64_t, std::shared_ptr<_TapGesture>> _gestureMap;
};

// 连续点击手势识别器类
class SerialTapGestureRecognizer : public GestureRecognizer {
public:
    SerialTapGestureRecognizer(
        std::optional<std::string> debugOwner = std::nullopt,
        std::optional<std::set<PointerDeviceKind>> supportedDevices = std::nullopt,
        std::optional<AllowedButtonsFilter> allowedButtonsFilter = std::nullopt);

    GestureSerialTapDownCallback onSerialTapDown;
    GestureSerialTapCancelCallback onSerialTapCancel;
    GestureSerialTapUpCallback onSerialTapUp;

    bool isTrackingPointer() const;
    void addAllowedPointer(std::shared_ptr<PointerDownEvent> &event) override;
    void acceptGesture(int pointer) override;
    void rejectGesture(int pointer) override;
    void dispose() override;
    bool isPointerAllowed(std::shared_ptr<PointerDownEvent> &event) override;
    std::string debugDescription() const override;
    std::string getType() override {
        return "SerialTapGestureRecognizer";
    }

private:
    bool _representsSameSeries(const std::shared_ptr<_TapTracker> &tap,
                               std::shared_ptr<PointerDownEvent> &event);
    void _trackTap(const std::shared_ptr<PointerDownEvent>& event);
    void _handleEvent(const std::shared_ptr<PointerEvent>& event);
    void _rejectPendingTap();
    void _reset();
    void _registerTap(const std::shared_ptr<PointerUpEvent>& event, const std::shared_ptr<_TapTracker>& tracker);
    void _stopTrackingPointer(const std::shared_ptr<_TapTracker>& tracker);
    void _startSerialTapTimer();
    void _stopSerialTapTimer();
    void _checkUp(const std::shared_ptr<PointerUpEvent>& event, const std::shared_ptr<_TapTracker>& tracker);
    void _checkCancel(int64_t count);

    std::unique_ptr<std::function<void()>> _serialTapTimer;
    std::vector<std::shared_ptr<_TapTracker>> _completedTaps;
    std::unordered_map<int64_t, GestureDisposition> _gestureResolutions;
    std::shared_ptr<_TapTracker> _pendingTap;
    PointerRoute _route;
};

class SerialTapCancelDetails {
public:
    SerialTapCancelDetails(int count = 1) : count(count) {
        assert(count > 0);
    }
    int count;
};

class SerialTapDownDetails {
public:
SerialTapDownDetails(
        PointerDeviceKind kind,    
        const Offset& globalPosition = Offset::zero,
        const std::optional<Offset> localPosition = std::nullopt,
        int64_t buttons = 0,
        int64_t count = 1
    ) : kind(kind),
        globalPosition(globalPosition),
        localPosition(localPosition.has_value() ? localPosition.value() : globalPosition),
        buttons(buttons),
        count(count) {
        assert(count > 0);
    }
    PointerDeviceKind kind;
    Offset globalPosition;
    Offset localPosition;
    int buttons;
    int count;
};

class SerialTapUpDetails {
public:
    // 构造函数
    SerialTapUpDetails(
        PointerDeviceKind kind,
        const Offset& globalPosition = Offset::zero,
        const std::optional<Offset> localPosition = std::nullopt,        
        int64_t count = 1
    ) : kind(kind),
        globalPosition(globalPosition),
        localPosition(localPosition.has_value() ? localPosition.value() : globalPosition),
        count(count) {
        assert(count > 0);
    }
    const std::optional<PointerDeviceKind> kind = std::nullopt;
    const Offset globalPosition;
    const Offset localPosition;
    const int count;
};
}  // namespace keels
#endif  // FLUTTER_LIB_GESTURES_MULTITAP_H_
