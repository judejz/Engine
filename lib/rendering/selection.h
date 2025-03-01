#pragma once
#include <string>
#include <functional>
#include <cassert>
#include <cmath>
#include <type_traits>
#include <memory>
#include <stack>
#include <stdexcept>
#include <vector>
#include <optional>
#include <vector>
#include <set>
#include "object.h"
#include "../base/matrix4.h"
#include "../base/geometry.h"

namespace keels {

/// The result after handling a [SelectionEvent].
///
/// [SelectionEvent]s are sent from [SelectionRegistrar] to be handled by
/// [SelectionHandler.dispatchSelectionEvent]. The subclasses of
/// [SelectionHandler] or [Selectable] must return appropriate
/// [SelectionResult]s after handling the events.
///
/// This is used by the [SelectionContainer] to determine how a selection
/// expands across its [Selectable] children.
enum class SelectionResult {
    /// There is nothing left to select forward in this [Selectable], and further
    /// selection should extend to the next [Selectable] in screen order.
    ///
    /// {@template flutter.rendering.selection.SelectionResult.footNote}
    /// This is used after subclasses [SelectionHandler] or [Selectable] handled
    /// [SelectionEdgeUpdateEvent].
    /// {@endtemplate}
    NEXT,

    /// Selection does not reach this [Selectable] and is located before it in
    /// screen order.
    ///
    /// {@macro flutter.rendering.selection.SelectionResult.footNote}
    PREVIOUS,

    /// Selection ends in this [Selectable].
    ///
    /// Part of the [Selectable] may or may not be selected, but there is still
    /// content to select forward or backward.
    ///
    /// {@macro flutter.rendering.selection.SelectionResult.footNote}
    END,

    /// The result can't be determined in this frame.
    ///
    /// This is typically used when the subtree is scrolling to reveal more
    /// content.
    ///
    /// {@macro flutter.rendering.selection.SelectionResult.footNote}
    // See `_SelectableRegionState._triggerSelectionEndEdgeUpdate` for how this
    // result affects the selection.
    PENDING,

    /// There is no result for the selection event.
    ///
    /// This is used when a selection result is not applicable, e.g.
    /// [SelectAllSelectionEvent], [ClearSelectionEvent], and
    /// [SelectWordSelectionEvent].
    NONE,
};

/// The type of a [SelectionEvent].
///
/// Used by [SelectionEvent.type] to distinguish different types of events.
enum class SelectionEventType {
    /// An event to update the selection start edge.
    ///
    /// Used by [SelectionEdgeUpdateEvent].
    STARTEDGEUPDATE,

    /// An event to update the selection end edge.
    ///
    /// Used by [SelectionEdgeUpdateEvent].
    ENDEDGEUPDATE,

    /// An event to clear the current selection.
    ///
    /// Used by [ClearSelectionEvent].
    CLEAR,

    /// An event to select all the available content.
    ///
    /// Used by [SelectAllSelectionEvent].
    SELECTALL,

    /// An event to select a word at the location
    /// [SelectWordSelectionEvent.globalPosition].
    ///
    /// Used by [SelectWordSelectionEvent].
    SELECTWORD,

    /// An event that extends the selection by a specific [TextGranularity].
    GRANULARLYEXTENDSELECTION,

    /// An event that extends the selection in a specific direction.
    DIRECTIONALLYEXTENDSELECTION,
};

/// The unit of how selection handles move in text.
///
/// The [GranularlyExtendSelectionEvent] uses this enum to describe how
/// [Selectable] should extend its selection.
enum class TextGranularity {
    /// Treats each character as an atomic unit when moving the selection handles.
    CHARACTER,

    /// Treats word as an atomic unit when moving the selection handles.
    WORD,

    /// Treats each line break as an atomic unit when moving the selection handles.
    LINE,

    /// Treats the entire document as an atomic unit when moving the selection handles.
    DOCUMENT,
};

/// The direction to extend a selection.
///
/// The [DirectionallyExtendSelectionEvent] uses this enum to describe how
/// [Selectable] should extend their selection.
enum class SelectionExtendDirection {
    /// Move one edge of the selection vertically to the previous adjacent line.
    ///
    /// For text selection, it should consider both soft and hard linebreak.
    ///
    /// See [DirectionallyExtendSelectionEvent.dx] on how to
    /// calculate the horizontal offset.
    PREVIOUSLINE,

