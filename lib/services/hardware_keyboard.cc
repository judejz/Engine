#include "hardware_keyboard.h"
#include <iostream>
#include <map>

namespace keels {

std::map<int, int> getKeyboardStateFromSystem() {
    std::map<int, int> state;
    state[65] = 0;
    state[66] = 1;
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

    for (const auto& entry : keyboardState) {
        PhysicalKeyboardKey physicalKey(entry.first);
        LogicalKeyboardKey logicalKey(entry.second);
        // TODO 适配PhysicalKeyboardKey的实现方法，实现可比较
//        pressedKeys_[physicalKey] = logicalKey;
    }
}

KeyEventManager::~KeyEventManager() {}
}