#ifndef KEELS_LIB_UI_TEXT_GLYPHINFO_H_
#define KEELS_LIB_UI_TEXT_GLYPHINFO_H_

#include <string>
#include "flutter/lib/base/geometry.h"
#include "flutter/third_party/txt/src/txt/paragraph.h"

namespace keels {

enum class TextDirection : uint8_t { RTL, LTR, UNSET };
/// A range of characters in a string of text.
class TextRange {
 public:
  TextRange(int start, int end);

  static TextRange collapsed(int offset);

  static const TextRange empty;

  int getStart() const;
  int getEnd() const;
  bool isValid() const;
  bool isCollapsed() const;
  bool isNormalized() const;

  std::string textBefore(const std::string& text) const;
  std::string textAfter(const std::string& text) const;

  std::string textInside(const std::string& text) const;

  bool operator==(const TextRange& other) const;
  bool operator!=(const TextRange& other) const;
  
  size_t hashCode() const;
  std::string toString() const;

  int start;
  int end;
};

class GlyphInfo {
 public:
  Rect graphemeClusterLayoutBounds;
  TextRange graphemeClusterCodeUnitRange;
  TextDirection writingDirection;

  GlyphInfo(const Rect& bounds,
            const TextRange& codeUnitRange,
            TextDirection direction);

  explicit GlyphInfo(const skia::textlayout::Paragraph::GlyphInfo& glyphInfo);

  // Static constructor for creating GlyphInfo with specific arguments (similar
  // to Dart's private constructor)
  static GlyphInfo create(double left,
                          double top,
                          double right,
                          double bottom,
                          int graphemeStart,
                          int graphemeEnd,
                          bool isLTR);

  bool operator==(const GlyphInfo& other) const;
  size_t hashCode();
  std::string toString() const;
};

class LineMetrics {
 public:
  LineMetrics(bool hardBreak,
              double ascent,
              double descent,
              double unscaledAscent,
              double height,
              double width,
              double left,
              double baseline,
              int lineNumber);

  explicit LineMetrics(const skia::textlayout::LineMetrics& lineMetrics);

  // Overloaded equality operator
  bool operator==(const LineMetrics& other) const;
  size_t hashCode();
  std::string toString() const;

  bool hardBreak;
  double ascent;
  double descent;
  double unscaledAscent;
  double height;
  double width;
  double left;
  double baseline;
  int lineNumber;
};

std::vector<LineMetrics> _computeLineMetrics(
    const std::vector<double>& encoded);

}  // namespace keels

#endif