    /// Move one edge of the selection vertically to the next adjacent line.
    ///
    /// For text selection, it should consider both soft and hard linebreak.
    ///
    /// See [DirectionallyExtendSelectionEvent.dx] on how to
    /// calculate the horizontal offset.
    NEXTLINE,

    /// Move the selection edges forward to a certain horizontal offset in the
    /// same line.
    ///
    /// If there is no on-going selection, the selection must start with the first
    /// line (or equivalence of first line in a non-text selectable) and select
    /// toward the horizontal offset in the same line.
    ///
    /// The selectable that receives [DirectionallyExtendSelectionEvent] with this
    /// enum must return [SelectionResult.end].
    ///
    /// See [DirectionallyExtendSelectionEvent.dx] on how to
    /// calculate the horizontal offset.
    FORWARD,

    /// Move the selection edges backward to a certain horizontal offset in the
    /// same line.
    ///
    /// If there is no on-going selection, the selection must start with the last
    /// line (or equivalence of last line in a non-text selectable) and select
    /// backward the horizontal offset in the same line.
    ///
    /// The selectable that receives [DirectionallyExtendSelectionEvent] with this
    /// enum must return [SelectionResult.end].
    ///
    /// See [DirectionallyExtendSelectionEvent.dx] on how to
    /// calculate the horizontal offset.
    BACKWARD,
};

/// The status that indicates whether there is a selection and whether the
/// selection is collapsed.
///
/// A collapsed selection means the selection starts and ends at the same
/// location.
enum class SelectionStatus {
    /// The selection is not collapsed.
    ///
    /// For example if `{}` represent the selection edges:
    ///   'ab{cd}', the collapsing status is [uncollapsed].
    ///   '{abcd}', the collapsing status is [uncollapsed].
    UNCOLLAPSED,

    /// The selection is collapsed.
    ///
    /// For example if `{}` represent the selection edges:
    ///   'ab{}cd', the collapsing status is [collapsed].
    ///   '{}abcd', the collapsing status is [collapsed].
    ///   'abcd{}', the collapsing status is [collapsed].
    COLLAPSED,

    /// No selection.
    NONE,
};

/// The type of selection handle to be displayed.
///
/// With mixed-direction text, both handles may be the same type. Examples:
///
/// * LTR text: 'the &lt;quick brown&gt; fox':
///
///   The '&lt;' is drawn with the [left] type, the '&gt;' with the [right]
///
/// * RTL text: 'XOF &lt;NWORB KCIUQ&gt; EHT':
///
///   Same as above.
///
/// * mixed text: '&lt;the NWOR&lt;B KCIUQ fox'
///
///   Here 'the QUICK B' is selected, but 'QUICK BROWN' is RTL. Both are drawn
///   with the [left] type.
///
/// See also:
///
///  * [TextDirection], which discusses left-to-right and right-to-left text in
///    more detail.
enum class TextSelectionHandleType {
    /// The selection handle is to the left of the selection end point.
    LEFT,

    /// The selection handle is to the right of the selection end point.
    RIGHT,

    /// The start and end of the selection are co-incident at this point.
    COLLAPSED,
};

/// The geometry information of a selection point.
class SelectionPoint : public Diagnosticable {
public:
    /// Creates a selection point object.
    SelectionPoint(std::shared_ptr<Offset> localPosition, double lineHeight, TextSelectionHandleType handleType)
        : localPosition_(localPosition), lineHeight_(lineHeight), handleType_(handleType)
    {
    }

    /// The position of the selection point in the local coordinates of the
    /// containing [Selectable].
    std::shared_ptr<Offset> localPosition() const
    {
        return localPosition_;
    }

    /// The line height at the selection point.
    double lineHeight() const
    {
        return lineHeight_;
    }

    /// The selection handle type that should be used at the selection point.
    ///
    /// This is used for building the mobile selection handle.
    TextSelectionHandleType handleType() const
    {
        return handleType_;
    }

    bool operator==(const SelectionPoint &other) const;

