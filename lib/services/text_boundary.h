#ifndef TEXT_BOUNDARY_H
#define TEXT_BOUNDARY_H

#include "flutter/lib/ui/text_glyphinfo.h"

namespace keels {

using UntilPredicate = std::function<bool(int64_t, bool)>;

// TODO 暂时mock，待完善
class TextBoundary {
 public:
  virtual ~TextBoundary() = default;
  virtual TextRange getTextBoundaryAt(int position) { return TextRange(0, 0); }
  virtual int64_t getLeadingTextBoundaryAt(int64_t position) const { return 0; }
  virtual int64_t getTrailingTextBoundaryAt(int64_t position) const {
    return 0;
  }
};
}  // namespace keels
#endif  // TEXT_BOUNDARY_H