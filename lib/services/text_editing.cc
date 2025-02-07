#include "text_editing.h"
#include <iostream>

namespace keels {
// TextRange 静态方法：生成一个折叠选区（起始位置和结束位置相同）
TextRange TextRange::collapsed(int offset) {
    return TextRange(offset, offset);
}

// TextSelection 构造函数：创建一个文本选区，指定起始位置和结束位置
TextSelection::TextSelection(int baseOffset, int extentOffset, TextAffinity affinity, bool isDirectional)
    : TextRange(std::min(baseOffset, extentOffset), std::max(baseOffset, extentOffset)), // 先初始化基类
      baseOffset(baseOffset), extentOffset(extentOffset), affinity(affinity), isDirectional(isDirectional) {}


// TextSelection 静态方法：生成一个折叠选区（起始位置和结束位置相同）
TextSelection TextSelection::collapsed(int offset, TextAffinity affinity) {
    return TextSelection(offset, offset, affinity);
}
}