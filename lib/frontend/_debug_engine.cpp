#if defined(_DEBUG) && defined(FLUTTER_LINUX_COMPILATION)

#include "flutter/lib/frontend/render_tree_generator.h"

namespace keels {
void DebugEngine() {
    RenderTreeGenerator generator{};

    // [NOTE] Add your own RenderObject generation logic.

    generator.SetDepth(0);
    TextAttributes attr{"demo", 100, 0xF00000FF};
    generator.CreateTextRenderNode(attr);
    
    generator.CreateRoot();
}
}  // namespace flutter

#endif