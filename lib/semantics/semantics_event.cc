#include "semantics_event.h"
#include <iostream>

namespace keels {
// 基类构造函数，初始化事件类型
SemanticsEvent::SemanticsEvent(const std::string& type) : type_(type) {}

// 获取事件类型
const std::string& SemanticsEvent::getType() const {
    return type_;
}

// 长按事件构造函数，传递 "longPress" 给基类
LongPressSemanticsEvent::LongPressSemanticsEvent() : SemanticsEvent("longPress") {}

// 点击事件构造函数，传递 "tap" 给基类
TapSemanticEvent::TapSemanticEvent() : SemanticsEvent("tap") {}

// 焦点事件构造函数，传递 "focus" 给基类
FocusSemanticEvent::FocusSemanticEvent() : SemanticsEvent("focus") {}
}