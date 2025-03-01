#include <memory>
#include <map>
#include <algorithm>
#include "selection.h"

namespace keels {

std::shared_ptr<SelectionGeometry> SelectionGeometry::copyWith(std::shared_ptr<SelectionPoint> &startSelectionPoint,
                                                               std::shared_ptr<SelectionPoint> &endSelectionPoint,
                                                               std::shared_ptr<std::vector<Rect>> &selectionRects,
                                                               std::optional<SelectionStatus> status,
                                                               std::optional<bool> hasContent) const
{
    return std::make_shared<SelectionGeometry>(status.has_value() ? status.value() : status_,
                                               hasContent.has_value() ? hasContent.value() : hasContent_,
                                               startSelectionPoint ? startSelectionPoint : startSelectionPoint_,
                                               endSelectionPoint ? endSelectionPoint : endSelectionPoint_,
                                               selectionRects ? selectionRects : selectionRects_);
}

bool SelectionGeometry::operator==(const SelectionGeometry &other) const
{
    if (this == &other) {
        return true;
    }

    return startSelectionPoint_.get() == other.startSelectionPoint_.get() && endSelectionPoint_.get() == other.endSelectionPoint_.get() &&
           selectionRects_.get() == other.selectionRects_.get() && status_ == other.status_ && hasContent_ == other.hasContent_;
}

bool SelectionPoint::operator==(const SelectionPoint &other) const
{
    if (this == &other) {
        return true;
    }

    return localPosition_ == other.localPosition_ && lineHeight_ == other.lineHeight_ &&
           handleType_ == other.handleType_;
}

void SelectionRegistrant::setRegistrar(std::shared_ptr<SelectionRegistrar> &value)
{
    if (value == _registrar) {
        return;
    }
    if (value == nullptr) {
        // When registrar goes from non-null to null;
        removeListener(std::make_shared<std::function<void()>>(_updateSelectionRegistrarSubscriptionCallback));
    } else if (_registrar == nullptr) {
        // When registrar goes from null to non-null;
        addListener(std::make_shared<std::function<void()>>(_updateSelectionRegistrarSubscriptionCallback));
    }
    _removeSelectionRegistrarSubscription();
    _registrar = value;
    _updateSelectionRegistrarSubscription();
}

void SelectionRegistrant::dispose()
{
    _removeSelectionRegistrarSubscription();
    Selectable::dispose();
}

void SelectionRegistrant::_updateSelectionRegistrarSubscription()
{
    if (_registrar == nullptr) {
        _subscribedToSelectionRegistrar = false;
        return;
    }

    if (_subscribedToSelectionRegistrar && !getValue().hasContent()) {
        _registrar->remove(this);
        _subscribedToSelectionRegistrar = false;
    } else if (!_subscribedToSelectionRegistrar && getValue().hasContent()) {
        _registrar->add(this);
        _subscribedToSelectionRegistrar = true;
    }
}

void SelectionRegistrant::_removeSelectionRegistrarSubscription()
{
    if (_subscribedToSelectionRegistrar) {
        _registrar->remove(this);
        _subscribedToSelectionRegistrar = false;
    }
}

SelectAllSelectionEvent::SelectAllSelectionEvent() : SelectionEvent(SelectionEventType::SELECTALL) {}

ClearSelectionEvent::ClearSelectionEvent() : SelectionEvent(SelectionEventType::CLEAR) {}

SelectWordSelectionEvent::SelectWordSelectionEvent(std::shared_ptr<Offset> globalPosition)
    : SelectionEvent(SelectionEventType::SELECTWORD), globalPosition_(globalPosition)
{
}

SelectionEdgeUpdateEvent::SelectionEdgeUpdateEvent(std::shared_ptr<Offset> globalPosition,
                                                   TextGranularity granularity,
                                                   bool isStart)
    : SelectionEvent(isStart ? SelectionEventType::STARTEDGEUPDATE : SelectionEventType::ENDEDGEUPDATE),
      globalPosition_(globalPosition),
      granularity_(granularity)
{
}

GranularlyExtendSelectionEvent::GranularlyExtendSelectionEvent(bool forward, bool isEnd, TextGranularity granularity)
    : SelectionEvent(SelectionEventType::GRANULARLYEXTENDSELECTION),
      forward_(forward),
      isEnd_(isEnd),
      granularity_(granularity)
{
}

DirectionallyExtendSelectionEvent DirectionallyExtendSelectionEvent::copyWith(
    std::optional<double> dx,
    std::optional<bool> isEnd,
    std::optional<SelectionExtendDirection> direction) const
{
    return DirectionallyExtendSelectionEvent(dx.value_or(dx_), isEnd.value_or(isEnd_), direction.value_or(direction_));
}

SelectionResult SelectionUtils::getResultBasedOnRect(const Rect &targetRect, const Offset &point)
{
    if (targetRect.contains(point)) {
        return SelectionResult::END;
    }
    if (point.dy() < targetRect.top) {
        return SelectionResult::PREVIOUS;
    }
    if (point.dy() > targetRect.bottom) {
        return SelectionResult::NEXT;
    }
    return point.dx() >= targetRect.right ? SelectionResult::NEXT : SelectionResult::PREVIOUS;
}

Offset SelectionUtils::adjustDragOffset(const Rect &targetRect, const Offset &point, TextDirection direction)
{
    if (targetRect.contains(point)) {
        return point;
    }

    if (point.dy() <= targetRect.top || (point.dy() <= targetRect.bottom && point.dx() <= targetRect.left)) {
        // Area 1
        return (direction == TextDirection::LTR) ? targetRect.topLeft() : targetRect.topRight();
    }
    // Area 2
    return (direction == TextDirection::LTR) ? targetRect.bottomRight() : targetRect.bottomLeft();
}

} // namespace keels