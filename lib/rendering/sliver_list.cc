#include "flutter/lib/rendering/sliver_list.h"
#include <stdexcept>
#include <cmath>

namespace keels {
RenderSliverList::RenderSliverList(const std::shared_ptr<RenderSliverBoxChildManager>& childManager)
    : RenderSliverMultiBoxAdaptor(childManager) {
        assert([&]() {
            _debugDanglingKeepAlives = {};
            return true;
        }());
    }

void RenderSliverList::performLayout() {
    auto constraints = this->constraints();
    getChildManager()->didStartLayout();
    getChildManager()->setDidUnderflow(false);

    auto sliverConstraints = std::static_pointer_cast<const SliverConstraints>(constraints);
    const double scrollOffset = sliverConstraints->scrollOffset + sliverConstraints->cacheOrigin;
    assert(scrollOffset >= 0.0);
    const double remainingExtent = sliverConstraints->remainingCacheExtent;
    assert(remainingExtent >= 0.0);
    const double targetEndScrollOffset = scrollOffset + remainingExtent;
    const BoxConstraints childConstraints = sliverConstraints->asBoxConstraints();
    int64_t leadingGarbage = 0;
    int64_t trailingGarbage = 0;
    bool reachedEnd = false;

    // This algorithm in principle is straight-forward: find the first child
    // that overlaps the given scrollOffset, creating more children at the top
    // of the list if necessary, then walk down the list updating and laying out
    // each child and adding more at the end if necessary until we have enough
    // children to cover the entire viewport.
    //
    // It is complicated by one minor issue, which is that any time you update
    // or create a child, it's possible that the some of the children that
    // haven't yet been laid out will be removed, leaving the list in an
    // inconsistent state, and requiring that missing nodes be recreated.
    //
    // To keep this mess tractable, this algorithm starts from what is currently
    // the first child, if any, and then walks up and/or down from there, so
    // that the nodes that might get removed are always at the edges of what has
    // already been laid out.

    // Make sure we have at least one child to start from.
    if (getFirstChild() == nullptr) {
        if (!addInitialChild()) {
            // There are no children.
            setGeometry(SliverGeometry::zero);
            getChildManager()->didFinishLayout();
            return;
        }
    }

    std::shared_ptr<RenderBox> leadingChildWithLayout = nullptr;
    std::shared_ptr<RenderBox> trailingChildWithLayout = nullptr;
    auto earliestUsefulChild = getFirstChild();

    // Find the first child with a valid layout offset.
    // [FIXME] : null --> -1 ??
    if (childScrollOffset(*getFirstChild()) == -1) {
        int64_t leadingChildrenWithoutLayoutOffset = 0;
        while (earliestUsefulChild != nullptr && childScrollOffset(*earliestUsefulChild) == -1) {
            earliestUsefulChild = childAfter(earliestUsefulChild);
            leadingChildrenWithoutLayoutOffset += 1;
        }
        // We should be able to destroy children with null layout offset safely,
        // because they are likely outside of viewport
        collectGarbage(leadingChildrenWithoutLayoutOffset, 0);
        // If can not find a valid layout offset, start from the initial child.
        if (getFirstChild() == nullptr) {
            if (!addInitialChild()) {
                // There are no children.
                setGeometry(SliverGeometry::zero);
                getChildManager()->didFinishLayout();
                return;
            }
        }
    }

    // Find the last child that is at or before the scrollOffset.
    earliestUsefulChild = getFirstChild();
    for (double earliestScrollOffset = childScrollOffset(*earliestUsefulChild);
         earliestScrollOffset > scrollOffset;
         earliestScrollOffset = childScrollOffset(*earliestUsefulChild))
    {
        earliestUsefulChild = insertAndLayoutLeadingChild(std::make_shared<BoxConstraints>(childConstraints), true);
        if (earliestUsefulChild == nullptr) {
            auto childParentData = std::static_pointer_cast<SliverMultiBoxAdaptorParentData>(getFirstChild()->parentData);
            childParentData->layoutOffset = 0.0;

            if (scrollOffset == 0.0) { // Check if scrollOffset is approximately zero
                // insertAndLayoutLeadingChild only lays out the children before
                // firstChild. In this case, nothing has been laid out. We have
                // to lay out firstChild manually.
                getFirstChild()->layout(std::make_shared<BoxConstraints>(childConstraints), true);
                earliestUsefulChild = getFirstChild();
                leadingChildWithLayout = earliestUsefulChild;
                if (trailingChildWithLayout == nullptr) {
                    trailingChildWithLayout = earliestUsefulChild;
                }
                break;
            } else {
                // We ran out of children before reaching the scroll offset.
                // We must inform our parent that this sliver cannot fulfill
                // its contract and that we need a scroll offset correction.
                auto sliverGeometry = std::make_shared<SliverGeometry>(
                    std::nullopt, std::nullopt, std::nullopt, std::nullopt, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false, -scrollOffset);
                setGeometry(sliverGeometry);
                return;
            }
        }

        const double firstChildScrollOffset = earliestScrollOffset - paintExtentOf(getFirstChild());
        // firstChildScrollOffset may contain double precision error
        if (firstChildScrollOffset < -precisionErrorTolerance) { // Check if firstChildScrollOffset is significantly negative
            // Let's assume there is no child before the first child. We will
            // correct it on the next layout if it is not.
            auto sliverGeometry = std::make_shared<SliverGeometry>(
                std::nullopt, std::nullopt, std::nullopt, std::nullopt, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false, -firstChildScrollOffset);
            setGeometry(sliverGeometry);
            auto childParentData = std::static_pointer_cast<SliverMultiBoxAdaptorParentData>(getFirstChild()->parentData);
            childParentData->layoutOffset = 0.0;
            return;
        }

        auto childParentData = std::static_pointer_cast<SliverMultiBoxAdaptorParentData>(earliestUsefulChild->parentData);
        childParentData->layoutOffset = firstChildScrollOffset;
        assert(earliestUsefulChild == getFirstChild());
        leadingChildWithLayout = earliestUsefulChild;
        if (trailingChildWithLayout == nullptr) {
            trailingChildWithLayout = earliestUsefulChild;
        }
    }

    assert(childScrollOffset(*getFirstChild()) > -precisionErrorTolerance);

    // If the scroll offset is at zero, we should make sure we are
    // actually at the beginning of the list.
    if (scrollOffset < precisionErrorTolerance) {
        // We iterate from the firstChild in case the leading child has a 0 paint
        // extent.
        while (indexOf(getFirstChild()) > 0) {
            const double earliestScrollOffset = childScrollOffset(*getFirstChild());
            // We correct one child at a time. If there are more children before
            // the earliestUsefulChild, we will correct it once the scroll offset
            // reaches zero again.
            earliestUsefulChild = insertAndLayoutLeadingChild(std::make_shared<BoxConstraints>(childConstraints), true);
            assert(earliestUsefulChild != nullptr);
            const double firstChildScrollOffset = earliestScrollOffset - paintExtentOf(getFirstChild());
            auto childParentData = std::static_pointer_cast<SliverMultiBoxAdaptorParentData>(getFirstChild()->parentData);
            childParentData->layoutOffset = 0.0;
            // We only need to correct if the leading child actually has a
            // paint extent.
            if (firstChildScrollOffset < -precisionErrorTolerance) {
                auto sliverGeometry = std::make_shared<SliverGeometry>(
                    std::nullopt, std::nullopt, std::nullopt, std::nullopt, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false, -firstChildScrollOffset);
                setGeometry(sliverGeometry);
                return;
            }
        }
    }

    // At this point, earliestUsefulChild is the first child, and is a child
    // whose scrollOffset is at or before the scrollOffset, and
    // leadingChildWithLayout and trailingChildWithLayout are either null or
    // cover a range of render boxes that we have laid out with the first being
    // the same as earliestUsefulChild and the last being either at or after the
    // scroll offset.
    assert(earliestUsefulChild == getFirstChild());
    assert(childScrollOffset(*earliestUsefulChild) <= scrollOffset);

    // Make sure we've laid out at least one child.
    if (leadingChildWithLayout == nullptr) {
        earliestUsefulChild->layout(std::make_shared<BoxConstraints>(childConstraints), true);
        leadingChildWithLayout = earliestUsefulChild;
        trailingChildWithLayout = earliestUsefulChild;
    }

    // Here, earliestUsefulChild is still the first child, it's got a
    // scrollOffset that is at or before our actual scrollOffset, and it has
    // been laid out, and is in fact our leadingChildWithLayout. It's possible
    // that some children beyond that one have also been laid out.
    bool inLayoutRange = true;
    auto child = earliestUsefulChild;
    int64_t index = indexOf(child);
    double endScrollOffset = childScrollOffset(*child) + paintExtentOf(child);

    auto advance = [&]() { // returns true if we advanced, false if we have no more children
        // This function is used in two different places below, to avoid code duplication.
        assert(child != nullptr);
        if (child == trailingChildWithLayout) {
            inLayoutRange = false;
        }
        child = childAfter(child);
        if (child == nullptr) {
            inLayoutRange = false;
        }
        index += 1;
        if (!inLayoutRange) {
            if (child == nullptr || indexOf(child) != index) {
                // We are missing a child. Insert it (and lay it out) if possible.
                child = insertAndLayoutChild(std::make_shared<BoxConstraints>(childConstraints), trailingChildWithLayout, true);
                if (child == nullptr) {
                    // We have run out of children.
                    return false;
                }
            } else {
                // Lay out the child.
                child->layout(std::make_shared<BoxConstraints>(childConstraints), true);
            }
            trailingChildWithLayout = child;
        }
        assert(child != nullptr);
        auto childParentData = std::static_pointer_cast<SliverMultiBoxAdaptorParentData>(child->parentData);
        childParentData->layoutOffset = endScrollOffset;
        assert(childParentData->index == index);
        endScrollOffset = childScrollOffset(*child) + paintExtentOf(child);
        return true;
    };

    // Find the first child that ends after the scroll offset.
    while (endScrollOffset < scrollOffset) {
        leadingGarbage += 1;
        if (!advance()) {
            assert(leadingGarbage == getChildCount());
            assert(child == nullptr);
            // we want to make sure we keep the last child around so we know the end scroll offset
            collectGarbage(leadingGarbage - 1, 0);
            assert(getFirstChild() == getLastChild());
            const double extent = childScrollOffset(*getLastChild()) + paintExtentOf(getLastChild());
            
            auto sliverGeometry = std::make_shared<SliverGeometry>(
                std::nullopt, std::nullopt, std::nullopt, std::nullopt, extent, 0.0, 0.0, extent);
            setGeometry(sliverGeometry);
            return;
        }
    }

    // Now find the first child that ends after our end.
    while (endScrollOffset < targetEndScrollOffset) {
        if (!advance()) {
            reachedEnd = true;
            break;
        }
    }

    // Finally count up all the remaining children and label them as garbage.
    if (child != nullptr) {
        child = childAfter(child);
        while (child != nullptr) {
            trailingGarbage += 1;
            child = childAfter(child);
        }
    }

    // At this point everything should be good to go, we just have to clean up
    // the garbage and report the geometry.

    collectGarbage(leadingGarbage, trailingGarbage);

    assert(debugAssertChildListIsNonEmptyAndContiguous());
    double estimatedMaxScrollOffset;
    if (reachedEnd) {
        estimatedMaxScrollOffset = endScrollOffset;
    } else {
        std::optional<int64_t> firstIndex = indexOf(getFirstChild());
        std::optional<int64_t> lastIndex = indexOf(getLastChild());
        std::optional<double> leadingScrollOffset = childScrollOffset(*getFirstChild());
        std::optional<double> trailingScrollOffset = endScrollOffset;
        estimatedMaxScrollOffset = getChildManager()->estimateMaxScrollOffset(
            *sliverConstraints,
            firstIndex,
            lastIndex,
            leadingScrollOffset,
            trailingScrollOffset
        );
        assert(estimatedMaxScrollOffset >= endScrollOffset - childScrollOffset(*getFirstChild()));
    }
    const double paintExtent = calculatePaintOffset(
        *sliverConstraints,
        childScrollOffset(*getFirstChild()),
        endScrollOffset
    );
    const double cacheExtent = calculateCacheOffset(
        *sliverConstraints,
        childScrollOffset(*getFirstChild()),
        endScrollOffset
    );
    const double targetEndScrollOffsetForPaint = sliverConstraints->scrollOffset + sliverConstraints->remainingPaintExtent;
    
    auto sliverGeometry = std::make_shared<SliverGeometry>(
        std::nullopt,
        std::nullopt,
        std::nullopt,
        cacheExtent,
        estimatedMaxScrollOffset,
        paintExtent,
        0.0,
        estimatedMaxScrollOffset,
        0.0,
        0.0,
        endScrollOffset > targetEndScrollOffsetForPaint || sliverConstraints->scrollOffset > 0.0);
    setGeometry(sliverGeometry);

    // We may have started the layout while scrolled to the end, which would not
    // expose a new child.
    if (estimatedMaxScrollOffset == endScrollOffset) {
        getChildManager()->setDidUnderflow(true);
    }
    getChildManager()->didFinishLayout();
}
} // namespace keels