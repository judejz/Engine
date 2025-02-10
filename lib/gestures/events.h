#ifndef FLUTTER_LIB_GESTURES_EVENTS_H_
#define FLUTTER_LIB_GESTURES_EVENTS_H_

#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>
#include <optional>
#include <vector>

#include "constants.h"
#include "duration.h"
#include "flutter/lib/base/geometry.h"
#include "lsq_solver.h"
#include "gesture_settings.h"
#include "matrix4.h"

namespace keels {
/// The bit of [PointerEvent.buttons] that corresponds to a cross-device
/// behavior of "primary operation".
///
/// More specifically, it includes:
///
///  * [kTouchContact]: The pointer contacts the touch screen.
///  * [kStylusContact]: The stylus contacts the screen.
///  * [kPrimaryMouseButton]: The primary mouse button.
const int64_t kPrimaryButton = 0x01;

/// The bit of [PointerEvent.buttons] that corresponds to a cross-device
/// behavior of "secondary operation".
///
/// It is equivalent to:
///
///  * [kPrimaryStylusButton]: The stylus' primary button.
///  * [kSecondaryMouseButton]: The secondary mouse button.
const int64_t kSecondaryButton = 0x02;

/// The bit of [PointerEvent.buttons] that corresponds to the primary mouse button.
///
/// The primary mouse button is typically the left button on the top of the
/// mouse but can be reconfigured to be a different physical button.
const int64_t kPrimaryMouseButton = kPrimaryButton;

/// The bit of [PointerEvent.buttons] that corresponds to the secondary mouse button.
///
/// The secondary mouse button is typically the right button on the top of the
/// mouse but can be reconfigured to be a different physical button.
const int64_t kSecondaryMouseButton = kSecondaryButton;

/// The bit of [PointerEvent.buttons] that corresponds to when a stylus
/// contacting the screen.
const int64_t kStylusContact = kPrimaryButton;

/// The bit of [PointerEvent.buttons] that corresponds to the primary stylus button.
const int64_t kPrimaryStylusButton = kSecondaryButton;

/// The bit of [PointerEvent.buttons] that corresponds to a cross-device
/// behavior of "tertiary operation".
///
/// It is equivalent to:
///
///  * [kMiddleMouseButton]: The tertiary mouse button.
///  * [kSecondaryStylusButton]: The secondary button on a stylus. This is considered
///    a tertiary button as the primary button of a stylus already corresponds to a
///    "secondary operation" (where stylus contact is the primary operation).
const int64_t kTertiaryButton = 0x04;

/// The bit of [PointerEvent.buttons] that corresponds to the middle mouse button.
const int64_t kMiddleMouseButton = kTertiaryButton;

/// The bit of [PointerEvent.buttons] that corresponds to the secondary stylus button.
const int64_t kSecondaryStylusButton = kTertiaryButton;

/// The bit of [PointerEvent.buttons] that corresponds to the back mouse button.
const int64_t kBackMouseButton = 0x08;

/// The bit of [PointerEvent.buttons] that corresponds to the forward mouse button.
const int64_t kForwardMouseButton = 0x10;

/// The bit of [PointerEvent.buttons] that corresponds to the pointer contacting
/// a touch screen.
const int64_t kTouchContact = kPrimaryButton;

// TODO: should be implement in foundation bitfield
const int64_t kMaxUnsignedSMI = 0x3FFFFFFFFFFFFFFF; 

/// The bit of [PointerEvent.buttons] that corresponds to the nth mouse button.
int64_t nthMouseButton(int64_t number);

/// The bit of [PointerEvent.buttons] that corresponds to the nth stylus button.
int64_t nthStylusButton(int64_t number);

/// Returns the button of `buttons` with the smallest integer.
///
/// The `buttons` parameter is a bit field where each set bit represents a button.
/// This function returns the set bit closest to the least significant bit.
///
/// It returns zero when `buttons` is zero.
int64_t smallestButton(int64_t buttons);

/// Returns whether `buttons` contains one and only one button.
///
/// The `buttons` parameter is a bit field where each set bit represents a button.
/// This function returns whether there is only one set bit in the given integer.
/// 
/// It returns false when `buttons` is zero.
bool isSingleButton(int64_t buttons);

enum class PointerDeviceKind {
    Touch,      // Touch device
    Mouse,      // Mouse device
    Stylus,     // Stylus device
    InvertedStylus, // Inverted stylus device
    Trackpad,   // Trackpad device
    Unknown     // Unknown device
};

/// Determine the appropriate hit slop pixels based on the [kind] of pointer.
double computeHitSlop(PointerDeviceKind kind, std::optional<DeviceGestureSettings> settings);

/// Determine the appropriate scale slop pixels based on the [kind] of pointer.
double computeScaleSlop(PointerDeviceKind kind);

/// Determine the appropriate pan slop pixels based on the [kind] of pointer.
double computePanSlop(PointerDeviceKind kind, std::optional<DeviceGestureSettings> settings);

enum class PointerEventType {
    kPointerAdded,
    kPointerButton,
    kPointerCancel,
    kPointerDown,
    kPointerEnter,
    kPointerEvent,
    kPointerExit,
    kPointerHover,
    kPointerMove,
    kPointerPanZoomEnd,
    kPointerPanZoomStart,
    kPointerPanZoomUpdate,
    kPointerScale,
    kPointerScroll,
    kPointerScrollInertiaCancel,
    kPointerSignal,
    kPointerRemoved,
    kPointerUp,
    kTransPointerAdded,
    kTransPointerButton,
    kTransPointerCancel,
    kTransPointerDown,
    kTransPointerEnter,
    kTransPointerExit,
    kTransPointerHover,
    kTransPointerMove,
    kTransPointerPanZoomEnd,
    kTransPointerPanZoomStart,
    kTransPointerPanZoomUpdate,
    kTransPointerScale,
    kTransPointerScroll,
    kTransPointerScrollInertiaCancel,
    kTransPointerRemoved,
    kTransPointerUp,
    kUnknown,
};

// TODO: implement debugger

/*
 * The original inheritance relationship was :
 * PointerEvent ---> _AbstractPointerEvent ---> _TransformedPointerEvent --\
 *                                               /----------------------------> _TransformedPointerXXXEvent
 * mixin _CopyPointerXXXEvent on PointerEvent ---> PointerXXXEvent ------/
 * 
 * However, the current relationship is :
 * PointerEvent(contains methods in _TransformedPointerEvent) ---> PointerXXXEvent --> _TransformedPointerXXXEvent
 *
 * CopyWith method in mixin _CopyPointerXXXEvent is implemented in the
 * PointerXXXEvent type and is also inherited by _TransformedPointerXXXEvent.
 *
 * The reason for deleting _AbstractPointerEvent is that in Dart's syntax, it
 * completely implements PointerEvent but does not add any new members or
 * interfaces. Therefore, it is considered that these two types are the same. 
 *
 * At the same time, since the _AbstractPointerEvent type has been removed, and
 * whether the subclass PointerXXXEvent has been transformed is recorded by
 * 'isTransformed'. Therefore, the common methods in _TransformedPointerEvent
 * are placed in the parent class PointerEvent, and the return values of these
 * methods are controlled by 'isTransformed'.
 *
 * The _TransformedPointerXXXEvent class is used to store the transformed
 * pointer event. The PointerXXXEvent class is used to store the original
 * pointer event.
 */

class PointerEvent {
public:
    virtual ~PointerEvent() = default;

