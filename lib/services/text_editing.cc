#include "text_editing.h"
#include <iostream>

namespace keels {

TextSelection::TextSelection(int64_t baseOffset,
                             int64_t extentOffset,
                             TextAffinity affinity,
                             bool isDirectional)
    : TextRange(std::min(baseOffset, extentOffset),
                std::max(baseOffset, extentOffset)),
      baseOffset(baseOffset),
      extentOffset(extentOffset),
      affinity(affinity),
      isDirectional(isDirectional) {}

TextPosition TextSelection::getBase() {
  TextAffinity affinity;
  if (!isValid() || baseOffset == extentOffset) {
    affinity = this->affinity;
  } else if (baseOffset < extentOffset) {
    affinity = TextAffinity::DOWNSTREAM;
  } else {
    affinity = TextAffinity::UPSTREAM;
  }
  return TextPosition(baseOffset, affinity);
}
TextSelection TextSelection::collapsed(int64_t offset, TextAffinity affinity) {
  return TextSelection(offset, offset, affinity);
}
}  // namespace keels