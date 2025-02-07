#ifndef SEMANTICSEVENT_H
#define SEMANTICSEVENT_H

#include <string>
#include <memory>

namespace keels {
// 基类表示语义事件
class SemanticsEvent {
public:
    // 构造函数，初始化事件类型
    explicit SemanticsEvent(const std::string& type);

    // 获取事件类型
    const std::string& getType() const;

    // 虚拟析构函数，保证继承时正确清理
    virtual ~SemanticsEvent() = default;

private:
    std::string type_;  // 事件类型（例如 "longPress"、"tap" 等）
};

// 长按事件类，继承自 SemanticsEvent
class LongPressSemanticsEvent : public SemanticsEvent {
public:
    // 构造函数，传递 "longPress" 给基类
    LongPressSemanticsEvent();
};

// 点击事件类，继承自 SemanticsEvent
class TapSemanticEvent : public SemanticsEvent {
public:
    // 构造函数，传递 "tap" 给基类
    TapSemanticEvent();
};

// 焦点事件类，继承自 SemanticsEvent
class FocusSemanticEvent : public SemanticsEvent {
public:
    // 构造函数，传递 "focus" 给基类
    FocusSemanticEvent();
};
}

#endif // SEMANTICSEVENT_H
