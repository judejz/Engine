#include "flutter/lib/rendering/sliver_grid.h"

namespace keels {
double SliverGridGeometry::getTrailingScrollOffset() {
    return scrollOffset + mainAxisExtent;
}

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

std::string SliverGridDelegate::getType() const {
    return "SliverGridDelegate";
}

std::string SliverGridParentData::toString() const {
    return "crossAxisOffset=" + 
            (crossAxisOffset.has_value() ? std::to_string(crossAxisOffset.value()) : "null") +
            "; " + 
            SliverMultiBoxAdaptorParentData::toString();
}

RenderSliverGrid::RenderSliverGrid(
    const std::shared_ptr<RenderSliverBoxChildManager>& childManager,
    const std::shared_ptr<SliverGridDelegate>& gridDelegate
) : RenderSliverMultiBoxAdaptor(childManager), _gridDelegate(gridDelegate) {}

const std::shared_ptr<SliverGridDelegate>& RenderSliverGrid::getGridDelegate() const {
    return _gridDelegate;
}

void RenderSliverGrid::setGridDelegate(std::shared_ptr<SliverGridDelegate>& value) {
    if (_gridDelegate == value) {
        return;
    }
    if (value->getType() != _gridDelegate->getType() ||
        value->shouldRelayout(*_gridDelegate)) {
        markNeedsLayout();
    }
    _gridDelegate = value;
}

double RenderSliverGrid::childCrossAxisPosition(const RenderObject &child) const {
    auto childParentData = std::static_pointer_cast<SliverGridParentData>(child.parentData);
    return childParentData->crossAxisOffset.value();
}

void RenderSliverGrid::setupParentData(RenderObject& child) {
    if (child.parentData == nullptr || child.parentData->getParentDataKind() != ParentDataKind::SLIVER_GRID) {
        child.parentData = std::make_shared<SliverGridParentData>();
    }
}

void RenderSliverGrid::performLayout() {
    auto constraints = this->constraints();
    auto sliverConstraints = std::static_pointer_cast<const SliverConstraints>(constraints);
    getChildManager()->didStartLayout();
    getChildManager()->setDidUnderflow(false);

    double scrollOffset = sliverConstraints->scrollOffset + sliverConstraints->cacheOrigin;
    assert(scrollOffset >= 0.0);
    double remainingExtent = sliverConstraints->remainingCacheExtent;
    assert(remainingExtent >= 0.0);
    double targetEndScrollOffset = scrollOffset + remainingExtent;

    std::unique_ptr<SliverGridLayout> layout = _gridDelegate->getLayout(*sliverConstraints);

    int64_t firstIndex = layout->getMinChildIndexForScrollOffset(scrollOffset);
    int64_t targetLastIndex = std::isfinite(targetEndScrollOffset)
        ? layout->getMaxChildIndexForScrollOffset(targetEndScrollOffset)
        : -1;

    if (getFirstChild() != nullptr) {
        int64_t leadingGarbage = calculateLeadingGarbage(firstIndex);
        int64_t trailingGarbage = targetLastIndex != -1 ? calculateTrailingGarbage(targetLastIndex) : 0;
        collectGarbage(leadingGarbage, trailingGarbage);
    } else {
        collectGarbage(0, 0);
    }

    auto firstChildGridGeometry = layout->getGeometryForChildIndex(firstIndex);

    if (getFirstChild() == nullptr) {
        if (!addInitialChild(firstIndex, firstChildGridGeometry.scrollOffset)) {
            // There are either no children, or we are past the end of all our children.
            double max = layout->computeMaxScrollOffset(getChildManager()->childCount());
            auto sliverGeometry = std::make_shared<SliverGeometry>(
                std::nullopt, std::nullopt, std::nullopt, std::nullopt,  max, 0.0, 0.0, max, 0.0, 0.0, false // hasVisualOverflow
            );
            setGeometry(sliverGeometry);
            getChildManager()->didFinishLayout();
            return;
        }
    }

    double leadingScrollOffset = firstChildGridGeometry.scrollOffset;
    double trailingScrollOffset = firstChildGridGeometry.getTrailingScrollOffset();
    std::shared_ptr<RenderBox> trailingChildWithLayout = nullptr;
    bool reachedEnd = false;

    for (int64_t index = indexOf(getFirstChild()) - 1; index >= firstIndex; --index) {
        auto gridGeometry = layout->getGeometryForChildIndex(index);
        auto child = insertAndLayoutLeadingChild(std::make_shared<BoxConstraints>(gridGeometry.getBoxConstraints(*sliverConstraints)));
        auto childParentData = std::static_pointer_cast<SliverGridParentData>(child->parentData);
        childParentData->layoutOffset = gridGeometry.scrollOffset;
        childParentData->crossAxisOffset = gridGeometry.crossAxisOffset;
        assert(childParentData->index == index);
        if (trailingChildWithLayout == nullptr) {
            trailingChildWithLayout = child;
        }
        trailingScrollOffset = std::max(trailingScrollOffset, gridGeometry.getTrailingScrollOffset());
    }

    if (trailingChildWithLayout == nullptr) {
        auto boxConstraints = std::make_shared<BoxConstraints>(firstChildGridGeometry.getBoxConstraints(*sliverConstraints));
        getFirstChild()->layout(std::static_pointer_cast<Constraints>(boxConstraints));
        auto childParentData =std::static_pointer_cast<SliverGridParentData>(getFirstChild()->parentData);
        childParentData->layoutOffset = firstChildGridGeometry.scrollOffset;
        childParentData->crossAxisOffset = firstChildGridGeometry.crossAxisOffset;
        trailingChildWithLayout = getFirstChild();
    }

    for (int64_t index = indexOf(trailingChildWithLayout) + 1; targetLastIndex == -1 || index <= targetLastIndex; ++index) {
        auto gridGeometry = layout->getGeometryForChildIndex(index);
        auto childConstraints = gridGeometry.getBoxConstraints(*sliverConstraints);
        auto child = childAfter(trailingChildWithLayout);
        if (child == nullptr || indexOf(child) != index) {
            child = insertAndLayoutChild(std::make_shared<BoxConstraints>(childConstraints), trailingChildWithLayout);
            if (child == nullptr) {
                reachedEnd = true;
                // We have run out of children.
                break;
            }
        } else {
            auto boxConstraints = std::make_shared<BoxConstraints>(childConstraints);
            child->layout(std::static_pointer_cast<Constraints>(boxConstraints));
        }
        trailingChildWithLayout = child;
        auto childParentData = std::static_pointer_cast<SliverGridParentData>(child->parentData);
        childParentData->layoutOffset = gridGeometry.scrollOffset;
        childParentData->crossAxisOffset = gridGeometry.crossAxisOffset;
        assert(childParentData->index == index);
        trailingScrollOffset = std::max(trailingScrollOffset, gridGeometry.getTrailingScrollOffset());
    }

    int64_t lastIndex = indexOf(getLastChild());

    assert(debugAssertChildListIsNonEmptyAndContiguous());
    assert(indexOf(getFirstChild()) == firstIndex);
    assert(targetLastIndex == -1 || lastIndex <= targetLastIndex);

    std::optional<int64_t> firstIndexOpt = firstIndex;
    std::optional<int64_t> lastIndexOpt = lastIndex;
    std::optional<double> leadingScrollOffsetOpt = leadingScrollOffset;
    std::optional<double> trailingScrollOffsetOpt = trailingScrollOffset;
    double estimatedTotalExtent = reachedEnd
        ? trailingScrollOffset
        : getChildManager()->estimateMaxScrollOffset(
            *sliverConstraints,
            firstIndexOpt,
            lastIndexOpt,
            leadingScrollOffsetOpt,
            trailingScrollOffsetOpt
        );
    double paintExtent = calculatePaintOffset(
        *sliverConstraints,
        std::min(sliverConstraints->scrollOffset, leadingScrollOffset),
        trailingScrollOffset
    );
    double cacheExtent = calculateCacheOffset(
        *sliverConstraints,
        leadingScrollOffset,
        trailingScrollOffset
    );

    auto sliverGeometry = std::make_shared<SliverGeometry>(
        std::nullopt, std::nullopt, std::nullopt, cacheExtent, // cacheExtent
        estimatedTotalExtent, // scrollExtent
        paintExtent, // paintExtent
        0.0,
        estimatedTotalExtent, // maxPaintExtent
        0.0,
        0.0,
        estimatedTotalExtent > paintExtent || sliverConstraints->scrollOffset > 0.0 || sliverConstraints->overlap != 0.0 // hasVisualOverflow
    );

    setGeometry(sliverGeometry);

    // We may have started the layout while scrolled to the end, which
    // would not expose a new child.
    if (estimatedTotalExtent == trailingScrollOffset) {
        getChildManager()->setDidUnderflow(true);
    }
    getChildManager()->didFinishLayout();
}
} // namespace keels