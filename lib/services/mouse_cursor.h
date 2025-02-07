#ifndef MOUSE_CURSOR_H
#define MOUSE_CURSOR_H

#include <string>
#include <memory>

namespace keels {
// TODO 临时定义，待适配 foundation/diagnostics.dart中的Diagnosticable
class Diagnosticable {
public:
    virtual ~Diagnosticable() = default;
};

enum class MouseCursorType {
    MouseCursorBase,
    DeferringMouseCursor,
    NoopMouseCursor,
    SystemMouseCursor
};

class MouseCursor : public Diagnosticable {
public:
    // 默认构造函数
    MouseCursor() = default;

    // 虚析构函数
    virtual ~MouseCursor() = default;

    // 静态方法，返回一个不可变的 defer 实例
    static const MouseCursor& defer();
    static const MouseCursor& uncontrolled();

    MouseCursor(const MouseCursor&) = default;
    bool operator==(const MouseCursor& other) const;

    virtual MouseCursorType getType() const;

protected:
    // 拷贝构造函数和赋值运算符设为 protected，限制外部拷贝
    MouseCursor& operator=(const MouseCursor&) = default;
};

// _DeferringMouseCursor 是 MouseCursor 的具体实现，也是不可变的
class _DeferringMouseCursor : public MouseCursor {
private:
    // 构造函数
    _DeferringMouseCursor();

    // 析构函数
    ~_DeferringMouseCursor() override = default;
    // 禁止拷贝和赋值
    _DeferringMouseCursor(const _DeferringMouseCursor&) = delete;
    _DeferringMouseCursor& operator=(const _DeferringMouseCursor&) = delete;

    MouseCursorType getType() const override { return MouseCursorType::DeferringMouseCursor; }

    // 允许 MouseCursor 访问构造函数
    friend class MouseCursor;
};

// _NoopMouseCursor 是 MouseCursor 的具体实现，也是不可变的
class _NoopMouseCursor : public MouseCursor {
private:
    // 构造函数
    _NoopMouseCursor();

    // 析构函数
    ~_NoopMouseCursor() override = default;
    // 禁止拷贝和赋值
    _NoopMouseCursor(const _NoopMouseCursor&) = delete;
    _NoopMouseCursor& operator=(const _NoopMouseCursor&) = delete;

    MouseCursorType getType() const override { return MouseCursorType::NoopMouseCursor; }

    // 允许 MouseCursor 访问构造函数
    friend class MouseCursor;
};

// SystemMouseCursor 类定义
class SystemMouseCursor : public MouseCursor {
public:
    // 构造函数
    SystemMouseCursor(const std::string& kind);

    bool operator==(const MouseCursor& other) const;

    MouseCursorType getType() const override { return MouseCursorType::SystemMouseCursor; }

    // 公有成员变量
    std::string kind;  // kind 现在是公有变量
};

class MouseCursorManager {
public:
    // 构造函数，接收 fallbackMouseCursor 作为参数
    explicit MouseCursorManager(const MouseCursor& fallbackMouseCursor);

    // 公有成员变量，直接访问
    MouseCursor fallbackMouseCursor;
};

// 抽象类 MouseCursorSession
class MouseCursorSession {
public:
    // 构造函数
    MouseCursorSession(const MouseCursor& cursor, int device);

    // 虚析构函数
    virtual ~MouseCursorSession() = default;

    // 公有成员变量
    MouseCursor cursor;  // 鼠标光标对象
    int device;          // 设备标识符

protected:
    // 受保护的虚拟函数 dispose
    virtual void dispose() = 0;  // 纯虚函数，要求子类实现
};
}

#endif // MOUSE_CURSOR_H