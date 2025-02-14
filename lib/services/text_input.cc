#include "text_input.h"
#include "system_channels.h"


namespace keels {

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


TextEditingValue::TextEditingValue(std::string text, TextSelection selection, int composing)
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

TextInput* TextInput::instance = nullptr;

TextInput::TextInput()
    : channel_(*SystemChannels::textInput)
{
    channel_.setMethodCallHandler([this](const MethodCall& call) -> std::future<std::any> {
        _loudlyHandleTextInputInvocation(call);

        return std::async(std::launch::deferred, []() -> std::any {
            return std::any();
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
    getInstance();
}

void TextInput::_loudlyHandleTextInputInvocation(const MethodCall& call) {
}

PlatformTextInputControl& PlatformTextInputControl::getInstance() {
    static PlatformTextInputControl instance;
    return instance;
}
}