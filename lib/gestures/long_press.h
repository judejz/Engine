#ifndef FLUTTER_LIB_GESTURES_LONG_PRESS_H_
#define FLUTTER_LIB_GESTURES_LONG_PRESS_H_

#include <functional>
#include <optional>
#include <memory>
#include <string>

#include "flutter/lib/base/geometry.h"
#include "flutter/lib/gestures/recognizer.h"
#include "flutter/lib/gestures/velocity_tracker.h"

namespace keels {
class LongPressDownDetails;
class LongPressStartDetails;
class LongPressMoveUpdateDetails;
class LongPressEndDetails;

using GestureLongPressDownCallback = std::function<void(const LongPressDownDetails&)>;
using GestureLongPressCancelCallback = std::function<void()>;
using GestureLongPressCallback = std::function<void()>;
using GestureLongPressStartCallback = std::function<void(const LongPressStartDetails&)>;
using GestureLongPressMoveUpdateCallback = std::function<void(const LongPressMoveUpdateDetails&)>;
using GestureLongPressUpCallback = std::function<void()>;
using GestureLongPressEndCallback = std::function<void(const LongPressEndDetails&)>;

class LongPressDownDetails {
public:
    LongPressDownDetails(const Offset& globalPosition = Offset::zero, 
                         const std::optional<Offset>& localPosition = std::nullopt,
                         PointerDeviceKind kind = PointerDeviceKind::UNKNOWN)
        : globalPosition(globalPosition), 
          localPosition(localPosition.value_or(globalPosition)), 
          kind(kind) {}

    Offset globalPosition;
    Offset localPosition;
    PointerDeviceKind kind;
};

class LongPressStartDetails {
public:
    LongPressStartDetails(const Offset& globalPosition = Offset::zero, 
                          const std::optional<Offset>& localPosition = std::nullopt)
        : globalPosition(globalPosition), 
          localPosition(localPosition.value_or(globalPosition)) {}

    Offset globalPosition;
    Offset localPosition;
};

class LongPressMoveUpdateDetails {
public:
    LongPressMoveUpdateDetails(const Offset& globalPosition = Offset::zero, 
                               const std::optional<Offset>& localPosition = std::nullopt,
                               const Offset& offsetFromOrigin = Offset::zero,
                               const std::optional<Offset>& localOffsetFromOrigin = std::nullopt)
        : globalPosition(globalPosition), 
          localPosition(localPosition.value_or(globalPosition)), 
          offsetFromOrigin(offsetFromOrigin), 
          localOffsetFromOrigin(localOffsetFromOrigin.value_or(offsetFromOrigin)) {}

    Offset globalPosition;
    Offset localPosition;
    Offset offsetFromOrigin;
    Offset localOffsetFromOrigin;
};

class LongPressEndDetails {
public:
    LongPressEndDetails(const Offset& globalPosition = Offset::zero, 
                        const std::optional<Offset>& localPosition = std::nullopt,
                        const Velocity& velocity = Velocity::zero)
        : globalPosition(globalPosition), 
          localPosition(localPosition.value_or(globalPosition)), 
          velocity(velocity) {}

    Offset globalPosition;
    Offset localPosition;
    Velocity velocity;
};

class LongPressGestureRecognizer : public PrimaryPointerGestureRecognizer {
public:
    LongPressGestureRecognizer(
        std::optional<Duration> duration = std::nullopt,
        std::optional<double> preAcceptSlopTolerance = std::nullopt,
        std::optional<double> postAcceptSlopTolerance = std::nullopt,
        std::optional<std::set<PointerDeviceKind>> supportedDevices = std::nullopt,
        std::optional<std::string> debugOwner = std::nullopt,
        std::optional<std::function<bool(int)>> allowedButtonsFilter = std::nullopt
    );

    bool isPointerAllowed(std::shared_ptr<PointerDownEvent> &event) override;
    void didExceedDeadline() override;
    void handlePrimaryPointer(std::shared_ptr<PointerEvent> event) override;
    void resolve(const GestureDisposition& disposition) override;
    void acceptGesture(int pointer) override;
    std::string debugDescription() const override;

    GestureLongPressDownCallback* onLongPressDown = nullptr;
    GestureLongPressCancelCallback* onLongPressCancel = nullptr;
    GestureLongPressCallback* onLongPress = nullptr;
    GestureLongPressStartCallback* onLongPressStart = nullptr;
    GestureLongPressMoveUpdateCallback* onLongPressMoveUpdate = nullptr;
    GestureLongPressUpCallback* onLongPressUp = nullptr;
    GestureLongPressEndCallback* onLongPressEnd = nullptr;

    GestureLongPressDownCallback* onSecondaryLongPressDown = nullptr;
    GestureLongPressCancelCallback* onSecondaryLongPressCancel = nullptr;
    GestureLongPressCallback* onSecondaryLongPress = nullptr;
    GestureLongPressStartCallback* onSecondaryLongPressStart = nullptr;
    GestureLongPressMoveUpdateCallback* onSecondaryLongPressMoveUpdate = nullptr;
    GestureLongPressUpCallback* onSecondaryLongPressUp = nullptr;
    GestureLongPressEndCallback* onSecondaryLongPressEnd = nullptr;

    GestureLongPressDownCallback* onTertiaryLongPressDown = nullptr;
    GestureLongPressCancelCallback* onTertiaryLongPressCancel = nullptr;
    GestureLongPressCallback* onTertiaryLongPress = nullptr;
    GestureLongPressStartCallback* onTertiaryLongPressStart = nullptr;
    GestureLongPressMoveUpdateCallback* onTertiaryLongPressMoveUpdate = nullptr;
    GestureLongPressUpCallback* onTertiaryLongPressUp = nullptr;
    GestureLongPressEndCallback* onTertiaryLongPressEnd = nullptr;

private:
    void _checkLongPressDown(std::shared_ptr<PointerDownEvent> &event);
    void _checkLongPressCancel();
    void _checkLongPressStart();
    void _checkLongPressMoveUpdate(std::shared_ptr<PointerEvent> &event);
    void _checkLongPressEnd(std::shared_ptr<PointerEvent> &event);
    void _reset();

    bool _longPressAccepted = false;
    std::optional<OffsetPair> _longPressOrigin;
    std::optional<int> _initialButtons;
    std::unique_ptr<VelocityTracker> _velocityTracker;
};
} // namespace keels
#endif // FLUTTER_LIB_GESTURES_LONG_PRESS_H_