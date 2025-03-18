#ifndef FLUTTER_LIB_FRONTEND_RENDER_TREE_GENERATOR_H
#define FLUTTER_LIB_FRONTEND_RENDER_TREE_GENERATOR_H

#include <vector>

#include "flutter/lib/rendering/binding.h"
#include "flutter/lib/rendering/object.h"

#define RENDER_TREE_GENERATOR_EXPORT __attribute__((visibility("default")))

namespace keels {
typedef struct {
    const char *textStr = nullptr;
    double fontSize = 0.0;
    uint32_t fontColor = 0x0;
} TextAttributes;

typedef struct {
    bool isColumn = true;
    double width = 0.0;
    double height = 0.0;
    uint32_t backgroundColor = 0x0;
    uint8_t flexAlignType = 0;
} FlexAttributes;

class RENDER_TREE_GENERATOR_EXPORT RenderTreeGenerator {
public:
    void CreateRoot();
    void CreateTextRenderNode(const TextAttributes& textAttr);
    void CreateFlexRenderNode(const FlexAttributes& flexAttr);
    void SetDepth(int depth);

private:
    RendererBinding* root_ = nullptr;

    std::vector<std::vector<std::shared_ptr<RenderBox>>> objLists_{};
    int curDepth_ = 0;
    int lastDepth_ = 0;
};
} // namespace keels

#endif // FLUTTER_LIB_FRONTEND_RENDER_TREE_GENERATOR_H
