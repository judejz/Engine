#ifndef TEXT_INPUT_H
#define TEXT_INPUT_H

#include <string>
#include <optional>
#include <iostream>
#include <functional>
#include "restoration.h"
#include "platform_channel.h"
#include "text_editing.h"

namespace keels {
// TextInputType 类用于表示不同类型的文本输入
class TextInputType {
public:
    enum class Type {
        Text = 0,
        Number = 1,
        NumberWithOptions = 2
    };

    TextInputType(Type type);
    TextInputType(bool signedOption, bool decimalOption);

    Type getType() const;
    std::optional<bool> getSigned() const;
    std::optional<bool> getDecimal() const;

private:
    Type type;
    std::optional<bool> signedOption;
    std::optional<bool> decimalOption;
};

// TextEditingValue 类用于表示文本编辑状态，包括文本内容和选择
class TextEditingValue {
public:
    TextEditingValue(std::string text = "", int selection = -1, int composing = -1);

    std::string getText() const;
    TextSelection getSelection() const;
    int getComposing() const;

private:
    const std::string text_;
    // TODO  TextRange(ui中) composing 待适配
    const TextSelection selection_;
    const int composing_;
};


class TextInput {
public:
    // 确保实例已初始化
    static void ensureInitialized();

    // 获取单例实例
    static TextInput& getInstance();

private:
    // 私有构造函数，确保外部不能直接实例化
    TextInput();
    TextInput(const TextInput&) = delete;
    TextInput& operator=(const TextInput&) = delete;

    // 静态实例
    static TextInput* instance;

    MethodChannel channel_;

    void _loudlyHandleTextInputInvocation(const MethodCall& call);
};


// TextInputControl 类是基类，PlatformTextInputControl 类实现平台特定的控制
class TextInputControl {
public:
    virtual ~TextInputControl() = default;
};

class PlatformTextInputControl : public TextInputControl {

public:
    static PlatformTextInputControl& getInstance();

private:
    PlatformTextInputControl() = default;
};
}

#endif // TEXT_INPUT_H