    // [TODO]: debug is not supported for now
    // override bool debugFillProperties

private:
    std::shared_ptr<Offset> localPosition_;
    const double lineHeight_;
    const TextSelectionHandleType handleType_;
};

/// The geometry of the current selection.
///
/// This includes details such as the locations of the selection start and end,
/// line height, the rects that encompass the selection, etc. This information
/// is used for drawing selection controls for mobile platforms.
///
/// The positions in geometry are in local coordinates of the [SelectionHandler]
/// or [Selectable].
class SelectionGeometry {
public:
    /// Creates a selection geometry object.
    ///
    /// If any of the [startSelectionPoint] and [endSelectionPoint] is not null,
    /// the [status] must not be [SelectionStatus.none].
    SelectionGeometry(SelectionStatus status,
                      bool hasContent,
                      std::shared_ptr<SelectionPoint> startSelectionPoint = nullptr,
                      std::shared_ptr<SelectionPoint> endSelectionPoint = nullptr,
                      std::shared_ptr<std::vector<Rect>> selectionRects = nullptr)
        : startSelectionPoint_(startSelectionPoint),
          endSelectionPoint_(endSelectionPoint),
          selectionRects_(selectionRects),
          status_(status),
          hasContent_(hasContent)
    {
      assert(
          (startSelectionPoint_ == nullptr && endSelectionPoint_ == nullptr) ||
          status_ != SelectionStatus::NONE);
    }

    SelectionGeometry() = default;

    /// Makes a copy of this object with the given values updated.
    std::shared_ptr<SelectionGeometry> copyWith(std::shared_ptr<SelectionPoint> &startSelectionPoint,
                                                std::shared_ptr<SelectionPoint> &endSelectionPoint,
                                                std::shared_ptr<std::vector<Rect>> &selectionRects,
                                                std::optional<SelectionStatus> status,
                                                std::optional<bool> hasContent) const;

    /// Whether there is an ongoing selection.
    bool hasSelection() const
    {
        return status_ != SelectionStatus::NONE;
    }

    // Getters
    std::shared_ptr<SelectionPoint> startSelectionPoint() const
    {
        return startSelectionPoint_;
    }
    std::shared_ptr<SelectionPoint> endSelectionPoint() const
    {
        return endSelectionPoint_;
    }
    SelectionStatus status() const
    {
        return status_;
    }
    std::shared_ptr<std::vector<Rect>> selectionRects() const
    {
        return selectionRects_;
    }
    bool hasContent() const
    {
        return hasContent_;
    }

    bool operator==(const SelectionGeometry &other) const;

    struct Hash {
        size_t operator()(const SelectionGeometry &geometry) const;
    };

private:
    /// The geometry information at the selection start.
    ///
    /// This information is used for drawing mobile selection controls. The
    /// [SelectionPoint.localPosition] of the selection start is typically at the
    /// start of the selection highlight at where the start selection handle
    /// should be drawn.
    ///
    /// The [SelectionPoint.handleType] should be [TextSelectionHandleType.left]
    /// for forward selection or [TextSelectionHandleType.right] for backward
    /// selection in most cases.
    ///
    /// Can be null if the selection start is offstage, for example, when the
    /// selection is outside of the viewport or is kept alive by a scrollable.
    std::shared_ptr<SelectionPoint> startSelectionPoint_;

    /// The geometry information at the selection end.
    ///
    /// This information is used for drawing mobile selection controls. The
    /// [SelectionPoint.localPosition] of the selection end is typically at the end
    /// of the selection highlight at where the end selection handle should be
    /// drawn.
    ///
    /// The [SelectionPoint.handleType] should be [TextSelectionHandleType.right]
    /// for forward selection or [TextSelectionHandleType.left] for backward
    /// selection in most cases.
    ///
    /// Can be null if the selection end is offstage, for example, when the
    /// selection is outside of the viewport or is kept alive by a scrollable.
    std::shared_ptr<SelectionPoint> endSelectionPoint_;

    /// The rects in the local coordinates of the containing [Selectable] that
    /// represent the selection if there is any.
    std::shared_ptr<std::vector<Rect>> selectionRects_;

    /// The status of ongoing selection in the [Selectable] or [SelectionHandler].
    SelectionStatus status_;

