#include <memory>
#include <map>
#include <algorithm>
#include "viewport.h"

namespace keels {
const SemanticsTag RenderViewport::useTwoPaneSemantics = SemanticsTag("RenderViewport.twoPane");

const SemanticsTag RenderViewport::excludeFromScrolling = SemanticsTag("RenderViewport.excludeFromScrolling");
} // namespace keels