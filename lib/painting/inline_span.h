#ifndef INLINE_SPAN_H
#define INLINE_SPAN_H

#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <optional>
#include "basic_types.h"
#include "flutter/lib/gestures/recognizer.h"
#include "flutter/lib/painting/text_scaler.h"
#include "flutter/lib/ui/semantics.h"
#include "flutter/lib/ui/text.h"

namespace keels {

class TextStyle;
class PlaceholderDimensions;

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
                                   const std::vector<std::shared_ptr<StringAttribute>>& stringAttributes = {},
                                   std::shared_ptr<GestureRecognizer> recognizer = nullptr);

    static const InlineSpanSemanticsInformation placeholder;

    std::string text() const { return text_; }
    std::optional<std::string> semanticsLabel() const { return semanticsLabel_; }
    std::shared_ptr<GestureRecognizer> recognizer() const { return recognizer_; }
    bool isPlaceholder() const { return isPlaceholder_; }
    bool requiresOwnNode() const { return requiresOwnNode_; }
    const std::vector<std::shared_ptr<StringAttribute>>& stringAttributes() const { return stringAttributes_; }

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
    std::vector<std::shared_ptr<StringAttribute>> stringAttributes_;
};

using InlineSpanVisitor = std::function<bool(std::shared_ptr<InlineSpan>)>;

enum class SpanType {
    Text,
    Widget,
    Placeholder,
};

class TextStyle;
class InlineSpan {
public:
    explicit InlineSpan(const std::optional<std::shared_ptr<TextStyle>>& style = std::nullopt);

    virtual ~InlineSpan() = default;

    /// Apply the properties of this object to the given [ParagraphBuilder], from
    /// which a [Paragraph] can be obtained.
    ///
    /// The `textScaler` parameter specifies a [TextScaler] that the text and
    /// placeholders will be scaled by. The scaling is performed before layout,
    /// so the text will be laid out with the scaled glyphs and placeholders.
    ///
    /// The `dimensions` parameter specifies the sizes of the placeholders.
    /// Each [PlaceholderSpan] must be paired with a [PlaceholderDimensions]
    /// in the same order as defined in the [InlineSpan] tree.
    ///
    /// [Paragraph] objects can be drawn on [Canvas] objects.
    virtual void build(ParagraphBuilder& builder,
                       const TextScaler& textScaler = *TextScaler::noScaling(),
                       const std::vector<PlaceholderDimensions>& dimensions = {}) = 0;

    virtual bool visitChildren(const InlineSpanVisitor& visitor) const = 0;
    virtual bool visitDirectChildren(const InlineSpanVisitor& visitor) const = 0;

    std::shared_ptr<InlineSpan> getSpanForPosition(const TextPosition& position) const;
    std::string toPlainText(bool includeSemanticsLabels = true, bool includePlaceholders = true) const;
    std::vector<InlineSpanSemanticsInformation> getSemanticsInformation() const;
    int64_t codeUnitAt(int index) const;
    bool debugAssertIsValid() const;

    virtual RenderComparison compareTo(const InlineSpan& other) const = 0;

    const std::optional<std::shared_ptr<TextStyle>>& style() const { return style_; }
    void setStyle(const std::optional<std::shared_ptr<TextStyle>>& style) { style_ = style; }

    bool operator==(const InlineSpan& other) const;
    bool operator!=(const InlineSpan& other) const { return !(*this == other); }
    std::size_t hashCode() const;
    virtual void debugFillProperties() const = 0;
    virtual SpanType getType() const = 0;
    virtual void computeSemanticsInformation(
        std::vector<InlineSpanSemanticsInformation>& collector) const = 0;
    virtual void computeSemanticsInformation(
        std::vector<InlineSpanSemanticsInformation>& collector,
        std::shared_ptr<Locale>& inheritedLocal,
        bool inheritedSpellOut = false) const = 0;
    virtual void computeToPlainText(std::ostringstream& buffer, bool includeSemanticsLabels = true, bool includePlaceholders = true) const = 0;
    
    // Whether or not this class inherits from HitTestTarget
    virtual bool isHitTestTarget() = 0;

protected:
    virtual std::shared_ptr<InlineSpan> getSpanForPositionVisitor(const TextPosition& position, Accumulator& offset) const = 0;
    virtual int codeUnitAtVisitor(int index, Accumulator& offset) const = 0;

private:
    std::optional<std::shared_ptr<TextStyle>> style_; // [TODO] optimize, remove optional/shared_ptr
};

// [TODO] : 待补充
std::vector<std::shared_ptr<InlineSpanSemanticsInformation>> combineSemanticsInfo (
    std::vector<std::shared_ptr<InlineSpanSemanticsInformation>> infoList);
} // namespace keels

#endif // INLINE_SPAN_H