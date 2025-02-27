
#include "flutter/lib/ui/text_glyphinfo.h"

namespace keels {
GlyphInfo::GlyphInfo(const Rect& bounds,
                     const TextRange& codeUnitRange,
                     TextDirection direction)
    : graphemeClusterLayoutBounds(bounds),
      graphemeClusterCodeUnitRange(codeUnitRange),
      writingDirection(direction) {}

GlyphInfo::GlyphInfo(const skia::textlayout::Paragraph::GlyphInfo& glyphInfo)
    : graphemeClusterLayoutBounds(
          Rect(glyphInfo.fGraphemeLayoutBounds.fLeft,
               glyphInfo.fGraphemeLayoutBounds.fTop,
               glyphInfo.fGraphemeLayoutBounds.fRight,
               glyphInfo.fGraphemeLayoutBounds.fBottom)),
      graphemeClusterCodeUnitRange(
          TextRange(glyphInfo.fGraphemeClusterTextRange.start,
                    glyphInfo.fGraphemeClusterTextRange.end)),
      writingDirection(glyphInfo.fDirection ==
                               skia::textlayout::TextDirection::kLtr
                           ? TextDirection::LTR
                           : TextDirection::RTL) {}

GlyphInfo GlyphInfo::create(double left,
                            double top,
                            double right,
                            double bottom,
                            int graphemeStart,
                            int graphemeEnd,
                            bool isLTR) {
  Rect bounds(left, top, right, bottom);
  TextRange range(graphemeStart, graphemeEnd);
  TextDirection direction = isLTR ? TextDirection::LTR : TextDirection::RTL;
  return GlyphInfo(bounds, range, direction);
}

bool GlyphInfo::operator==(const GlyphInfo& other) const {
  return graphemeClusterLayoutBounds == other.graphemeClusterLayoutBounds &&
         graphemeClusterCodeUnitRange == other.graphemeClusterCodeUnitRange &&
         writingDirection == other.writingDirection;
}

size_t GlyphInfo::hashCode() {
  size_t hash1 =
      std::hash<std::string>{}(graphemeClusterLayoutBounds.toString());
  size_t hash2 =
      std::hash<std::string>{}(graphemeClusterCodeUnitRange.toString());
  size_t hash3 = std::hash<int>{}(static_cast<int>(writingDirection));
  return hash1 ^ (hash2 << 1) ^ (hash3 << 2);
}

std::string GlyphInfo::toString() const {
  return "Glyph(" + graphemeClusterLayoutBounds.toString() +
         ", textRange: " + graphemeClusterCodeUnitRange.toString() +
         ", direction: " +
         (writingDirection == TextDirection::LTR ? "LTR" : "RTL") + ")";
}

LineMetrics::LineMetrics(bool hardBreak,
                         double ascent,
                         double descent,
                         double unscaledAscent,
                         double height,
                         double width,
                         double left,
                         double baseline,
                         int lineNumber)
    : hardBreak(hardBreak),
      ascent(ascent),
      descent(descent),
      unscaledAscent(unscaledAscent),
      height(height),
      width(width),
      left(left),
      baseline(baseline),
      lineNumber(lineNumber) {}

LineMetrics::LineMetrics(const skia::textlayout::LineMetrics& lineMetrics)
    : hardBreak(lineMetrics.fHardBreak),
      ascent(lineMetrics.fAscent),
      descent(lineMetrics.fDescent),
      unscaledAscent(lineMetrics.fUnscaledAscent),
      height(lineMetrics.fHeight),
      width(lineMetrics.fWidth),
      left(lineMetrics.fLeft),
      baseline(lineMetrics.fBaseline),
      lineNumber(lineMetrics.fLineNumber) {}

bool LineMetrics::operator==(const LineMetrics& other) const {
  return hardBreak == other.hardBreak && ascent == other.ascent &&
         descent == other.descent && unscaledAscent == other.unscaledAscent &&
         height == other.height && width == other.width && left == other.left &&
         baseline == other.baseline && lineNumber == other.lineNumber;
}

size_t LineMetrics::hashCode() {
  return std::hash<bool>()(hardBreak) ^ std::hash<double>()(ascent) ^
         std::hash<double>()(descent) ^ std::hash<double>()(unscaledAscent) ^
         std::hash<double>()(height) ^ std::hash<double>()(width) ^
         std::hash<double>()(left) ^ std::hash<double>()(baseline) ^
         std::hash<int>()(lineNumber);
}

std::string LineMetrics::toString() const {
  return "LineMetrics(hardBreak: " + std::to_string(hardBreak) + ", " +
         "ascent: " + std::to_string(ascent) + ", " +
         "descent: " + std::to_string(descent) + ", " +
         "unscaledAscent: " + std::to_string(unscaledAscent) + ", " +
         "height: " + std::to_string(height) + ", " +
         "width: " + std::to_string(width) + ", " +
         "left: " + std::to_string(left) + ", " +
         "baseline: " + std::to_string(baseline) + ", " +
         "lineNumber: " + std::to_string(lineNumber) + ")";
}

std::vector<LineMetrics> _computeLineMetrics(
    const std::vector<double>& encoded) {
  size_t count = encoded.size() / 9;
  size_t position = 0;
  std::vector<LineMetrics> metrics;
  metrics.reserve(count);
  for (size_t index = 0; index < count; index++) {
    bool isValid = static_cast<bool>(encoded[position++] != 0.0);
    double ascent = encoded[position++];
    double descent = encoded[position++];
    double unscaledAscent = encoded[position++];
    double unscaledDescent = encoded[position++];
    double baseline = encoded[position++];
    double height = encoded[position++];
    double width = encoded[position++];
    int64_t startIndex = static_cast<int64_t>(encoded[position++]);
    
    metrics.emplace_back(LineMetrics(isValid, ascent, descent, unscaledAscent, unscaledDescent,
                                    baseline, height, width, startIndex));
}
  return metrics;
}

}  // namespace keels