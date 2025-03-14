#ifndef FLUTTER_LIB_RENDERING_PROXY_BOX_H
#define FLUTTER_LIB_RENDERING_PROXY_BOX_H

#include <cstdint>
#include <vector>
#include <string>
#include <memory>
#include <optional>
#include <unordered_map>
#include <unordered_set>
#include "flutter/lib/gestures/drag_details.h"
#include "flutter/lib/gestures/events.h"
#include "flutter/lib/gestures/long_press.h"
#include "flutter/lib/gestures/tap.h"
#include "flutter/lib/painting/decoration.h"
#include "flutter/lib/painting/imageProvider.h"
#include "flutter/lib/rendering/box.h"
#include "flutter/lib/rendering/object.h"
#include "flutter/lib/ui/semantics.h"
#include "flutter/lib/semantics/semantics.h"
#include "flutter/lib/services/text_editing.h"

namespace keels {

/// Implementation of [RenderProxyBox].
///
/// Use this mixin in situations where the proxying behavior
/// of [RenderProxyBox] is desired but inheriting from [RenderProxyBox] is
/// impractical (e.g. because you want to inherit from a different class).
///
/// If a class already inherits from [RenderProxyBox] and also uses this mixin,
/// you can safely delete the use of the mixin.
template<typename SuperClass, typename T>
class RenderProxyBoxMixin : public SuperClass {
// TODO: on RenderObjectWithChildMixin
static_assert(std::is_base_of_v<RenderBox, SuperClass>);
public:
    // using RenderBox::RenderBox;
    // using RenderObjectWithChildMixin<T>::_child;

    ~RenderProxyBoxMixin() override = default;

    void setupParentData(RenderObject& child) override {
        // We don't actually use the offset argument in BoxParentData, so let's avoid allocating it at all.
        if (child.parentData == nullptr) {
            child.parentData = std::make_shared<ParentData>();
        }
    }

    double computeMinIntrinsicWidth(double height) override {
        return this->_child ? this->_child->getMinIntrinsicWidth(height) : 0.0;
    }

    double computeMaxIntrinsicWidth(double height) override {
        return this->_child ? this->_child->getMaxIntrinsicWidth(height) : 0.0;
    }

    double computeMinIntrinsicHeight(double width) override {
        return this->_child ? this->_child->getMinIntrinsicHeight(width) : 0.0;
    }

    double computeMaxIntrinsicHeight(double width) override {
        return this->_child ? this->_child->getMaxIntrinsicHeight(width) : 0.0;
    }

    std::optional<double> computeDistanceToActualBaseline(TextBaseline baseline) override {
        if (this->_child) {
            return this->_child->getDistanceToActualBaseline(baseline);
        }

        return RenderBox::computeDistanceToActualBaseline(baseline);
    }

    void paint(PaintingContext& context, const Offset& offset) override {
        if (this->_child) {
            RenderBox& ref = *(this->_child);
            context.paintChild(ref, offset);
        }
    }


protected:
    Size computeDryLayout(const Constraints& constraints) override {
        // make sure your constraints is type of BoxConstraints
        const BoxConstraints& boxRef = static_cast<const BoxConstraints&>(constraints);
        if (this->_child) {
            return this->_child->getDryLayout(boxRef);
        }
        return computeSizeForNoChild(boxRef);
    }

    Size _computeDryLayout(const BoxConstraints& constraints) {
        return computeDryLayout(constraints);
    }

    void performLayout() override {
        auto& child = this->getChild();
        auto constrains = this->constraints();
        if (child) {
            child->layout(constrains, true); // parentUsesSize: true
            // this->size = _child->size;
            this->setSize(child->getSize());
        } else {
            // this->size = computeSizeForNoChild(this->constraints);
            assert(constrains);
            auto boxConstrains = std::static_pointer_cast<const BoxConstraints>(constrains);
            this->setSize(computeSizeForNoChild(*boxConstrains));
        }
    }

    virtual Size computeSizeForNoChild(const BoxConstraints& constraints) {
        return constraints.smallest();
    }

    bool hitTestChildren(BoxHitTestResult& result, const Offset& position) override {
        if (this->_child) {
            return this->_child->hitTest(result, position);
        }
        return false;
    }

