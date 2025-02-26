#ifndef MOUSE_CURSOR_H
#define MOUSE_CURSOR_H

#include <string>
#include <memory>
#include "flutter/lib/foundation/diagnostics.h"

namespace keels {

enum class MouseCursorType {
    MouseCursorBase,
    DeferringMouseCursor,
    NoopMouseCursor,
    SystemMouseCursor
};

class MouseCursor : public Diagnosticable {
public:
    MouseCursor() = default;

    virtual ~MouseCursor() = default;

    static const MouseCursor& defer();
    static const MouseCursor& uncontrolled();

    MouseCursor(const MouseCursor&) = default;
    bool operator==(const MouseCursor& other) const;

    virtual MouseCursorType getMouseCursorType() const{
        return MouseCursorType::MouseCursorBase;
    };

    bool operator!=(const MouseCursor& other) const;

protected:
    MouseCursor& operator=(const MouseCursor&) = default;
};

class DeferringMouseCursor : public MouseCursor {
private:
    DeferringMouseCursor();

    ~DeferringMouseCursor() override = default;
    DeferringMouseCursor(const DeferringMouseCursor&) = delete;
    DeferringMouseCursor& operator=(const DeferringMouseCursor&) = delete;

    MouseCursorType getMouseCursorType() const override { return MouseCursorType::DeferringMouseCursor; }

    friend class MouseCursor;
};

class NoopMouseCursor : public MouseCursor {
private:
    NoopMouseCursor();

    ~NoopMouseCursor() override = default;
    NoopMouseCursor(const NoopMouseCursor&) = delete;
    NoopMouseCursor& operator=(const NoopMouseCursor&) = delete;

    MouseCursorType getMouseCursorType() const override { return MouseCursorType::NoopMouseCursor; }

    friend class MouseCursor;
};

class SystemMouseCursor : public MouseCursor {
public:
    SystemMouseCursor(const std::string& kind);

    static const SystemMouseCursor click();
    // [TODO] more static constructors

    bool operator==(const MouseCursor& other) const;

    MouseCursorType getMouseCursorType() const override { return MouseCursorType::SystemMouseCursor; }

    std::string kind;
};

class MouseCursorManager {
public:
    explicit MouseCursorManager(const MouseCursor& fallbackMouseCursor);

    MouseCursor fallbackMouseCursor;
};

class MouseCursorSession {
public:
    MouseCursorSession(const MouseCursor& cursor, int device);

    virtual ~MouseCursorSession() = default;

    MouseCursor cursor;
    int device;

protected:
    virtual void dispose() = 0;
};
}

#endif // MOUSE_CURSOR_H