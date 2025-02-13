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

class TextEditingValue {
public:
    TextEditingValue(std::string text = "", TextSelection selection = TextSelection::collapsed(-1), int composing = -1);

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
    static void ensureInitialized();
    static TextInput& getInstance();

private:
    TextInput();
    TextInput(const TextInput&) = delete;
    TextInput& operator=(const TextInput&) = delete;

    static TextInput* instance;
    MethodChannel channel_;
    void _loudlyHandleTextInputInvocation(const MethodCall& call);
};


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
