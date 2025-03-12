#ifndef RENDER_TREE_GENERATOR_MOCK_H
#define RENDER_TREE_GENERATOR_MOCK_H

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

class RenderTreeGenerator {
public:
    void CreateRoot();
    void CreateTextRenderNode(const TextAttributes& textAttr);
    void SetDepth(int depth);
};
} // namespace keels

#endif // RENDER_TREE_GENERATOR_MOCK_H