    // Pure virtual function, needs to be implemented in derived classes
    virtual std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const = 0;

    static Offset transformPosition(const Matrix4* transform, const Offset& position);

    static Offset transformDeltaViaPositions(
        const Matrix4* transform,
        const Offset& transformedEndPosition,
        const Offset& untransformedEndPosition,
        const Offset& untransformedDelta);

    static Matrix4 removePerspectiveTransform(const Matrix4* transform);

    virtual PointerEventType getType() const;

    virtual double getDistanceMin() const;

    virtual std::shared_ptr<PointerEvent> copyWith(
        std::optional<int64_t> viewId = std::nullopt,
        std::optional<int64_t> embedderId = std::nullopt,
        std::optional<Duration> timeStamp = std::nullopt,
        std::optional<int64_t> pointer = std::nullopt,
        std::optional<PointerDeviceKind> kind = std::nullopt,
        std::optional<int64_t> device = std::nullopt,
        std::optional<Offset> position = std::nullopt,
        std::optional<Offset> delta = std::nullopt,
        std::optional<int64_t> buttons = std::nullopt,
        std::optional<bool> obscured = std::nullopt,
        std::optional<double> pressure = std::nullopt,
        std::optional<double> pressureMin = std::nullopt,
        std::optional<double> pressureMax = std::nullopt,
        std::optional<double> distance = std::nullopt,
        std::optional<double> distanceMax = std::nullopt,
        std::optional<double> size = std::nullopt,
        std::optional<double> radiusMajor = std::nullopt,
        std::optional<double> radiusMinor = std::nullopt,
        std::optional<double> radiusMin = std::nullopt,
        std::optional<double> radiusMax = std::nullopt,
        std::optional<double> orientation = std::nullopt,
        std::optional<double> tilt = std::nullopt,
        std::optional<bool> synthesized = std::nullopt) const = 0;

    // The following functions are from abstract class _TransformedPointerEvent.
    virtual int64_t getViewId() const;
    virtual int64_t getEmbedderId() const;
    virtual Duration getTimeStamp() const;
    virtual int64_t getPointer() const;
    virtual PointerDeviceKind getKind() const;
    virtual int64_t getDevice() const;
    virtual Offset getPosition() const;
    virtual Offset getDelta() const;
    virtual int64_t getButtons() const;
    virtual bool isDown() const;
    virtual bool isObscured() const;
    virtual double getPressure() const;
    virtual double getPressureMin() const;
    virtual double getPressureMax() const;
    virtual double getDistance() const;
    virtual double getDistanceMax() const;
    virtual double getSize() const;
    virtual double getRadiusMajor() const;
    virtual double getRadiusMinor() const;
    virtual double getRadiusMin() const;
    virtual double getRadiusMax() const;
    virtual double getOrientation() const;
    virtual double getTilt() const;
    virtual int64_t getPlatformData() const;
    virtual bool isSynthesized() const;
    virtual Offset getLocalPosition() const;
    virtual Offset getLocalDelta() const;
    virtual std::shared_ptr<Matrix4> getTransform() const;
    virtual std::shared_ptr<PointerEvent> getOriginal() const;

protected:
    PointerEvent(int64_t viewId = 0,
               int64_t embedderId = 0,
               Duration timeStamp = Duration::Zero(),
               int64_t pointer = 0,
               PointerDeviceKind kind = PointerDeviceKind::Touch,
               int64_t device = 0,
               Offset position = Offset::zero,
               Offset delta = Offset::zero,
               int64_t buttons = 0,
               bool down = false,
               bool obscured = false,
               double pressure = 1.0,
               double pressureMin = 1.0,
               double pressureMax = 1.0,
               double distance = 0.0,
               double distanceMax = 0.0,
               double size = 0.0,
               double radiusMajor = 0.0,
               double radiusMinor = 0.0,
               double radiusMin = 0.0,
               double radiusMax = 0.0,
               double orientation = 0.0,
               double tilt = 0.0,
               int64_t platformData = 0,
               bool synthesized = false,
               std::shared_ptr<Matrix4> transform = nullptr,
               std::shared_ptr<PointerEvent> original = nullptr)
      : viewId_(viewId),
        embedderId_(embedderId),
        timeStamp_(timeStamp),
        pointer_(pointer),
        kind_(kind),
        device_(device),
        position_(position),
        delta_(delta),
        buttons_(buttons),
        down_(down),
        obscured_(obscured),
        pressure_(pressure),
        pressureMin_(pressureMin),
        pressureMax_(pressureMax),
        distance_(distance),
        distanceMax_(distanceMax),
        size_(size),
        radiusMajor_(radiusMajor),
        radiusMinor_(radiusMinor),
        radiusMin_(radiusMin),
        radiusMax_(radiusMax),
        orientation_(orientation),
        tilt_(tilt),
        platformData_(platformData),
        synthesized_(synthesized),
        transform_(transform),
        original_(original){}

protected:
    const int64_t viewId_;
    const int64_t embedderId_;
    const Duration timeStamp_;
    const int64_t pointer_;
    const PointerDeviceKind kind_;
    const int64_t device_;
    const Offset position_;
    const Offset delta_;
    const int64_t buttons_;
    const bool down_;
    const bool obscured_;
    const double pressure_;
    const double pressureMin_;
    const double pressureMax_;
    const double distance_;
    const double distanceMax_;
    const double size_;
    const double radiusMajor_;
    const double radiusMinor_;
    const double radiusMin_;
    const double radiusMax_;
    const double orientation_;
    const double tilt_;
    const int64_t platformData_;
    const bool synthesized_;
    bool isTransformed_ = false;  // Since the interface implementation of class
                         // _TransformedPointerEvent is placed in the current
                         // class, which changes the original inheritance
                         // relationship, an identifier is needed here to
                         // determine whether the class type has been
                         // transformed or not.
    std::shared_ptr<Matrix4> transform_ = nullptr;
    std::shared_ptr<PointerEvent> original_ = nullptr;
};

class PointerAddedEvent : public PointerEvent {
public:
    PointerAddedEvent(int64_t viewId = 0,
                    Duration timeStamp = Duration::Zero(),
                    int64_t pointer = 0,
                    PointerDeviceKind kind = PointerDeviceKind::Touch,
                    int64_t device = 0,
                    Offset position = Offset::zero,
                    bool obscured = false,
                    double pressureMin = 1.0,
                    double pressureMax = 1.0,
                    double distance = 0.0,
                    double distanceMax = 0.0,
                    double radiusMin = 0.0,
                    double radiusMax = 0.0,
                    double orientation = 0.0,
                    double tilt = 0.0,
                    int64_t embedderId = 0)
        : PointerEvent(viewId,
                        embedderId,
                        timeStamp,
                        pointer,
                        kind,
                        device,
                        position,
                        Offset::zero,  // delta
                        0,  // buttons
                        false,  // down
                        obscured,
                        0.0,  // pressure
                        pressureMin,
                        pressureMax,
                        distance,
                        distanceMax,
                        0.0,  // size
                        0.0,  // radiusMajor
                        0.0,  // radiusMinor
                        radiusMin,
                        radiusMax,
                        orientation,
                        tilt,
                        0,  // platformData
                        false,  // synthesized
                        nullptr,  // transform
                        nullptr  // original
        ) {}
    virtual ~PointerAddedEvent() = default;

