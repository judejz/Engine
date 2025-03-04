#include "long_press.h"
#include "flutter/lib/base/duration.h"
namespace keels {
LongPressGestureRecognizer::LongPressGestureRecognizer(
    std::optional<Duration> duration,
    std::optional<double> _preAcceptSlopTolerance,
    std::optional<double> _postAcceptSlopTolerance,
    std::optional<std::set<PointerDeviceKind>> supportedDevices,
    std::optional<std::string> debugOwner,
    std::optional<std::function<bool(int)>> allowedButtonsFilter
) : PrimaryPointerGestureRecognizer(
        duration.value_or(Duration(500)),
        _preAcceptSlopTolerance,
        _postAcceptSlopTolerance,
        debugOwner,
        supportedDevices,
        allowedButtonsFilter.value_or([](int buttons) {
            return buttons == kPrimaryButton || buttons == kSecondaryButton || buttons == kTertiaryButton;
        })
    ) {}

bool LongPressGestureRecognizer::isPointerAllowed(const PointerDownEvent& event) {
    switch (event.getButtons()) {
        case kPrimaryButton:
            if (!onLongPressDown && 
                !onLongPressCancel && 
                !onLongPressStart && 
                !onLongPress &&
                !onLongPressMoveUpdate && 
                !onLongPressEnd && 
                !onLongPressUp) {
                return false;
            }
            break;
        case kSecondaryButton:
            if (!onSecondaryLongPressDown && 
                !onSecondaryLongPressCancel && 
                !onSecondaryLongPressStart &&
                !onSecondaryLongPress && 
                !onSecondaryLongPressMoveUpdate && 
                !onSecondaryLongPressEnd &&
                !onSecondaryLongPressUp) {
                return false;
            }
            break;
        case kTertiaryButton:
            if (!onTertiaryLongPressDown && 
                !onTertiaryLongPressCancel && 
                !onTertiaryLongPressStart &&
                !onTertiaryLongPress && 
                !onTertiaryLongPressMoveUpdate && 
                !onTertiaryLongPressEnd &&
                !onTertiaryLongPressUp) {
                return false;
            }
            break;
        default:
            return false;
    }
    return PrimaryPointerGestureRecognizer::isPointerAllowed(event);
}

void LongPressGestureRecognizer::didExceedDeadline() {
    resolve(GestureDisposition::accepted);
    _longPressAccepted = true;
    acceptGesture(primaryPointer.value());
    _checkLongPressStart();
}

void LongPressGestureRecognizer::handlePrimaryPointer(std::shared_ptr<PointerEvent> event) {
    if (!event->isSynthesized()) {
        if (event->getType() == PointerEventType::kPointerDown) {
            _velocityTracker = std::make_unique<VelocityTracker>(event->getKind());
            _velocityTracker->addPosition(Duration(event->getTimeStamp()), event->getLocalPosition());
        } else if (event->getType() == PointerEventType::kPointerMove) {
            _velocityTracker->addPosition(Duration(event->getTimeStamp()), event->getLocalPosition());
        }
    }

    if (event->getType() == PointerEventType::kPointerUp) {
        if (_longPressAccepted) {
            _checkLongPressEnd(*event);
        } else {
            resolve(GestureDisposition::rejected);
        }
        _reset();
    } else if (event->getType() == PointerEventType::kPointerCancel) {
        _checkLongPressCancel();
        _reset();
    } else if (event->getType() == PointerEventType::kPointerDown) {
        _longPressOrigin = OffsetPair::fromEventPosition(event);
        _initialButtons = event->getButtons();
        _checkLongPressDown(static_cast<const PointerDownEvent&>(*event));
    } else if (event->getType() == PointerEventType::kPointerMove) {
        if (event->getButtons() != _initialButtons && !_longPressAccepted) {
            resolve(GestureDisposition::rejected);
            stopTrackingPointer(primaryPointer.value());
        } else if (_longPressAccepted) {
            _checkLongPressMoveUpdate(*event);
        }
    }
}

void LongPressGestureRecognizer::_checkLongPressDown(const PointerDownEvent& event) {
    assert(_longPressOrigin.has_value());
    LongPressDownDetails details(_longPressOrigin->global, _longPressOrigin->local, getKindForPointer(event.getPointer()));
    switch (_initialButtons.value()) {
        case kPrimaryButton:
            if (onLongPressDown) {
                (*onLongPressDown)(details);
            }
            break;
        case kSecondaryButton:
            if (onSecondaryLongPressDown) {
                (*onSecondaryLongPressDown)(details);
            }
            break;
        case kTertiaryButton:
            if (onTertiaryLongPressDown) {
                (*onTertiaryLongPressDown)(details);
            }
            break;
        default:
            assert(false);
    }
}

void LongPressGestureRecognizer::_checkLongPressCancel() {
    if (state == GestureRecognizerState::possible) {
        switch (_initialButtons.value()) {
            case kPrimaryButton:
                if (onLongPressCancel) {
                    (*onLongPressCancel)();
                }
                break;
            case kSecondaryButton:
                if (onSecondaryLongPressCancel) {
                    (*onSecondaryLongPressCancel)();
                }
                break;
            case kTertiaryButton:
                if (onTertiaryLongPressCancel) {
                    (*onTertiaryLongPressCancel)();
                }
                break;
            default:
                assert(false);
        }
    }
}

void LongPressGestureRecognizer::_checkLongPressStart() {
    switch (_initialButtons.value()) {
        case kPrimaryButton:
            if (onLongPressStart) {
                LongPressStartDetails details(_longPressOrigin->global, _longPressOrigin->local);
                (*onLongPressStart)(details);
            }
            if (onLongPress) {
                (*onLongPress)();
            }
            break;
        case kSecondaryButton:
            if (onSecondaryLongPressStart) {
                LongPressStartDetails details(_longPressOrigin->global, _longPressOrigin->local);
                (*onSecondaryLongPressStart)(details);
            }
            if (onSecondaryLongPress) {
                (*onSecondaryLongPress)();
            }
            break;
        case kTertiaryButton:
            if (onTertiaryLongPressStart) {
                LongPressStartDetails details(_longPressOrigin->global, _longPressOrigin->local);
                (*onTertiaryLongPressStart)(details);
            }
            if (onTertiaryLongPress) {
                (*onTertiaryLongPress)();
            }
            break;
        default:
            assert(false);
    }
}

void LongPressGestureRecognizer::_checkLongPressMoveUpdate(const PointerEvent& event) {
    LongPressMoveUpdateDetails details(
        event.getPosition(), 
        event.getLocalPosition(), 
        event.getPosition() - _longPressOrigin->global, 
        event.getLocalPosition() - _longPressOrigin->local
    );
    switch (_initialButtons.value()) {
        case kPrimaryButton:
            if (onLongPressMoveUpdate) {
                (*onLongPressMoveUpdate)(details);
            }
            break;
        case kSecondaryButton:
            if (onSecondaryLongPressMoveUpdate) {
                (*onSecondaryLongPressMoveUpdate)(details);
            }
            break;
        case kTertiaryButton:
            if (onTertiaryLongPressMoveUpdate) {
                (*onTertiaryLongPressMoveUpdate)(details);
            }
            break;
        default:
            assert(false);
    }
}

void LongPressGestureRecognizer::_checkLongPressEnd(const PointerEvent& event) {
    auto estimate = _velocityTracker->getVelocityEstimate();
    Velocity velocity = estimate ? Velocity(estimate->pixelsPerSecond) : Velocity::zero;
    LongPressEndDetails details(event.getPosition(), event.getLocalPosition(), velocity);

    _velocityTracker.reset();
    switch (_initialButtons.value()) {
        case kPrimaryButton:
            if (onLongPressEnd) {
                (*onLongPressEnd)(details);
            }
            if (onLongPressUp) {
                (*onLongPressUp)();
            }
            break;
        case kSecondaryButton:
            if (onSecondaryLongPressEnd) {
                (*onSecondaryLongPressEnd)(details);
            }
            if (onSecondaryLongPressUp) {
                (*onSecondaryLongPressUp)();
            }
            break;
        case kTertiaryButton:
            if (onTertiaryLongPressEnd) {
                (*onTertiaryLongPressEnd)(details);
            }
            if (onTertiaryLongPressUp) {
                (*onTertiaryLongPressUp)();
            }
            break;
        default:
            assert(false);
    }
}

void LongPressGestureRecognizer::_reset() {
    _longPressAccepted = false;
    _longPressOrigin.reset();
    _initialButtons.reset();
    _velocityTracker.reset();
}

void LongPressGestureRecognizer::resolve(const GestureDisposition& disposition) {
    if (disposition == GestureDisposition::rejected) {
        if (_longPressAccepted) {
            _reset();
        } else {
            _checkLongPressCancel();
        }
    }
    PrimaryPointerGestureRecognizer::resolve(disposition);
}

void LongPressGestureRecognizer::acceptGesture(int pointer) {
    // Winning the arena isn't important here since it may happen from a sweep.
    // Explicitly exceeding the deadline puts the gesture in accepted _state.
}

std::string LongPressGestureRecognizer::debugDescription() const {
    return "long press";
}
} // namespace keels