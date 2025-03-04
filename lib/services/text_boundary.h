#pragma once
#include <string>
#include <optional>
#include <iostream>
#include <functional>
#include "flutter/lib/ui/text_glyphinfo.h"
#include "flutter/lib/services/text_layout_metrics.h" 

namespace keels {

using UntilPredicate = std::function<bool(int64_t, bool)>;

/// A constant constructor to enable subclass override.
class TextBoundary {
 public:
  virtual ~TextBoundary() = default;

  /// Returns the offset of the closest text boundary before or at the given
  /// [position], or null if no boundaries can be found.
  ///
  /// The return value, if not null, is usually less than or equal to [position].
  ///
  /// The range of the return value is given by the closed interval
  /// [0, string.length].
  virtual std::optional<int64_t> getLeadingTextBoundaryAt(int64_t position);

  /// Returns the offset of the closest text boundary after the given
  /// [position], or null if there is no boundary can be found after [position].
  ///
  /// The return value, if not null, is usually greater than [position].
  ///
  /// The range of the return value is given by the closed interval
  /// [0, string.length].
  virtual std::optional<int64_t> getTrailingTextBoundaryAt(int64_t position);

  /// Returns the text boundary range that encloses the input position.
  ///
  /// The returned [TextRange] may contain `-1`, which indicates no boundaries
  /// can be found in that direction.
  virtual std::shared_ptr<TextRange> getTextBoundaryAt(int64_t position);

 protected:
  // Explicitly default constructor for subclassing
  constexpr TextBoundary() noexcept = default;
};

/// Character boundary detection implementation using ICU BreakIterator.
///
/// Creates a [CharacterBoundary] with the text.
/// Dart equivalent: class CharacterBoundary extends TextBoundary
class CharacterBoundary : public TextBoundary {
public:
    explicit CharacterBoundary(std::string text);
    
    // [TODO]: CharacterRange do not support now
    // std::optional<int64_t> getLeadingTextBoundaryAt(int64_t position) override;
    // std::optional<int64_t> getTrailingTextBoundaryAt(int64_t position) override;
    // std::shared_ptr<TextRange> getTextBoundaryAt(int64_t position) override;

private:
    const std::string _text;
};

class LineBoundary : public TextBoundary {
public:
    /// Creates a [LineBoundary] with the text and layout information.
    explicit LineBoundary(std::shared_ptr<TextLayoutMetrics> textLayout);

    std::shared_ptr<TextRange> getTextBoundaryAt(int64_t position) override;

private:
    std::shared_ptr<TextLayoutMetrics> _textLayout;
};

class DocumentBoundary final : public TextBoundary {
public:
    /// Creates a [DocumentBoundary] with the text.
    explicit DocumentBoundary(const std::string& text);

    std::optional<int64_t> getLeadingTextBoundaryAt(int64_t position) override;
    std::optional<int64_t> getTrailingTextBoundaryAt(int64_t position) override;
private:
    const std::string _text;
};

} // namespace keels