    virtual PointerEventType getType() const override;

    std::shared_ptr<PointerEvent> copyWith(
        std::optional<int64_t> viewId = std::nullopt,
        std::optional<int64_t> embedderId = std::nullopt,
        std::optional<Duration> timeStamp = std::nullopt,
        std::optional<int64_t> pointer = std::nullopt,
        std::optional<PointerDeviceKind> kind = std::nullopt,
        std::optional<int64_t> device = std::nullopt,
        std::optional<Offset> position = std::nullopt,
        std::optional<Offset> delta = std::nullopt,
        std::optional<int64_t> buttons = std::nullopt,
        std::optional<bool> obscured = std::nullopt,
        std::optional<double> pressure = std::nullopt,
        std::optional<double> pressureMin = std::nullopt,
        std::optional<double> pressureMax = std::nullopt,
        std::optional<double> distance = std::nullopt,
        std::optional<double> distanceMax = std::nullopt,
        std::optional<double> size = std::nullopt,
        std::optional<double> radiusMajor = std::nullopt,
        std::optional<double> radiusMinor = std::nullopt,
        std::optional<double> radiusMin = std::nullopt,
        std::optional<double> radiusMax = std::nullopt,
        std::optional<double> orientation = std::nullopt,
        std::optional<double> tilt = std::nullopt,
        std::optional<bool> synthesized = std::nullopt) const override;

    virtual std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override;
};

class PointerRemovedEvent : public PointerEvent {
public:
    PointerRemovedEvent(int64_t viewId = 0,
                    Duration timeStamp = Duration::Zero(),
                    int64_t pointer = 0,
                    PointerDeviceKind kind = PointerDeviceKind::Touch,
                    int64_t device = 0,
                    Offset position = Offset::zero,
                    bool obscured = false,
                    double pressureMin = 1.0,
                    double pressureMax = 1.0,
                    double distanceMax = 0.0,
                    double radiusMin = 0.0,
                    double radiusMax = 0.0,
                    int64_t embedderId = 0,
                    std::shared_ptr<PointerEvent> original = nullptr)
        : PointerEvent(viewId,
                        embedderId,
                        timeStamp,
                        pointer,
                        kind,
                        device,
                        position,
                        Offset::zero,  // delta
                        0, // buttons
                        false, // down
                        obscured,
                        0.0, // pressure
                        pressureMin,
                        pressureMax,
                        0.0, // distance
                        distanceMax,
                        0.0, // size
                        0.0, // radiusMajor
                        0.0, // radiusMinor
                        radiusMin,
                        radiusMax,
                        0.0, // orientation
                        0.0, // tilt
                        0, // platformData
                        false, // synthesized
                        nullptr, // transform
                        original // original
        ) {
            if (original != nullptr) {
                assert(original->getType() == PointerEventType::kPointerRemoved ||
                    original->getType() == PointerEventType::kTransPointerRemoved);
            }
        }
    
    virtual ~PointerRemovedEvent() = default;

    virtual PointerEventType getType() const override;
    
    virtual std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override;
    
    std::shared_ptr<PointerEvent> copyWith(
        std::optional<int64_t> viewId = std::nullopt,
        std::optional<int64_t> embedderId = std::nullopt,
        std::optional<Duration> timeStamp = std::nullopt,
        std::optional<int64_t> pointer = std::nullopt,
        std::optional<PointerDeviceKind> kind = std::nullopt,
        std::optional<int64_t> device = std::nullopt,
        std::optional<Offset> position = std::nullopt,
        std::optional<Offset> delta = std::nullopt,
        std::optional<int64_t> buttons = std::nullopt,
        std::optional<bool> obscured = std::nullopt,
        std::optional<double> pressure = std::nullopt,
        std::optional<double> pressureMin = std::nullopt,
        std::optional<double> pressureMax = std::nullopt,
        std::optional<double> distance = std::nullopt,
        std::optional<double> distanceMax = std::nullopt,
        std::optional<double> size = std::nullopt,
        std::optional<double> radiusMajor = std::nullopt,
        std::optional<double> radiusMinor = std::nullopt,
        std::optional<double> radiusMin = std::nullopt,
        std::optional<double> radiusMax = std::nullopt,
        std::optional<double> orientation = std::nullopt,
        std::optional<double> tilt = std::nullopt,
        std::optional<bool> synthesized = std::nullopt) const override;
};

class PointerEnterEvent : public PointerEvent {
public:
    PointerEnterEvent(int64_t viewId = 0,
                    int64_t embedderId = 0,
                    Duration timeStamp = Duration::Zero(),
                    int64_t pointer = 0,
                    PointerDeviceKind kind = PointerDeviceKind::Touch,
                    int64_t device = 0,
                    Offset position = Offset::zero,
                    Offset delta = Offset::zero,
                    int64_t buttons = 0,
                    bool down = false,
                    bool obscured = false,
                    double pressureMin = 1.0,
                    double pressureMax = 1.0,
                    double distance = 0.0,
                    double distanceMax = 0.0,
                    double size = 0.0,
                    double radiusMajor = 0.0,
                    double radiusMinor = 0.0,
                    double radiusMin = 0.0,
                    double radiusMax = 0.0,
                    double orientation = 0.0,
                    double tilt = 0.0,
                    bool synthesized = false)
        : PointerEvent(viewId,
                        embedderId,
                        timeStamp,
                        pointer,
                        kind,
                        device,
                        position,
                        delta,
                        buttons,
                        down,
                        obscured,
                        0.0,  // pressure
                        pressureMin,
                        pressureMax,
                        distance,
                        distanceMax,
                        size,
                        radiusMajor,
                        radiusMinor,
                        radiusMin,
                        radiusMax,
                        orientation,
                        tilt,
                        0,  // platformData
                        synthesized,
                        nullptr,  // transform
                        nullptr   // original
        ) {
        assert(kind != PointerDeviceKind::Trackpad);
    }

    virtual ~PointerEnterEvent() = default;
    
    virtual PointerEventType getType() const override;
    
    virtual std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override;
    
    static std::shared_ptr<PointerEvent> fromMouseEvent(const PointerEvent& event);

    std::shared_ptr<PointerEvent> copyWith(
        std::optional<int64_t> viewId = std::nullopt,
        std::optional<int64_t> embedderId = std::nullopt,
        std::optional<Duration> timeStamp = std::nullopt,
        std::optional<int64_t> pointer = std::nullopt,
        std::optional<PointerDeviceKind> kind = std::nullopt,
        std::optional<int64_t> device = std::nullopt,
        std::optional<Offset> position = std::nullopt,
        std::optional<Offset> delta = std::nullopt,
        std::optional<int64_t> buttons = std::nullopt,
        std::optional<bool> obscured = std::nullopt,
        std::optional<double> pressure = std::nullopt,
        std::optional<double> pressureMin = std::nullopt,
        std::optional<double> pressureMax = std::nullopt,
        std::optional<double> distance = std::nullopt,
        std::optional<double> distanceMax = std::nullopt,
        std::optional<double> size = std::nullopt,
        std::optional<double> radiusMajor = std::nullopt,
        std::optional<double> radiusMinor = std::nullopt,
        std::optional<double> radiusMin = std::nullopt,
        std::optional<double> radiusMax = std::nullopt,
        std::optional<double> orientation = std::nullopt,
        std::optional<double> tilt = std::nullopt,
        std::optional<bool> synthesized = std::nullopt) const override;
private:
    void setIsFromMouseEvent(bool isFromMouseEvent);

