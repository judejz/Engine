#ifndef HARDWARE_KEYBOARD_H
#define HARDWARE_KEYBOARD_H

#include "keyboard_key.h"
#include "raw_keyboard.h"
#include <map>

namespace keels {
class HardwareKeyboard {
public:
    static HardwareKeyboard& getInstance();

    void syncKeyboardState();
    HardwareKeyboard() = default;

private:
    std::map<PhysicalKeyboardKey, LogicalKeyboardKey> pressedKeys_;
};


class KeyEventManager {
public:
    KeyEventManager(const HardwareKeyboard& hardwareKeyboard,const RawKeyboard& rawKeyboard) : hardwareKeyboard_(hardwareKeyboard), rawKeyboard_(rawKeyboard) {}

    KeyEventManager(const KeyEventManager&) = delete;
    ~KeyEventManager();

    const HardwareKeyboard& getHardwareKeyboard() const {
        return hardwareKeyboard_;
    }

    const RawKeyboard& getRawKeyboard() const {
        return rawKeyboard_;
    }

private:
    const HardwareKeyboard& hardwareKeyboard_;
    const RawKeyboard& rawKeyboard_;
};
}

#endif  // HARDWARE_KEYBOARD_H