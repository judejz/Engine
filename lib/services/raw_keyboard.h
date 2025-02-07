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
    // 私有构造函数，防止直接实例化
    RawKeyboard();

    // 静态实例，单例模式
    static RawKeyboard* instance;

public:
    // 公共静态方法，获取实例
    static RawKeyboard* getInstance();
};

class _ModifierSidePair {
public:
    // 构造函数
    _ModifierSidePair(ModifierKey modifier, std::optional<KeyboardSide> side = std::nullopt)
        : modifier(modifier), side(side) {}

    // 公有成员变量
    ModifierKey modifier;  // 修饰符键
    std::optional<KeyboardSide> side;     // 键盘侧面（left, right, etc.）
};
}

#endif // RAW_KEYBOARD_H
