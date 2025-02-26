#ifndef RENDER_TREE_GENERATOR_H
#define RENDER_TREE_GENERATOR_H

#include <list>

#include "flutter/lib/rendering/object.h"

#define RENDER_TREE_GENERATOR_EXPORT __attribute__((visibility("default")))

namespace keels {
typedef struct {
    int32_t framenodeId;
    const char *textStr;
    double fontSize;
    uint32_t fontColor;
} TextAttributes;

class RENDER_TREE_GENERATOR_EXPORT RenderTreeGenerator {
public:
    void CreateTextNode(const TextAttributes& textAttr);
    void SetDepth(int depth);

private:
    std::list<std::list<RenderObject>> objLists_ = {}; // [TODO] RenderObject unrecognized
    int curDepth_ = 0;
    int lastDepth_ = 0;
};
} // namespace keels

#endif // RENDER_TREE_GENERATOR_H
