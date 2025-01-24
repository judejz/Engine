#ifndef TEXT_SPAN_H
#define TEXT_SPAN_H

#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <optional>
#include <string>
#include "inline_span.h"
namespace keels {
class TextSpan : public InlineSpan {
public:
    TextSpan(const std::string& text, const std::vector<std::shared_ptr<InlineSpan>>& children,
             const std::optional<std::string>& semanticsLabel = std::nullopt,
             const std::optional<std::string>& locale = std::nullopt,
             bool spellOut = false);

    void build() override;

    std::string getText() const;
    std::vector<std::shared_ptr<InlineSpan>> getChildren() const;
    std::optional<std::string> getSemanticsLabel() const;
    std::optional<std::string> getLocale() const;
    bool getSpellOut() const;

private:
    std::string text;
    std::vector<std::shared_ptr<InlineSpan>> children;
    std::optional<std::string> semanticsLabel;
    std::optional<std::string> locale;
    bool spellOut;
};
} // namespace keels
#endif // TEXT_SPAN_H