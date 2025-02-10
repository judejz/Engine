#include "text_editing.h"
#include <iostream>

namespace keels {
TextRange TextRange::collapsed(int offset) {
    return TextRange(offset, offset);
}

TextSelection::TextSelection(int baseOffset, int extentOffset, TextAffinity affinity, bool isDirectional)
    : TextRange(std::min(baseOffset, extentOffset), std::max(baseOffset, extentOffset)), // 先初始化基类
      baseOffset(baseOffset), extentOffset(extentOffset), affinity(affinity), isDirectional(isDirectional) {}


TextSelection TextSelection::collapsed(int offset, TextAffinity affinity) {
    return TextSelection(offset, offset, affinity);
}
}