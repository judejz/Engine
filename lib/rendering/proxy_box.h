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

    void setupParentData(const std::shared_ptr<RenderObject>& child) override {
        // We don't actually use the offset argument in BoxParentData, so let's avoid allocating it at all.
        if (child->parentData == nullptr) {
            child->parentData = std::make_shared<ParentData>();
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
        // [TODO] constraints ?
        // if (_child) {
        //     _child->layout(this->constraints, true); // parentUsesSize: true
        //     this->size = _child->size;
        // } else {
        //     this->size = computeSizeForNoChild(this->constraints);
        // }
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
        DecorationPosition position = DecorationPosition::background,
        ImageConfiguration configuration = ImageConfiguration(),
        std::shared_ptr<RenderBox> child = nullptr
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
    
}  // namespace keels

#endif // FLUTTER_LIB_RENDERING_PROXY_BOX_H