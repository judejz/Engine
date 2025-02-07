#ifndef RAW_KEYBOARD_H
#define RAW_KEYBOARD_H
#include <optional>

namespace keels {
enum class ModifierKey {
    controlModifier,
    shiftModifier,
    altModifier,
    metaModifier,
    capsLockModifier,
    numLockModifier,
    scrollLockModifier,
    functionModifier,
    symbolModifier
};

enum class KeyboardSide {
    any,   // Matches any side (left, right, or both)
    left,  // Matches the left side
    right, // Matches the right side
    all    // Matches both sides simultaneously
};

class RawKeyboard {
private:
    RawKeyboard();

    static RawKeyboard* instance;

public:
    static RawKeyboard* getInstance();
};

class _ModifierSidePair {
public:
    _ModifierSidePair(ModifierKey modifier, std::optional<KeyboardSide> side = std::nullopt)
        : modifier(modifier), side(side) {}

    ModifierKey modifier;
    std::optional<KeyboardSide> side;
};
}

#endif // RAW_KEYBOARD_H
