#ifndef RENDER_TREE_GENERATOR_H
#define RENDER_TREE_GENERATOR_H

#include <list>
#include <vector>

#include "flutter/lib/rendering/object.h"

#define RENDER_TREE_GENERATOR_EXPORT __attribute__((visibility("default")))

namespace keels {
typedef struct {
    const char *textStr;
    double fontSize;
    uint32_t fontColor;
} TextAttributes;

class RENDER_TREE_GENERATOR_EXPORT RenderTreeGenerator {
public:
    void CreateTextRenderNode(const TextAttributes& textAttr);
    void SetDepth(int depth);

private:
    std::vector<std::list<RenderObject>> objLists_ = {};
    int curDepth_ = 0;
    int lastDepth_ = 0;
};
} // namespace keels

#endif // RENDER_TREE_GENERATOR_H
