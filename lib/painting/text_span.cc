#include "text_span.h"
#include <iostream>
namespace keels {
TextSpan::TextSpan(const std::string& text, const std::vector<std::shared_ptr<InlineSpan>>& children,
                   const std::optional<std::string>& semanticsLabel,
                   const std::optional<std::string>& locale,
                   bool spellOut)
    : text(text), children(children), semanticsLabel(semanticsLabel), locale(locale), spellOut(spellOut) {}

void TextSpan::build() {
    // TODO Placeholder for the build method implementation
    for (const auto& child : children) {
        child->build();
    }
}

std::string TextSpan::getText() const {
    return text;
}

std::vector<std::shared_ptr<InlineSpan>> TextSpan::getChildren() const {
    return children;
}

std::optional<std::string> TextSpan::getSemanticsLabel() const {
    return semanticsLabel;
}

std::optional<std::string> TextSpan::getLocale() const {
    return locale;
}

bool TextSpan::getSpellOut() const {
    return spellOut;
}
}