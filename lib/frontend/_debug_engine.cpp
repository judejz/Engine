#if defined(DEBUG_ENGINE_ON_LINUX)

#include "flutter/lib/frontend/render_tree_generator.h"

namespace keels {
void DebugEngine() {
    RenderTreeGenerator generator{};

    // [NOTE] Add your own RenderObject generation logic.

    generator.SetDepth(1);
    TextAttributes textAttr{"demo", 100, 0xF00000FF};
    generator.CreateTextRenderNode(textAttr);

    generator.SetDepth(0);
    FlexAttributes flexAttr{false, 380, 30, 0, 2};
    generator.CreateFlexRenderNode(flexAttr);

    generator.CreateRoot();
}
}  // namespace flutter

#endif