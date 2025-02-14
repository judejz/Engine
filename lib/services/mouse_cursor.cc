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
    if (this->getType() != other.getType()){
        return false;
    }
    return true;
}

bool MouseCursor::operator!=(const MouseCursor& other) const {
    return this->getType() != other.getType();
}

SystemMouseCursor::SystemMouseCursor(const std::string& kind) : kind(kind) {}

bool SystemMouseCursor::operator==(const MouseCursor& other) const {
    if (this->getType() != other.getType()){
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