    void applyPaintTransform(const RenderObject& _child, Matrix4& transform) override {
        // No-op by default
    }
};

/// A base class for render boxes that resemble their children.
///
/// A proxy box has a single child and mimics all the properties of that
/// child by calling through to the child for each function in the render box
/// protocol. For example, a proxy box determines its size by asking its child
/// to layout with the same constraints and then matching the size.
///
/// A proxy box isn't useful on its own because you might as well just replace
/// the proxy box with its child. However, RenderProxyBox is a useful base class
/// for render objects that wish to mimic most, but not all, of the properties
/// of their child.
///
/// See also:
///
///  * [RenderProxySliver], a base class for render slivers that resemble their
///    children.
class RenderProxyBox : public RenderProxyBoxMixin<RenderObjectWithChildMixin<RenderBox, RenderBox>, RenderBox> {
public:
    /// Proxy render boxes are rarely created directly because they proxy
    /// the render box protocol to [child]. Instead, consider using one of the
    /// subclasses.
    explicit RenderProxyBox(std::shared_ptr<RenderBox> child = nullptr) {
        setChild(std::move(child));
    }
};

/// Add annotations to the [SemanticsNode] for this subtree.
class RenderSemanticsAnnotations : public RenderProxyBox {
public:
    /// Creates a render object that attaches a semantic annotation.
    ///
    /// If the [SemanticsProperties.attributedLabel] is not null, the [textDirection] must also not be null.
    RenderSemanticsAnnotations(
        std::shared_ptr<RenderBox> &child,
        std::shared_ptr<SemanticsProperties> &properties,
        bool container = false,
        bool explicitChildNodes = false,
        bool excludeSemantics = false,
        bool blockUserActions = false,
        TextDirection textDirection = TextDirection::UNSET
    );

    /// All of the [SemanticsProperties] for this [RenderSemanticsAnnotations].
    const std::shared_ptr<SemanticsProperties>& getProperties() const { return _properties; }
    void setProperties(std::shared_ptr<SemanticsProperties>& value);

    /// If 'container' is true, this [RenderObject] will introduce a new
    /// node in the semantics tree. Otherwise, the semantics will be
    /// merged with the semantics of any ancestors.
    ///
    /// Whether descendants of this [RenderObject] can add their semantic information
    /// to the [SemanticsNode] introduced by this configuration is controlled by
    /// [explicitChildNodes].
    bool getContainer() const { return _container; }
    void setContainer(bool value);

    /// Whether descendants of this [RenderObject] are allowed to add semantic
    /// information to the [SemanticsNode] annotated by this widget.
    ///
    /// When set to false descendants are allowed to annotate [SemanticsNode]s of
    /// their parent with the semantic information they want to contribute to the
    /// semantic tree.
    /// When set to true the only way for descendants to contribute semantic
    /// information to the semantic tree is to introduce new explicit
    /// [SemanticsNode]s to the tree.
    ///
    /// This setting is often used in combination with
    /// [SemanticsConfiguration.isSemanticBoundary] to create semantic boundaries
    /// that are either writable or not for children.
    bool getExplicitChildNodes() const { return _explicitChildNodes; }
    void setExplicitChildNodes(bool value);

    /// Whether descendants of this [RenderObject] should have their semantic
    /// information ignored.
    ///
    /// When this flag is set to true, all child semantics nodes are ignored.
    /// This can be used as a convenience for cases where a child is wrapped in
    /// an [ExcludeSemantics] widget and then another [Semantics] widget.
    bool getExcludeSemantics() const { return _excludeSemantics; }
    void setExcludeSemantics(bool value);

    /// Whether to block user interactions for the semantics subtree.
    ///
    /// Setting this true prevents user from activating pointer related
    /// [SemanticsAction]s, such as [SemanticsAction.tap] or
    /// [SemanticsAction.longPress].
    bool getBlockUserActions() const { return _blockUserActions; }
    void setBlockUserActions(bool value);

    /// If non-null, sets the [SemanticsNode.textDirection] semantic to the given
    /// value.
    ///
    /// This must not be null if [SemanticsProperties.attributedLabel],
    /// [SemanticsProperties.attributedHint],
    /// [SemanticsProperties.attributedValue],
    /// [SemanticsProperties.attributedIncreasedValue], or
    /// [SemanticsProperties.attributedDecreasedValue] are not null.
    TextDirection getTextDirection() { return _textDirection; }
    void setTextDirection(TextDirection value);

    void visitChildrenForSemantics(RenderObjectVisitor visitor) override;

    void describeSemanticsConfiguration(SemanticsConfiguration& config) override;

private:
    void _updateAttributedFields(const SemanticsProperties& properties);

