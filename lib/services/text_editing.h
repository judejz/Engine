#ifndef TEXT_EDITING_H
#define TEXT_EDITING_H

#include <algorithm>  // For std::min and std::max
#include "flutter/lib/ui/text.h"

namespace keels {
class TextSelection : public TextRange {
public:
    TextSelection(int baseOffset, int extentOffset, TextAffinity affinity = TextAffinity::DOWNSTREAM, bool isDirectional = false);

    static TextSelection collapsed(int offset, TextAffinity affinity = TextAffinity::DOWNSTREAM);

    int baseOffset;
    int extentOffset;
    TextAffinity affinity;
    bool isDirectional;
};
}

#endif  // TEXT_EDITING_H