    bool isFromMouseEvent_ = false;
};

class PointerExitEvent : public PointerEvent {
public:
    PointerExitEvent(int64_t viewId = 0,
                    int64_t embedderId = 0,
                    Duration timeStamp = Duration::Zero(),
                    int64_t pointer = 0,
                    PointerDeviceKind kind = PointerDeviceKind::Touch,
                    int64_t device = 0,
                    Offset position = Offset::zero,
                    Offset delta = Offset::zero,
                    int64_t buttons = 0,
                    bool down = false,
                    bool obscured = false,
                    double pressureMin = 1.0,
                    double pressureMax = 1.0,
                    double distance = 0.0,
                    double distanceMax = 0.0,
                    double size = 0.0,
                    double radiusMajor = 0.0,
                    double radiusMinor = 0.0,
                    double radiusMin = 0.0,
                    double radiusMax = 0.0,
                    double orientation = 0.0,
                    double tilt = 0.0,
                    bool synthesized = false)
        : PointerEvent(viewId,
                        embedderId,
                        timeStamp,
                        pointer,
                        kind,
                        device,
                        position,
                        delta,
                        buttons,
                        down,
                        obscured,
                        0.0,  // pressure
                        pressureMin,
                        pressureMax,
                        distance,
                        distanceMax,
                        size,
                        radiusMajor,
                        radiusMinor,
                        radiusMin,
                        radiusMax,
                        orientation,
                        tilt,
                        0,  // platformData
                        synthesized,
                        nullptr,  // transform
                        nullptr   // original
        ) {
        assert(kind != PointerDeviceKind::Trackpad);
    }

    virtual ~PointerExitEvent() = default;

    virtual PointerEventType getType() const override;
    
    virtual std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override;
    
    static std::shared_ptr<PointerEvent> fromMouseEvent(const PointerEvent& event);

    std::shared_ptr<PointerEvent> copyWith(
        std::optional<int64_t> viewId = std::nullopt,
        std::optional<int64_t> embedderId = std::nullopt,
        std::optional<Duration> timeStamp = std::nullopt,
        std::optional<int64_t> pointer = std::nullopt,
        std::optional<PointerDeviceKind> kind = std::nullopt,
        std::optional<int64_t> device = std::nullopt,
        std::optional<Offset> position = std::nullopt,
        std::optional<Offset> delta = std::nullopt,
        std::optional<int64_t> buttons = std::nullopt,
        std::optional<bool> obscured = std::nullopt,
        std::optional<double> pressure = std::nullopt,
        std::optional<double> pressureMin = std::nullopt,
        std::optional<double> pressureMax = std::nullopt,
        std::optional<double> distance = std::nullopt,
        std::optional<double> distanceMax = std::nullopt,
        std::optional<double> size = std::nullopt,
        std::optional<double> radiusMajor = std::nullopt,
        std::optional<double> radiusMinor = std::nullopt,
        std::optional<double> radiusMin = std::nullopt,
        std::optional<double> radiusMax = std::nullopt,
        std::optional<double> orientation = std::nullopt,
        std::optional<double> tilt = std::nullopt,
        std::optional<bool> synthesized = std::nullopt) const override;
private:
    void setIsFromMouseEvent(bool isFromMouseEvent);

    bool isFromMouseEvent_ = false;
};

class PointerHoverEvent : public PointerEvent {
public:
    PointerHoverEvent(int64_t viewId = 0,
                    int64_t embedderId = 0,
                    Duration timeStamp = Duration::Zero(),
                    int64_t pointer = 0,
                    PointerDeviceKind kind = PointerDeviceKind::Touch,
                    int64_t device = 0,
                    Offset position = Offset::zero,
                    Offset delta = Offset::zero,
                    int64_t buttons = 0,
                    bool obscured = false,
                    double pressureMin = 1.0,
                    double pressureMax = 1.0,
                    double distance = 0.0,
                    double distanceMax = 0.0,
                    double size = 0.0,
                    double radiusMajor = 0.0,
                    double radiusMinor = 0.0,
                    double radiusMin = 0.0,
                    double radiusMax = 0.0,
                    double orientation = 0.0,
                    double tilt = 0.0,
                    bool synthesized = false)
        : PointerEvent(viewId,
                        embedderId,
                        timeStamp,
                        pointer,
                        kind,
                        device,
                        position,
                        delta,
                        buttons,
                        false,  // down
                        obscured,
                        0.0,  // pressure
                        pressureMin,
                        pressureMax,
                        distance,
                        distanceMax,
                        size,
                        radiusMajor,
                        radiusMinor,
                        radiusMin,
                        radiusMax,
                        orientation,
                        tilt,
                        0,  // platformData
                        synthesized,
                        nullptr,  // transform
                        nullptr   // original
        ) {}

 virtual ~PointerHoverEvent() = default;

 virtual PointerEventType getType() const override;

 virtual std::shared_ptr<PointerEvent> transformed(
     std::shared_ptr<Matrix4> transform) const override;

 std::shared_ptr<PointerEvent> copyWith(
     std::optional<int64_t> viewId = std::nullopt,
     std::optional<int64_t> embedderId = std::nullopt,
     std::optional<Duration> timeStamp = std::nullopt,
     std::optional<int64_t> pointer = std::nullopt,
     std::optional<PointerDeviceKind> kind = std::nullopt,
     std::optional<int64_t> device = std::nullopt,
     std::optional<Offset> position = std::nullopt,
     std::optional<Offset> delta = std::nullopt,
     std::optional<int64_t> buttons = std::nullopt,
     std::optional<bool> obscured = std::nullopt,
     std::optional<double> pressure = std::nullopt,
     std::optional<double> pressureMin = std::nullopt,
     std::optional<double> pressureMax = std::nullopt,
     std::optional<double> distance = std::nullopt,
     std::optional<double> distanceMax = std::nullopt,
     std::optional<double> size = std::nullopt,
     std::optional<double> radiusMajor = std::nullopt,
     std::optional<double> radiusMinor = std::nullopt,
     std::optional<double> radiusMin = std::nullopt,
     std::optional<double> radiusMax = std::nullopt,
     std::optional<double> orientation = std::nullopt,
     std::optional<double> tilt = std::nullopt,
     std::optional<bool> synthesized = std::nullopt) const override;
};

class PointerDownEvent : public PointerEvent {
public:
    PointerDownEvent(int64_t viewId = 0,
                    int64_t embedderId = 0,
                    Duration timeStamp = Duration::Zero(),
                    int64_t pointer = 0,
                    PointerDeviceKind kind = PointerDeviceKind::Touch,
                    int64_t device = 0,
                    Offset position = Offset::zero,
                    int64_t buttons = kPrimaryButton,
                    bool obscured = false,
                    double pressure = 1.0,
                    double pressureMin = 1.0,
                    double pressureMax = 1.0,
                    double distanceMax = 0.0,
                    double size = 0.0,
                    double radiusMajor = 0.0,
                    double radiusMinor = 0.0,
                    double radiusMin = 0.0,
                    double radiusMax = 0.0,
                    double orientation = 0.0,
                    double tilt = 0.0)
        : PointerEvent(viewId,
                        embedderId,
                        timeStamp,
                        pointer,
                        kind,
                        device,
                        position,
                        Offset::zero,  // delta,
                        buttons,
                        true,  // down
                        obscured,
                        0.0,  // pressure
                        pressureMin,
                        pressureMax,
                        0.0,  // distance,
                        distanceMax,
                        size,
                        radiusMajor,
                        radiusMinor,
                        radiusMin,
                        radiusMax,
                        orientation,
                        tilt,
                        0,        // platformData
                        false,    // synthesized
                        nullptr,  // transform
                        nullptr   // original
        ) {
            assert(kind != PointerDeviceKind::Trackpad);
        }

