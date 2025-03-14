#include "flutter/lib/widgets/scroll_physics.h"

namespace keels {
ScrollPhysics::ScrollPhysics(const std::shared_ptr<ScrollPhysics>& parent) : parent(parent) {}
} // namespace keels