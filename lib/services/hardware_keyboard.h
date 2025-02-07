#ifndef HARDWARE_KEYBOARD_H
#define HARDWARE_KEYBOARD_H

#include "keyboard_key.h"
#include "raw_keyboard.h"
#include <map>

namespace keels {
class HardwareKeyboard {
public:
    // 单例模式
    static HardwareKeyboard& getInstance();

    // 同步键盘状态
    void syncKeyboardState();
    HardwareKeyboard() = default;

private:

    // 保存物理按键和逻辑按键的映射关系
    std::map<PhysicalKeyboardKey, LogicalKeyboardKey> pressedKeys_;
};


class KeyEventManager {
public:
    // 构造函数，接受 HardwareKeyboard 和 RawKeyboard 实例
    KeyEventManager(const HardwareKeyboard& hardwareKeyboard,const RawKeyboard& rawKeyboard) : hardwareKeyboard_(hardwareKeyboard), rawKeyboard_(rawKeyboard) {}

    KeyEventManager(const KeyEventManager&) = delete;  // 禁止拷贝
    // 析构函数（如果有必要）
    ~KeyEventManager();

	// 获取 hardwareKeyboard_ 的引用
    const HardwareKeyboard& getHardwareKeyboard() const {
        return hardwareKeyboard_;
    }

    // 获取 rawKeyboard_ 的引用
    const RawKeyboard& getRawKeyboard() const {
        return rawKeyboard_;
    }

private:
    const HardwareKeyboard& hardwareKeyboard_;
    const RawKeyboard& rawKeyboard_;
};
}

#endif  // HARDWARE_KEYBOARD_H