#include <memory>
#include <map>
#include <algorithm>
#include "flutter/lib/rendering/viewport.h"

namespace keels {
std::shared_ptr<RenderAbstractViewport> RenderAbstractViewport::maybeOf(std::optional<RenderObject> object) {
    // [TODO]
    return nullptr;
}
const SemanticsTag RenderViewport::useTwoPaneSemantics = SemanticsTag("RenderViewport.twoPane");

const SemanticsTag RenderViewport::excludeFromScrolling = SemanticsTag("RenderViewport.excludeFromScrolling");
} // namespace keels