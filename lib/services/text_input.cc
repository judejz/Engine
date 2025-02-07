#include "text_input.h"
#include "system_channels.h"


namespace keels {
// TextInputType 实现

TextInputType::TextInputType(Type type) : type(type), signedOption(std::nullopt), decimalOption(std::nullopt) {}

TextInputType::TextInputType(bool signedOption, bool decimalOption)
    : type(Type::NumberWithOptions), signedOption(signedOption), decimalOption(decimalOption) {}

TextInputType::Type TextInputType::getType() const {
    return type;
}

std::optional<bool> TextInputType::getSigned() const {
    return signedOption;
}

std::optional<bool> TextInputType::getDecimal() const {
    return decimalOption;
}

// TextEditingValue 实现

TextEditingValue::TextEditingValue(std::string text, int selection, int composing)
    : text_(text), selection_(selection), composing_(composing) {}

std::string TextEditingValue::getText() const {
    return text_;
}

TextSelection TextEditingValue::getSelection() const {
    return selection_;
}

int TextEditingValue::getComposing() const {
    return composing_;
}

// TextInput 实现
// 静态成员初始化
TextInput* TextInput::instance = nullptr;

TextInput::TextInput()
    : channel_(*SystemChannels::textInput)
{
    // 注册方法调用处理器，确保返回 std::future<std::any>
    channel_.setMethodCallHandler([this](const MethodCall& call) -> std::future<std::any> {
        // 你可以在这里进行异步操作，也可以直接返回一个空的 std::any
        _loudlyHandleTextInputInvocation(call); // 假设你处理 call 后做一些同步操作

        // 返回一个已完成的 std::future
        return std::async(std::launch::deferred, []() -> std::any {
            return std::any(); // 返回一个空的 std::any
        });
    });
}

TextInput& TextInput::getInstance() {
    if (instance == nullptr) {
        instance = new TextInput();
    }
    return *instance;
}

void TextInput::ensureInitialized() {
    getInstance(); // 确保单例已初始化
}

// 模拟处理接收到的方法调用
void TextInput::_loudlyHandleTextInputInvocation(const MethodCall& call) {
    // 这里你可以执行你想做的任何事情，比如打印日志、执行操作等
}

// TextInputControl 实现
PlatformTextInputControl& PlatformTextInputControl::getInstance() {
    static PlatformTextInputControl instance;
    return instance;
}
}