    virtual ~PointerDownEvent() = default;

    virtual PointerEventType getType() const override;

    virtual std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override;

    std::shared_ptr<PointerEvent> copyWith(
        std::optional<int64_t> viewId = std::nullopt,
        std::optional<int64_t> embedderId = std::nullopt,
        std::optional<Duration> timeStamp = std::nullopt,
        std::optional<int64_t> pointer = std::nullopt,
        std::optional<PointerDeviceKind> kind = std::nullopt,
        std::optional<int64_t> device = std::nullopt,
        std::optional<Offset> position = std::nullopt,
        std::optional<Offset> delta = std::nullopt,
        std::optional<int64_t> buttons = std::nullopt,
        std::optional<bool> obscured = std::nullopt,
        std::optional<double> pressure = std::nullopt,
        std::optional<double> pressureMin = std::nullopt,
        std::optional<double> pressureMax = std::nullopt,
        std::optional<double> distance = std::nullopt,
        std::optional<double> distanceMax = std::nullopt,
        std::optional<double> size = std::nullopt,
        std::optional<double> radiusMajor = std::nullopt,
        std::optional<double> radiusMinor = std::nullopt,
        std::optional<double> radiusMin = std::nullopt,
        std::optional<double> radiusMax = std::nullopt,
        std::optional<double> orientation = std::nullopt,
        std::optional<double> tilt = std::nullopt,
        std::optional<bool> synthesized = std::nullopt) const override;
};

class PointerMoveEvent : public PointerEvent {
public:
    PointerMoveEvent(int64_t viewId = 0,
                    int64_t embedderId = 0,
                    Duration timeStamp = Duration::Zero(),
                    int64_t pointer = 0,
                    PointerDeviceKind kind = PointerDeviceKind::Touch,
                    int64_t device = 0,
                    Offset position = Offset::zero,
                    Offset delta = Offset::zero,
                    int64_t buttons = kPrimaryButton,
                    bool obscured = false,
                    double pressure = 1.0,
                    double pressureMin = 1.0,
                    double pressureMax = 1.0,
                    double distanceMax = 0.0,
                    double size = 0.0,
                    double radiusMajor = 0.0,
                    double radiusMinor = 0.0,
                    double radiusMin = 0.0,
                    double radiusMax = 0.0,
                    double orientation = 0.0,
                    double tilt = 0.0,
                    int64_t platformData = 0,
                    bool synthesized = false)
        : PointerEvent(viewId,
                        embedderId,
                        timeStamp,
                        pointer,
                        kind,
                        device,
                        position,
                        delta,
                        buttons,
                        true,  // down
                        obscured,
                        pressure,
                        pressureMin,
                        pressureMax,
                        0.0,  // distance
                        distanceMax,
                        size,
                        radiusMajor,
                        radiusMinor,
                        radiusMin,
                        radiusMax,
                        orientation,
                        tilt,
                        platformData,
                        synthesized,
                        nullptr,  // transform
                        nullptr   // original
        ) {
            assert(kind != PointerDeviceKind::Trackpad);
        }
    
    virtual ~PointerMoveEvent() = default;
    
    virtual PointerEventType getType() const override;

    virtual std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override;

    std::shared_ptr<PointerEvent> copyWith(
        std::optional<int64_t> viewId = std::nullopt,
        std::optional<int64_t> embedderId = std::nullopt,
        std::optional<Duration> timeStamp = std::nullopt,
        std::optional<int64_t> pointer = std::nullopt,
        std::optional<PointerDeviceKind> kind = std::nullopt,
        std::optional<int64_t> device = std::nullopt,
        std::optional<Offset> position = std::nullopt,
        std::optional<Offset> delta = std::nullopt,
        std::optional<int64_t> buttons = std::nullopt,
        std::optional<bool> obscured = std::nullopt,
        std::optional<double> pressure = std::nullopt,
        std::optional<double> pressureMin = std::nullopt,
        std::optional<double> pressureMax = std::nullopt,
        std::optional<double> distance = std::nullopt,
        std::optional<double> distanceMax = std::nullopt,
        std::optional<double> size = std::nullopt,
        std::optional<double> radiusMajor = std::nullopt,
        std::optional<double> radiusMinor = std::nullopt,
        std::optional<double> radiusMin = std::nullopt,
        std::optional<double> radiusMax = std::nullopt,
        std::optional<double> orientation = std::nullopt,
        std::optional<double> tilt = std::nullopt,
        std::optional<bool> synthesized = std::nullopt) const override;
};

class PointerUpEvent : public PointerEvent {
public:
    PointerUpEvent(int64_t viewId = 0,
                    int64_t embedderId = 0,
                    Duration timeStamp = Duration::Zero(),
                    int64_t pointer = 0,
                    PointerDeviceKind kind = PointerDeviceKind::Touch,
                    int64_t device = 0,
                    Offset position = Offset::zero,
                    int64_t buttons = 0,
                    bool obscured = false,
                    double pressure = 0.0,
                    double pressureMin = 1.0,
                    double pressureMax = 1.0,
                    double distance = 0.0,
                    double distanceMax = 0.0,
                    double size = 0.0,
                    double radiusMajor = 0.0,
                    double radiusMinor = 0.0,
                    double radiusMin = 0.0,
                    double radiusMax = 0.0,
                    double orientation = 0.0,
                    double tilt = 0.0)
        : PointerEvent(viewId,
                        embedderId,
                        timeStamp,
                        pointer,
                        kind,
                        device,
                        position,
                        Offset::zero,  // delta
                        buttons,
                        false,  // down
                        obscured,
                        pressure,
                        pressureMin,
                        pressureMax,
                        distance,
                        distanceMax,
                        size,
                        radiusMajor,
                        radiusMinor,
                        radiusMin,
                        radiusMax,
                        orientation,
                        tilt,
                        0,        // platformData
                        false,    // synthesized
                        nullptr,  // transform
                        nullptr   // original
        ) {
            assert(kind != PointerDeviceKind::Trackpad);
        }
    
