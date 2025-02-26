#ifndef INLINE_SPAN_H
#define INLINE_SPAN_H

#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <optional>
#include "text_style.h"
#include "flutter/lib/gestures/recognizer.h"
#include "flutter/lib/ui/semantics.h"

namespace keels {

namespace mocked {
class StringAttribute {
public:
    StringAttribute(const std::string& name, const std::string& value)
        : attributeName(name), attributeValue(value) {}

    bool operator==(const StringAttribute& other) const {
        return attributeName == other.attributeName && attributeValue == other.attributeValue;
    }

    bool operator!=(const StringAttribute& other) const { return !(*this == other); }

    std::size_t hashCode() const {
        return std::hash<std::string>{}(attributeName) ^ std::hash<std::string>{}(attributeValue);
    }

    std::string attributeName;
    std::string attributeValue;
};

class TextPosition {
public:
    TextPosition(int offset = 0) : offset_(offset) {}
    int offset() const { return offset_; }
private:
    int offset_;
};

class MouseCursor {
public:
    MouseCursor(const std::string& name) : name_(name) {}
    std::string name() const { return name_; }
    bool operator==(const MouseCursor& other) const { return name_ == other.name_; }
    bool operator!=(const MouseCursor& other) const { return !(*this == other); }
    std::size_t hashCode() const { return std::hash<std::string>{}(name_); }

    static MouseCursor defer() { return MouseCursor("defer"); }
    static MouseCursor click() { return MouseCursor("click"); }

private:
    std::string name_;
};
} // namespace mocked

enum class RenderComparison {
    identical,
    metadata,
    paint,
    layout
};

class Accumulator {
public:
    Accumulator(int value = 0) : value_(value) {}

    int value() const { return value_; }
    void increment(int addend) {
        assert(addend >= 0);
        value_ += addend;
    }

private:
    int value_;
};

class InlineSpan;
class InlineSpanSemanticsInformation {
public:
    InlineSpanSemanticsInformation(const std::string& text,
                                   bool isPlaceholder = false,
                                   const std::optional<std::string>& semanticsLabel = std::nullopt,
                                   const std::vector<mocked::StringAttribute>& stringAttributes = {},
                                   std::shared_ptr<GestureRecognizer> recognizer = nullptr);

    static const InlineSpanSemanticsInformation placeholder;

    std::string text() const { return text_; }
    std::optional<std::string> semanticsLabel() const { return semanticsLabel_; }
    std::shared_ptr<GestureRecognizer> recognizer() const { return recognizer_; }
    bool isPlaceholder() const { return isPlaceholder_; }
    bool requiresOwnNode() const { return requiresOwnNode_; }
    const std::vector<mocked::StringAttribute>& stringAttributes() const { return stringAttributes_; }

    bool operator==(const InlineSpanSemanticsInformation& other) const;
    bool operator!=(const InlineSpanSemanticsInformation& other) const { return !(*this == other); }
    std::size_t hashCode() const;
    std::string toString() const;

private:
    std::string text_;
    std::optional<std::string> semanticsLabel_;
    std::shared_ptr<GestureRecognizer> recognizer_;
    bool isPlaceholder_;
    bool requiresOwnNode_;
    std::vector<mocked::StringAttribute> stringAttributes_;
};

using InlineSpanVisitor = std::function<bool(std::shared_ptr<InlineSpan>)>;

enum class SpanType {
    Text,
    Widget,
    Placeholder,
};

class InlineSpan {
public:
    explicit InlineSpan(const std::optional<std::shared_ptr<TextStyle>>& style = std::nullopt);

    virtual ~InlineSpan() = default;

    virtual void build() = 0;
    virtual bool visitChildren(const InlineSpanVisitor& visitor) const = 0;
    virtual bool visitDirectChildren(const InlineSpanVisitor& visitor) const = 0;

    std::shared_ptr<InlineSpan> getSpanForPosition(const mocked::TextPosition& position) const;
    std::string toPlainText(bool includeSemanticsLabels = true, bool includePlaceholders = true) const;
    std::vector<InlineSpanSemanticsInformation> getSemanticsInformation() const;
    int codeUnitAt(int index) const;
    bool debugAssertIsValid() const;

    virtual RenderComparison compareTo(const InlineSpan& other) const = 0;

    std::optional<std::shared_ptr<TextStyle>> style() const { return style_; }

    bool operator==(const InlineSpan& other) const;
    bool operator!=(const InlineSpan& other) const { return !(*this == other); }
    std::size_t hashCode() const;
    virtual void debugFillProperties() const = 0;
    virtual SpanType getType() const = 0;
    virtual void computeSemanticsInformation(std::vector<InlineSpanSemanticsInformation>& collector) const = 0;
    virtual void computeToPlainText(std::ostringstream& buffer, bool includeSemanticsLabels = true, bool includePlaceholders = true) const = 0;

protected:
    virtual std::shared_ptr<InlineSpan> getSpanForPositionVisitor(const mocked::TextPosition& position, Accumulator& offset) const = 0;
    virtual int codeUnitAtVisitor(int index, Accumulator& offset) const = 0;

private:
    std::optional<std::shared_ptr<TextStyle>> style_;
};

} // namespace keels

#endif // INLINE_SPAN_H