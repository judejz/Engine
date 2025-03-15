#include "flutter/lib/gestures/tap.h"

namespace keels {
TapDownDetails::TapDownDetails(const Offset &globalPosition,
                               std::optional<Offset> localPosition,
                               std::optional<PointerDeviceKind> kind)
    : globalPosition_(globalPosition),
      localPosition_(localPosition != std::nullopt ? localPosition.value()
                                                   : globalPosition),
      kind_(kind) {}

const Offset &TapDownDetails::getGlobalPosition() const {
    return globalPosition_;
}
const Offset &TapDownDetails::getLocalPosition() const {
    return localPosition_;
}
std::optional<PointerDeviceKind> &TapDownDetails::getKind() { return kind_; }

const std::optional<PointerDeviceKind> &TapDownDetails::getKind() const {
    return kind_;
}

TapUpDetails::TapUpDetails(const Offset &globalPosition,
                           std::optional<Offset> localPosition,
                           PointerDeviceKind kind)
    : globalPosition_(globalPosition),
      localPosition_(localPosition != std::nullopt ? localPosition.value()
                                                   : globalPosition),
      kind_(kind) {}

const Offset &TapUpDetails::getGlobalPosition() const {
    return globalPosition_;
}
const Offset &TapUpDetails::getLocalPosition() const { return localPosition_; }
const PointerDeviceKind &TapUpDetails::getKind() const { return kind_; }

BaseTapGestureRecognizer::BaseTapGestureRecognizer(
    const std::string &debugOwner,
    std::optional<std::set<PointerDeviceKind>> supportedDevices,
    std::optional<AllowedButtonsFilter> allowedButtonsFilter)
    : PrimaryPointerGestureRecognizer(kPressTimeout, std::nullopt, std::nullopt,
                                      debugOwner, supportedDevices,
                                      allowedButtonsFilter) {}

std::string BaseTapGestureRecognizer::debugDescription() const {
    return "base tap";
}
bool BaseTapGestureRecognizer::isSentTapDown() const { return sentTapDown_; }
bool BaseTapGestureRecognizer::isWonArenaForPrimaryPointer() const {
    return wonArenaForPrimaryPointer_;
}
std::shared_ptr<PointerDownEvent> &BaseTapGestureRecognizer::getDownEvent() {
    return down_;
}
std::shared_ptr<PointerUpEvent> &BaseTapGestureRecognizer::getUpEvent() {
    return up_;
}

void BaseTapGestureRecognizer::checkDown() {
    if (sentTapDown_) {
        return;
    }
    assert(down_ != nullptr);
    handleTapDown(down_);
    sentTapDown_ = true;
}

void BaseTapGestureRecognizer::checkUp() {
    if (!wonArenaForPrimaryPointer_ || !up_) {
        return;
    }
    assert(down_ != nullptr);
    assert(up_->getPointer() == down_->getPointer());
    handleTapUp(down_, up_);
    reset();
}

void BaseTapGestureRecognizer::reset() {
    sentTapDown_ = false;
    wonArenaForPrimaryPointer_ = false;
    up_ = nullptr;
    down_ = nullptr;
}

void BaseTapGestureRecognizer::checkCancel(
    const std::shared_ptr<PointerCancelEvent> event, const std::string &note) {
    assert(down_ != nullptr);
    handleTapCancel(down_, event, note);
}

void BaseTapGestureRecognizer::acceptGesture(int pointer) {
    PrimaryPointerGestureRecognizer::acceptGesture(pointer);
    if (pointer == _primaryPointer.value()) {
        checkDown();
        wonArenaForPrimaryPointer_ = true;
        checkUp();
    }
}

void BaseTapGestureRecognizer::rejectGesture(int pointer) {
    PrimaryPointerGestureRecognizer::rejectGesture(pointer);
    if (pointer == _primaryPointer.value()) {
        assert(_state != GestureRecognizerState::possible);
        if (sentTapDown_) {
            checkCancel(nullptr, "forced");
        }
        reset();
    }
}

void BaseTapGestureRecognizer::didExceedDeadline() { checkDown(); }

void BaseTapGestureRecognizer::handlePrimaryPointer(
    std::shared_ptr<PointerEvent> event) {
    if (!event) {
        return;
    }
    PointerEventType type = event->getType();
    if (type == PointerEventType::kTransPointerUp ||
        type == PointerEventType::kPointerUp) {
        up_ = std::static_pointer_cast<PointerUpEvent>(event);
        checkUp();
        return;
    } else if (type == PointerEventType::kPointerCancel ||
               type == PointerEventType::kTransPointerCancel) {
        resolve(GestureDisposition::rejected);
        if (sentTapDown_) {
            checkCancel(std::static_pointer_cast<PointerCancelEvent>(event),
                        "");
        }
        reset();
        return;
    }
    assert(down_ != nullptr);
    if (event->getButtons() != down_->getButtons()) {
        resolve(GestureDisposition::rejected);
        assert(_primaryPointer.has_value());
        stopTrackingPointer(_primaryPointer.value());
    }
}

void BaseTapGestureRecognizer::addAllowedPointer(
    const PointerDownEvent &event) {
    if (_state == GestureRecognizerState ::ready) {
        if (down_ != nullptr || up_ != nullptr) {
            assert(down_->getPointer() == up_->getPointer());
            reset();
        }
        assert(down_ == nullptr && up_ == nullptr);
        down_ = std::make_shared<PointerDownEvent>(event);
    }
    if (down_ != nullptr) {
        PrimaryPointerGestureRecognizer::addAllowedPointer(event);
    }
}

void BaseTapGestureRecognizer::resolve(const GestureDisposition &disposition) {
    if (wonArenaForPrimaryPointer_ &&
        disposition == GestureDisposition::rejected) {
        assert(sentTapDown_);
        checkCancel(nullptr, "spontaneous");
        reset();
    }
    PrimaryPointerGestureRecognizer::resolve(disposition);
}

void BaseTapGestureRecognizer::startTrackingPointer(
    int pointer, std::shared_ptr<Matrix4> transform) {
    assert(down_ != nullptr);
    PrimaryPointerGestureRecognizer::startTrackingPointer(pointer, transform);
}

TapGestureRecognizer::TapGestureRecognizer(
    const std::string &debugOwner,
    std::optional<std::set<PointerDeviceKind>> supportedDevices,
    std::optional<AllowedButtonsFilter> allowedButtonsFilter)
    : BaseTapGestureRecognizer(debugOwner, supportedDevices,
                               allowedButtonsFilter) {}

bool TapGestureRecognizer::isPointerAllowed(const PointerDownEvent &event) {
    switch (event.getButtons()) {
    case kPrimaryButton: {
        if (!onTapDown && !onTap && !onTapUp && !onTapCancel) {
            return false;
        }
        break;
    }
    case kSecondaryButton: {
        if (!onSecondaryTap && !onSecondaryTapDown && !onSecondaryTapUp &&
            !onSecondaryTapCancel) {
            return false;
        }
        break;
    }
    case kTertiaryButton: {
        if (!onTertiaryTapDown && !onTertiaryTapUp && !onTertiaryTapCancel) {
            return false;
        }
        break;
    }
    default:
        return false;
    }
    return BaseTapGestureRecognizer::isPointerAllowed(event);
}

void TapGestureRecognizer::handleTapDown(
    const std::shared_ptr<PointerDownEvent> &down) {
    assert(down_ != nullptr);
    const TapDownDetails details =
        TapDownDetails(down->getPosition(), down->getLocalPosition(),
                       getKindForPointer(down->getPointer()));

    switch (down->getButtons()) {
    case kPrimaryButton: {
        if (onTapDown) {
            invokeCallback("onTapDown", [this, details]() -> void {
                onTapDown(details);
                return;
            });
        }
        break;
    }
    case kSecondaryButton: {
        if (onSecondaryTapDown) {
            invokeCallback("onSecondaryTapDown", [this, details]() -> void {
                onSecondaryTapDown(details);
            });
        }
        break;
    }
    case kTertiaryButton: {
        if (onTertiaryTapDown) {
            invokeCallback("onTertiaryTapDown",
                           [this, details] { onTertiaryTapDown(details); });
        }
        break;
    }
    default:
        assert(false);
    }
}

void TapGestureRecognizer::handleTapUp(
    const std::shared_ptr<PointerDownEvent> &down,
    const std::shared_ptr<PointerUpEvent> &up) {
    assert(down_ != nullptr);
    assert(up_ != nullptr);
    const TapUpDetails details =
        TapUpDetails(up->getPosition(), up->getLocalPosition(),
                     getKindForPointer(up->getPointer()));

    switch (down->getButtons()) {
    case kPrimaryButton: {
        if (onTapUp) {
            invokeCallback("onTapUp",
                           [this, details]() -> void { onTapUp(details); });
        }
        if (onTap) {
            invokeCallback("onTap", [this]() -> void { onTap(); });
        }
        break;
    }
    case kSecondaryButton: {
        if (onSecondaryTapUp) {
            invokeCallback("onSecondaryTapUp", [this, details]() -> void {
                onSecondaryTapUp(details);
            });
        }
        if (onSecondaryTap) {
            invokeCallback("onSecondaryTap",
                           [this]() -> void { onSecondaryTap(); });
        }
        break;
    }
    case kTertiaryButton: {
        if (onTertiaryTapUp) {
            invokeCallback("onTertiaryTapUp", [this, details]() -> void {
                onTertiaryTapUp(details);
            });
        }
        break;
    }
    default:
        assert(false);
    }
}

void TapGestureRecognizer::handleTapCancel(
    const std::shared_ptr<PointerDownEvent> &down,
    const std::shared_ptr<PointerCancelEvent> cancel,
    const std::string &reason) {
    const std::string note = reason == "" ? reason : "$reason ";
    switch (down->getButtons()) {
    case kPrimaryButton: {
        if (onTapCancel) {
            invokeCallback(note + "onTapCancel",
                           [this]() -> void { onTapCancel(); });
        }
        break;
    }
    case kSecondaryButton: {
        if (onSecondaryTapCancel) {
            invokeCallback(note + "onSecondaryTapCancel",
                           [this]() -> void { onSecondaryTapCancel(); });
        }
        break;
    }
    case kTertiaryButton: {
        if (onTertiaryTapCancel) {
            invokeCallback(note + "onTertiaryTapCancel",
                           [this]() -> void { onTertiaryTapCancel(); });
        }
        break;
    }
    default:
        assert(false);
    }
}

std::string TapGestureRecognizer::debugDescription() const { return "tap"; }
} // namespace keels