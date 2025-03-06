#include <memory>
#include <map>
#include <algorithm>
#include "sliver.h"

namespace keels {

SliverConstraints::SliverConstraints(AxisDirection axisDirection,
                                     GrowthDirection growthDirection,
                                     ScrollDirection userScrollDirection,
                                     double scrollOffset,
                                     double precedingScrollExtent,
                                     double overlap,
                                     double remainingPaintExtent,
                                     double crossAxisExtent,
                                     AxisDirection crossAxisDirection,
                                     double viewportMainAxisExtent,
                                     double remainingCacheExtent,
                                     double cacheOrigin)
    : axisDirection(axisDirection),
      growthDirection(growthDirection),
      userScrollDirection(userScrollDirection),
      scrollOffset(scrollOffset),
      precedingScrollExtent(precedingScrollExtent),
      overlap(overlap),
      remainingPaintExtent(remainingPaintExtent),
      crossAxisExtent(crossAxisExtent),
      crossAxisDirection(crossAxisDirection),
      viewportMainAxisExtent(viewportMainAxisExtent),
      remainingCacheExtent(remainingCacheExtent),
      cacheOrigin(cacheOrigin)
{
}

SliverConstraints SliverConstraints::copyWith(std::optional<AxisDirection> &axisDirection,
                                              std::optional<GrowthDirection> &growthDirection,
                                              std::optional<ScrollDirection> &userScrollDirection,
                                              std::optional<double> &scrollOffset,
                                              std::optional<double> &precedingScrollExtent,
                                              std::optional<double> &overlap,
                                              std::optional<double> &remainingPaintExtent,
                                              std::optional<double> &crossAxisExtent,
                                              std::optional<AxisDirection> &crossAxisDirection,
                                              std::optional<double> &viewportMainAxisExtent,
                                              std::optional<double> &remainingCacheExtent,
                                              std::optional<double> &cacheOrigin) const
{
    return SliverConstraints(
        axisDirection.value_or(this->axisDirection), growthDirection.value_or(this->growthDirection),
        userScrollDirection.value_or(this->userScrollDirection), scrollOffset.value_or(this->scrollOffset),
        precedingScrollExtent.value_or(this->precedingScrollExtent), overlap.value_or(this->overlap),
        remainingPaintExtent.value_or(this->remainingPaintExtent), crossAxisExtent.value_or(this->crossAxisExtent),
        crossAxisDirection.value_or(this->crossAxisDirection),
        viewportMainAxisExtent.value_or(this->viewportMainAxisExtent),
        remainingCacheExtent.value_or(this->remainingCacheExtent), cacheOrigin.value_or(this->cacheOrigin));
}

Axis SliverConstraints::getAxis() const
{
    return axisDirectionToAxis(axisDirection);
}

GrowthDirection SliverConstraints::getNormalizedGrowthDirection() const
{
    if (axisDirectionIsReversed(axisDirection)) {
        switch (growthDirection) {
            case GrowthDirection::FORWARD:
                return GrowthDirection::REVERSE;
            case GrowthDirection::REVERSE:
                return GrowthDirection::FORWARD;
        }
    }
    return growthDirection;
}

bool SliverConstraints::isNormalized() const
{
    return scrollOffset >= 0.0 && crossAxisExtent >= 0.0 &&
           (axisDirectionToAxis(axisDirection) != axisDirectionToAxis(crossAxisDirection)) &&
           viewportMainAxisExtent >= 0.0 && remainingPaintExtent >= 0.0;
}

BoxConstraints SliverConstraints::asBoxConstraints(double minExtent,
                                                   double maxExtent,
                                                   std::optional<double> crossAxisExtent) const
{
    const double effectiveCrossExtent = crossAxisExtent.value_or(this->crossAxisExtent);

    switch (getAxis()) {
        case Axis::HORIZONTAL:
            return BoxConstraints(
                /*minWidth=*/minExtent,
                /*maxWidth=*/maxExtent,
                /*minHeight=*/effectiveCrossExtent,
                /*maxHeight=*/effectiveCrossExtent);
        case Axis::VERTICAL:
            return BoxConstraints(
                /*minWidth=*/effectiveCrossExtent,
                /*maxWidth=*/effectiveCrossExtent,
                /*minHeight=*/minExtent,
                /*maxHeight=*/maxExtent);
    }
}

bool SliverConstraints::operator==(const SliverConstraints &other) const
{
    if (this == &other) {
        return true;
    }

    // [TODO]: debug do not support now
    // assert(other.debugAssertIsValid());

    return other.axisDirection == axisDirection && other.growthDirection == growthDirection &&
           other.userScrollDirection == userScrollDirection && other.scrollOffset == scrollOffset &&
           other.precedingScrollExtent == precedingScrollExtent && other.overlap == overlap &&
           other.remainingPaintExtent == remainingPaintExtent && other.crossAxisExtent == crossAxisExtent &&
           other.crossAxisDirection == crossAxisDirection && other.viewportMainAxisExtent == viewportMainAxisExtent &&
           other.remainingCacheExtent == remainingCacheExtent && other.cacheOrigin == cacheOrigin;
}

bool SliverConstraints::operator!=(const SliverConstraints &other) const
{
    return !(*this == other);
}

std::string SliverConstraints::toString() const
{
    // [TODO]
    // std::vector<std::string> properties;
    // properties.reserve(12);
    // properties.push_back(std::to_string(axisDirection));
    // properties.push_back(std::to_string(growthDirection));
    // properties.push_back(std::to_string(userScrollDirection));
    // properties.push_back("scrollOffset: " + formatDouble(scrollOffset));
    // properties.push_back("precedingScrollExtent: " + formatDouble(precedingScrollExtent));
    // properties.push_back("remainingPaintExtent: " + formatDouble(remainingPaintExtent));
    // if (overlap != 0.0) {
    //     properties.push_back("overlap: " + formatDouble(overlap));
    // }
    // properties.push_back("crossAxisExtent: " + formatDouble(crossAxisExtent));
    // properties.push_back("crossAxisDirection: " + std::to_string(crossAxisDirection));
    // properties.push_back("viewportMainAxisExtent: " + formatDouble(viewportMainAxisExtent));
    // properties.push_back("remainingCacheExtent: " + formatDouble(remainingCacheExtent));
    // properties.push_back("cacheOrigin: " + formatDouble(cacheOrigin));
    // return "SliverConstraints(" +
    //     std::accumulate(properties.begin(), properties.end(), std::string(),
    //         [](const std::string& a, const std::string& b) {
    //             return a + (a.empty() ? "" : ", ") + b;
    //         }) + ")";

    return "SliverConstraints";
}

} // namespace keels