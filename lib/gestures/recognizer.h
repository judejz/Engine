#ifndef RECOGNIZER_H
#define RECOGNIZER_H

#include <map>
#include <set>
#include <optional>
#include <memory>
#include <functional>
#include <string>

// #include "offset.h"
#include "flutter/lib/base/geometry.h"
#include "arena.h"
#include "team.h"
#include "pointer_router.h"
// #include "gesture_binding.h"
#include "duration.h"
#include "matrix4.h"
#include "gesture_types.h"
#include "utils.h"

namespace keels {
class GestureRecognizer : public GestureArenaMember {
public:
    using AllowedButtonsFilter = std::function<bool(int)>;

    GestureRecognizer(
        std::optional<std::string> debugOwner = std::nullopt,
        std::optional<std::set<PointerDeviceKind>> supportedDevices = std::nullopt,
        std::optional<AllowedButtonsFilter> allowedButtonsFilter = std::nullopt
    );

    virtual ~GestureRecognizer();

    virtual void addPointerPanZoom(const PointerPanZoomStartEvent& event);
    virtual void addPointer(const PointerDownEvent& event);

    virtual void dispose();
    virtual std::string debugDescription() const = 0;

protected:
    virtual void addAllowedPointerPanZoom(const PointerPanZoomStartEvent& event);
    virtual void addAllowedPointer(const PointerDownEvent& event);
    virtual void handleNonAllowedPointer(const PointerDownEvent& event);
    virtual void handleNonAllowedPointerPanZoom(const PointerPanZoomStartEvent& event);

    virtual bool isPointerAllowed(const PointerDownEvent& event);
    virtual bool isPointerPanZoomAllowed(const PointerPanZoomStartEvent& event);

    PointerDeviceKind getKindForPointer(int pointer) const;

    template <typename T>
    std::optional<T> invokeCallback(const std::string& name, std::function<T()> callback, std::function<std::string()> debugReport = nullptr);

    std::optional<std::string> debugOwner;
    std::optional<std::set<PointerDeviceKind>> supportedDevices;
    AllowedButtonsFilter allowedButtonsFilter;

private:
    std::map<int, PointerDeviceKind> pointerToKind;
};

class OneSequenceGestureRecognizer : public GestureRecognizer {
public:
    OneSequenceGestureRecognizer(
        std::optional<std::string> debugOwner = std::nullopt,
        std::optional<std::set<PointerDeviceKind>> supportedDevices = std::nullopt,
        std::optional<AllowedButtonsFilter> allowedButtonsFilter = std::nullopt
    );

    virtual ~OneSequenceGestureRecognizer();

    virtual void handleEvent(const PointerEvent& event) = 0;
    virtual void acceptGesture(int pointer) override;
    virtual void rejectGesture(int pointer) override;
    virtual void didStopTrackingLastPointer(int pointer);
    virtual std::string debugDescription() const override {
        return "OneSequenceGestureRecognizer";
    }

protected:
    virtual void resolve(GestureDisposition disposition);
    virtual void resolvePointer(int pointer, GestureDisposition disposition);

    void startTrackingPointer(int pointer, Matrix4 transform = Matrix4::identity());
    void stopTrackingPointer(int pointer);
    void stopTrackingIfPointerNoLongerDown(const PointerEvent& event);

private:
    std::map<int, GestureArenaEntry> entries;
    std::set<int> trackedPointers;
    std::optional<GestureArenaTeam> team;
};

class OffsetPair {
public:
    OffsetPair(const Offset& local, const Offset& global) : local(local), global(global) {}

    static OffsetPair fromEventPosition(const PointerEvent& event);
    static OffsetPair fromEventDelta(const PointerEvent& event);

    OffsetPair operator+(const OffsetPair& other) const;
    OffsetPair operator-(const OffsetPair& other) const;

    Offset local;
    Offset global;
};

class PrimaryPointerGestureRecognizer : public OneSequenceGestureRecognizer {
public:
    PrimaryPointerGestureRecognizer(
        std::optional<Duration> deadline = std::nullopt,
        std::optional<double> preAcceptSlopTolerance = std::nullopt,
        std::optional<double> postAcceptSlopTolerance = std::nullopt,
        std::optional<std::string> debugOwner = std::nullopt,
        std::optional<std::set<PointerDeviceKind>> supportedDevices = std::nullopt,
        std::optional<AllowedButtonsFilter> allowedButtonsFilter = std::nullopt
    );

    virtual ~PrimaryPointerGestureRecognizer();

    virtual void handlePrimaryPointer(const PointerEvent& event) = 0;
    virtual void didExceedDeadline();
    virtual void didExceedDeadlineWithEvent(const PointerEvent& event);
    virtual std::string debugDescription() const override {
        return "PrimaryPointerGestureRecognizer";
    }

protected:
    virtual void handleEvent(const PointerEvent& event) override;
    std::optional<int> primaryPointer;
    GestureRecognizerState state = GestureRecognizerState::ready;
private:
    void stopTimer();

    std::optional<Duration> deadline;
    std::optional<double> preAcceptSlopTolerance;
    std::optional<double> postAcceptSlopTolerance;
    std::optional<OffsetPair> initialPosition;
    // bool gestureAccepted = false;
    std::unique_ptr<Timer> timer;
};
}
#endif // RECOGNIZER_H