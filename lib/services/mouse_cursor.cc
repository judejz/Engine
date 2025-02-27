#include "mouse_cursor.h"
#include <cassert>

namespace keels {
const MouseCursor& MouseCursor::defer() {
    static const DeferringMouseCursor instance;
    return instance;
}

DeferringMouseCursor::DeferringMouseCursor() {
}

const MouseCursor& MouseCursor::uncontrolled() {
    static const NoopMouseCursor instance; // 单例实例
    return instance;
}

NoopMouseCursor::NoopMouseCursor() {
}

bool MouseCursor::operator==(const MouseCursor& other) const {
    return this->getMouseCursorType() == other.getMouseCursorType();
}

bool MouseCursor::operator!=(const MouseCursor& other) const {
    return !(*this == other);
}

SystemMouseCursor::SystemMouseCursor(const std::string& kind) : kind(kind) {}

const SystemMouseCursor SystemMouseCursor::click() {
    return SystemMouseCursor("click");
}

bool SystemMouseCursor::operator==(const MouseCursor& other) const {
    if (this->getMouseCursorType() != other.getMouseCursorType()){
        return false;
    }
    const SystemMouseCursor& otherCursor = static_cast<const SystemMouseCursor&>(other);
    return kind == otherCursor.kind;
}


MouseCursorManager::MouseCursorManager(const MouseCursor& fallbackMouseCursor)
    : fallbackMouseCursor(fallbackMouseCursor) {
    assert(fallbackMouseCursor != MouseCursor::defer() && "Invalid MouseCursor: cannot be defer.");
}


MouseCursorSession::MouseCursorSession(const MouseCursor& cursor, int device)
    : cursor(cursor), device(device) {
}
}