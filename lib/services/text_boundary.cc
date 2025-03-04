#include "text_boundary.h"
#include <iostream>

namespace keels {

std::optional<int64_t> TextBoundary::getLeadingTextBoundaryAt(int64_t position)
{
    if (position < 0) {
      return std::nullopt;
    }
    const auto boundary = getTextBoundaryAt(position);
    return (boundary->getStart() >= 0) 
        ? std::make_optional(boundary->getStart())
        : std::nullopt;
}

std::optional<int64_t> TextBoundary::getTrailingTextBoundaryAt(int64_t position)
{
    const int64_t safePosition = std::max<int64_t>(0, position);
    const auto boundary = getTextBoundaryAt(safePosition);
    return (boundary->getEnd() >= 0)
        ? std::make_optional(boundary->getEnd())
        : std::nullopt;
}

std::shared_ptr<TextRange> TextBoundary::getTextBoundaryAt(int64_t position)
{
    const auto start = getLeadingTextBoundaryAt(position).value_or(-1);
    const auto end = getTrailingTextBoundaryAt(position).value_or(-1);
    return std::make_shared<TextRange>(TextRange(start, end));
}

CharacterBoundary::CharacterBoundary(std::string text)
    : _text(text) {}

// [TODO]: CharacterRange do not support now
// std::optional<int64_t> CharacterBoundary::getLeadingTextBoundaryAt(
//     int64_t position) const {
//   if (position < 0) {
//     return std::nullopt;
//   }
  
//   BreakIteratorWrapper iterator = [this]() {
//     std::lock_guard<std::mutex> lock(iterator_mutex_);
//     if (!cached_iterator_.get()) {
//       cached_iterator_ = CreateGraphemeIterator();
//     }
//     return cached_iterator_;
//   }();
  
//   if (!iterator.get()) {
//     return std::nullopt;
//   }

//   const int64_t safe_pos = std::min<int64_t>(position, text_.size());
//   const int32_t boundary = iterator->preceding(safe_pos + 1);
//   return (boundary != icu::BreakIterator::DONE) 
//       ? std::make_optional(static_cast<int64_t>(boundary))
//       : std::nullopt;
// }

// [TODO]: CharacterRange do not support now
// std::optional<int64_t> CharacterBoundary::GetTrailingTextBoundaryAt(
//     int64_t position) const {
//   if (position >= static_cast<int64_t>(text_.size())) {
//     return std::nullopt;
//   }

//   BreakIteratorWrapper iterator = CreateGraphemeIterator();
//   if (!iterator.get()) {
//     return std::nullopt;
//   }

//   const int64_t safe_pos = std::max<int64_t>(0, position + 1);
//   const int32_t boundary = iterator->following(safe_pos);
//   return (boundary != icu::BreakIterator::DONE)
//       ? std::make_optional(static_cast<int64_t>(boundary))
//       : std::nullopt;
// }

// [TODO]: CharacterRange do not support now
// TextRange CharacterBoundary::GetTextBoundaryAt(int64_t position) const {
//   if (position < 0) {
//     const auto end = GetTrailingTextBoundaryAt(position);
//     return TextRange(-1, end.value_or(-1));
//   }
  
//   if (position >= static_cast<int64_t>(text_.size())) {
//     const auto start = GetLeadingTextBoundaryAt(position);
//     return TextRange(start.value_or(-1), -1);
//   }

//   BreakIteratorWrapper iterator = CreateGraphemeIterator();
//   if (!iterator.get()) {
//     return TextRange(-1, -1);
//   }

//   const int32_t start_pos = iterator->preceding(position + 1);
//   if (start_pos == icu::BreakIterator::DONE) {
//     return TextRange(-1, -1);
//   }

//   const int32_t end_pos = iterator->next();
//   if (end_pos == icu::BreakIterator::DONE) {
//     return TextRange(start_pos, -1);
//   }

//   assert(start_pos <= position && position <= end_pos);
//   return TextRange(start_pos, end_pos);
// }

LineBoundary::LineBoundary(std::shared_ptr<TextLayoutMetrics> textLayout)
: _textLayout(textLayout) {}

std::shared_ptr<TextRange> LineBoundary::getTextBoundaryAt(int64_t position)
{
    return _textLayout->getLineAtOffset(TextPosition{std::max(position, int64_t{0})});
}

DocumentBoundary::DocumentBoundary(const std::string& text)
: _text(text) {}

std::optional<int64_t> DocumentBoundary::getLeadingTextBoundaryAt(int64_t position)
{
    return position < 0 ? std::nullopt : std::make_optional(int64_t{0});
}

std::optional<int64_t> DocumentBoundary::getTrailingTextBoundaryAt(int64_t position)
{
    return position >= static_cast<int64_t>(_text.length())
        ? std::nullopt
        : std::make_optional(static_cast<int64_t>(_text.length()));
}

} // namespace keels
