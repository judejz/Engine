#ifndef TEXT_EDITING_H
#define TEXT_EDITING_H

#include <algorithm>  // For std::min and std::max

namespace keels {
enum class TextAffinity {
    Downstream,
    Upstream
};

class TextRange {
public:
    int start;
    int end;

    TextRange(int start, int end) : start(start), end(end) {}

    static TextRange collapsed(int offset);
};

class TextSelection : public TextRange {
public:
    TextSelection(int baseOffset, int extentOffset, TextAffinity affinity = TextAffinity::Downstream, bool isDirectional = false);

    static TextSelection collapsed(int offset, TextAffinity affinity = TextAffinity::Downstream);

    // TextSelection(int offset, TextAffinity affinity = TextAffinity::Downstream);

    int baseOffset;
    int extentOffset;
    TextAffinity affinity;
    bool isDirectional;
};
}

#endif  // TEXT_EDITING_H
