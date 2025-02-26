#ifndef RENDER_TREE_GENERATOR_H
#define RENDER_TREE_GENERATOR_H

#include <vector>

#include "flutter/lib/rendering/binding.h"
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
    void CreateRoot();
    void CreateTextRenderNode(const TextAttributes& textAttr);
    void SetDepth(int depth);

private:
    std::unique_ptr<RendererBinding> root_ = nullptr;

    std::vector<std::vector<RenderObject>> objLists_ = {};
    int curDepth_ = 0;
    int lastDepth_ = 0;
};
} // namespace keels

#endif // RENDER_TREE_GENERATOR_H
