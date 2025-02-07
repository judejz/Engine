#include "raw_keyboard.h"
#include <iostream>

namespace keels {
RawKeyboard* RawKeyboard::instance = nullptr;

RawKeyboard::RawKeyboard() {
    std::cout << "警告：请使用 HardwareKeyboard。此特性已在 v3.18.0-2.0.pre 后被弃用。\n";
}
}