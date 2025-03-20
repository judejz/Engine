#include "flutter/lib/rendering/sliver_grid.h"

namespace keels {
BoxConstraints SliverGridGeometry::getBoxConstraints(const SliverConstraints& constraints) const {
    return constraints.asBoxConstraints(
        mainAxisExtent,
        mainAxisExtent,
        crossAxisExtent
    );
}

std::string SliverGridGeometry::toString() const {
    std::ostringstream oss;
    oss << "SliverGridGeometry("
        << "scrollOffset: " << scrollOffset << ", "
        << "crossAxisOffset: " << crossAxisOffset << ", "
        << "mainAxisExtent: " << mainAxisExtent << ", "
        << "crossAxisExtent: " << crossAxisExtent << ")";
    return oss.str();
}

std::string SliverGridParentData::toString() const {
    return "crossAxisOffset=" + 
            (crossAxisOffset.has_value() ? std::to_string(crossAxisOffset.value()) : "null") +
            "; " + 
            SliverMultiBoxAdaptorParentData::toString();
}

} // namespace keels