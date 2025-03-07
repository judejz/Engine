#ifndef TEXT_EDITING_H
#define TEXT_EDITING_H

#include <algorithm>
#include "flutter/lib/ui/text.h"

namespace keels {

class TextSelection : public TextRange {
 public:
  TextSelection(int64_t baseOffset,
                int64_t extentOffset,
                TextAffinity affinity = TextAffinity::DOWNSTREAM,
                bool isDirectional = false);
  
  TextPosition getBase();
  static TextSelection collapsed(
      int64_t offset,
      TextAffinity affinity = TextAffinity::DOWNSTREAM);
  int baseOffset;
  int extentOffset;
  TextAffinity affinity;
  bool isDirectional;
};
}  // namespace keels

#endif  // TEXT_EDITING_H