    /// Whether there is any selectable content in the [Selectable] or
    /// [SelectionHandler].
    bool hasContent_;
};

/// A utility class that provides useful methods for handling selection events.
class SelectionUtils {
public:
    /// Determines [SelectionResult] purely based on the target rectangle.
    ///
    /// This method returns [SelectionResult.end] if the `point` is inside the
    /// `targetRect`. Returns [SelectionResult.previous] if the `point` is
    /// considered to be lower than `targetRect` in screen order. Returns
    /// [SelectionResult.next] if the point is considered to be higher than
    /// `targetRect` in screen order.
    static SelectionResult getResultBasedOnRect(const Rect &targetRect, const Offset &point);

    /// Adjusts the dragging offset based on the target rect.
    ///
    /// This method moves the offsets to be within the target rect in case they are
    /// outside the rect.
    ///
    /// This is used in the case where a drag happens outside of the rectangle
    /// of a [Selectable].
    ///
    /// The logic works as the following:
    /// ![](https://flutter.github.io/assets-for-api-docs/assets/rendering/adjust_drag_offset.png)
    ///
    /// For points inside the rect:
    ///   Their effective locations are unchanged.
    ///
    /// For points in Area 1:
    ///   Move them to top-left of the rect if text direction is ltr, or top-right
    ///   if rtl.
    ///
    /// For points in Area 2:
    ///   Move them to bottom-right of the rect if text direction is ltr, or
    ///   bottom-left if rtl.
    static Offset adjustDragOffset(const Rect &targetRect,
                                   const Offset &point,
                                   TextDirection direction = TextDirection::LTR);
};

/// An abstract base class for selection events.
///
/// This should not be directly used. To handle a selection event, it should
/// be downcast to a specific subclass. One can use [type] to look up which
/// subclasses to downcast to.
///
/// See also:
/// * [SelectAllSelectionEvent], for events to select all contents.
/// * [ClearSelectionEvent], for events to clear selections.
/// * [SelectWordSelectionEvent], for events to select words at the locations.
/// * [SelectionEdgeUpdateEvent], for events to update selection edges.
/// * [SelectionEventType], for determining the subclass types.
class SelectionEvent {
public:
    explicit SelectionEvent(SelectionEventType type) : type(type) {}

    /// The type of this selection event.
    const SelectionEventType type;
};

/// Selects all selectable contents.
///
/// This event can be sent as the result of keyboard select-all, i.e.
/// ctrl + A, or cmd + A in macOS.
class SelectAllSelectionEvent : public SelectionEvent {
public:
    /// Creates a select all selection event.
    SelectAllSelectionEvent();
};

/// Clears the selection from the [Selectable] and removes any existing
/// highlight as if there is no selection at all.
class ClearSelectionEvent : public SelectionEvent {
public:
    /// Create a clear selection event.
    ClearSelectionEvent();
};

class SelectWordSelectionEvent : public SelectionEvent {
public:
    /// Creates a select word event at the [globalPosition].
    explicit SelectWordSelectionEvent(std::shared_ptr<Offset> globalPosition);

    /// The position in global coordinates to select word at.
    std::shared_ptr<Offset> globalPosition() const
    {
        return globalPosition_;
    }

private:
    std::shared_ptr<Offset> globalPosition_;
};

class SelectionEdgeUpdateEvent : public SelectionEvent {
public:
    /// Creates a selection start edge update event.
    ///
    /// The [globalPosition] contains the location of the selection start edge.
    ///
    /// The [granularity] contains the granularity which the selection edge should move by.
    /// This value defaults to [TextGranularity.character].
    /// Creates a selection end edge update event.
    ///
    /// The [globalPosition] contains the new location of the selection end edge.
    ///
    /// The [granularity] contains the granularity which the selection edge should move by.
    /// This value defaults to [TextGranularity.character].
    SelectionEdgeUpdateEvent(std::shared_ptr<Offset> globalPosition, TextGranularity granularity, bool isStart);

    /// The new location of the selection edge.
    std::shared_ptr<Offset> globalPosition() const
    {
        return globalPosition_;
    }

    /// The granularity for which the selection moves.
    ///
    /// Only [TextGranularity.character] and [TextGranularity.word] are currently supported.
    ///
    /// Defaults to [TextGranularity.character].
    TextGranularity granularity() const
    {
        return granularity_;
    }

private:
    std::shared_ptr<Offset> globalPosition_;
    const TextGranularity granularity_;
};

/// Extends the start or end of the selection by a given [TextGranularity].
///
/// To handle this event, move the associated selection edge, as dictated by
/// [isEnd], according to the [granularity].
class GranularlyExtendSelectionEvent : public SelectionEvent {
public:
    /// Creates a [GranularlyExtendSelectionEvent].
    GranularlyExtendSelectionEvent(bool forward, bool isEnd, TextGranularity granularity);

