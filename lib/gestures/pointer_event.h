#ifndef POINTER_EVENT_H
#define POINTER_EVENT_H

#include <memory>
#include <chrono>
#include "matrix4.h"
#include "offset.h"

namespace flutter {

enum class PointerDeviceKind {
    Touch,      // 触摸设备
    Mouse,      // 鼠标设备
    Stylus,     // 触控笔设备
    InvertedStylus, // 反转触控笔设备
    Trackpad,   // 触控板设备
    Unknown     // 未知设备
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

    // 纯虚函数，需要在派生类中实现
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
        Vector3 position3 = {position.GetX(), position.GetY(), 0.0};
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

    // 其他成员函数和变量
    int pointer; // 示例成员变量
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

    // 实现 transformed 方法
    std::shared_ptr<PointerEvent> transformed(std::shared_ptr<Matrix4> transform) const override {
        // 这里可以添加具体的转换逻辑
        // 例如，创建一个新的 ConcretePointerEvent 并应用变换
        return std::make_shared<ConcretePointerEvent>(pointer);
    }

    // 其他成员函数和变量
};

class PointerPanZoomStartEvent : public PointerEvent {
public:
    PointerPanZoomStartEvent(int pointer) : PointerEvent() {
        this->pointer = pointer;
    }

    // 实现 transformed 方法
    std::shared_ptr<PointerEvent> transformed(std::shared_ptr<Matrix4> transform) const override {
        if (!transform || transform == this->transform) {
            return std::make_shared<PointerPanZoomStartEvent>(*this);
        }
        auto newEvent = std::make_shared<PointerPanZoomStartEvent>(*this);
        newEvent->transform = transform;
        return newEvent;
    }

    // 其他成员函数和变量
};

class PointerDownEvent : public PointerEvent {
    PointerDownEvent(int pointer) : PointerEvent() {
        this->pointer = pointer;
    }

    // 实现 transformed 方法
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

    // 实现 transformed 方法
    std::shared_ptr<PointerEvent> transformed(std::shared_ptr<Matrix4> transform) const override {
        if (!transform || transform == this->transform) {
            return std::make_shared<PointerSignalEvent>(*this);
        }
        auto newEvent = std::make_shared<PointerSignalEvent>(*this);
        newEvent->transform = transform;
        return newEvent;
    }
};

} // namespace flutter

#endif // POINTER_EVENT_H