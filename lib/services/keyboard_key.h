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
    explicit LogicalKeyboardKey(int keyId) : keyId(keyId) {}

    bool operator<(const LogicalKeyboardKey& other) const {
        return keyId < other.keyId;
    }

    bool operator==(const LogicalKeyboardKey& other) const {
        return keyId == other.keyId;
    }

    int keyId;
};

class PhysicalKeyboardKey : public KeyboardKey {
public:
    explicit PhysicalKeyboardKey(int usbHidUsage) : usbHidUsage(usbHidUsage) {}

    int usbHidUsage;
};
}

#endif // KEYBOARD_KEY_H