    /// Whether to extend the selection forward.
    bool forward() const
    {
        return forward_;
    }

    /// Whether this event is updating the end selection edge.
    bool isEnd() const
    {
        return isEnd_;
    }

    /// The granularity for which the selection extend.
    TextGranularity granularity() const
    {
        return granularity_;
    }

private:
    const bool forward_;
    const bool isEnd_;
    const TextGranularity granularity_;
};

/// Extends the current selection with respect to a [direction].
///
/// To handle this event, move the associated selection edge, as dictated by
/// [isEnd], according to the [direction].
///
/// The movements are always based on [dx]. The value is in
/// global coordinates and is the horizontal offset the selection edge should
/// move to when moving to across lines.
class DirectionallyExtendSelectionEvent : public SelectionEvent {
public:
    /// The horizontal offset the selection should move to.
    ///
    /// The offset is in global coordinates.
    double dx() const
    {
        return dx_;
    }

    /// Whether this event is updating the end selection edge.
    bool isEnd() const
    {
        return isEnd_;
    }

    /// The directional movement of this event.
    ///
    /// See also:
    ///  * [SelectionExtendDirection], which explains how to handle each enum.
    SelectionExtendDirection direction() const
    {
        return direction_;
    }

    /// Creates a DirectionallyExtendSelectionEvent.
    DirectionallyExtendSelectionEvent(double dx, bool isEnd, SelectionExtendDirection direction)
        : SelectionEvent(SelectionEventType::DIRECTIONALLYEXTENDSELECTION),
          dx_(dx),
          isEnd_(isEnd),
          direction_(direction)
    {
    }

    /// Makes a copy of this object with its property replaced with the new
    /// values.
    DirectionallyExtendSelectionEvent copyWith(std::optional<double> dx = std::nullopt,
                                               std::optional<bool> isEnd = std::nullopt,
                                               std::optional<SelectionExtendDirection> direction = std::nullopt) const;

private:
    double dx_;
    bool isEnd_;
    SelectionExtendDirection direction_;
};

/// The selected content in a [Selectable] or [SelectionHandler].
// TODO(chunhtai): Add more support for rich content.
// https://github.com/flutter/flutter/issues/104206.
class SelectedContent {
public:
    /// Creates a selected content object.
    ///
    /// Only supports plain text.
    explicit SelectedContent(const std::string &plainText) : plainText(plainText) {}

    /// The selected content in plain text format.
    const std::string plainText;
};

class SelectionHandler : public ValueListenable<SelectionGeometry> {
public:
    virtual ~SelectionHandler() = default;

    /// Marks this handler to be responsible for pushing [LeaderLayer]s for the
    /// selection handles.
    ///
    /// This handler is responsible for pushing the leader layers with the
    /// given layer links if they are not null. It is possible that only one layer
    /// is non-null if this handler is only responsible for pushing one layer
    /// link.
    ///
    /// The `startHandle` needs to be placed at the visual location of selection
    /// start, the `endHandle` needs to be placed at the visual location of selection
    /// end. Typically, the visual locations should be the same as
    /// [SelectionGeometry.startSelectionPoint] and
    /// [SelectionGeometry.endSelectionPoint].
    virtual void pushHandleLayers(std::shared_ptr<LayerLink> &startHandle, std::shared_ptr<LayerLink> &endHandle) = 0;

    /// Gets the selected content in this object.
    ///
    /// Return `null` if nothing is selected.
    virtual std::shared_ptr<SelectedContent> getSelectedContent() = 0;

