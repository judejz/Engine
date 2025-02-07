#include "mouse_cursor.h"
#include <cassert>

namespace keels {
// 静态方法，返回一个不可变的 defer 实例
const MouseCursor& MouseCursor::defer() {
    static const _DeferringMouseCursor instance; // 单例实例
    return instance;
}

// _DeferringMouseCursor 的构造函数
_DeferringMouseCursor::_DeferringMouseCursor() {
    // 初始化逻辑（如果需要）
}

// 静态方法，返回一个不可变的 defer 实例
const MouseCursor& MouseCursor::uncontrolled() {
    static const _NoopMouseCursor instance; // 单例实例
    return instance;
}

// _NoopMouseCursor 的构造函数
_NoopMouseCursor::_NoopMouseCursor() {
    // 初始化逻辑（如果需要）
}

// 重载 == 运算符
bool MouseCursor::operator==(const MouseCursor& other) const {
    if (this->getType() != other.getType()){
        return false;
    }
    return true;
}

// SystemMouseCursor 类的实现
// 构造函数：初始化 kind
SystemMouseCursor::SystemMouseCursor(const std::string& kind) : kind(kind) {}

// 重载 == 运算符
bool SystemMouseCursor::operator==(const MouseCursor& other) const {
    if (this->getType() != other.getType()){
        return false;
    }

    const SystemMouseCursor& otherCursor = static_cast<const SystemMouseCursor&>(other);
    return kind == otherCursor.kind;
}


// MouseCursorManager 构造函数实现
MouseCursorManager::MouseCursorManager(const MouseCursor& fallbackMouseCursor)
    : fallbackMouseCursor(fallbackMouseCursor) {
    // 断言：确保 fallbackMouseCursor 不是 MouseCursor.defer
    assert(fallbackMouseCursor != MouseCursor::defer() && "Invalid MouseCursor: cannot be defer.");
}


// MouseCursorSession 构造函数实现
MouseCursorSession::MouseCursorSession(const MouseCursor& cursor, int device)
    : cursor(cursor), device(device) {
    // 可以在这里做其他初始化操作，如果需要
}
}