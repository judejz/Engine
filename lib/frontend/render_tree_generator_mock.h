#ifndef RENDER_TREE_GENERATOR_MOCK_H
#define RENDER_TREE_GENERATOR_MOCK_H

/* [TODO]
 * This file is ONLY for exposing RenderTreeGenerator and its methods declarations to FrameNodeVisitor
 * without including header files in engine. Remove this file after FrameNode's building is merged with
 * engine's.
 */

namespace keels {
typedef struct {
    int32_t framenodeId;
    const char *textStr;
    double fontSize;
    uint32_t fontColor;
} TextAttributes;

class RenderTreeGenerator {
public:
    void CreateTextNode(const TextAttributes& textAttr);
    void SetDepth(int depth);
};
} // namespace keels

#endif // RENDER_TREE_GENERATOR_MOCK_H