    virtual ~PointerUpEvent() = default;

    virtual PointerEventType getType() const override;

    virtual std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override;

    std::shared_ptr<PointerEvent> copyWith(
        std::optional<int64_t> viewId = std::nullopt,
        std::optional<int64_t> embedderId = std::nullopt,
        std::optional<Duration> timeStamp = std::nullopt,
        std::optional<int64_t> pointer = std::nullopt,
        std::optional<PointerDeviceKind> kind = std::nullopt,
        std::optional<int64_t> device = std::nullopt,
        std::optional<Offset> position = std::nullopt,
        std::optional<Offset> delta = std::nullopt,
        std::optional<int64_t> buttons = std::nullopt,
        std::optional<bool> obscured = std::nullopt,
        std::optional<double> pressure = std::nullopt,
        std::optional<double> pressureMin = std::nullopt,
        std::optional<double> pressureMax = std::nullopt,
        std::optional<double> distance = std::nullopt,
        std::optional<double> distanceMax = std::nullopt,
        std::optional<double> size = std::nullopt,
        std::optional<double> radiusMajor = std::nullopt,
        std::optional<double> radiusMinor = std::nullopt,
        std::optional<double> radiusMin = std::nullopt,
        std::optional<double> radiusMax = std::nullopt,
        std::optional<double> orientation = std::nullopt,
        std::optional<double> tilt = std::nullopt,
        std::optional<bool> synthesized = std::nullopt) const override;
};

class PointerPanZoomStartEvent : public PointerEvent {
public:
    PointerPanZoomStartEvent(int64_t viewId = 0,
                            int64_t embedderId = 0,
                            Duration timeStamp = Duration::Zero(),
                            int64_t pointer = 0,
                            int64_t device = 0,
                            Offset position = Offset::zero,
                            bool synthesized = false
                          )
        : PointerEvent(viewId,
                        embedderId,
                        timeStamp,
                        pointer,
                        PointerDeviceKind::Trackpad,
                        device,
                        position,
                        Offset::zero,  // delta
                        0, // buttons
                        false, // down
                        false, // obscured
                        0.0, // pressure
                        1.0, // pressureMin
                        1.0, // pressureMax
                        0.0, // distance
                        0.0, // distanceMax
                        0.0, // size
                        0.0, // radiusMajor
                        0.0, // radiusMinor
                        0.0, // radiusMin
                        0.0, // radiusMax
                        0.0, // orientation
                        0.0, // tilt
                        0, // platformData
                        synthesized,
                        nullptr, // transform
                        nullptr  // original
        ) {}

    virtual ~PointerPanZoomStartEvent() = default;

    virtual PointerEventType getType() const override;

    virtual std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override;

    std::shared_ptr<PointerEvent> copyWith(
        std::optional<int64_t> viewId = std::nullopt,
        std::optional<int64_t> embedderId = std::nullopt,
        std::optional<Duration> timeStamp = std::nullopt,
        std::optional<int64_t> pointer = std::nullopt,
        std::optional<PointerDeviceKind> kind = std::nullopt,
        std::optional<int64_t> device = std::nullopt,
        std::optional<Offset> position = std::nullopt,
        std::optional<Offset> delta = std::nullopt,
        std::optional<int64_t> buttons = std::nullopt,
        std::optional<bool> obscured = std::nullopt,
        std::optional<double> pressure = std::nullopt,
        std::optional<double> pressureMin = std::nullopt,
        std::optional<double> pressureMax = std::nullopt,
        std::optional<double> distance = std::nullopt,
        std::optional<double> distanceMax = std::nullopt,
        std::optional<double> size = std::nullopt,
        std::optional<double> radiusMajor = std::nullopt,
        std::optional<double> radiusMinor = std::nullopt,
        std::optional<double> radiusMin = std::nullopt,
        std::optional<double> radiusMax = std::nullopt,
        std::optional<double> orientation = std::nullopt,
        std::optional<double> tilt = std::nullopt,
        std::optional<bool> synthesized = std::nullopt) const override;
};

class PointerPanZoomUpdateEvent : public PointerEvent {
public:
    PointerPanZoomUpdateEvent(int64_t viewId = 0,
                            int64_t embedderId = 0,
                            Duration timeStamp = Duration::Zero(),
                            int64_t pointer = 0,
                            int64_t device = 0,
                            Offset position = Offset::zero,
                            Offset pan = Offset::zero,
                            Offset panDelta = Offset::zero,
                            double scale = 1.0,
                            double rotation = 0.0,
                            bool synthesized = false)
        : PointerEvent(viewId,
                        embedderId,
                        timeStamp,
                        pointer,
                        PointerDeviceKind::Trackpad,
                        device,
                        position,
                        Offset::zero,  // delta
                        0,             // buttons
                        false,         // down
                        false,         // obscured
                        1.0,           // pressure
                        1.0,           // pressureMin
                        1.0,           // pressureMax
                        0.0,           // distance
                        0.0,           // distanceMax
                        0.0,           // size
                        0.0,           // radiusMajor
                        0.0,           // radiusMinor
                        0.0,           // radiusMin
                        0.0,           // radiusMax
                        0.0,           // orientation
                        0.0,           // tilt
                        0,             // platformData
                        synthesized,
                        nullptr,  // transform
                        nullptr   // original
        ) {}

    virtual ~PointerPanZoomUpdateEvent() = default;

    virtual PointerEventType getType() const override;

    virtual std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override;

    Offset getPan() const;
    Offset getLocalPan() const;
    Offset getPanDelta() const;
    Offset getLocalPanDelta() const;
    double getscale() const;
    double getRotation() const;

    std::shared_ptr<PointerEvent> copyWith(
        std::optional<int64_t> viewId = std::nullopt,
        std::optional<int64_t> embedderId = std::nullopt,
        std::optional<Duration> timeStamp = std::nullopt,
        std::optional<int64_t> pointer = std::nullopt,
        std::optional<PointerDeviceKind> kind = std::nullopt,
        std::optional<int64_t> device = std::nullopt,
        std::optional<Offset> position = std::nullopt,
        std::optional<Offset> delta = std::nullopt,
        std::optional<int64_t> buttons = std::nullopt,
        std::optional<bool> obscured = std::nullopt,
        std::optional<double> pressure = std::nullopt,
        std::optional<double> pressureMin = std::nullopt,
        std::optional<double> pressureMax = std::nullopt,
        std::optional<double> distance = std::nullopt,
        std::optional<double> distanceMax = std::nullopt,
        std::optional<double> size = std::nullopt,
        std::optional<double> radiusMajor = std::nullopt,
        std::optional<double> radiusMinor = std::nullopt,
        std::optional<double> radiusMin = std::nullopt,
        std::optional<double> radiusMax = std::nullopt,
        std::optional<double> orientation = std::nullopt,
        std::optional<double> tilt = std::nullopt,
        std::optional<bool> synthesized = std::nullopt) const override;

private:
    Offset pan_;
    Offset localPan_;
    Offset panDelta_;
    Offset localPanDelta_;
    double scale_;
    double rotation_;
};

class PointerPanZoomEndEvent : public PointerEvent {
public:
    PointerPanZoomEndEvent(int64_t viewId = 0,
                            int64_t embedderId = 0,
                            Duration timeStamp = Duration::Zero(),
                            int64_t pointer = 0,
                            int64_t device = 0,
                            Offset position = Offset::zero,
                            bool synthesized = false
                          )
        : PointerEvent(viewId,
                        embedderId,
                        timeStamp,
                        pointer,
                        PointerDeviceKind::Trackpad,
                        device,
                        position,
                        Offset::zero,  // delta
                        0, // buttons
                        false, // down
                        false, // obscured
                        0.0, // pressure
                        1.0, // pressureMin
                        1.0, // pressureMax
                        0.0, // distance
                        0.0, // distanceMax
                        0.0, // size
                        0.0, // radiusMajor
                        0.0, // radiusMinor
                        0.0, // radiusMin
                        0.0, // radiusMax
                        0.0, // orientation
                        0.0, // tilt
                        0, // platformData
                        synthesized,
                        nullptr, // transform
                        nullptr  // original
        ) {}
    
