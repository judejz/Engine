#ifndef INLINE_SPAN_H
#define INLINE_SPAN_H

#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <sstream>
#include <cassert>
#include <unordered_set>
#include "text_style.h"
#include "flutter/lib/ui/semantics.h"

namespace keels {
class GestureRecognizer {
    // Placeholder for GestureRecognizer class
};

// class StringAttribute {
// public:
//     std::string attributeName;
//     std::string attributeValue;

//     StringAttribute(const std::string& name, const std::string& value)
//         : attributeName(name), attributeValue(value) {}

//     bool operator==(const StringAttribute& other) const {
//         return attributeName == other.attributeName && attributeValue == other.attributeValue;
//     }

//     bool operator!=(const StringAttribute& other) const {
//         return !(*this == other);
//     }

//     std::size_t hashCode() const {
//         return std::hash<std::string>()(attributeName) ^ std::hash<std::string>()(attributeValue);
//     }
// };

class TextPosition {
    // TODO Placeholder for TextPosition class
};

class Accumulator {
public:
    Accumulator(int value = 0) : _value(value) {}

    int getValue() const { return _value; }
    void increment(int addend) {
        assert(addend >= 0);
        _value += addend;
    }

private:
    int _value;
};

class InlineSpanSemanticsInformation {
public:
    InlineSpanSemanticsInformation(const std::string& text, bool isPlaceholder = false,
                                    const std::string& semanticsLabel = "",
                                    const std::vector<StringAttribute>& stringAttributes = {},
                                    std::shared_ptr<GestureRecognizer> recognizer = nullptr);

    static const InlineSpanSemanticsInformation placeholder;

    std::string text;
    std::string semanticsLabel;
    std::shared_ptr<GestureRecognizer> recognizer;
    bool isPlaceholder;
    bool requiresOwnNode;
    std::vector<StringAttribute> stringAttributes;

    bool operator==(const InlineSpanSemanticsInformation& other) const;
    bool operator!=(const InlineSpanSemanticsInformation& other) const;
    std::size_t hashCode() const;
    std::string toString() const;
};

class InlineSpan {
public:
    InlineSpan(const std::shared_ptr<TextStyle>& style = nullptr);

    virtual ~InlineSpan() = default;

    std::shared_ptr<TextStyle> style;

    virtual void build() = 0;
    virtual bool visitChildren(std::function<bool(const InlineSpan&)> visitor) = 0;
    virtual bool visitDirectChildren(std::function<bool(const InlineSpan&)> visitor) = 0;
    virtual std::shared_ptr<InlineSpan> getSpanForPosition(const TextPosition& position) = 0;
    virtual std::shared_ptr<InlineSpan> getSpanForPositionVisitor(const TextPosition& position, Accumulator& offset) = 0;
    virtual std::string toPlainText(bool includeSemanticsLabels = true, bool includePlaceholders = true) = 0;
    virtual std::vector<InlineSpanSemanticsInformation> getSemanticsInformation() = 0;
    virtual void computeSemanticsInformation(std::vector<InlineSpanSemanticsInformation>& collector) = 0;
    virtual void computeToPlainText(std::stringstream& buffer, bool includeSemanticsLabels = true, bool includePlaceholders = true) = 0;
    virtual int codeUnitAt(int index) = 0;
    virtual int codeUnitAtVisitor(int index, Accumulator& offset) = 0;
    virtual bool debugAssertIsValid() = 0;
    virtual int compareTo(const InlineSpan& other) = 0;

    bool operator==(const InlineSpan& other) const;
    bool operator!=(const InlineSpan& other) const;
    std::size_t hashCode() const;
    virtual void debugFillProperties() = 0;
};
} // namespace keels
#endif // INLINE_SPAN_H