#ifndef TEXT_SPAN_H
#define TEXT_SPAN_H

#include "inline_span.h"
#include "flutter/lib/gestures/events.h"
#include "flutter/lib/gestures/hit_test.h"
#include "flutter/lib/gestures/recognizer.h"
#include "flutter/lib/ui/platform_dispatcher.h"
#include "flutter/lib/services/mouse_cursor.h"
#include <memory>
#include <optional>
#include <vector>
#include <functional>

namespace keels {

class TextSpan : public InlineSpan, public HitTestTarget {
public:
    TextSpan(const std::optional<std::string>& text = std::nullopt,
             const std::optional<std::vector<std::shared_ptr<InlineSpan>>>& children = std::nullopt,
             const std::optional<std::shared_ptr<TextStyle>>& style = std::nullopt,
             std::shared_ptr<GestureRecognizer> recognizer = nullptr,
             const std::optional<MouseCursor>& mouseCursor = std::nullopt,
             std::function<void(const PointerEnterEvent&)> onEnter = nullptr,
             std::function<void(const PointerExitEvent&)> onExit = nullptr,
             const std::optional<std::string>& semanticsLabel = std::nullopt,
             const std::shared_ptr<Locale> locale = nullptr,
             const std::optional<bool>& spellOut = std::nullopt);

    const std::optional<std::string>& text() const { return text_; }
    const std::optional<std::vector<std::shared_ptr<InlineSpan>>>& children() const { return children_; }
    std::shared_ptr<GestureRecognizer> recognizer() const { return recognizer_; }
    MouseCursor cursor() const { return mouseCursor_; }
    std::function<void(const PointerEnterEvent&)> onEnter() const { return onEnter_; }
    std::function<void(const PointerExitEvent&)> onExit() const { return onExit_; }
    bool validForMouseTracker() const { return true; }
    void handleEvent(std::shared_ptr<PointerEvent> event, const HitTestEntry<HitTestTarget>& entry) override;

    std::optional<std::string> semanticsLabel() const { return semanticsLabel_; }
    std::shared_ptr<const Locale> locale() const { return locale_; }
    std::optional<bool> spellOut() const { return spellOut_; }

    // [TODO] other setters
    void setText(const std::optional<std::string>& text) { text_ = text; }
    void setStyle(const std::optional<std::shared_ptr<TextStyle>>& style) { InlineSpan::setStyle(style); }

    /// Apply the [style], [text], and [children] of this object to the
    /// given [ParagraphBuilder], from which a [Paragraph] can be obtained.
    /// [Paragraph] objects can be drawn on [Canvas] objects.
    ///
    /// Rather than using this directly, it's simpler to use the
    /// [TextPainter] class to paint [TextSpan] objects onto [Canvas]
    /// objects.
    void build(ParagraphBuilder& builder, const TextScaler& textScaler,
               const std::vector<PlaceholderDimensions>& dimensions) override;

    bool visitChildren(const InlineSpanVisitor& visitor) const override;
    bool visitDirectChildren(const InlineSpanVisitor& visitor) const override;

    std::shared_ptr<InlineSpan> getSpanForPosition(const TextPosition& position) const;
    std::shared_ptr<InlineSpan> getSpanForPositionVisitor(const TextPosition& position, Accumulator& offset) const override;
    std::string toPlainText(bool includeSemanticsLabels = true, bool includePlaceholders = true) const;
    std::vector<InlineSpanSemanticsInformation> getSemanticsInformation() const;
    virtual void computeSemanticsInformation(
        std::vector<InlineSpanSemanticsInformation>& collector) const override;
    virtual void computeSemanticsInformation(
        std::vector<InlineSpanSemanticsInformation>& collector,
        std::shared_ptr<Locale>& inheritedLocal,
        bool inheritedSpellOut = false) const override;
    void computeToPlainText(std::ostringstream& buffer, bool includeSemanticsLabels = true, bool includePlaceholders = true) const override;
    int codeUnitAt(int index) const;
    int codeUnitAtVisitor(int index, Accumulator& offset) const override;
    bool debugAssertIsValid() const;
    RenderComparison compareTo(const InlineSpan& other) const override;
    void debugFillProperties() const override;

    SpanType getType() const override { return SpanType::Text; }

    bool operator==(const InlineSpan& other) const;
    bool operator!=(const InlineSpan& other) const { return !(*this == other); }
    std::size_t hashCode() const;
    std::string toStringShort() const;

    // Whether or not this class inherits from HitTestTarget
    bool isHitTestTarget() override;

private:
    std::optional<std::string> text_; // [TODO] optimize, remove optional
    std::optional<std::vector<std::shared_ptr<InlineSpan>>> children_; // [TODO] optimize, remove optional
    std::shared_ptr<GestureRecognizer> recognizer_;
    MouseCursor mouseCursor_;
    std::function<void(const PointerEnterEvent&)> onEnter_;
    std::function<void(const PointerExitEvent&)> onExit_;
    std::optional<std::string> semanticsLabel_;
    std::shared_ptr<Locale> locale_;
    std::optional<bool> spellOut_;
};

} // namespace keels

#endif // TEXT_SPAN_H