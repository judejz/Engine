#ifndef TEXT_PAINTER_H
#define TEXT_PAINTER_H

#include <string>
#include <cstdint>
#include <cmath>
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/ui/text.h"
#include "inline_span.h" 
#include "strut_style.h"
#include "text_scaler.h"

namespace keels {

enum class TextWidthBasis {
    PARENT,
    LONGESTLINE
};

class PlaceholderDimensions {
public:
    PlaceholderDimensions(
        Size size,
        PlaceholderAlignment alignment,
        double baselineOffset = 0.0,
        TextBaseline baseline = TextBaseline::ALPHABETIC
    );

    static const PlaceholderDimensions empty;
    Size size;
    PlaceholderAlignment alignment;
    double baselineOffset;
    TextBaseline baseline;
    bool operator==(const PlaceholderDimensions& other) const;
    bool operator!=(const PlaceholderDimensions& other) const;
    size_t hash() const;
    std::string toString() const;
};

/// How overflowing text should be handled.
///
/// A [TextOverflow] can be passed to [Text] and [RichText] via their
/// [Text.overflow] and [RichText.overflow] properties respectively.
enum class TextOverflow {
    /// Clip the overflowing text to fix its container.
    CLIP,

    /// Fade the overflowing text to transparent.
    FADE,

    /// Use an ellipsis to indicate that the text has overflowed.
    ELLIPSIS,

    /// Render overflowing text outside of its container.
    VISIBLE,
};

class InlineSpan;
class TextStyle;
class TextScaler;
class StrutStyle;
class TextPainter {
public:
    TextPainter() = default;
    void dispose();
    std::shared_ptr<InlineSpan> getText();
    void setText(std::shared_ptr<InlineSpan> value);

    std::shared_ptr<TextAlign> getTextAlign();
    void setTextAlign(std::shared_ptr<TextAlign> value);

    TextDirection getTextDirection();
    void setTextDirection(TextDirection value);

    std::optional<std::string> getEllipsis();
    void setEllipsis(std::optional<std::string> value);

    double getTextScaleFactor();

    std::shared_ptr<TextScaler> getTextScaler();
    void setTextScaler(std::shared_ptr<TextScaler> value);

    std::optional<int64_t> getMaxLines();
    void setMaxLines(std::optional<int64_t> value);

    std::shared_ptr<Locale> getLocale();
    void setLocale(std::shared_ptr<Locale> value);

    std::shared_ptr<StrutStyle> getStrutStyle();
    void setStrutStyle(std::shared_ptr<StrutStyle> value);

    std::shared_ptr<TextWidthBasis> getTextWidthBasis();
    void setTextWidthBasis(std::shared_ptr<TextWidthBasis> value);

    std::shared_ptr<TextHeightBehavior> getTextHeightBehavior();
    void setTextHeightBehavior(std::shared_ptr<TextHeightBehavior> value);

    void setPlaceholderDimensions(std::vector<PlaceholderDimensions>);

    void layout(double minWidth = 0.0, double maxWidth = std::numeric_limits<double>::infinity());

private:
    std::shared_ptr<InlineSpan> _text;
    std::shared_ptr<TextAlign> _textAlign;
    TextDirection _textDirection;
    std::optional<std::string> _ellipsis;
    std::shared_ptr<TextScaler> _textScaler;
    std::optional<int64_t> _maxLines;
    std::shared_ptr<Locale> _locale;
    std::shared_ptr<StrutStyle> _strutStyle;
    std::shared_ptr<TextWidthBasis> _textWidthBasis;
    std::shared_ptr<TextHeightBehavior> _textHeightBehavior;
};
} // namespace keels
#endif // TEXT_PAINTER_H