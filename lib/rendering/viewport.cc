#include <memory>
#include <map>
#include <algorithm>
#include "viewport.h"

namespace keels {

// FIXME: Potential performance issue when traversing deep parent hierarchies.
// Consider adding caching mechanism for viewport lookups.
RenderAbstractViewport* RenderAbstractViewport::maybeOf(RenderObject* object) {
    while (object != nullptr) {
        if (auto viewport = static_cast<RenderAbstractViewport*>(object)) {
            return viewport;
        }
        object = object->getParent();
    }
    return nullptr;
}

RenderAbstractViewport* RenderAbstractViewport::of(RenderObject* object) {
    auto* viewport = maybeOf(object);
    if (viewport == nullptr) {
        // [TODO] uncomment below
        // throw FlutterError(
        //     "RenderAbstractViewport::of() was called with a render object that was "
        //     "not a descendant of a RenderAbstractViewport.\n"
        //     "No RenderAbstractViewport render object ancestor could be found starting "
        //     "from the passed object.\n"
        // );
    }
    return viewport;
}
} // namespace keels