    virtual ~PointerPanZoomEndEvent() = default;

    virtual PointerEventType getType() const override;

    virtual std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override;

    std::shared_ptr<PointerEvent> copyWith(
        std::optional<int64_t> viewId = std::nullopt,
        std::optional<int64_t> embedderId = std::nullopt,
        std::optional<Duration> timeStamp = std::nullopt,
        std::optional<int64_t> pointer = std::nullopt,
        std::optional<PointerDeviceKind> kind = std::nullopt,
        std::optional<int64_t> device = std::nullopt,
        std::optional<Offset> position = std::nullopt,
        std::optional<Offset> delta = std::nullopt,
        std::optional<int64_t> buttons = std::nullopt,
        std::optional<bool> obscured = std::nullopt,
        std::optional<double> pressure = std::nullopt,
        std::optional<double> pressureMin = std::nullopt,
        std::optional<double> pressureMax = std::nullopt,
        std::optional<double> distance = std::nullopt,
        std::optional<double> distanceMax = std::nullopt,
        std::optional<double> size = std::nullopt,
        std::optional<double> radiusMajor = std::nullopt,
        std::optional<double> radiusMinor = std::nullopt,
        std::optional<double> radiusMin = std::nullopt,
        std::optional<double> radiusMax = std::nullopt,
        std::optional<double> orientation = std::nullopt,
        std::optional<double> tilt = std::nullopt,
        std::optional<bool> synthesized = std::nullopt) const override;
};

class PointerCancelEvent : public PointerEvent {
public:
    PointerCancelEvent(int64_t viewId = 0,
                    int64_t embedderId = 0,
                    Duration timeStamp = Duration::Zero(),
                    int64_t pointer = 0,
                    PointerDeviceKind kind = PointerDeviceKind::Touch,
                    int64_t device = 0,
                    Offset position = Offset::zero,
                    int64_t buttons = 0,
                    bool obscured = false,
                    double pressureMin = 1.0,
                    double pressureMax = 1.0,
                    double distance = 0.0,
                    double distanceMax = 0.0,
                    double size = 0.0,
                    double radiusMajor = 0.0,
                    double radiusMinor = 0.0,
                    double radiusMin = 0.0,
                    double radiusMax = 0.0,
                    double orientation = 0.0,
                    double tilt = 0.0)
        : PointerEvent(viewId,
                        embedderId,
                        timeStamp,
                        pointer,
                        kind,
                        device,
                        position,
                        Offset::zero,  // delta
                        buttons,
                        false,  // down
                        obscured,
                        0.0,  // pressure
                        pressureMin,
                        pressureMax,
                        distance,
                        distanceMax,
                        size,
                        radiusMajor,
                        radiusMinor,
                        radiusMin,
                        radiusMax,
                        orientation,
                        tilt,
                        0,        // platformData
                        false,    // synthesized
                        nullptr,  // transform
                        nullptr   // original
        ) {
            assert(kind != PointerDeviceKind::Trackpad);
        }

    virtual ~PointerCancelEvent() = default;

    virtual PointerEventType getType() const override;

    virtual std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override;

    std::shared_ptr<PointerEvent> copyWith(
        std::optional<int64_t> viewId = std::nullopt,
        std::optional<int64_t> embedderId = std::nullopt,
        std::optional<Duration> timeStamp = std::nullopt,
        std::optional<int64_t> pointer = std::nullopt,
        std::optional<PointerDeviceKind> kind = std::nullopt,
        std::optional<int64_t> device = std::nullopt,
        std::optional<Offset> position = std::nullopt,
        std::optional<Offset> delta = std::nullopt,
        std::optional<int64_t> buttons = std::nullopt,
        std::optional<bool> obscured = std::nullopt,
        std::optional<double> pressure = std::nullopt,
        std::optional<double> pressureMin = std::nullopt,
        std::optional<double> pressureMax = std::nullopt,
        std::optional<double> distance = std::nullopt,
        std::optional<double> distanceMax = std::nullopt,
        std::optional<double> size = std::nullopt,
        std::optional<double> radiusMajor = std::nullopt,
        std::optional<double> radiusMinor = std::nullopt,
        std::optional<double> radiusMin = std::nullopt,
        std::optional<double> radiusMax = std::nullopt,
        std::optional<double> orientation = std::nullopt,
        std::optional<double> tilt = std::nullopt,
        std::optional<bool> synthesized = std::nullopt) const override;
};

// abstract class
class PointerSignalEvent : public PointerEvent {
public:
    virtual ~PointerSignalEvent() = default;

    virtual std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const = 0;

    virtual PointerEventType getType() const { return PointerEventType::kPointerSignal;}

    virtual std::shared_ptr<PointerEvent> copyWith(
        std::optional<int64_t> viewId = std::nullopt,
        std::optional<int64_t> embedderId = std::nullopt,
        std::optional<Duration> timeStamp = std::nullopt,
        std::optional<int64_t> pointer = std::nullopt,
        std::optional<PointerDeviceKind> kind = std::nullopt,
        std::optional<int64_t> device = std::nullopt,
        std::optional<Offset> position = std::nullopt,
        std::optional<Offset> delta = std::nullopt,
        std::optional<int64_t> buttons = std::nullopt,
        std::optional<bool> obscured = std::nullopt,
        std::optional<double> pressure = std::nullopt,
        std::optional<double> pressureMin = std::nullopt,
        std::optional<double> pressureMax = std::nullopt,
        std::optional<double> distance = std::nullopt,
        std::optional<double> distanceMax = std::nullopt,
        std::optional<double> size = std::nullopt,
        std::optional<double> radiusMajor = std::nullopt,
        std::optional<double> radiusMinor = std::nullopt,
        std::optional<double> radiusMin = std::nullopt,
        std::optional<double> radiusMax = std::nullopt,
        std::optional<double> orientation = std::nullopt,
        std::optional<double> tilt = std::nullopt,
        std::optional<bool> synthesized = std::nullopt) const = 0;

protected:
    PointerSignalEvent(int64_t viewId = 0,
                        int64_t embedderId = 0,
                        Duration timeStamp = Duration::Zero(),
                        int64_t pointer = 0,
                        PointerDeviceKind kind = PointerDeviceKind::Mouse,
                        int64_t device = 0,
                        Offset position = Offset::zero)
        : PointerEvent(viewId,
                        embedderId,
                        timeStamp,
                        pointer,
                        kind,
                        device,
                        position,
                        Offset::zero,  // delta
                        0,             // buttons
                        false,         // down
                        false,         // obscured
                        0.0,           // pressure
                        1.0,           // pressureMin
                        1.0,           // pressureMax
                        0.0,           // distance
                        0.0,           // distanceMax
                        0.0,           // size
                        0.0,           // radiusMajor
                        0.0,           // radiusMinor
                        0.0,           // radiusMin
                        0.0,           // radiusMax
                        0.0,           // orientation
                        0.0,           // tilt
                        0,             // platformData
                        false,         // synthesized
                        nullptr,       // transform
                        nullptr        // original
        ) {}
};

class PointerScrollEvent : public PointerSignalEvent {
public:
    PointerScrollEvent(int64_t viewId = 0,
                        int64_t embedderId = 0,
                        Duration timeStamp = Duration::Zero(),
                        int64_t pointer = 0,
                        PointerDeviceKind kind = PointerDeviceKind::Mouse,
                        int64_t device = 0,
                        Offset position = Offset::zero,
                        Offset scrollDelta = Offset::zero)
        : PointerSignalEvent(viewId,
                            embedderId,
                            timeStamp,
                            pointer,
                            kind,
                            device,
                            position),
        scrollDelta_(scrollDelta) {}

