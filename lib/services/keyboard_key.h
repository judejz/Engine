#ifndef KEYBOARD_KEY_H
#define KEYBOARD_KEY_H

#include <iostream>
#include <string>

namespace keels {
class KeyboardKey {
public:
    virtual ~KeyboardKey() = default;
};

class LogicalKeyboardKey : public KeyboardKey {
public:
    // 构造函数，接受一个keyId来标识键
    explicit LogicalKeyboardKey(int keyId) : keyId(keyId) {}

    int keyId;  // 公有的唯一key ID
};

class PhysicalKeyboardKey : public KeyboardKey {
public:
    // 构造函数，接受一个usbHidUsage来标识物理键
    explicit PhysicalKeyboardKey(int usbHidUsage) : usbHidUsage(usbHidUsage) {}

    int usbHidUsage;  // 公有的唯一USB HID usage ID
};
}

#endif // KEYBOARD_KEY_H
