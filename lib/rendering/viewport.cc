#include <memory>
#include <map>
#include <algorithm>
#include "flutter/lib/rendering/viewport.h"

namespace keels {

const SemanticsTag RenderViewport::useTwoPaneSemantics("RenderViewport.twoPane");
const SemanticsTag RenderViewport::excludeFromScrolling("RenderViewport.excludeFromScrolling");

std::optional<RevealedOffset> RevealedOffset::clampOffset(const RevealedOffset& leadingEdgeOffset,
                                                          const RevealedOffset& trailingEdgeOffset,
                                                          double currentOffset)
{
    const bool inverted = leadingEdgeOffset.offset < trailingEdgeOffset.offset;
    
    const auto& smaller = inverted ? leadingEdgeOffset : trailingEdgeOffset;
    const auto& larger = inverted ? trailingEdgeOffset : leadingEdgeOffset;

    if (currentOffset > larger.offset) {
        return larger;
    } else if (currentOffset < smaller.offset) {
        return smaller;
    }
    return std::nullopt;
}

RenderAbstractViewport* RenderAbstractViewport::maybeOf(RenderObject* object) {
    while (object != nullptr) {
        if (object->getRenderObjectKind() == RenderObjectKind::VIEWPORT_BASE) {
            auto objectPtr = static_cast<RenderViewportBase<SliverPhysicalContainerParentData>*>(object);
            return static_cast<RenderAbstractViewport*>(objectPtr);
        }
        if (object->getRenderObjectKind() == RenderObjectKind::VIEWPORT) {
            auto objectPtr = static_cast<RenderViewport*>(object);
            return static_cast<RenderAbstractViewport*>(objectPtr);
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

bool RenderAbstractViewport::isAbstractViewport(RenderObject* object) {
    auto kind = object->getRenderObjectKind();
    return (kind == RenderObjectKind::LIST_WHEEL_VIEWPORT ||
            kind == RenderObjectKind::VIEWPORT_BASE ||
            kind == RenderObjectKind::VIEWPORT ||
            kind == RenderObjectKind::SINGLE_CHILD_VIEWPORT ||
            kind == RenderObjectKind::TWO_DIMENSIONAL_VIEWPORT);
}

void RenderViewport::setAnchor(double value) {
    assert(value >= 0.0 && value <= 1.0);
    if (value == _anchor) {
        return;
    }
    _anchor = value;
    RenderBox::markNeedsLayout();
}

void RenderViewport::setCenter(const std::shared_ptr<RenderSliver> &value) {
    if (value == _center) {
        return;
    }
    _center = value;
    RenderBox::markNeedsLayout();
}

void RenderViewport::performLayout() {
    switch (getAxis()) {
        case Axis::VERTICAL:
            getOffset()->applyViewportDimension(getSize().height());
            break;
        case Axis::HORIZONTAL:
            getOffset()->applyViewportDimension(getSize().width());
            break;
    }

    if (!getCenter()) {
        assert(getFirstChild() == nullptr);
        _minScrollExtent = 0.0;
        _maxScrollExtent = 0.0;
        _hasVisualOverflow = false;
        getOffset()->applyContentDimensions(0.0, 0.0);
        return;
    }
    // [TODO] ambiguous conversion from derived class 'keels::RenderViewport' to base class 'RenderObject'
    // assert(static_cast<RenderObject*>(getCenter()->getParent()) == static_cast<RenderObject*>(this));

    double mainAxisExtent, crossAxisExtent;
    if (getAxis() == Axis::VERTICAL) {
        mainAxisExtent = getSize().height();
        crossAxisExtent = getSize().width();
    } else {
        mainAxisExtent = getSize().width();
        crossAxisExtent = getSize().height();
    }

    const double centerOffsetAdjustment = getCenter()->getCenterOffsetAdjustment();
    const int maxLayoutCycles = _maxLayoutCyclesPerChild * getChildCount();

    double correction;
    int count = 0;
    do {
        // [TODO] support _attemptLayout
        correction = _attemptLayout(mainAxisExtent, crossAxisExtent, getOffset()->getPixels() + centerOffsetAdjustment);
        correction = 0.0;
        if (correction != 0.0) {
            getOffset()->correctBy(correction);
        } else {
            if (getOffset()->applyContentDimensions(
                std::min(0.0, _minScrollExtent + mainAxisExtent * getAnchor()),
                std::max(0.0, _maxScrollExtent - mainAxisExtent * (1.0 - getAnchor()))
            )) break;
        }
        count++;
    } while (count < maxLayoutCycles);

    assert([&]() {
        if (count >= maxLayoutCycles) {
            // [TODO] uncomment below
            // throw FlutterError("Layout cycle exceeded");
        }
        return true;
    }());
}

double RenderViewport::maxScrollObstructionExtentBefore(const RenderSliver& child) {
    // [TODO] ambiguous conversion from derived class 'keels::RenderViewport' to base class 'RenderObject'
    // assert(static_cast<RenderObject*>(getCenter()->getParent()) == static_cast<RenderObject*>(this));
    std::shared_ptr<const SliverConstraints> sliverConstraints =
        std::static_pointer_cast<const SliverConstraints>(child.constraints());
    GrowthDirection growthDirection = sliverConstraints->growthDirection;
    
    switch (growthDirection) {
        case GrowthDirection::FORWARD: {
            double pinnedExtent = 0.0;
            auto current = _center;
            while (current.get() != &child) {
                pinnedExtent += current->getGeometry()->maxScrollObstructionExtent();
                current = childAfter(current);
            }
            return pinnedExtent;
        }
        case GrowthDirection::REVERSE: {
            double pinnedExtent = 0.0;
            auto current = childBefore(_center);
            while (current.get() != &child) {
                pinnedExtent += current->getGeometry()->maxScrollObstructionExtent();
                current = childBefore(current);
            }
            return pinnedExtent;
        }
    }
}

void RenderViewport::applyPaintTransform(const RenderObject& child, Matrix4& transform) {
    auto* parentData = static_cast<SliverPhysicalParentData*>(child.parentData.get());
    assert(parentData != nullptr);
    parentData->applyPaintTransform(transform);
}

double RenderViewport::computeChildMainAxisPosition(const RenderSliver& child, double parentMainAxisPosition) {
    auto* parentData = static_cast<SliverPhysicalParentData*>(child.parentData.get());
    assert(parentData != nullptr);
    Offset paintOffset = parentData->paintOffset;
    std::shared_ptr<const SliverConstraints> sliverConstraints =
        std::static_pointer_cast<const SliverConstraints>(child.constraints());
    AxisDirection effectiveDir = applyGrowthDirectionToAxisDirection(
        sliverConstraints->axisDirection, 
        sliverConstraints->growthDirection
    );
    
    switch (effectiveDir) {
        case AxisDirection::DOWN:
            return parentMainAxisPosition - paintOffset.dy();
        case AxisDirection::RIGHT:
            return parentMainAxisPosition - paintOffset.dx();
        case AxisDirection::UP:
            return child.getGeometry()->paintExtent() - (parentMainAxisPosition - paintOffset.dy());
        case AxisDirection::LEFT:
            return child.getGeometry()->paintExtent() - (parentMainAxisPosition - paintOffset.dx());
    }
}

int RenderViewport::getIndexOfFirstChild() {
    assert(getCenter());
    // [TODO] ambiguous conversion from derived class 'keels::RenderViewport' to base class 'RenderObject'
    // assert(static_cast<RenderObject*>(getCenter()->getParent()) == static_cast<RenderObject*>(this));
    assert(getFirstChild());
    
    int count = 0;
    auto child = _center;
    while (child != getFirstChild()) {
        count--;
        child = childBefore(child);
    }
    return count;
}

std::string RenderViewport::labelForChild(int index) {
    return index == 0 ? "center child" : "child " + std::to_string(index);
}

std::vector<std::shared_ptr<RenderSliver>> RenderViewport::getChildrenInPaintOrder() {
    std::vector<std::shared_ptr<RenderSliver>> children;
    if (!getFirstChild()) return children;
    
    // Forward traverse from first to center
    auto child = getFirstChild();
    while (child != _center) {
        children.push_back(child);
        child = childAfter(child);
    }
    
    // Reverse traverse from last to center
    child = getLastChild();
    while (true) {
        children.push_back(child);
        if (child == _center) break;
        child = childBefore(child);
    }
    return children;
}

void RenderViewport::setupParentData(RenderObject& child) {
    if (!child.parentData || child.parentData->getParentDataKind() != ParentDataKind::SLIVER_PHYSICAL_CONTAINER) {
        child.parentData = std::make_shared<SliverPhysicalContainerParentData>();
    }
}

void RenderViewport::updateOutOfBandData(GrowthDirection growthDirection, const SliverGeometry& childLayoutGeometry) {
    switch (growthDirection) {
        case GrowthDirection::FORWARD:
            _maxScrollExtent += childLayoutGeometry.scrollExtent();
            break;
        case GrowthDirection::REVERSE:
            _minScrollExtent -= childLayoutGeometry.scrollExtent();
            break;
    }

    if (childLayoutGeometry.hasVisualOverflow()) {
        _hasVisualOverflow = true;
    }
}

void RenderViewport::updateChildLayoutOffset(const RenderSliver& child, double layoutOffset, GrowthDirection growthDirection) {
    auto childParentData = std::static_pointer_cast<SliverPhysicalParentData>(child.parentData);
    assert(childParentData && "Invalid parent data type");
    childParentData->paintOffset = computeAbsolutePaintOffset(child, layoutOffset, growthDirection);
}

Offset RenderViewport::paintOffsetOf(const RenderSliver& child) {
    auto childParentData = std::static_pointer_cast<SliverPhysicalParentData>(child.parentData);
    return childParentData->paintOffset;
}

double RenderViewport::scrollOffsetOf(const RenderSliver& child, double scrollOffsetWithinChild) {
    auto constraints = std::static_pointer_cast<const SliverConstraints>(child.constraints());
    GrowthDirection growthDirection = constraints->growthDirection;
    switch (growthDirection) {
        case GrowthDirection::FORWARD: {
            double scrollOffsetToChild = 0.0;
            auto current = _center;
            while (current.get() != &child) {
                assert(current != nullptr);
                scrollOffsetToChild += current->getGeometry()->scrollExtent();
                current = childAfter(current);
            }
            return scrollOffsetToChild + scrollOffsetWithinChild;
        }
        case GrowthDirection::REVERSE: {
            double scrollOffsetToChild = 0.0;
            auto current = childBefore(_center);
            while (current.get() != &child) {
                assert(current != nullptr);
                scrollOffsetToChild += current->getGeometry()->scrollExtent();
                current = childBefore(current);
            }
            return scrollOffsetToChild - scrollOffsetWithinChild;
        }
    }
}

std::vector<std::shared_ptr<RenderSliver>> RenderViewport::getChildrenInHitTestOrder() {
    std::vector<std::shared_ptr<RenderSliver>> children;
        auto child = getFirstChild();
        while (child != nullptr) {
            children.push_back(child);
            child = childAfter(child);
        }
        return children;
}

void RenderViewport::debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) {
    RenderViewportBase::debugFillProperties(properties);
    properties->add(std::make_shared<DoubleProperty>("anchor", _anchor));
}

Size RenderViewport::computeDryLayout(const Constraints& constraints) {
    // [TODO] debugCheckHasBoundedAxis in debug
    // assert(debugCheckHasBoundedAxis(axis, constraints));
    const BoxConstraints& boxRef = static_cast<const BoxConstraints&>(constraints);
    return boxRef.biggest();
}

Size RenderViewport::_computeDryLayout(const BoxConstraints& constraints) {
    return computeDryLayout(constraints);
}

std::optional<RenderSliver> RenderViewport::adaptChildBefore(std::shared_ptr<RenderSliver> child) {
    auto result = childBefore(child);

    if (result) {
        return *result;
    } else {
        return std::nullopt;
    }
}

std::optional<RenderSliver> RenderViewport::adaptChildAfter(std::shared_ptr<RenderSliver> child) {
    auto result = childAfter(child);

    if (result) {
        return *result;
    } else {
        return std::nullopt;
    }
}

double RenderViewport::_attemptLayout(double mainAxisExtent, double crossAxisExtent, double correctedOffset) {
    assert(mainAxisExtent >= 0.0 && !std::isnan(mainAxisExtent));
    assert(std::isfinite(crossAxisExtent) && crossAxisExtent >= 0.0);
    assert(std::isfinite(correctedOffset));

    _minScrollExtent = _maxScrollExtent = 0.0;
    _hasVisualOverflow = false;

    // centerOffset is the offset from the leading edge of the RenderViewport
    // to the zero scroll offset (the line between the forward slivers and the
    // reverse slivers).
    const double centerOffset = mainAxisExtent * _anchor - correctedOffset;
    const double reverseDirectionRemainingPaintExtent = std::clamp(centerOffset, 0.0, mainAxisExtent);
    const double forwardDirectionRemainingPaintExtent = std::clamp(mainAxisExtent - centerOffset, 0.0, mainAxisExtent);

    _calculatedCacheExtent = (getCacheExtentStyle() == CacheExtentStyle::PIXEL)
            ? getCacheExtent()
            : mainAxisExtent * getCacheExtent();

        double fullCacheExtent = mainAxisExtent + 2 * _calculatedCacheExtent.value();
        double centerCacheOffset = centerOffset + _calculatedCacheExtent.value();
        double reverseDirectionRemainingCacheExtent = clampDouble(centerCacheOffset, 0.0, fullCacheExtent);
        double forwardDirectionRemainingCacheExtent = clampDouble(fullCacheExtent - centerCacheOffset, 0.0, fullCacheExtent);

    auto leadingChild = childBefore(_center);
    if (leadingChild != nullptr) {
        const double result = layoutChildSequence(
            leadingChild,
            std::max(mainAxisExtent, centerOffset) - mainAxisExtent,
            0.0,
            forwardDirectionRemainingPaintExtent,
            reverseDirectionRemainingPaintExtent,
            mainAxisExtent,
            crossAxisExtent,
            GrowthDirection::REVERSE,
            [this](RenderSliver child) { 
                auto childPtr = std::make_shared<RenderSliver>(child);
                return this->adaptChildBefore(childPtr).has_value() ? std::make_shared<RenderSliver>(this->adaptChildBefore(childPtr).value()) : nullptr; 
            },
            reverseDirectionRemainingCacheExtent,
            clampDouble(mainAxisExtent - centerOffset, -_calculatedCacheExtent.value(), 0.0)
        );
        if (result != 0.0) return -result;
    }

    auto tempCenter = getCenter();

    return layoutChildSequence(
        tempCenter,
        std::max(0.0, -centerOffset),
        (leadingChild == nullptr) ? std::min(0.0, -centerOffset) : 0.0,
        (centerOffset >= mainAxisExtent) ? centerOffset : reverseDirectionRemainingPaintExtent,
        forwardDirectionRemainingPaintExtent,
        mainAxisExtent,
        crossAxisExtent,
        GrowthDirection::FORWARD,
        [this](RenderSliver child) { 
            auto childPtr = std::make_shared<RenderSliver>(child);
            return this->adaptChildAfter(childPtr).has_value() ? std::make_shared<RenderSliver>(this->adaptChildAfter(childPtr).value()) : nullptr;
        },
        forwardDirectionRemainingCacheExtent,
        clampDouble(centerOffset, -_calculatedCacheExtent.value(), 0.0)
    );
}

} // namespace keels