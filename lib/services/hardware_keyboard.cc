#include "hardware_keyboard.h"
#include <iostream>
#include <map>

namespace keels {

std::map<int, int> getKeyboardStateFromSystem() {
    // 假设这是从系统获取键盘状态的模拟数据
    // 键值对中的 key 是物理按键 ID，value 是逻辑按键 ID
    std::map<int, int> state;
    state[65] = 0;  // 例如，物理键 A 对应逻辑键 A
    state[66] = 1;  // 例如，物理键 B 对应逻辑键 B
    return state;
}

HardwareKeyboard& HardwareKeyboard::getInstance() {
    static HardwareKeyboard instance;
    // TODO 适配 binding.dart  instance.keyboard
    return instance;
}

void HardwareKeyboard::syncKeyboardState() {

    // TODO platform_channel.dart invokeMapMethod，待实现。实现后删除 getKeyboardStateFromSystem()
    std::map<int, int> keyboardState = getKeyboardStateFromSystem();

    // 将获取的键盘状态更新到 pressedKeys_ 中
    for (const auto& entry : keyboardState) {
        PhysicalKeyboardKey physicalKey(entry.first);
        LogicalKeyboardKey logicalKey(entry.second);
        // TODO 适配PhysicalKeyboardKey的实现方法，实现可比较
//        pressedKeys_[physicalKey] = logicalKey;
    }
}

// 析构函数实现
KeyEventManager::~KeyEventManager() {}
}