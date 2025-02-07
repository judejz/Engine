#include "raw_keyboard.h"
#include <iostream>

namespace keels {
// 初始化静态成员
RawKeyboard* RawKeyboard::instance = nullptr;

// 私有构造函数，防止直接实例化
RawKeyboard::RawKeyboard() {
    // 显示弃用警告信息
    std::cout << "警告：请使用 HardwareKeyboard。此特性已在 v3.18.0-2.0.pre 后被弃用。\n";
}
}