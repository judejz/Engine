#ifndef FLUTTER_LIB_GESTURES_RECOGNIZER_H_
#define FLUTTER_LIB_GESTURES_RECOGNIZER_H_

#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>

#include "flutter/lib/base/duration.h"
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/base/matrix4.h"
#include "flutter/lib/gestures/arena.h"
#include "flutter/lib/gestures/constants.h"
#include "flutter/lib/gestures/pointer_router.h"
#include "flutter/lib/gestures/team.h"
#include "flutter/lib/gestures/utils.h"

namespace keels {

using AllowedButtonsFilter = std::function<bool(int)>;

template <typename T> using RecognizerCallback = std::function<void(T)>;

enum class DragStartBehavior {
    down,
    start,
};

enum class GestureRecognizerState { ready, possible, defunct };

enum class MultitouchDragStrategy {
    latestPointer,
    averageBoundaryPointers,
    sumAllPointers
};

class GestureRecognizer : public GestureArenaMember {
public:
    GestureRecognizer(std::optional<std::string> debugOwner = std::nullopt,
                      std::optional<std::set<PointerDeviceKind>>
                          supportedDevices = std::nullopt,
                      std::optional<AllowedButtonsFilter> allowedButtonsFilter =
                          std::nullopt);

    virtual ~GestureRecognizer();
    static bool _defaultButtonAcceptBehavior(int buttons);
    virtual void
    addPointerPanZoom(std::shared_ptr<PointerPanZoomStartEvent> &event);
    virtual void addPointer(std::shared_ptr<PointerDownEvent> &event);

    virtual void dispose();
    virtual std::string debugDescription() const;

    std::string getType() override { return "GestureRecognizer"; }
    // TODO
    // void debugFillProperties(DiagnosticPropertiesBuilder properties);

protected:
    virtual void
    addAllowedPointerPanZoom(std::shared_ptr<PointerPanZoomStartEvent> &event);
    virtual void addAllowedPointer(std::shared_ptr<PointerDownEvent> &event);
    virtual void
    handleNonAllowedPointer(std::shared_ptr<PointerDownEvent> &event);
    virtual void handleNonAllowedPointerPanZoom(
        std::shared_ptr<PointerPanZoomStartEvent> &event);

    virtual bool isPointerAllowed(std::shared_ptr<PointerDownEvent> &event);
    virtual bool
    isPointerPanZoomAllowed(std::shared_ptr<PointerPanZoomStartEvent> &event);

    PointerDeviceKind getKindForPointer(int pointer) const;

    template <typename T>
    std::optional<T>
    invokeCallback(const std::string &name, std::function<T()> callback,
                   std::function<std::string()> debugReport = nullptr) {
        // TODO： Not yet implemented debugPrintRecognizerCallbacksTrace
        if (callback) {
            return callback();
        }
        return std::nullopt;
    }

    void invokeCallback(const std::string &name, std::function<void()> callback,
                        std::function<std::string()> debugReport = nullptr);

    // TODO： debugowner's type is object in dart
    std::optional<std::string> debugOwner;
    std::optional<DeviceGestureSettings> gestureSettings;
    std::optional<std::set<PointerDeviceKind>> supportedDevices;
    AllowedButtonsFilter _allowedButtonsFilter = _defaultButtonAcceptBehavior;

