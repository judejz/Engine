#ifndef POINTER_EVENT_H
#define POINTER_EVENT_H

#include <memory>
#include <chrono>
#include "matrix4.h"
// #include "offset.h"
#include "flutter/lib/base/geometry.h"
// #include "utils.h"

namespace keels {

enum class PointerDeviceKind {
    Touch,      // Touch device
    Mouse,      // Mouse device
    Stylus,     // Stylus device
    InvertedStylus, // Inverted stylus device
    Trackpad,   // Trackpad device
    Unknown     // Unknown device
};

enum class PointerEventType {
    kPointerDown,
    kPointerMove,
    kPointerUp,
    kPointerCancel,
    kPointerPanZoomEnd,
    kPointerPanZoomStart,
    kPointerSignal,
    kPointerScroll,
    kPointerHover,
    kPointerEnter,
    kPointerExit,
    kPointerAdded,
    kPointerRemoved,
    kPointerHoverEnter,
    kPointerHoverExit,
    kPointerButton,
    kPointerMoveWithParent,
    kPointerUpWithParent,
    kPointerCancelWithParent,
    kPointerSignalWithParent,
    kPointerScrollWithParent,
    kPointerHoverWithParent,
    kPointerEnterWithParent,
    kPointerExitWithParent,
    kPointerAddedWithParent,
    kPointerRemovedWithParent,
    kPointerHoverEnterWithParent,
    kPointerHoverExitWithParent,
    kPointerButtonWithParent,
    kUnknown,
};

class PointerEvent {
public:
    virtual ~PointerEvent() = default;

    // Pure virtual function, needs to be implemented in derived classes
    virtual std::shared_ptr<PointerEvent> transformed(std::shared_ptr<Matrix4> transform) const = 0;
    virtual Offset getLocalPosition() const {
        if (transform) {
            return transformPosition(transform.get(), position);
        }
        return position;
    }

    virtual Offset getLocalDelta() const {
        if (transform) {
            return transformDeltaViaPositions(transform.get(), position, delta);
        }
        return delta;
    }

    static Offset transformPosition(const Matrix4* transform, const Offset& position) {
        if (!transform) {
            return position;
        }
        Vector3 position3 = {position.dx(), position.dy(), 0.0};
        Vector3 transformed3 = transform->perspectiveTransform(position3);
        return {transformed3.x, transformed3.y};
    }

    static Offset transformDeltaViaPositions(const Matrix4* transform, const Offset& untransformedEndPosition, const Offset& untransformedDelta) {
        if (!transform) {
            return untransformedDelta;
        }
        Offset transformedEndPosition = transformPosition(transform, untransformedEndPosition);
        Offset transformedStartPosition = transformPosition(transform, untransformedEndPosition - untransformedDelta);
        return transformedEndPosition - transformedStartPosition;
    }

    virtual PointerEventType getType() const {
        return PointerEventType::kUnknown;
    }

    // Other member functions and variables
    int pointer; // Example member variable
    Offset position;
    Offset localPosition;
    Offset delta;
    Offset localDelta;
    Offset scrollDelta;
    Offset localScrollDelta;
    Offset radi;
    int buttons;
    int viewId;
    bool synchronized;
    bool synthesized;
    PointerDeviceKind kind;
    std::chrono::milliseconds timeStamp;
    std::shared_ptr<Matrix4> transform;
    std::shared_ptr<PointerEvent> original;
};

class ConcretePointerEvent : public PointerEvent {
public:
    ConcretePointerEvent(int pointer) : PointerEvent() {
        this->pointer = pointer;
    }

    // Implement the transformed method
    std::shared_ptr<PointerEvent> transformed(std::shared_ptr<Matrix4> transform) const override {
        // Add specific transformation logic here
        // For example, create a new ConcretePointerEvent and apply the transformation
        return std::make_shared<ConcretePointerEvent>(pointer);
    }

    // Other member functions and variables
};

class PointerPanZoomStartEvent : public PointerEvent {
public:
    PointerPanZoomStartEvent(int pointer) : PointerEvent() {
        this->pointer = pointer;
    }

    // Implement the transformed method
    std::shared_ptr<PointerEvent> transformed(std::shared_ptr<Matrix4> transform) const override {
        if (!transform || transform == this->transform) {
            return std::make_shared<PointerPanZoomStartEvent>(*this);
        }
        auto newEvent = std::make_shared<PointerPanZoomStartEvent>(*this);
        newEvent->transform = transform;
        return newEvent;
    }

    // Other member functions and variables
};

class PointerDownEvent : public PointerEvent {
    PointerDownEvent(int pointer) : PointerEvent() {
        this->pointer = pointer;
    }

    // Implement the transformed method
    std::shared_ptr<PointerEvent> transformed(std::shared_ptr<Matrix4> transform) const override {
        if (!transform || transform == this->transform) {
            return std::make_shared<PointerDownEvent>(*this);
        }
        auto newEvent = std::make_shared<PointerDownEvent>(*this);
        newEvent->transform = transform;
        return newEvent;
    }
};

class PointerSignalEvent : public PointerEvent {
    PointerSignalEvent(int pointer) : PointerEvent() {
        this->pointer = pointer;
    }

    // Implement the transformed method
    std::shared_ptr<PointerEvent> transformed(std::shared_ptr<Matrix4> transform) const override {
        if (!transform || transform == this->transform) {
            return std::make_shared<PointerSignalEvent>(*this);
        }
        auto newEvent = std::make_shared<PointerSignalEvent>(*this);
        newEvent->transform = transform;
        return newEvent;
    }
};

} // namespace keels

#endif // POINTER_EVENT_H