    virtual ~PointerScrollEvent() = default;

    virtual PointerEventType getType() const override;

    virtual std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override;

    Offset getScrollDelta();

    std::shared_ptr<PointerEvent> copyWith(
        std::optional<int64_t> viewId = std::nullopt,
        std::optional<int64_t> embedderId = std::nullopt,
        std::optional<Duration> timeStamp = std::nullopt,
        std::optional<int64_t> pointer = std::nullopt,
        std::optional<PointerDeviceKind> kind = std::nullopt,
        std::optional<int64_t> device = std::nullopt,
        std::optional<Offset> position = std::nullopt,
        std::optional<Offset> delta = std::nullopt,
        std::optional<int64_t> buttons = std::nullopt,
        std::optional<bool> obscured = std::nullopt,
        std::optional<double> pressure = std::nullopt,
        std::optional<double> pressureMin = std::nullopt,
        std::optional<double> pressureMax = std::nullopt,
        std::optional<double> distance = std::nullopt,
        std::optional<double> distanceMax = std::nullopt,
        std::optional<double> size = std::nullopt,
        std::optional<double> radiusMajor = std::nullopt,
        std::optional<double> radiusMinor = std::nullopt,
        std::optional<double> radiusMin = std::nullopt,
        std::optional<double> radiusMax = std::nullopt,
        std::optional<double> orientation = std::nullopt,
        std::optional<double> tilt = std::nullopt,
        std::optional<bool> synthesized = std::nullopt) const override;

private:
    Offset scrollDelta_;
};

class PointerScrollInertiaCancelEvent : public PointerSignalEvent {
public:
    PointerScrollInertiaCancelEvent(
        int64_t viewId = 0,
        int64_t embedderId = 0,
        Duration timeStamp = Duration::Zero(),
        PointerDeviceKind kind = PointerDeviceKind::Mouse,
        int64_t device = 0,
        Offset position = Offset::zero)
        : PointerSignalEvent(viewId,
                            embedderId,
                            timeStamp,
                            0,
                            kind,
                            device,
                            position) {}

    virtual ~PointerScrollInertiaCancelEvent() = default;

    virtual PointerEventType getType() const override;

    virtual std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override;

    std::shared_ptr<PointerEvent> copyWith(
        std::optional<int64_t> viewId = std::nullopt,
        std::optional<int64_t> embedderId = std::nullopt,
        std::optional<Duration> timeStamp = std::nullopt,
        std::optional<int64_t> pointer = std::nullopt,
        std::optional<PointerDeviceKind> kind = std::nullopt,
        std::optional<int64_t> device = std::nullopt,
        std::optional<Offset> position = std::nullopt,
        std::optional<Offset> delta = std::nullopt,
        std::optional<int64_t> buttons = std::nullopt,
        std::optional<bool> obscured = std::nullopt,
        std::optional<double> pressure = std::nullopt,
        std::optional<double> pressureMin = std::nullopt,
        std::optional<double> pressureMax = std::nullopt,
        std::optional<double> distance = std::nullopt,
        std::optional<double> distanceMax = std::nullopt,
        std::optional<double> size = std::nullopt,
        std::optional<double> radiusMajor = std::nullopt,
        std::optional<double> radiusMinor = std::nullopt,
        std::optional<double> radiusMin = std::nullopt,
        std::optional<double> radiusMax = std::nullopt,
        std::optional<double> orientation = std::nullopt,
        std::optional<double> tilt = std::nullopt,
        std::optional<bool> synthesized = std::nullopt) const override;
};

class PointerScaleEvent : public PointerSignalEvent {
public:
    PointerScaleEvent(int64_t viewId = 0,
                    int64_t embedderId = 0,
                    Duration timeStamp = Duration::Zero(),
                    PointerDeviceKind kind = PointerDeviceKind::Mouse,
                    int64_t device = 0,
                    Offset position = Offset::zero,
                    double scale = 1.0)
        : PointerSignalEvent(viewId,
                            embedderId,
                            timeStamp,
                            0,
                            kind,
                            device,
                            position),
        scale_(scale) {}

    virtual ~PointerScaleEvent() = default;

    virtual PointerEventType getType() const override;

    virtual std::shared_ptr<PointerEvent> transformed(
        std::shared_ptr<Matrix4> transform) const override;

    double getScale();

    std::shared_ptr<PointerEvent> copyWith(
        std::optional<int64_t> viewId = std::nullopt,
        std::optional<int64_t> embedderId = std::nullopt,
        std::optional<Duration> timeStamp = std::nullopt,
        std::optional<int64_t> pointer = std::nullopt,
        std::optional<PointerDeviceKind> kind = std::nullopt,
        std::optional<int64_t> device = std::nullopt,
        std::optional<Offset> position = std::nullopt,
        std::optional<Offset> delta = std::nullopt,
        std::optional<int64_t> buttons = std::nullopt,
        std::optional<bool> obscured = std::nullopt,
        std::optional<double> pressure = std::nullopt,
        std::optional<double> pressureMin = std::nullopt,
        std::optional<double> pressureMax = std::nullopt,
        std::optional<double> distance = std::nullopt,
        std::optional<double> distanceMax = std::nullopt,
        std::optional<double> size = std::nullopt,
        std::optional<double> radiusMajor = std::nullopt,
        std::optional<double> radiusMinor = std::nullopt,
        std::optional<double> radiusMin = std::nullopt,
        std::optional<double> radiusMax = std::nullopt,
        std::optional<double> orientation = std::nullopt,
        std::optional<double> tilt = std::nullopt,
        std::optional<bool> synthesized = std::nullopt) const override;

private:
    double scale_;
};
}  // namespace keels
#endif  // FLUTTER_LIB_GESTURES_EVENTS_H_