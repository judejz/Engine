// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "flutter/lib/ui/text/paragraph.h"

#include <memory>
#include "flutter/common/settings.h"
#include "flutter/common/task_runners.h"
#include "flutter/fml/logging.h"
#include "flutter/fml/task_runner.h"
#include "flutter/lib/ui/text.h"
#include "third_party/dart/runtime/include/dart_api.h"
#include "third_party/skia/modules/skparagraph/include/DartTypes.h"
#include "third_party/skia/modules/skparagraph/include/Paragraph.h"
#include "third_party/tonic/converter/dart_converter.h"
#include "third_party/tonic/dart_args.h"
#include "third_party/tonic/dart_binding_macros.h"
#include "third_party/tonic/dart_library_natives.h"
#include "third_party/tonic/logging/dart_invoke.h"

namespace flutter {

IMPLEMENT_WRAPPERTYPEINFO(ui, Paragraph);

fml::RefPtr<Paragraph> Paragraph::Create(
    std::unique_ptr<txt::Paragraph> txt_paragraph) {
  return fml::MakeRefCounted<Paragraph>(std::move(txt_paragraph));
}

Paragraph::Paragraph(std::unique_ptr<txt::Paragraph> paragraph)
    : m_paragraph_(std::move(paragraph)) {}

Paragraph::~Paragraph() = default;

double Paragraph::width() {
  return m_paragraph_->GetMaxWidth();
}

double Paragraph::height() {
  return m_paragraph_->GetHeight();
}

double Paragraph::longestLine() {
  return m_paragraph_->GetLongestLine();
}

double Paragraph::minIntrinsicWidth() {
  return m_paragraph_->GetMinIntrinsicWidth();
}

double Paragraph::maxIntrinsicWidth() {
  return m_paragraph_->GetMaxIntrinsicWidth();
}

double Paragraph::alphabeticBaseline() {
  return m_paragraph_->GetAlphabeticBaseline();
}

double Paragraph::ideographicBaseline() {
  return m_paragraph_->GetIdeographicBaseline();
}

bool Paragraph::didExceedMaxLines() {
  return m_paragraph_->DidExceedMaxLines();
}

void Paragraph::layout(double width) {
  m_paragraph_->Layout(width);
}

void Paragraph::paint(Canvas* canvas, double x, double y) {
  if (!m_paragraph_ || !canvas) {
    // disposed.
    return;
  }

  DisplayListBuilder* builder = canvas->builder();
  if (builder) {
    m_paragraph_->Paint(builder, x, y);
  }
}

static std::vector<float> EncodeTextBoxes(
    const std::vector<txt::Paragraph::TextBox>& boxes) {
  // Layout:
  // First value is the number of values.
  // Then there are boxes.size() groups of 5 which are LTRBD, where D is the
  // text direction index.
  std::vector<float> result(boxes.size() * 5);
  uint64_t position = 0;
  for (uint64_t i = 0; i < boxes.size(); i++) {
    const txt::Paragraph::TextBox& box = boxes[i];
    result[position++] = box.rect.fLeft;
    result[position++] = box.rect.fTop;
    result[position++] = box.rect.fRight;
    result[position++] = box.rect.fBottom;
    result[position++] = static_cast<float>(box.direction);
  }
  return result;
}

std::vector<float> Paragraph::getRectsForRange(int start,
                                               int end,
                                               int boxHeightStyle,
                                               int boxWidthStyle) {
  std::vector<txt::Paragraph::TextBox> boxes = m_paragraph_->GetRectsForRange(
      start, end, static_cast<txt::Paragraph::RectHeightStyle>(boxHeightStyle),
      static_cast<txt::Paragraph::RectWidthStyle>(boxWidthStyle));
  return EncodeTextBoxes(boxes);
}

std::vector<float> Paragraph::getRectsForPlaceholders() {
  std::vector<txt::Paragraph::TextBox> boxes =
      m_paragraph_->GetRectsForPlaceholders();
  return EncodeTextBoxes(boxes);
}

::keels::TextPosition Paragraph::getPositionForOffset(
    const ::keels::Offset& offset) const {
  txt::Paragraph::PositionWithAffinity pos =
      m_paragraph_->GetGlyphPositionAtCoordinate(offset.dx(), offset.dy());
  return ::keels::TextPosition(
      pos.position,
      static_cast<::keels::TextAffinity>(static_cast<size_t>(pos.affinity)));
}

std::shared_ptr<keels::GlyphInfo> converToKeelsGlyphInfo(
    const skia::textlayout::Paragraph::GlyphInfo& glyphInfo) {
  auto rect = glyphInfo.fGraphemeLayoutBounds;
  return std::make_shared<keels::GlyphInfo>(
      keels::Rect(rect.fLeft, rect.fTop, rect.fRight, rect.fBottom),
      keels::TextRange(glyphInfo.fGraphemeClusterTextRange.start,
                       glyphInfo.fGraphemeClusterTextRange.end),
      glyphInfo.fDirection == skia::textlayout::TextDirection::kLtr
          ? keels::TextDirection::LTR
          : keels::TextDirection::RTL);
}

std::shared_ptr<keels::GlyphInfo> Paragraph::getGlyphInfoAt(
    unsigned utf16Offset) const {
  skia::textlayout::Paragraph::GlyphInfo glyphInfo;
  const bool found = m_paragraph_->GetGlyphInfoAt(utf16Offset, &glyphInfo);
  if (!found) {
    return nullptr;
  }
  return converToKeelsGlyphInfo(glyphInfo);
}

std::shared_ptr<keels::GlyphInfo> Paragraph::getClosestGlyphInfo(
    double dx,
    double dy) const {
  skia::textlayout::Paragraph::GlyphInfo glyphInfo;
  const bool found =
      m_paragraph_->GetClosestGlyphInfoAtCoordinate(dx, dy, &glyphInfo);
  if (!found) {
    return nullptr;
  }
  return converToKeelsGlyphInfo(glyphInfo);
}

::keels::TextRange Paragraph::getWordBoundary(
    const ::keels::TextPosition& position) {
  int64_t characterPosition = 0;
  switch (position.getAffinity()) {
    case ::keels::TextAffinity::UPSTREAM:
      characterPosition = position.getOffset() - 1;
    case ::keels::TextAffinity::DOWNSTREAM:
      characterPosition = position.getOffset();
  }
  txt::Paragraph::Range<size_t> point =
      m_paragraph_->GetWordBoundary(characterPosition);
  return ::keels::TextRange(point.start, point.end);
}

std::vector<int64_t> Paragraph::getLineBoundary(unsigned utf16Offset) {
  std::vector<txt::LineMetrics> metrics = m_paragraph_->GetLineMetrics();
  int64_t line_start = -1;
  int64_t line_end = -1;
  for (txt::LineMetrics& line : metrics) {
    if (utf16Offset >= line.start_index && utf16Offset <= line.end_index) {
      line_start = line.start_index;
      line_end = line.end_index;
      break;
    }
  }
  std::vector<int64_t> result = {line_start, line_end};
  return result;
}

::keels::TextRange Paragraph::getLineBoundary(
    const ::keels::TextPosition& position) {
  std::vector<int64_t> boundary =
      getLineBoundary(static_cast<unsigned>(position.getOffset()));
  ::keels::TextRange line = ::keels::TextRange(boundary[0], boundary[1]);
  std::vector<int64_t> nextBoundary =
      getLineBoundary(static_cast<unsigned>(position.getOffset() + 1));
  ::keels::TextRange nextLine =
      ::keels::TextRange(nextBoundary[0], nextBoundary[1]);
  // If there is no next line, because we're at the end of the field, return
  // line.
  if (!nextLine.isValid()) {
    return line;
  }

  // _getLineBoundary only considers the offset and assumes that the
  // TextAffinity is upstream. In the case that TextPosition is just after a
  // word wrap (downstream), we need to return the line for the next offset.
  if (position.getAffinity() == ::keels::TextAffinity::DOWNSTREAM &&
      line != nextLine && position.getOffset() == line.end &&
      line.end == nextLine.start) {
    return ::keels::TextRange(nextBoundary[0], nextBoundary[1]);
  }
  return line;
}

std::vector<::keels::LineMetrics> Paragraph::computeLineMetrics() const {
  std::vector<txt::LineMetrics> encoded = m_paragraph_->GetLineMetrics();
  int position = 0;
  std::vector<::keels::LineMetrics> metrics;
  for (uint64_t i = 0; i < encoded.size(); i++) {
    metrics.emplace_back(::keels::LineMetrics(
        encoded[i].hard_break,                          // hardBreak (bool)
        encoded[i].ascent,                              // ascent
        encoded[i].descent,                             // descent
        encoded[i].unscaled_ascent,                     // unscaledAscent
        round(encoded[i].ascent + encoded[i].descent),  // height
        encoded[i].width,                               // width
        encoded[i].left,                                // left
        encoded[i].baseline,                            // baseline
        encoded[i].line_number                          // lineNumber
        ));
  }
  return metrics;
}

std::shared_ptr<keels::LineMetrics> convertToKeelsLineMetrics(
    const skia::textlayout::LineMetrics& line) {
  return std::make_shared<keels::LineMetrics>(
      line.fHardBreak, line.fAscent, line.fDescent, line.fUnscaledAscent,
      line.fHeight, line.fWidth, line.fLeft, line.fBaseline, line.fLineNumber);
}

std::shared_ptr<::keels::LineMetrics> Paragraph::getLineMetricsAt(
    int lineNumber) const {
  skia::textlayout::LineMetrics line;
  const bool found = m_paragraph_->GetLineMetricsAt(lineNumber, &line);
  if (!found) {
    return nullptr;
  }
  return convertToKeelsLineMetrics(line);
}

size_t Paragraph::getNumberOfLines() const {
  return m_paragraph_->GetNumberOfLines();
}

std::optional<int> Paragraph::getLineNumberAt(size_t utf16Offset) const {
  auto result = m_paragraph_->GetLineNumberAt(utf16Offset);
  return result < 0 ? std::optional<int>{std::nullopt} : std::optional<int>{result};
}

void Paragraph::dispose() {
  m_paragraph_.reset();
}

std::vector<::keels::TextBox> Paragraph::_decodeTextBoxes(
    std::vector<float> encoded) {
  int count = encoded.size() / 5;
  std::vector<::keels::TextBox> boxes;
  int position = 0;
  for (int index = 0; index < count; ++index) {
    auto left = encoded[position];
    position++;
    auto top = encoded[position];
    position++;
    auto right = encoded[position];
    position++;
    auto bottom = encoded[position];
    boxes.emplace_back(::keels::TextBox::fromLTRBD(
        left, top, right, bottom,
        static_cast<::keels::TextDirection>(
            static_cast<int>(encoded[position++]))  // TextDirection
        ));
  }
  return boxes;
}

std::vector<::keels::TextBox> Paragraph::getBoxesForRange(int start,
                                                          int end,
                                                          int boxHeightStyle,
                                                          int boxWidthStyle) {
  return _decodeTextBoxes(
      getRectsForRange(start, end, boxHeightStyle, boxWidthStyle));
}

std::vector<::keels::TextBox> Paragraph::getBoxesForPlaceholders() {
  return _decodeTextBoxes(getRectsForPlaceholders());
}

std::shared_ptr<::keels::GlyphInfo> Paragraph::getClosestGlyphInfoForOffset(
    const ::keels::Offset& offset) {
  return getClosestGlyphInfo(offset.dx(), offset.dy());
}

}  // namespace flutter
