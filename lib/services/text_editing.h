#ifndef TEXT_EDITING_H
#define TEXT_EDITING_H

#include <algorithm>  // For std::min and std::max

namespace keels {
// 定义一个枚举类型 TextAffinity 来模拟 Dart 中的 TextAffinity
enum class TextAffinity {
    Downstream,  // 默认值
    Upstream
};

// TextRange 类用于定义文本范围
class TextRange {
public:
    // 公有变量 start 和 end，表示文本范围的起始和结束位置
    int start;
    int end;

    // 构造函数初始化文本范围
    TextRange(int start, int end) : start(start), end(end) {}

    // 静态方法：生成一个折叠选区（起始位置和结束位置相同）
    static TextRange collapsed(int offset);
};

// TextSelection 类继承自 TextRange 类
class TextSelection : public TextRange {
public:
    // 构造函数：创建一个文本选区，指定起始位置和结束位置
    TextSelection(int baseOffset, int extentOffset, TextAffinity affinity = TextAffinity::Downstream, bool isDirectional = false);

    static TextSelection collapsed(int offset, TextAffinity affinity = TextAffinity::Downstream);

    // 生成一个折叠选区（起始位置和结束位置相同）
    TextSelection(int offset, TextAffinity affinity = TextAffinity::Downstream);

    // 这些字段都变成公有变量
    int baseOffset;  // 选区的起始偏移
    int extentOffset; // 选区的结束偏移
    TextAffinity affinity; // 选区的亲和力
    bool isDirectional; // 选区是否有方向性
};
}

#endif  // TEXT_EDITING_H
