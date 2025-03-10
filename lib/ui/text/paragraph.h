// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef FLUTTER_LIB_UI_TEXT_PARAGRAPH_H_
#define FLUTTER_LIB_UI_TEXT_PARAGRAPH_H_

#include "flutter/fml/message_loop.h"
#include "flutter/lib/ui/dart_wrapper.h"
#include "flutter/lib/ui/painting/canvas.h"
#include "flutter/lib/ui/text_glyphinfo.h"
#include "flutter/third_party/txt/src/txt/paragraph.h"

namespace keels {
class TextBox;
class TextPosition;
}  // namespace keels
namespace flutter {
class Paragraph : public RefCountedDartWrappable<Paragraph> {
  DEFINE_WRAPPERTYPEINFO();
  FML_FRIEND_MAKE_REF_COUNTED(Paragraph);

 public:
  static fml::RefPtr<Paragraph> Create(
      std::unique_ptr<txt::Paragraph> txt_paragraph);
  ~Paragraph() override;

  double width();
  double height();
  double longestLine();
  double minIntrinsicWidth();
  double maxIntrinsicWidth();
  double alphabeticBaseline();
  double ideographicBaseline();
  bool didExceedMaxLines();

  void layout(double width);
  void paint(Canvas* canvas, double x, double y);

  std::vector<float> getRectsForRange(int start,
                                      int end,
                                      int boxHeightStyle,
                                      int boxWidthStyle);

  std::vector<float> getRectsForPlaceholders();

  ::keels::TextPosition getPositionForOffset(
      const ::keels::Offset& offset) const;

  std::shared_ptr<::keels::GlyphInfo> getGlyphInfoAt(
      unsigned utf16Offset) const;

  std::shared_ptr<::keels::GlyphInfo> getClosestGlyphInfoForOffset(
      const ::keels::Offset& offset);

  std::shared_ptr<::keels::GlyphInfo> getClosestGlyphInfo(double dx,
                                                          double dy) const;

  ::keels::TextRange getWordBoundary(const ::keels::TextPosition& position);

  ::keels::TextRange getLineBoundary(const ::keels::TextPosition& position);

  std::vector<::keels::LineMetrics> computeLineMetrics() const;

  std::shared_ptr<::keels::LineMetrics> getLineMetricsAt(int lineNumber) const;

  size_t getNumberOfLines() const;

  std::optional<int> getLineNumberAt(size_t utf16Offset) const;

  bool debugDisposed;

  void dispose();

  std::vector<::keels::TextBox> getBoxesForRange(
      int start,
      int end,
      int boxHeightStyle = 0,
      int boxWidthStyle =
          0);  // default value of boxHeightStyle and boxWidthStyle are TIGHT

  std::vector<::keels::TextBox> getBoxesForPlaceholders();

 private:
  std::unique_ptr<txt::Paragraph> m_paragraph_;

  explicit Paragraph(std::unique_ptr<txt::Paragraph> paragraph);

  std::vector<int64_t> getLineBoundary(unsigned offset);

  std::vector<::keels::TextBox> _decodeTextBoxes(std::vector<float> encoded);
};

}  // namespace flutter

#endif  // FLUTTER_LIB_UI_TEXT_PARAGRAPH_H_