    std::shared_ptr<AttributedString> _effectiveAttributedLabel(const SemanticsProperties& value);
    std::shared_ptr<AttributedString> _effectiveAttributedValue(const SemanticsProperties& value);
    std::shared_ptr<AttributedString> _effectiveAttributedIncreasedValue(const SemanticsProperties& value);
    std::shared_ptr<AttributedString> _effectiveAttributedDecreasedValue(const SemanticsProperties& value);
    std::shared_ptr<AttributedString> _effectiveAttributedHint(const SemanticsProperties& value);

    std::shared_ptr<AttributedString> _attributedLabel;
    std::shared_ptr<AttributedString> _attributedValue;
    std::shared_ptr<AttributedString> _attributedIncreasedValue;
    std::shared_ptr<AttributedString> _attributedDecreasedValue;
    std::shared_ptr<AttributedString> _attributedHint;

    void _performTap();
    void _performLongPress();
    void _performDismiss();
    void _performScrollLeft();
    void _performScrollRight();
    void _performScrollUp();
    void _performScrollDown();
    void _performIncrease();
    void _performDecrease();
    void _performCopy();
    void _performCut();
    void _performPaste();
    void _performMoveCursorForwardByCharacter(bool extendSelection);
    void _performMoveCursorBackwardByCharacter(bool extendSelection);
    void _performMoveCursorForwardByWord(bool extendSelection);
    void _performMoveCursorBackwardByWord(bool extendSelection);
    void _performSetSelection(const TextSelection &selection);
    void _performSetText(const std::string &text);
    void _performDidGainAccessibilityFocus();
    void _performDidLoseAccessibilityFocus();

    bool _container;
    bool _explicitChildNodes;
    bool _excludeSemantics;
    bool _blockUserActions;
    TextDirection _textDirection;
    std::shared_ptr<SemanticsProperties> _properties;
};

enum class DecorationPosition : uint8_t {
  /// Paint the box decoration behind the children.
  background,

  /// Paint the box decoration in front of the children.
  foreground,
};

/// Paints a [Decoration] either before or after its child paints.
class RenderDecoratedBox : public RenderProxyBox {
public:
    // Constructor
    RenderDecoratedBox(
        std::shared_ptr<Decoration> decoration,
        std::shared_ptr<RenderBox> child = nullptr,
        DecorationPosition position = DecorationPosition::background,
        ImageConfiguration configuration = ImageConfiguration()
    );

    // Destructor
    ~RenderDecoratedBox();

    // Getters and setters
    Decoration* getDecoration() const;
    void setDecoration(std::shared_ptr<Decoration> decoration);

    DecorationPosition getPosition() const;
    void setPosition(DecorationPosition position);

    ImageConfiguration getConfiguration() const;
    void setConfiguration(ImageConfiguration configuration);

    // Override methods from RenderBox
    void detach() override;
    void dispose() override;
    bool hitTestSelf(const Offset& position) override;
    void paint(PaintingContext& context, const Offset& offset) override;
    void debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) override;

private:
    std::shared_ptr<Decoration> _decoration;
    DecorationPosition _position;
    ImageConfiguration _configuration;
    std::shared_ptr<BoxPainter> _painter;

    void markNeedsPaint();
};

class RenderConstrainedBox : public RenderProxyBox {
public:
    RenderConstrainedBox(
        std::shared_ptr<RenderBox> child = nullptr,
        BoxConstraints additionalConstraints = BoxConstraints()
    );

    BoxConstraints getAdditionalConstraints() const;
    void setAdditionalConstraints(BoxConstraints value);

    double computeMinIntrinsicWidth(double height) override;
    double computeMaxIntrinsicWidth(double height) override;
    double computeMinIntrinsicHeight(double width) override;
    double computeMaxIntrinsicHeight(double width) override;

    void performLayout() override;
    Size computeDryLayout(const Constraints& constraints) override;
    Size _computeDryLayout(const BoxConstraints& constraints);

    void debugPaintSize(PaintingContext& context, const Offset& offset);
    void debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) override;

private:
    BoxConstraints _additionalConstraints;
    bool debugPaintSizeHelper(PaintingContext& context, const Offset& offset);
};

// How to behave during hit tests.
enum class HitTestBehavior {
    // Targets that defer to their children receive events within their bounds
    // only if one of their children is hit by the hit test.
    DeferToChild,
  
    // Opaque targets can be hit by hit tests, causing them to both receive
    // events within their bounds and prevent targets visually behind them from
    // also receiving events.
    Opaque,
  
    // Translucent targets both receive events within their bounds and permit
    // targets visually behind them to also receive events.
    Translucent,
};
  