    /// Handles the [SelectionEvent] sent to this object.
    ///
    /// The subclasses need to update their selections or delegate the
    /// [SelectionEvent]s to their subtrees.
    ///
    /// The `event`s are subclasses of [SelectionEvent]. Check
    /// [SelectionEvent.type] to determine what kinds of event are dispatched to
    /// this handler and handle them accordingly.
    ///
    /// See also:
    ///  * [SelectionEventType], which contains all of the possible types.
    virtual SelectionResult dispatchSelectionEvent(std::shared_ptr<SelectionEvent> &event) = 0;
};

/// A mixin that can be selected by users when under a [SelectionArea] widget.
///
/// This object receives selection events and the [value] must reflect the
/// current selection in this [Selectable]. The object must also notify its
/// listener if the [value] ever changes.
///
/// This object is responsible for drawing the selection highlight.
///
/// In order to receive the selection event, the mixer needs to register
/// itself to [SelectionRegistrar]s. Use
/// [SelectionContainer.maybeOf] to get the selection registrar, and
/// mix the [SelectionRegistrant] to subscribe to the [SelectionRegistrar]
/// automatically.
///
/// This mixin is typically mixed by [RenderObject]s. The [RenderObject.paint]
/// methods are responsible to push the [LayerLink]s provided to
/// [pushHandleLayers].
///
/// {@macro flutter.rendering.SelectionHandler}
///
/// See also:
///  * [SelectionArea], which provides an overview of selection system.
class Selectable : public SelectionHandler {
public:
    /// {@macro flutter.rendering.RenderObject.getTransformTo}
    virtual std::shared_ptr<Matrix4> getTransformTo(std::shared_ptr<RenderObject> &ancestor) = 0;

    /// The size of this [Selectable]
    virtual std::shared_ptr<Size> getSize() = 0;

    /// A list of [Rect]s that represent the bounding box of this [Selectable]
    /// in local coordinates.
    virtual std::shared_ptr<std::vector<Rect>>& getBoundingBoxes() = 0;

    /// Disposes resources held by the mixer
    virtual void dispose() {};

    virtual ~Selectable() = default;
};

/// A registrar that keeps track of [Selectable]s in the subtree.
///
/// A [Selectable] is only included in the [SelectableRegion] if they are
/// registered with a [SelectionRegistrar]. Once a [Selectable] is registered,
/// it will receive [SelectionEvent]s in
/// [SelectionHandler.dispatchSelectionEvent].
///
/// Use [SelectionContainer.maybeOf] to get the immediate [SelectionRegistrar]
/// in the ancestor chain above the build context.
///
/// See also:
///  * [SelectableRegion], which provides an overview of the selection system.
///  * [SelectionRegistrarScope], which hosts the [SelectionRegistrar] for the
///    subtree.
///  * [SelectionRegistrant], which auto registers the object with the mixin to
///    [SelectionRegistrar].
class SelectionRegistrar {
public:
    /// Adds the [selectable] into the registrar.
    ///
    /// A [Selectable] must register with the [SelectionRegistrar] in order to
    /// receive selection events.
    virtual void add(Selectable* selectable) = 0;

    /// Removes the [selectable] from the registrar.
    ///
    /// A [Selectable] must unregister itself if it is removed from the rendering
    /// tree.
    virtual void remove(Selectable* selectable) = 0;

    // Ensure proper cleanup for polymorphic classes
    virtual ~SelectionRegistrar() = default;
};

/// A mixin to auto-register the mixer to the [registrar].
///
/// To use this mixin, the mixer needs to set the [registrar] to the
/// [SelectionRegistrar] it wants to register to.
///
/// This mixin only registers the mixer with the [registrar] if the
/// [SelectionGeometry.hasContent] returned by the mixer is true.
class SelectionRegistrant : public Selectable {
public:
    virtual ~SelectionRegistrant() = default;

    /// The [SelectionRegistrar] the mixer will be or is registered to.
    ///
    /// This [Selectable] only registers the mixer if the
    /// [SelectionGeometry.hasContent] returned by the [Selectable] is true.
    std::shared_ptr<SelectionRegistrar> getRegistrar() const
    {
        return _registrar;
    }
    void setRegistrar(std::shared_ptr<SelectionRegistrar> &value);

    virtual void dispose() override;

private:
    void _updateSelectionRegistrarSubscription();
    void _removeSelectionRegistrarSubscription();

    std::shared_ptr<SelectionRegistrar> _registrar = nullptr;
    bool _subscribedToSelectionRegistrar = false;

    // FIXME: Using std::function may introduce slight performance overhead for
    // frequent listener updates. Consider using fast delegates if performance
    // becomes critical.
    std::function<void()> _updateSelectionRegistrarSubscriptionCallback = [this]() {
        this->_updateSelectionRegistrarSubscription();
    };
};

} // namespace keels