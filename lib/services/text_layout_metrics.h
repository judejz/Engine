#pragma once
#include <string>
#include <optional>
#include <iostream>
#include <functional>
#include "restoration.h"
#include "platform_channel.h"
#include "text_editing.h"

namespace keels {

/// A read-only interface for accessing visual information about the
/// implementing text.
class TextLayoutMetrics {
public:
    /// Check if the given code unit is a white space or separator character.
    ///
    /// Includes newline characters from ASCII and separators from the
    /// [unicode separator category](https://www.compart.com/en/unicode/category/Zs)
    static bool isWhitespace(int64_t codeUnit);

    /// Check if the given code unit is a line terminator character.
    ///
    /// Includes newline characters from ASCII
    /// (https://www.unicode.org/standard/reports/tr13/tr13-5.html).
    static bool isLineTerminator(int64_t codeUnit);

    /// Return a TextSelection containing the line of the given TextPosition.
    virtual std::shared_ptr<TextSelection> getLineAtOffset(const TextPosition& position) = 0;

    /// Get word boundary for given text position.
    virtual std::shared_ptr<TextRange> getWordBoundary(const TextPosition& position) = 0;

    /// Returns the TextPosition above the given offset into the text.
    ///
    /// If the offset is already on the first line, the given offset will be
    /// returned.
    virtual std::shared_ptr<TextSelection> getTextPositionAbove(const TextPosition& position) = 0;

    /// Returns the TextPosition below the given offset into the text.
    ///
    /// If the offset is already on the last line, the given offset will be
    /// returned.
    virtual std::shared_ptr<TextSelection> getTextPositionBelow(const TextPosition& position) = 0;

    virtual ~TextLayoutMetrics() = default;
};

} // namespace keels