// A RenderProxyBox subclass that allows you to customize the hit-testing behavior.
class RenderProxyBoxWithHitTestBehavior : public RenderProxyBox {
public:
    RenderProxyBoxWithHitTestBehavior(
        HitTestBehavior behavior = HitTestBehavior::DeferToChild,
        std::shared_ptr<RenderBox> child = nullptr
    ) : RenderProxyBox(child), behavior(behavior) {}
    ~RenderProxyBoxWithHitTestBehavior() {}
    
    bool hitTest(BoxHitTestResult& result, const Offset& position) override;
    bool hitTestSelf(const Offset& position) override;
    void debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) override;
private:
    HitTestBehavior behavior;
};

// Listens for the specified gestures from the semantics server (e.g.an accessibility tool).
class RenderSemanticsGestureHandler : public RenderProxyBoxWithHitTestBehavior {
public:
     RenderSemanticsGestureHandler(
        std::shared_ptr<RenderBox> child = nullptr,
        GestureTapCallback* onTap = nullptr,
        GestureLongPressCallback* onLongPress = nullptr,
        GestureDragUpdateCallback* onHorizontalDragUpdate = nullptr,
        GestureDragUpdateCallback* onVerticalDragUpdate = nullptr,
        double scrollFactor = 0.8,
        HitTestBehavior behavior = HitTestBehavior::DeferToChild
    ) : RenderProxyBoxWithHitTestBehavior(behavior, child),
        onTap(onTap),
        onLongPress(onLongPress),
        onHorizontalDragUpdate(onHorizontalDragUpdate),
        onVerticalDragUpdate(onVerticalDragUpdate),
        scrollFactor(scrollFactor) {
        assert(scrollFactor != 0);
    }

    const std::unordered_set<std::shared_ptr<SemanticsAction>>& getValidActions() const;
    void setValidActions(const std::unordered_set<std::shared_ptr<SemanticsAction>>& value);

    // Called when the user taps on the render object.
    GestureTapCallback* getOnTap() const;
    void setOnTap(GestureTapCallback* value);

    // Called when the user presses on the render object for a long period of time.
    GestureLongPressCallback* getOnLongPress() const;
    void setOnLongPress(GestureLongPressCallback* value);

    // Called when the user scrolls to the left or to the right.
    GestureDragUpdateCallback* getOnHorizontalDragUpdate() const;
    void setOnHorizontalDragUpdate(GestureDragUpdateCallback* value);

    // Called when the user scrolls up or down.
    GestureDragUpdateCallback* getOnVerticalDragUpdate() const;
    void setOnVerticalDragUpdate(GestureDragUpdateCallback* value);

    // The fraction of the dimension of this render box to use when scrolling. 
    // For example, if this is 0.8 and the box is 200 pixels wide, then when a left-scroll action is 
    // received from the accessibility system, it will translate into a 160 pixel leftwards drag.
    void describeSemanticsConfiguration(SemanticsConfiguration& config) override;
    void debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) override;

private:
    std::unordered_set<std::shared_ptr<SemanticsAction>> validActions;
    GestureTapCallback* onTap = nullptr;
    GestureLongPressCallback* onLongPress = nullptr;
    GestureDragUpdateCallback* onHorizontalDragUpdate = nullptr;
    GestureDragUpdateCallback* onVerticalDragUpdate = nullptr;
    double scrollFactor;
    bool isValidAction(SemanticsAction action) const;
    void performSemanticScrollLeft();
    void performSemanticScrollRight();
    void performSemanticScrollUp();
    void performSemanticScrollDown();
};

/// Calls callbacks in response to common pointer events.
class RenderPointerListener : public RenderProxyBoxWithHitTestBehavior {
public:
    RenderPointerListener(
        std::function<void(const PointerDownEvent&)> onPointerDown = nullptr,
        std::function<void(const PointerMoveEvent&)> onPointerMove = nullptr,
        std::function<void(const PointerUpEvent&)> onPointerUp = nullptr,
        std::function<void(const PointerHoverEvent&)> onPointerHover = nullptr,
        std::function<void(const PointerCancelEvent&)> onPointerCancel = nullptr,
        std::function<void(const PointerPanZoomStartEvent&)> onPointerPanZoomStart = nullptr,
        std::function<void(const PointerPanZoomUpdateEvent&)> onPointerPanZoomUpdate = nullptr,
        std::function<void(const PointerPanZoomEndEvent&)> onPointerPanZoomEnd = nullptr,
        std::function<void(const PointerSignalEvent&)> onPointerSignal = nullptr,
        HitTestBehavior behavior = HitTestBehavior::DeferToChild,
        std::shared_ptr<RenderBox> child = nullptr
    ) : RenderProxyBoxWithHitTestBehavior(behavior, child),
        onPointerDown(onPointerDown),
        onPointerMove(onPointerMove),
        onPointerUp(onPointerUp),
        onPointerHover(onPointerHover),
        onPointerCancel(onPointerCancel),
        onPointerPanZoomStart(onPointerPanZoomStart),
        onPointerPanZoomUpdate(onPointerPanZoomUpdate),
        onPointerPanZoomEnd(onPointerPanZoomEnd),
        onPointerSignal(onPointerSignal) {}

