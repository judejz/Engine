#include <memory>
#include <map>
#include <algorithm>
#include "sliver_multi_box_adaptor.h"

namespace keels {
// [TODO]
bool SliverMultiBoxAdaptorParentData::getKeptAlive() const {
    return _keptAlive;
}

  
std::string SliverMultiBoxAdaptorParentData::toString() const {
    std::string str = "index=";
    str += std::to_string(index);
    str += "; ";
    if (getKeptAlive()) {
        str += "keepAlive; ";
    }
    str += KeepAliveParentDataMixin::toString();
    return str;
}

RenderSliverMultiBoxAdaptor::RenderSliverMultiBoxAdaptor(
    const std::shared_ptr<RenderSliverBoxChildManager>& childManager)
    : _childManager(childManager) {
    assert([this]() {
        _debugDanglingKeepAlives = {};
        return true;
    }());
}

void RenderSliverMultiBoxAdaptor::setupParentData(const std::shared_ptr<RenderObject>& child) {
    // SliverMultiBoxAdaptorParentData的类型
    if (child->parentData && child->parentData->getParentDataKind() != ParentDataKind::SLIVER_MULTI_BOX_ADAPTOR) {
        child->parentData = std::make_shared<SliverMultiBoxAdaptorParentData>();
    }
}

const std::shared_ptr<RenderSliverBoxChildManager>& RenderSliverMultiBoxAdaptor::getChildManager() const {
    return _childManager; 
}

bool RenderSliverMultiBoxAdaptor::getDebugChildIntegrityEnabled() const {
    return _debugChildIntegrityEnabled;
}

void RenderSliverMultiBoxAdaptor::setDebugChildIntegrityEnabled(bool enabled) {
    assert([&]() {
        _debugChildIntegrityEnabled = enabled;
        return _debugVerifyChildOrder() &&
               (!_debugChildIntegrityEnabled || _debugDanglingKeepAlives.empty());
    }());
}

void RenderSliverMultiBoxAdaptor::adoptChild(std::shared_ptr<RenderObject> child) {
    RenderSliverWithKeepAliveMixin::adoptChild(child);
    auto childParentData = std::static_pointer_cast<SliverMultiBoxAdaptorParentData>(child->parentData);
    if (!childParentData->_keptAlive) {
        getChildManager()->didAdoptChild(std::static_pointer_cast<RenderBox>(child));
    }
}

bool RenderSliverMultiBoxAdaptor::_debugAssertChildListLocked() {
    return getChildManager()->debugAssertChildListLocked();
}

bool RenderSliverMultiBoxAdaptor::_debugVerifyChildOrder() {
    if (_debugChildIntegrityEnabled) {
        auto child = getFirstChild();
        int64_t index;
        while (child != nullptr) {
            index = indexOf(child);
            child = childAfter(child);
            assert(child == nullptr || indexOf(child) > index);
        }
    }
    return true;
}

void RenderSliverMultiBoxAdaptor::insert(std::shared_ptr<RenderBox> child, std::shared_ptr<RenderBox> after) {
    // [FIXME] : find的方式不确定是否正确
    assert(_keepAliveBucket.find(indexOf(child)) == _keepAliveBucket.end());
    RenderSliverWithKeepAliveMixin::insert(child, after);
    assert(getFirstChild() != nullptr);
    assert(_debugVerifyChildOrder());
}

void RenderSliverMultiBoxAdaptor::move(std::shared_ptr<RenderBox> child, std::shared_ptr<RenderBox> after) {
    // There are two scenarios:
    //
    // 1. The child is not keptAlive.
    // The child is in the childList maintained by ContainerRenderObjectMixin.
    // We can call super.move and update parentData with the new slot.
    //
    // 2. The child is keptAlive.
    // In this case, the child is no longer in the childList but might be stored in
    // [_keepAliveBucket]. We need to update the location of the child in the bucket.
    auto childParentData = std::static_pointer_cast<SliverMultiBoxAdaptorParentData>(child->parentData);
    // keptAlive: KeepAliveParentDataMixin
    if (!childParentData->getKeptAlive()) {
        RenderSliverWithKeepAliveMixin::move(child, after);
        getChildManager()->didAdoptChild(child); // updates the slot in the parentData
        // Its slot may change even if super.move does not change the position.
        // In this case, we still want to mark as needs layout.
        markNeedsLayout();
    } else {
        // If the child in the bucket is not current child, that means someone has
        // already moved and replaced current child, and we cannot remove this child.
        // index是SliverMultiBoxAdaptorParentData的成员变量
        if (_keepAliveBucket[childParentData->index] == child) {
            _keepAliveBucket.erase(childParentData->index);
        }
        assert([&]() {
            _debugDanglingKeepAlives.erase(std::remove(_debugDanglingKeepAlives.begin(), _debugDanglingKeepAlives.end(), child), _debugDanglingKeepAlives.end());
            return true;
        }());
        // Update the slot and reinsert back to _keepAliveBucket in the new slot.
        getChildManager()->didAdoptChild(child);
        // If there is an existing child in the new slot, that mean that child will
        // be moved to other index. In other cases, the existing child should have been
        // removed by updateChild. Thus, it is ok to overwrite it.
        assert([&]() {
            if (_keepAliveBucket.find(childParentData->index) != _keepAliveBucket.end()) {
                _debugDanglingKeepAlives.push_back(_keepAliveBucket[childParentData->index]);
            }
            return true;
        }());
        _keepAliveBucket[childParentData->index] = child;
    }
}

void RenderSliverMultiBoxAdaptor::remove(std::shared_ptr<RenderBox> child) {
    auto childParentData = std::static_pointer_cast<SliverMultiBoxAdaptorParentData>(child->parentData);
    if (!childParentData->_keptAlive) {
        RenderSliverWithKeepAliveMixin::remove(child);
        return;
    }
    assert(_keepAliveBucket[childParentData->index] == child);
    assert([&]() {
        _debugDanglingKeepAlives.erase(std::remove(_debugDanglingKeepAlives.begin(), _debugDanglingKeepAlives.end(), child), _debugDanglingKeepAlives.end());
        return true;
    }());
    _keepAliveBucket.erase(childParentData->index);
    dropChild(child);
}

void RenderSliverMultiBoxAdaptor::removeAll() {
    RenderSliverWithKeepAliveMixin::removeAll();
    for (auto& child : _keepAliveBucket) {
        dropChild(child.second);
    }
    _keepAliveBucket.clear();
}

void RenderSliverMultiBoxAdaptor::_createOrObtainChild(int64_t index, std::shared_ptr<RenderBox> after) {
    invokeLayoutCallback<SliverConstraints>([&](const SliverConstraints& constraints) {
        assert(constraints == *(std::static_pointer_cast<const SliverConstraints>(this->constraints())));
        if (_keepAliveBucket.find(index) != _keepAliveBucket.end()) {
            std::shared_ptr<RenderBox> child = _keepAliveBucket[index];
            _keepAliveBucket.erase(index);
            auto childParentData = std::static_pointer_cast<SliverMultiBoxAdaptorParentData>(child->parentData);
            assert(childParentData->_keptAlive);
            dropChild(child);
            child->parentData = childParentData;
            insert(child, after);
            childParentData->_keptAlive = false;
        } else {
            _childManager->createChild(index, after);
        }
    });
}

void RenderSliverMultiBoxAdaptor::_destroyOrCacheChild(std::shared_ptr<RenderBox>& child) {
    auto childParentData = std::static_pointer_cast<SliverMultiBoxAdaptorParentData>(child->parentData);
    if (childParentData->keepAlive) {
        assert(!childParentData->_keptAlive);
        remove(child);
        _keepAliveBucket[childParentData->index] = child;
        child->parentData = childParentData;
        RenderSliverWithKeepAliveMixin::adoptChild(child);
        childParentData->_keptAlive = true;
    } else {
        assert(child->getParent() == this);
        _childManager->removeChild(child);
        assert(child->getParent() == nullptr);
    }
}

void RenderSliverMultiBoxAdaptor::attach(PipelineOwner* owner) {
    RenderSliverWithKeepAliveMixin::attach(owner);
    for (auto& child : _keepAliveBucket) {
        child.second->attach(owner);
    }
}

void RenderSliverMultiBoxAdaptor::detach() {
    RenderSliverWithKeepAliveMixin::detach();
    for (auto& child : _keepAliveBucket) {
        child.second->detach();
    }
}

void RenderSliverMultiBoxAdaptor::redepthChildren() {
    RenderSliverWithKeepAliveMixin::redepthChildren();
    for (auto& child : _keepAliveBucket) {
        redepthChild(child.second);
    }
}

void RenderSliverMultiBoxAdaptor::visitChildren(RenderObjectVisitor visitor) {
    RenderSliverWithKeepAliveMixin::visitChildren(visitor);
    for (auto& child : _keepAliveBucket) {
        visitor(child.second);
    }
}

void RenderSliverMultiBoxAdaptor::visitChildrenForSemantics(RenderObjectVisitor visitor) {
    RenderSliverWithKeepAliveMixin::visitChildren(visitor);
    // Do not visit children in [_keepAliveBucket].
}

bool RenderSliverMultiBoxAdaptor::addInitialChild(int64_t index, double layoutOffset) {
    assert(_debugAssertChildListLocked());
    assert(getFirstChild() == nullptr);
    _createOrObtainChild(index, nullptr);
    if (getFirstChild() != nullptr) {
        assert(getFirstChild() == getLastChild());
        assert(indexOf(getFirstChild()) == index);
        auto firstChildParentData = std::static_pointer_cast<SliverMultiBoxAdaptorParentData>(getFirstChild()->parentData);
        firstChildParentData->layoutOffset = layoutOffset;
        return true;
    }
    getChildManager()->setDidUnderflow(true);
    return false;
}

std::shared_ptr<RenderBox> RenderSliverMultiBoxAdaptor::insertAndLayoutLeadingChild(
    const std::shared_ptr<BoxConstraints>& childConstraints, bool parentUsesSize)
{
    assert(_debugAssertChildListLocked());
    int64_t index = indexOf(getFirstChild()) - 1;
    _createOrObtainChild(index, nullptr);

    if (indexOf(getFirstChild()) == index) {
        getFirstChild()->layout(childConstraints, parentUsesSize);
        return getFirstChild();
    }
    getChildManager()->setDidUnderflow(true);
    return nullptr;
}

std::shared_ptr<RenderBox> RenderSliverMultiBoxAdaptor::insertAndLayoutChild(
    const std::shared_ptr<BoxConstraints>& childConstraints,
    std::shared_ptr<RenderBox>& after,
    bool parentUsesSize)
{
    assert(_debugAssertChildListLocked());
    assert(after != nullptr);
    int64_t index = indexOf(after) + 1;
    _createOrObtainChild(index, after);
    auto child = childAfter(after);
    if (child != nullptr && indexOf(child) == index) {
        child->layout(childConstraints, parentUsesSize);
        return child;
    }
    getChildManager()->setDidUnderflow(true);
    return nullptr;
}

int64_t RenderSliverMultiBoxAdaptor::calculateLeadingGarbage(int64_t firstIndex) {
    auto walker = getFirstChild();
    int64_t leadingGarbage = 0;
    while (walker != nullptr && indexOf(walker) < firstIndex) {
        leadingGarbage += 1;
        walker = childAfter(walker);
    }
    return leadingGarbage;
}

int64_t RenderSliverMultiBoxAdaptor::calculateTrailingGarbage(int64_t lastIndex) {
    auto walker = getLastChild();
    int64_t trailingGarbage = 0;
    while (walker != nullptr && indexOf(walker) > lastIndex) {
        trailingGarbage += 1;
        walker = childBefore(walker);
    }
    return trailingGarbage;
}

void RenderSliverMultiBoxAdaptor::collectGarbage(int64_t leadingGarbage, int64_t trailingGarbage) {
    assert(_debugAssertChildListLocked());
    assert(getChildCount() >= leadingGarbage + trailingGarbage);
    invokeLayoutCallback<SliverConstraints>([&](const SliverConstraints& constraints) {
        while (leadingGarbage > 0) {
            auto child = getFirstChild();
            _destroyOrCacheChild(child);
            leadingGarbage -= 1;
        }
        while (trailingGarbage > 0) {
            auto child = getFirstChild();
            _destroyOrCacheChild(child);
            trailingGarbage -= 1;
        }
        std::vector<std::shared_ptr<RenderBox>> toRemove;
        for (auto& child : _keepAliveBucket) {
            auto childParentData = std::static_pointer_cast<SliverMultiBoxAdaptorParentData>(child.second->parentData);
            if (!childParentData->keepAlive) { // KeepAliveParentDataMixin的get keepAlive
                toRemove.push_back(child.second);
            }
        }
        for (auto& child : toRemove) {
            _childManager->removeChild(child);
        }
        assert([this]() {
            std::vector<std::shared_ptr<RenderBox>> isEmpty;
            for (auto& child : _keepAliveBucket) {
                auto childParentData = std::static_pointer_cast<SliverMultiBoxAdaptorParentData>(child.second->parentData);
                if (!childParentData->keepAlive) { // KeepAliveParentDataMixin的get keepAlive
                    isEmpty.push_back(child.second);
                }
            }
            return isEmpty.empty();
        }());
    });
}

int64_t RenderSliverMultiBoxAdaptor::indexOf(const std::shared_ptr<RenderBox>& child) const {
    auto childParentData = std::static_pointer_cast<SliverMultiBoxAdaptorParentData>(child->parentData);
    assert(childParentData->index != -1); // SliverMultiBoxAdaptorParentData
    return childParentData->index;
}

double RenderSliverMultiBoxAdaptor::paintExtentOf(const std::shared_ptr<RenderBox>& child) const {
    assert(child->hasSize());
    auto sliverConstraints = std::static_pointer_cast<const SliverConstraints>(constraints());
    return sliverConstraints->getAxis() == Axis::HORIZONTAL ? child->getSize().width() : child->getSize().height();
}

// [FIXME] : BoxHitTestResult::wrap 的定义, static_cast的转换可能存在问题
bool RenderSliverMultiBoxAdaptor::hitTestChildren(SliverHitTestResult& result, double mainAxisPosition, double crossAxisPosition) {
    auto child = getLastChild();
    BoxHitTestResult boxResult = BoxHitTestResult::wrap(static_cast<HitTestResult>(result));
    while (child != nullptr) {
        // hitTestBoxChild of RenderSliverHelpers
        if (hitTestBoxChild(boxResult, *child, mainAxisPosition, crossAxisPosition)) {
            return true;
        }
        child = childBefore(child);
    }
    return false;
}

double RenderSliverMultiBoxAdaptor::childMainAxisPosition(const std::shared_ptr<RenderObject>& child) {
    // scrollOffset of SliverConstraints
    auto sliverConstraints = std::static_pointer_cast<const SliverConstraints>(constraints());
    return childScrollOffset(*child) - sliverConstraints->scrollOffset;
}

double RenderSliverMultiBoxAdaptor::childScrollOffset(const RenderObject& child) const {
    assert(child.getParent() == this);
    auto childParentData = std::static_pointer_cast<SliverMultiBoxAdaptorParentData>(child.parentData);
    if (!childParentData->layoutOffset.has_value()) { // layoutOffset of SliverLogicalParentData
        return -1;
    }
    return childParentData->layoutOffset.value();
}

bool RenderSliverMultiBoxAdaptor::paintsChild(RenderObject* child) {
    auto childParentData = std::static_pointer_cast<SliverMultiBoxAdaptorParentData>(child->parentData);
    return childParentData != nullptr && childParentData->index != -1 &&
           _keepAliveBucket.find(childParentData->index) == _keepAliveBucket.end();
}

void RenderSliverMultiBoxAdaptor::applyPaintTransform(const RenderObject& child, Matrix4& transform) {
    if (!paintsChild(const_cast<RenderObject*>(&child))) {
        // This can happen if some child asks for the global transform even though
        // they are not getting painted. In that case, the transform sets set to
        // zero since [applyPaintTransformForBoxChild] would end up throwing due
        // to the child not being configured correctly for applying a transform.
        // There's no assert here because asking for the paint transform is a
        // valid thing to do even if a child would not be painted, but there is no
        // meaningful non-zero matrix to use in this case.
        // transform.setZero();
        transform.zero();
    } else {
        applyPaintTransformForBoxChild(static_cast<const RenderBox&>(child), transform);
    }
}

void RenderSliverMultiBoxAdaptor::paint(PaintingContext& context, const Offset& offset) {
    if (getFirstChild() == nullptr) {
        return;
    }
    Offset mainAxisUnit, crossAxisUnit, originOffset;
    bool addExtent;
    auto sliverConstraints = std::static_pointer_cast<const SliverConstraints>(constraints());
    switch (
        applyGrowthDirectionToAxisDirection(sliverConstraints->axisDirection, sliverConstraints->growthDirection))
    {
        case AxisDirection::UP:
            mainAxisUnit = Offset(0.0, -1.0);
            crossAxisUnit = Offset(1.0, 0.0);
            originOffset = offset + Offset(0.0, getGeometry()->paintExtent());
            addExtent = true;
            break;
        case AxisDirection::RIGHT:
            mainAxisUnit = Offset(1.0, 0.0);
            crossAxisUnit = Offset(0.0, 1.0);
            originOffset = offset;
            addExtent = false;
            break;
        case AxisDirection::DOWN:
            mainAxisUnit = Offset(0.0, 1.0);
            crossAxisUnit = Offset(1.0, 0.0);
            originOffset = offset;
            addExtent = false;
            break;
        case AxisDirection::LEFT:
            mainAxisUnit = Offset(-1.0, 0.0);
            crossAxisUnit = Offset(0.0, 1.0);
            originOffset = offset + Offset(getGeometry()->paintExtent(), 0.0);
            addExtent = true;
            break;
    }
    auto child = getFirstChild();
    while (child != nullptr) {
        double mainAxisDelta = childMainAxisPosition(child);
        double crossAxisDelta = childCrossAxisPosition(*child);
        Offset childOffset = Offset(
            originOffset.dx() + mainAxisUnit.dx() * mainAxisDelta + crossAxisUnit.dx() * crossAxisDelta,
            originOffset.dy() + mainAxisUnit.dy() * mainAxisDelta + crossAxisUnit.dy() * crossAxisDelta
        );
        if (addExtent) {
            childOffset = childOffset + mainAxisUnit * paintExtentOf(child);
        }
        if (mainAxisDelta < sliverConstraints->remainingPaintExtent && mainAxisDelta + paintExtentOf(child) > 0) {
            context.paintChild(*child, childOffset);
        }
        child = childAfter(child);
    }
}

// [TODO] : depend on DiagnosticPropertiesBuilder
// void RenderSliverMultiBoxAdaptor::debugFillProperties(DiagnosticPropertiesBuilder* properties) {
//     RenderSliver::debugFillProperties(properties);
//     properties->add(DiagnosticsNode::message(firstChild() != nullptr ? "currently live children: " + std::to_string(indexOf(firstChild())) + " to " + std::to_string(indexOf(lastChild())) : "no children current live"));
// }

bool RenderSliverMultiBoxAdaptor::debugAssertChildListIsNonEmptyAndContiguous() {
    assert([this]() {
        assert(getFirstChild() != nullptr);
        int64_t index = indexOf(getFirstChild());
        auto child = childAfter(getFirstChild());
        while (child != nullptr) {
            index += 1;
            assert(indexOf(child) == index);
            child = childAfter(child);
        }
        return true;
    }());
    return true;
}

// [TODO] : depend on DiagnosticsNode
// std::vector<DiagnosticsNode*> RenderSliverMultiBoxAdaptor::debugDescribeChildren() {
//     std::vector<DiagnosticsNode*> children;
//     if (getFirstChild() != nullptr) {
//         auto child = getFirstChild();
//         while (true) {
//             auto childParentData = std::static_pointer_cast<SliverMultiBoxAdaptorParentData>(child->parentData);
//             children.push_back(child->toDiagnosticsNode("child with index " + std::to_string(childParentData->index())));
//             if (child == getLastChild()) {
//                 break;
//             }
//             child = childParentData->nextSibling();
//         }
//     }
//     if (!_keepAliveBucket.empty()) {
//         std::vector<int> indices;
//         for (auto& entry : _keepAliveBucket) {
//             indices.push_back(entry.first);
//         }
//         std::sort(indices.begin(), indices.end());
//         for (int index : indices) {
//             children.push_back(_keepAliveBucket[index]->toDiagnosticsNode(
//                 "child with index " + std::to_string(index) + " (kept alive but not laid out)",
//                 DiagnosticsTreeStyle::Offstage
//             ));
//         }
//     }
//     return children;
// }
} // namespace keels