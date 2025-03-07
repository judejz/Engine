// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef FLUTTER_LIB_UI_TEXT_PARAGRAPH_BUILDER_H_
#define FLUTTER_LIB_UI_TEXT_PARAGRAPH_BUILDER_H_

#include <memory>

#include "flutter/lib/ui/dart_wrapper.h"
#include "flutter/lib/ui/painting/paint.h"
#include "flutter/lib/ui/text/paragraph.h"
#include "flutter/third_party/txt/src/txt/paragraph_builder.h"
#include "third_party/tonic/typed_data/typed_list.h"

namespace keels {
class UITextStyle;
class ParagraphStyle;
}

namespace flutter {

class Paragraph;

class ParagraphBuilder : public RefCountedDartWrappable<ParagraphBuilder> {
  DEFINE_WRAPPERTYPEINFO();
  FML_FRIEND_MAKE_REF_COUNTED(ParagraphBuilder);

 public:
  static fml::RefPtr<ParagraphBuilder> Create(
      const std::vector<int32_t>& encoded,
      const std::vector<uint8_t>& strutData,
      const std::string& fontFamily,
      const std::vector<std::string>& strutFontFamilies,
      double fontSize,
      double height,
      const std::u16string& ellipsis,
      const std::string& locale);

  static fml::RefPtr<ParagraphBuilder> Create(
      const ::keels::ParagraphStyle& paraStylePara);

  ~ParagraphBuilder() override;

  void pushStyle(
      const std::vector<int32_t>& encoded,
      const std::vector<std::string>& fontFamilies,
      double fontSize,
      double letterSpacing,
      double wordSpacing,
      double height,
      double decorationThickness,
      const std::string& locale,
      const std::vector<std::any>& background_objects,
      const std::optional<std::vector<uint8_t>>& background_data,
      const std::vector<std::any>& foreground_objects,
      const std::optional<std::vector<uint8_t>>& foreground_data,
      const std::vector<uint8_t>& shadows_data,
      const std::optional<std::vector<uint8_t>>& font_features_data,
      const std::optional<std::vector<uint8_t>>& font_variations_data);
  void pushStyle(const keels::UITextStyle& style);

  void popStyle();

  void pop();

  std::string addText(const std::u16string& text);

  // Pushes the information required to leave an open space, where Flutter may
  // draw a custom placeholder into.
  //
  // Internally, this method adds a single object replacement character (0xFFFC)
  // and emplaces a new PlaceholderRun instance to the vector of inline
  // placeholders.
  void addPlaceholder(double width,
                      double height,
                      unsigned alignment,
                      double baseline_offset,
                      unsigned baseline);

  fml::RefPtr<Paragraph> build();

 private:
  explicit ParagraphBuilder(const std::vector<int32_t>& encoded,
                            const std::vector<uint8_t>& strutData,
                            const std::string& fontFamily,
                            const std::vector<std::string>& strutFontFamilies,
                            double fontSize,
                            double height,
                            const std::u16string& ellipsis,
                            const std::string& locale);

  std::unique_ptr<txt::ParagraphBuilder> m_paragraph_builder_;
};

}  // namespace flutter

#endif  // FLUTTER_LIB_UI_TEXT_PARAGRAPH_BUILDER_H_
