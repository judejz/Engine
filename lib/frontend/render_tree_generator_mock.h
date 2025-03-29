#ifndef FLUTTER_LIB_FRONTEND_RENDER_TREE_GENERATOR_MOCK_H
#define FLUTTER_LIB_FRONTEND_RENDER_TREE_GENERATOR_MOCK_H

/* [TODO]
 * This file is ONLY for exposing RenderTreeGenerator and its methods declarations to FrameNodeVisitor
 * without including header files in engine. Remove this file after FrameNode's building system is merged
 * with engine's.
 */

#include <stdint.h>

namespace keels {
typedef struct {
    const char *textStr;
    double fontSize;
    uint32_t fontColor;
} TextAttributes;

typedef struct {
    bool isColumn;
    double width;
    double height;
    uint32_t backgroundColor;
    uint8_t flexAlignType;
} FlexAttributes;

class RenderTreeGenerator {
public:
    void CreateRoot();
    void CreateTextRenderNode(const TextAttributes& textAttr);
    void CreateFlexRenderNode(const FlexAttributes& flexAttr);
    void SetDepth(int depth);
};
} // namespace keels

#endif // FLUTTER_LIB_FRONTEND_RENDER_TREE_GENERATOR_MOCK_H