    std::unordered_map<int, PointerDeviceKind> _pointerToKind;
};

class OneSequenceGestureRecognizer
    : public GestureRecognizer,
      public std::enable_shared_from_this<OneSequenceGestureRecognizer> {
public:
    OneSequenceGestureRecognizer(
        std::optional<std::string> debugOwner = std::nullopt,
        std::optional<std::set<PointerDeviceKind>> supportedDevices =
            std::nullopt,
        std::optional<AllowedButtonsFilter> allowedButtonsFilter =
            std::nullopt);

    virtual ~OneSequenceGestureRecognizer();
    virtual void
    addAllowedPointer(std::shared_ptr<PointerDownEvent> &event) override;
    virtual void handleEvent(std::shared_ptr<PointerEvent> event) = 0;
    virtual void
    handleNonAllowedPointer(std::shared_ptr<PointerDownEvent> &event) override;
    virtual void acceptGesture(int pointer) override;
    virtual void rejectGesture(int pointer) override;
    virtual void didStopTrackingLastPointer(int pointer) = 0;
    virtual void dispose() override;
    virtual std::string debugDescription() const override {
        return "OneSequenceGestureRecognizer";
    }
    std::shared_ptr<GestureArenaTeam> getTeam() const;
    void setTeam(const std::shared_ptr<GestureArenaTeam>& team);

    std::string getType() override { return "OneSequenceGestureRecognizer"; }

protected:
    virtual void resolve(const GestureDisposition &disposition);
    virtual void resolvePointer(int pointer, GestureDisposition disposition);

    void
    startTrackingPointer(int pointer,
                         std::shared_ptr<Matrix4> transform =
                             std::make_shared<Matrix4>(Matrix4::identity()));
    void stopTrackingPointer(int pointer);
    void stopTrackingIfPointerNoLongerDown(std::shared_ptr<PointerEvent> event);
    std::shared_ptr<GestureArenaEntry> _addPointerToArena(int pointer);

private:
    std::map<int, std::shared_ptr<GestureArenaEntry>> _entries;
    std::set<int> _trackedPointers;
    std::shared_ptr<GestureArenaTeam> _team;
    PointerRoute _route;
};

class OffsetPair {
public:
    OffsetPair(const Offset &local, const Offset &global)
        : local(local), global(global) {}

    static OffsetPair
    fromEventPosition(const std::shared_ptr<PointerEvent> &event);
    static OffsetPair
    fromEventDelta(const std::shared_ptr<PointerEvent> &event);
    static const OffsetPair zero;

    OffsetPair operator+(const OffsetPair &other) const;
    OffsetPair operator-(const OffsetPair &other) const;

    Offset local;
    Offset global;
};

class PrimaryPointerGestureRecognizer : public OneSequenceGestureRecognizer {
public:
    PrimaryPointerGestureRecognizer(
        std::optional<Duration> deadline = std::nullopt,
        std::optional<double> preAcceptSlopTolerance = kTouchSlop,
        std::optional<double> postAcceptSlopTolerance = kTouchSlop,
        std::optional<std::string> debugOwner = std::nullopt,
        std::optional<std::set<PointerDeviceKind>> supportedDevices =
            std::nullopt,
        std::optional<AllowedButtonsFilter> allowedButtonsFilter =
            std::nullopt);

    virtual ~PrimaryPointerGestureRecognizer();
    virtual void acceptGesture(int pointer) override;
    virtual void rejectGesture(int pointer) override;
    virtual void
    addAllowedPointer(std::shared_ptr<PointerDownEvent> &event) override;
    virtual void handleEvent(std::shared_ptr<PointerEvent> event) override;
    virtual void
    handleNonAllowedPointer(std::shared_ptr<PointerDownEvent> &event) override;
    virtual void handlePrimaryPointer(std::shared_ptr<PointerEvent> event) = 0;
    virtual void didExceedDeadline();
    virtual void
    didExceedDeadlineWithEvent(std::shared_ptr<PointerEvent> event);
    virtual std::string debugDescription() const override {
        return "PrimaryPointerGestureRecognizer";
    }
    virtual void didStopTrackingLastPointer(int pointer) override;
    virtual void dispose() override;
    std::optional<Duration> deadline;

    GestureRecognizerState getState() { return _state; }
    std::optional<int64_t> getPrimaryPointer() { return _primaryPointer; }
    std::optional<OffsetPair> getInitialPosition() { return _initialPosition; }

protected:
    virtual double _getGlobalDistance(std::shared_ptr<PointerEvent> &event);
    virtual void _stopTimer();
    std::optional<OffsetPair> _initialPosition{};
    std::optional<int64_t> _primaryPointer{};
    std::optional<double> preAcceptSlopTolerance;
    std::optional<double> postAcceptSlopTolerance;
    GestureRecognizerState _state = GestureRecognizerState::ready;

private:
    bool _gestureAccepted = false;
    std::shared_ptr<FakeTimer> _timer;
};
} // namespace keels
#endif // FLUTTER_LIB_GESTURES_RECOGNIZER_H_