    /// Called when a pointer comes into contact with the screen (for touch
    /// pointers), or has its button pressed (for mouse pointers) at this widget's
    /// location.
    std::function<void(const PointerDownEvent&)> onPointerDown;

    /// Called when a pointer that triggered an [onPointerDown] changes position.
    std::function<void(const PointerMoveEvent&)> onPointerMove;

    /// Called when a pointer that triggered an [onPointerDown] is no longer in
    /// contact with the screen.
    std::function<void(const PointerUpEvent&)> onPointerUp;

    /// Called when a pointer that has not an [onPointerDown] changes position.
    std::function<void(const PointerHoverEvent&)> onPointerHover;

    /// Called when the input from a pointer that triggered an [onPointerDown] is
    /// no longer directed towards this receiver.
    std::function<void(const PointerCancelEvent&)> onPointerCancel;

    /// Called when a pan/zoom begins such as from a trackpad gesture.
    std::function<void(const PointerPanZoomStartEvent&)> onPointerPanZoomStart;

    /// Called when a pan/zoom is updated.
    std::function<void(const PointerPanZoomUpdateEvent&)> onPointerPanZoomUpdate;

    /// Called when a pan/zoom finishes.
    std::function<void(const PointerPanZoomEndEvent&)> onPointerPanZoomEnd;

    /// Called when a pointer signal occurs over this object.
    std::function<void(const PointerSignalEvent&)> onPointerSignal;

    /// Computes the size for this render object when it has no child.
    Size computeSizeForNoChild(const BoxConstraints& constraints) override {
        return constraints.biggest();
    };

    /// Handles pointer events.
    void handleEvent(std::shared_ptr<PointerEvent> event, const HitTestEntry<HitTestTarget>& entry) override;
    
    /// Fills the diagnostic properties for debugging.
    void debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) override;
};
    
/// A render object that is invisible during hit testing.
///
/// When [ignoring] is true, this render object (and its subtree) is invisible
/// to hit testing. It still consumes space during layout and paints its child
/// as usual. It just cannot be the target of located events, because its render
/// object returns false from [hitTest].
///
/// ## Semantics
///
/// Using this class may also affect how the semantics subtree underneath is
/// collected.
///
/// {@macro flutter.widgets.IgnorePointer.semantics}
///
/// {@macro flutter.widgets.IgnorePointer.ignoringSemantics}
///
/// See also:
///
///  * [RenderAbsorbPointer], which takes the pointer events but prevents any
///    nodes in the subtree from seeing them.
class RenderIgnorePointer : public RenderProxyBox {
public:
    /// Creates a render object that is invisible to hit testing.
    RenderIgnorePointer(
        std::shared_ptr<RenderBox> child = nullptr,
        bool ignoring = true,
        std::optional<bool> ignoringSemantics = std::nullopt
    );

    /// Whether this render object is ignored during hit testing.
    ///
    /// Regardless of whether this render object is ignored during hit testing, it
    /// will still consume space during layout and be visible during painting.
    ///
    /// {@macro flutter.widgets.IgnorePointer.semantics}
    bool getIgnoring() const;
    void setIgnoring(bool value);

    /// Whether the semantics of this render object is ignored when compiling the semantics tree.
    ///
    /// {@macro flutter.widgets.IgnorePointer.ignoringSemantics}
    ///
    /// See [SemanticsNode] for additional information about the semantics tree.
    std::optional<bool> getIgnoringSemantics() const;
    void setIgnoringSemantics(std::optional<bool> value);

    bool hitTest(BoxHitTestResult& result, const Offset& position) override;
    void visitChildrenForSemantics(RenderObjectVisitor visitor) override;
    void describeSemanticsConfiguration(SemanticsConfiguration& config) override;
    void debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) override;

private:
    bool _ignoring;
    std::optional<bool> _ignoringSemantics;
};
}  // namespace keels

#endif // FLUTTER_LIB_RENDERING_PROXY_BOX_H