#ifndef PLACEHOLDER_SPAN_H
#define PLACEHOLDER_SPAN_H

#include "inline_span.h"
#include <memory>
#include <optional>

namespace keels {

enum class TextBaseline {
    Alphabetic,
    Ideographic
};

enum class PlaceholderAlignment {
    Top,
    Bottom,
    Middle
};

class PlaceholderSpan : public InlineSpan {
public:
    PlaceholderSpan(const std::optional<PlaceholderAlignment>& alignment = PlaceholderAlignment::Bottom,
                    const std::optional<TextBaseline>& baseline = std::nullopt,
                    const std::optional<std::shared_ptr<TextStyle>>& style = std::nullopt);

    static const int kPlaceholderCodeUnit = 0xFFFC;

    void build() override;
    bool visitChildren(const InlineSpanVisitor& visitor) const override;
    bool visitDirectChildren(const InlineSpanVisitor& visitor) const override;

    // These are not virtual in InlineSpan, so remove 'override'
    std::shared_ptr<InlineSpan> getSpanForPosition(const mocked::TextPosition& position) const;
    std::string toPlainText(bool includeSemanticsLabels = true, bool includePlaceholders = true) const;
    std::vector<InlineSpanSemanticsInformation> getSemanticsInformation() const;
    int codeUnitAt(int index) const;
    bool debugAssertIsValid() const;

    std::shared_ptr<InlineSpan> getSpanForPositionVisitor(const mocked::TextPosition& position, Accumulator& offset) const override;
    void computeSemanticsInformation(std::vector<InlineSpanSemanticsInformation>& collector) const override;
    void computeToPlainText(std::ostringstream& buffer, bool includeSemanticsLabels = true, bool includePlaceholders = true) const override;
    int codeUnitAtVisitor(int index, Accumulator& offset) const override;
    RenderComparison compareTo(const InlineSpan& other) const override;
    void debugFillProperties() const override;

    PlaceholderAlignment alignment() const { return alignment_.value_or(PlaceholderAlignment::Bottom); }
    std::optional<TextBaseline> baseline() const { return baseline_; }
    SpanType getType() const override { return SpanType::Placeholder; }

private:
    std::optional<PlaceholderAlignment> alignment_;
    std::optional<TextBaseline> baseline_;
};

} // namespace keels

#endif // PLACEHOLDER_SPAN_H