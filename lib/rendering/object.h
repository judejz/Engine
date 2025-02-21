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
#include <vector>
#include <set>
#include "external.h"
#include "layer.h"
#include "../base/matrix4.h"
#include "../base/geometry.h"
// #include "flutter/lib/ui/painting/canvas.h"
// #include "flutter/lib/ui/painting/picture_recorder.h"
// #include "flutter/lib/ui/painting/color_filter.h"
#include "flutter/lib/gestures/events.h"
#include "flutter/lib/gestures/hit_test.h"

namespace keels {

constexpr bool kFlutterMemoryAllocationsEnabled = false;
constexpr bool debugPrintMarkNeedsLayoutStacks = false;


class Constraints {
public:
    // Constructor
    Constraints() = default;

    // Virtual destructor for proper cleanup in derived classes
    virtual ~Constraints() = default;

    // Whether there is exactly one size possible given these constraints
    bool isTight() const { return tight_; };

    // Whether the constraint is expressed in a consistent manner
    bool isNormalized() const { return normalized_; };

    // Asserts that the constraints are valid
    virtual bool debugAssertIsValid(
        bool isAppliedConstraint = false,
        const std::function<void()>& informationCollector = nullptr
    ) const {
        assert(isNormalized());
        return isNormalized();
    }
private:
    bool tight_ = false;
    bool normalized_ = false;
};

class RenderObject;     // 建议后续包含RenderObject.h 
 
/// Signature for a function that is called for each [RenderObject].
///
/// Used by [RenderObject.visitChildren] and [RenderObject.visitChildrenForSemantics].
using RenderObjectVisitor = std::function<void(RenderObject*)>;

/// Signature for a function that is called during layout.
///
/// Used by [RenderObject.invokeLayoutCallback].
template<typename T>
struct LayoutCallbackType {
    static_assert(std::is_base_of<Constraints, T>::value,
                  "Template parameter T must derive from Constraints");
    using type = std::function<void(const T&)>;
};
 
template<typename T>
using LayoutCallback = typename LayoutCallbackType<T>::type;

using VoidCallback = std::function<void()>;

/// A place to paint.
///
/// Rather than holding a canvas directly, [RenderObject]s paint using a painting
/// context. The painting context has a [Canvas], which receives the
/// individual draw operations, and also has functions for painting child
/// render objects.
///
/// When painting a child render object, the canvas held by the painting context
/// can change because the draw operations issued before and after painting the
/// child might be recorded in separate compositing layers. For this reason, do
/// not hold a reference to the canvas across operations that might paint
/// child render objects.
///
/// New [PaintingContext] objects are created automatically when using
/// [PaintingContext.repaintCompositedChild] and [pushLayer].
class PaintingContext : public ClipContextMock {
public:
    using PaintingContextCallback = std::function<void(PaintingContext& context, const Offset& offset)>;

    /// Creates a painting context.
    ///
    /// Typically only called by [PaintingContext.repaintCompositedChild]
    /// and [pushLayer].
    PaintingContext(std::shared_ptr<ContainerLayer> containerLayer, const Rect& estimatedBounds);

    /// Repaint the given render object.
    static void repaintCompositedChild(RenderObject& child, bool debugAlsoPaintedParent = false);

    /// Update the composited layer of [child] without repainting its children.
    static void updateLayerProperties(RenderObject& child);

    static void debugInstrumentRepaintCompositedChild(RenderObject& child, bool debugAlsoPaintedParent, std::shared_ptr<PaintingContext> customContext);

    /// Paint a child [RenderObject].
    void paintChild(RenderObject& child, const Offset& offset);

    /// Adds a layer to the recording requiring that the recording is already
    /// stopped.
    void appendLayer(std::shared_ptr<Layer> layer);

    bool isRecording();

    /// Stop recording to a canvas if recording has started.
    void stopRecordingIfNeeded();

    /// The canvas on which to paint.
    ///
    /// The current canvas can change whenever you paint a child using this
    /// context, which means it's fragile to hold a reference to the canvas
    /// returned by this getter.
    flutter::Canvas& getCanvas();

    /// Hints that the painting in the current layer is complex and would benefit
    /// from caching.
    void setIsComplexHint();

    /// Hints that the painting in the current layer is likely to change next frame.
    void setWillChangeHint();

    /// Adds a composited leaf layer to the recording.
    void addLayer(std::shared_ptr<Layer> layer);

    /// Appends the given layer to the recording, and calls the `painter` callback
    /// with that layer, providing the `childPaintBounds` as the estimated paint
    /// bounds of the child. The `childPaintBounds` can be used for debugging but
    /// have no effect on painting.
    ///
    /// The given layer must be an unattached orphan. (Providing a newly created
    /// object, rather than reusing an existing layer, satisfies that
    /// requirement.)
    ///
    /// {@template flutter.rendering.PaintingContext.pushLayer.offset}
    /// The `offset` is the offset to pass to the `painter`. In particular, it is
    /// not an offset applied to the layer itself. Layers conceptually by default
    /// have no position or size, though they can transform their contents. For
    /// example, an [OffsetLayer] applies an offset to its children.
    /// {@endtemplate}
    ///
    /// If the `childPaintBounds` are not specified then the current layer's paint
    /// bounds are used. This is appropriate if the child layer does not apply any
    /// transformation or clipping to its contents. The `childPaintBounds`, if
    /// specified, must be in the coordinate system of the new layer (i.e. as seen
    /// by its children after it applies whatever transform to its contents), and
    /// should not go outside the current layer's paint bounds.
    ///
    /// See also:
    ///
    ///  * [addLayer], for pushing a layer without painting further contents
    ///    within it.
    void pushLayer(
        std::shared_ptr<ContainerLayer> childLayer,
        PaintingContextCallback painter,
        const Offset& offset,
        Rect* childPaintBounds = nullptr
    );

    /// Creates a painting context configured to paint into [childLayer].
    ///
    /// The `bounds` are estimated paint bounds for debugging purposes.
    std::shared_ptr<PaintingContext> createChildContext(
        std::shared_ptr<ContainerLayer> childLayer,
        const Rect& bounds
    );

    /// Clip further painting using a rectangle.
    std::shared_ptr<ClipRectLayer> pushClipRect(bool needsCompositing, const Offset& offset, const Rect& clipRect, PaintingContextCallback painter, Clip clipBehavior = Clip::HardEdge, std::shared_ptr<ClipRectLayer> oldLayer = nullptr);
  
    /// Clip further painting using a rounded rectangle.
    std::shared_ptr<ClipRRectLayer> pushClipRRect(bool needsCompositing, const Offset& offset, const Rect& bounds, const RRect& clipRRect, PaintingContextCallback painter, Clip clipBehavior = Clip::AntiAlias, std::shared_ptr<ClipRRectLayer> oldLayer = nullptr);
    
    /// Clip further painting using a path.
    std::shared_ptr<ClipPathLayer> pushClipPath(bool needsCompositing, const Offset& offset, const Rect& bounds, Path& clipPath, PaintingContextCallback painter, Clip clipBehavior = Clip::AntiAlias, std::shared_ptr<ClipPathLayer> oldLayer = nullptr);

    /// Blend further painting with a color filter.
    std::shared_ptr<ColorFilterLayer> pushColorFilter(const Offset& offset, std::shared_ptr<ColorFilter> colorFilter, PaintingContextCallback painter, std::shared_ptr<ColorFilterLayer> oldLayer = nullptr);

    /// Transform further painting using a matrix.
    std::shared_ptr<TransformLayer> pushTransform(bool needsCompositing, const Offset& offset, const Matrix4& transform, PaintingContextCallback painter, std::shared_ptr<TransformLayer> oldLayer = nullptr);

    /// Blend further painting with an alpha value.
    std::shared_ptr<OpacityLayer> pushOpacity(const Offset& offset, int alpha, PaintingContextCallback painter, std::shared_ptr<OpacityLayer> oldLayer = nullptr);
    
    /// tostring.
    std::string toString() const;

private:
    std::shared_ptr<ContainerLayer> _containerLayer;
    Rect _estimatedBounds;
    std::shared_ptr<PictureLayer> _currentLayer;
    std::shared_ptr<flutter::PictureRecorder> _recorder;
    std::shared_ptr<flutter::Canvas> _canvas;
    bool _isRecording = false;

    void _startRecording();
    void _compositeChild(RenderObject& child, const Offset& offset);
    static void _repaintCompositedChild(RenderObject& child, bool debugAlsoPaintedParent, std::shared_ptr<PaintingContext> childContext = nullptr);
};

class PipelineManifold {
public:
    virtual ~PipelineManifold() = default;
    virtual void requestVisualUpdate() = 0;
    virtual bool getSemanticsEnabled() const = 0;
};

class PipelineOwner {
public:
    PipelineOwner() {}
    PipelineOwner(std::function<void()> onSemanticsUpdate) : onSemanticsUpdate_(onSemanticsUpdate) {}

    void setRootNode(RenderObject* node) {
        _rootNode = node;
    }
    void onSemanticsUpdate() {
        if (onSemanticsUpdate_) {
            onSemanticsUpdate_();
        }
    }
    void flushLayout() {
        // TODO
    }
    void flushCompositingBits() {
        // TODO
    }
    void flushPaint() {
        // TODO
    }
    void flushSemantics() {
        // TODO
    }
    void attach(PipelineManifold* manifold) {
        // TODO
        _manifold = manifold;
    }
    void _didDisposeSemanticsHandle() {

    }
    void _enableMutationsToDirtySubtrees() {

    }
    std::vector<RenderObject*> _nodesNeedingCompositingBitsUpdate;
    std::vector<RenderObject*> _nodesNeedingLayout;
    std::vector<RenderObject*> _nodesNeedingPaint;
    bool debugDoingLayout() { return _debugDoingLayout; }
    bool _debugDoingLayout = false;
    bool debugDoingPaint() { return _debugDoingLayout; }
    bool _debugDoingPaint = false;

    RenderObject* getRootNode() {
        return _rootNode;
    }


    std::set<RenderObject*> _nodesNeedingSemantics;

    bool _debugDoingSemantics = false;

    void requestVisualUpdate() {}

    SemanticsOwner* getSemanticsOwner() { return _semanticsOwner; }
    SemanticsOwner* _semanticsOwner = nullptr;
private:
    std::function<void()> onSemanticsUpdate_;
    RenderObject* _rootNode;
    PipelineManifold* _manifold;
};

class _LocalSemanticsHandle { 
public: 
    /** 
     * Constructs a _LocalSemanticsHandle with the given owner and listener. 
     * 
     * TODO(polina-c): stop duplicating code across disposables 
     * https://github.com/flutter/flutter/issues/137435  
     */ 
    _LocalSemanticsHandle(PipelineOwner* owner, VoidCallback listener); 
 
    /// The callback that will be notified when the semantics tree updates. 
    VoidCallback listener; 
 
    /** 
     * Disposes the _LocalSemanticsHandle and its associated resources. 
     * 
     * TODO(polina-c): stop duplicating code across disposables 
     * https://github.com/flutter/flutter/issues/137435  
     */ 
    void dispose(); 
 
private: 
    PipelineOwner* _owner; 
};

enum class ParentDataKind : uint8_t {
    OBJECT,
    BOX,
};

class ParentData {
public:
    virtual ~ParentData() = default;
    virtual ParentDataKind getParengDataKind() { return parentDataKind; }
    virtual std::string toString() const {
        return "<none>";
    }

protected:
    // [NOTE]: mustCallSuper
    virtual void detach() { }
    ParentDataKind parentDataKind = ParentDataKind::OBJECT;
};

static constexpr const char* _flutterRenderingLibrary = "flutter/rendering";

class RenderObject : public DiagnosticableTreeMixin, public HitTestTarget {
public:
    RenderObject();

    virtual ~RenderObject() = default;
    virtual void reassemble();

    /// Whether this has been disposed.
    ///
    /// If asserts are disabled, this property is always null.
    std::optional<bool> getDebugDisposed() const {
    #ifdef NDEBUG
        // If asserts are disabled (release mode), return nullopt
        return std::nullopt;
    #else
        // If asserts are enabled (debug mode), return _debugDisposed
        return _debugDisposed;
    #endif
        }
    void dispose();

    virtual void setupParentData(RenderObject* child);

    void redepthChild(RenderObject* child);

    virtual void adoptChild(RenderObject* child);

    virtual void dropChild(RenderObject* child);

    virtual void visitChildren(RenderObjectVisitor visitor) {}

    int64_t depth() const { return _depth; }
 
    RenderObject* getParent() const { return _parent; }
    
    PipelineOwner* getOwner() { return _owner; }

    bool attached() const { return _owner != nullptr; }

    virtual void attach(PipelineOwner* owner);

    virtual void detach();

    bool debugNeedsLayout();

    virtual void markNeedsLayout();

    void markParentNeedsLayout();

    void markNeedsLayoutForSizedByParentChange();

    void scheduleInitialLayout();

    void layout(std::shared_ptr<Constraints> constraints, bool parentUsesSize = false);

    virtual const Constraints& constraints() const {
        assert(_constraints != nullptr && "A RenderObject does not have any constraints before it has been laid out.");
        return *_constraints;
    }

    virtual bool sizedByParent() const { return false; }

    virtual void performLayout() = 0;
    virtual void performResize() = 0;

    bool needsCompositing() const {
        assert(!_needsCompositingBitsUpdate); // make sure we don't use this bit when it is dirty 
        return _needsCompositing;
    }

    std::string describeIdentity() const {
        // 获取对象的类型信息
        const std::string typeInfo = "RenderObject";
        // 获取对象的内存地址
        const void* address = this;

        // 将类型信息和内存地址组合成字符串
        std::ostringstream oss;
        oss << "Instance of '" << typeInfo << "' at " << address;
        return oss.str();
    }

    virtual void redepthChildren() { }

    struct FinallyGuard { 
        bool& flag; 
        explicit FinallyGuard(bool& f) : flag(f) {} 
        ~FinallyGuard() { flag = false; } 
    }; 

    template<typename T>
    void invokeLayoutCallback(std::function<void(const T&)> callback) { 
        assert(_debugMutationsLocked); 
        assert(_debugDoingThisLayout);
        assert(!_doingThisLayoutWithCallback); 
 
        _doingThisLayoutWithCallback = true; 
 
        FinallyGuard guard(_doingThisLayoutWithCallback); 

        const auto* p = dynamic_cast<const T*>(&constraints()); 
        assert(p != nullptr);
        assert(getOwner() != nullptr);
        getOwner()->_enableMutationsToDirtySubtrees([&]() { 
            callback(*p); 
        }); 
    }

    /// bool get isRepaintBoundary => false;
    virtual bool isRepaintBoundary() { return false; }

    /// void debugRegisterRepaintBoundaryPaint({ bool includedParent = true, bool includedChild = false }) { }
    virtual void debugRegisterRepaintBoundaryPaint(bool includedParent = true, bool includedChild = false) {
        // 空实现保持Dart代码行为
    }

    // [TODO]
    /// @protected ContainerLayer? get layer {
    ///   assert(!isRepaintBoundary || _layerHandle.layer == null || _layerHandle.layer is OffsetLayer);
    ///   return _layerHandle.layer;
    /// }
    // ContainerLayer* layer() const {
    //     assert(!isRepaintBoundary() || 
    //         !_layerHandle.getLayer() || 
    //         dynamic_cast<OffsetLayer*>(_layerHandle.getLayer()) && 
    //         "Layer type mismatch for repaint boundary");
    //     return _layerHandle.getLayer();
    // }

    // /// @protected set layer(ContainerLayer? newLayer) {
    // void layer(ContainerLayer* newLayer) {
    //     assert(!isRepaintBoundary() &&
    //         "Attempted to set a layer to a repaint boundary render object.\n"
    //         "The framework creates and assigns an OffsetLayer to a repaint "
    //         "boundary automatically.");

    //     _layerHandle.setLayer(newLayer);
    // }

    // /// ContainerLayer? get debugLayer {
    // ContainerLayer* debugLayer() const {
    //     ContainerLayer* result = nullptr;
    //     #ifndef NDEBUG
    //         result = _layerHandle.getLayer();
    //     #endif
    //     return result;
    // }

    /// void markNeedsCompositingBitsUpdate() {
    void markNeedsCompositingBitsUpdate() {
        assert(!_debugDisposed && "Object already disposed");
        if (_needsCompositingBitsUpdate) return;

        _needsCompositingBitsUpdate = true;
        
        if (auto parent = dynamic_cast<RenderObject*>(getParent())) {
            if (parent->_needsCompositingBitsUpdate) return;

            if ((!_wasRepaintBoundary || !isRepaintBoundary()) && 
                !parent->isRepaintBoundary()) {
                parent->markNeedsCompositingBitsUpdate();
                return;
            }
        }


        PipelineOwner* owner = this->getOwner();

        if (owner) {
            owner->_nodesNeedingCompositingBitsUpdate.push_back(this);
        }
    }

    // [TODO]
    // /// bool get needsCompositing {
    // bool needsCompositing() const {
    //     assert(!_needsCompositingBitsUpdate && 
    //         "Should not check compositing bits when dirty");
    //     return _needsCompositing;
    // }

    void markNeedsPaint();

    void markNeedsCompositedLayerUpdate();

    void scheduleInitialPaint(std::shared_ptr<ContainerLayer> rootLayer);

    void replaceRootLayer(std::shared_ptr<OffsetLayer> rootLayer);

    /// Paint this render object into the given context at the given offset.
    ///
    /// Subclasses should override this method to provide a visual appearance
    /// for themselves. The render object's local coordinate system is
    /// axis-aligned with the coordinate system of the context's canvas and the
    /// render object's local origin (i.e, x=0 and y=0) is placed at the given
    /// offset in the context's canvas.
    ///
    /// Do not call this function directly. If you wish to paint yourself, call
    /// [markNeedsPaint] instead to schedule a call to this function. If you wish
    /// to paint one of your children, call [PaintingContext.paintChild] on the
    /// given `context`.
    ///
    /// When painting one of your children (via a paint child function on the
    /// given context), the current canvas held by the context might change
    /// because draw operations before and after painting children might need to
    /// be recorded on separate compositing layers.
    virtual void paint(PaintingContext& context, const Offset& offset) {}

    /// Override this method to paint debugging information.
    virtual void debugPaint(PaintingContext& context, const Offset& offset) {}


    /// Applies the transform that would be applied when painting the given child
    /// to the given matrix.
    ///
    /// Used by coordinate conversion functions to translate coordinates local to
    /// one render object into coordinates local to another render object.
    ///
    /// Some RenderObjects will provide a zeroed out matrix in this method,
    /// indicating that the child should not paint anything or respond to hit
    /// tests currently. A parent may supply a non-zero matrix even though it
    /// does not paint its child currently, for example if the parent is a
    /// [RenderOffstage] with `offstage` set to true. In both of these cases,
    /// the parent must return `false` from [paintsChild].
    virtual void applyPaintTransform(RenderObject* child, Matrix4& transform) {
        assert(child->getParent() == this);
    }

    /// Whether the given child would be painted if [paint] were called.
    ///
    /// Some RenderObjects skip painting their children if they are configured to
    /// not produce any visible effects. For example, a [RenderOffstage] with
    /// its `offstage` property set to true, or a [RenderOpacity] with its opacity
    /// value set to zero.
    ///
    /// In these cases, the parent may still supply a non-zero matrix in
    /// [applyPaintTransform] to inform callers about where it would paint the
    /// child if the child were painted at all. Alternatively, the parent may
    /// supply a zeroed out matrix if it would not otherwise be able to determine
    /// a valid matrix for the child and thus cannot meaningfully determine where
    /// the child would paint.
    virtual bool paintsChild(RenderObject* child) {
        assert(child->getParent() == this);
        return true;
    }

    // // Computes the transform from this node's coordinate system to the ancestor's
    Matrix4 getTransformTo(RenderObject* ancestor);

    /// Returns a rect in this object's coordinate system that describes
    /// the approximate bounding box of the clip rect that would be
    /// applied to the given child during the paint phase, if any.
    ///
    /// Returns null if the child would not be clipped.
    ///
    /// This is used in the semantics phase to avoid including children
    /// that are not physically visible.
    ///
    /// RenderObjects that respect a [Clip] behavior when painting _must_ respect
    /// that same behavior when describing this value. For example, if passing
    /// [Clip.none] to [PaintingContext.pushClipRect] as the `clipBehavior`, then
    /// the implementation of this method must return null.
    virtual std::shared_ptr<Rect> describeApproximatePaintClip(RenderObject* child) {
        return nullptr;
    }

    /// Returns a rect in this object's coordinate system that describes
    /// which [SemanticsNode]s produced by the `child` should be included in the
    /// semantics tree. [SemanticsNode]s from the `child` that are positioned
    /// outside of this rect will be dropped. Child [SemanticsNode]s that are
    /// positioned inside this rect, but outside of [describeApproximatePaintClip]
    /// will be included in the tree marked as hidden. Child [SemanticsNode]s
    /// that are inside of both rect will be included in the tree as regular
    /// nodes.
    ///
    /// This method only returns a non-null value if the semantics clip rect
    /// is different from the rect returned by [describeApproximatePaintClip].
    /// If the semantics clip rect and the paint clip rect are the same, this
    /// method returns null.
    ///
    /// A viewport would typically implement this method to include semantic nodes
    /// in the semantics tree that are currently hidden just before the leading
    /// or just after the trailing edge. These nodes have to be included in the
    /// semantics tree to implement implicit accessibility scrolling on iOS where
    /// the viewport scrolls implicitly when moving the accessibility focus from
    /// the last visible node in the viewport to the first hidden one.
    ///
    /// See also:
    ///
    /// * [RenderViewportBase.cacheExtent], used by viewports to extend their
    ///   semantics clip beyond their approximate paint clip.
    virtual std::shared_ptr<Rect> describeSemanticsClip(RenderObject* child) {
        return nullptr;
    }

    virtual Rect getPaintBounds() const = 0;

    // // Schedule initial semantics for this render object
    void scheduleInitialSemantics();

    // // Send a semantics event up the tree
    void sendSemanticsEvent(const SemanticsEvent& semanticsEvent);

    // // The bounding box of this render object's semantic information
    virtual Rect getSemanticBounds() const = 0;

    // // Clear all semantics information from this node and its descendants
    virtual void clearSemantics();

    // // Mark this object as needing a semantics update
    void markNeedsSemanticsUpdate();

    void buildRendererChain(RenderObject* ancestor, std::vector<RenderObject*>& renderers);

    // /// Returns the semantics that this node would like to add to its parent. 
    _SemanticsFragment _getSemanticsForParent(bool mergeIntoParent, bool blockUserActions);

    std::shared_ptr<SemanticsConfiguration> _semanticsConfiguration();

    // // void _marksExplicitInMergeGroup(List<_InterestingSemanticsFragment> mergeGroup, {bool isMergeUp = false}); 
    void _marksExplicitInMergeGroup(std::vector<std::shared_ptr<_InterestingSemanticsFragment>> mergeGroup, bool isMergeUp = false); 
 
    // // void visitChildrenForSemantics(RenderObjectVisitor visitor); 
    void visitChildrenForSemantics(RenderObjectVisitor visitor); 
 
    // // void assembleSemanticsNode( 
    // //   SemanticsNode node, 
    // //   SemanticsConfiguration config, 
    // //   Iterable<SemanticsNode> children, 
    // // ); 
    void assembleSemanticsNode(SemanticsNode& node, SemanticsConfiguration config, std::vector<std::shared_ptr<SemanticsNode>> children);

    // // Override this method to handle pointer events that hit this render object. 
    virtual void handleEvent(const PointerEvent& event, const HitTestEntry& entry) {}

    // // Returns a human understandable name. 
    virtual std::string toStringShort();

    /// If a subclass has a "size" (the state controlled by `parentUsesSize`,
    /// whatever it is in the subclass, e.g. the actual `size` property of
    /// [RenderBox]), and the subclass verifies that in debug mode this "size"
    /// property isn't used when [debugCanParentUseSize] isn't set, then that
    /// subclass should override [debugResetSize] to reapply the current values of
    /// [debugCanParentUseSize] to that state.
    virtual void debugResetSize() { }
    
    // // toString default implementation calls toStringShort. 
    // virtual std::string toString(const int minLevel = 2 /* equivalent to DiagnosticLevel.info  */); 
    
    // // Returns a description of the tree rooted at this node. 
    // // If the prefix argument is provided, then every line in the output 
    // // will be prefixed by that string. 
    // virtual std::string toStringDeep(const std::string& prefixLineOne = "", 
    //                                 const std::string* prefixOtherLines = nullptr, 
    //                                 const int minLevel = 1 /* equivalent to DiagnosticLevel.debug  */); 
    
    // // Returns a one-line detailed description of the render object. 
    // // This description is often somewhat long. 
    // // 
    // // This includes the same information for this RenderObject as given by 
    // // [toStringDeep], but does not recurse to any children. 
    // virtual std::string toStringShallow(const std::string& joiner = ", ", 
    //                                     const int minLevel = 1 /* equivalent to DiagnosticLevel.debug  */);

//     // [TODO] debug is not supported now
//     // // Object? debugCreator; 
//     // std::optional<Object> debugCreator; 
 
 
//     // bool debugDoingThisResize() const; 
 
//     // bool debugDoingThisLayout() const; 
 
//     // static RenderObject* debugActiveLayout(); 
 
//     // template<typename T> 
//     // static T _withDebugActiveLayoutCleared(const std::function<T()>& inner); 

//     // bool debugCanParentUseSize() const { return _debugCanParentUseSize.value();  }

//     // virtual RenderObject* debugLayoutParent();

//     // bool _debugMutationsLocked = false;
 
//     // bool _debugCanPerformMutations();
    bool getNeedsPaint();
    void setNeedsCompositedLayerUpdate(bool needsCompositedLayerUpdate);
    // LayerHandle<ContainerLayer> getLayerHandle();
    LayerHandle<ContainerLayer> _layerHandle;
    //     // Painting context handling
    void _paintWithContext(PaintingContext& context, const Offset& offset);
    bool getWasRepaintBoundary();
    bool getNeedsCompositedLayerUpdate();
    /// When true, a debug method ([debugAssertDoesMeetConstraints], for instance)
    /// is currently executing asserts for verifying the consistent behavior of
    /// intrinsic dimensions methods.
    ///
    /// This is typically set by framework debug methods. It is read by tests to
    /// selectively ignore custom layout callbacks. It should not be set outside of
    /// intrinsic-checking debug methods, and should not be checked in release mode
    /// (where it will always be false).
    static bool debugCheckingIntrinsics;

    std::shared_ptr<ParentData> parentData;

protected:
    PipelineOwner* _owner = nullptr;
    bool _needsLayout = true;
    RenderObject* _relayoutBoundary = nullptr;
    // bool _wasRepaintBoundary = false;

    bool _debugCanPerformMutations = true;
    bool _doingThisLayoutWithCallback = false;
    bool _debugDoingThisLayout = false;
    bool _debugDoingThisPaint = false;

    std::shared_ptr<SemanticsConfiguration> _cachedSemanticsConfiguration;
    SemanticsNode* _semantics;
    bool _needsSemanticsUpdate = true;

    int64_t _depth = 0;
    RenderObject* _parent = nullptr;

    std::shared_ptr<Constraints> _constraints;

    void _cleanRelayoutBoundary();

    void _propagateRelayoutBoundary();

    void _layoutWithoutResize();

    bool _debugMutationsLocked = false;
    bool _debugDoingThisResize = false;
    std::optional<bool> _debugCanParentUseSize;
    // bool sizedByParent = false;

    bool _needsCompositing = false; // initialized in the constructor 
    bool _needsCompositingBitsUpdate = true;
    bool _wasRepaintBoundary = false;
    bool _needsPaint = false;
    bool _needsCompositedLayerUpdate = false;

    bool debugProfileLayoutsEnabled = false;
    bool debugEnhanceLayoutTimelineArguments = false;
    bool debugPrintLayouts = false;
    static RenderObject* _debugActiveLayout;
    static RenderObject* _debugActivePaint;

    virtual bool alwaysNeedsCompositing() const { return false; }
    virtual void debugAssertDoesMeetConstraints() const {

    }

    void _skippedPaintingOnLayer();


    /// Report the semantics of this node, for example for accessibility purposes.
    ///
    /// This method should be overridden by subclasses that have interesting
    /// semantic information.
    ///
    /// The given [SemanticsConfiguration] object is mutable and should be
    /// annotated in a manner that describes the current state. No reference
    /// should be kept to that object; mutating it outside of the context of the
    /// [describeSemanticsConfiguration] call (for example as a result of
    /// asynchronous computation) will at best have no useful effect and at worse
    /// will cause crashes as the data will be in an inconsistent state.
    ///
    /// {@tool snippet}
    ///
    /// The following snippet will describe the node as a button that responds to
    /// tap actions.
    ///
    /// ```dart
    /// abstract class SemanticButtonRenderObject extends RenderObject {
    ///   @override
    ///   void describeSemanticsConfiguration(SemanticsConfiguration config) {
    ///     super.describeSemanticsConfiguration(config);
    ///     config
    ///       ..onTap = _handleTap
    ///       ..label = 'I am a button'
    ///       ..isButton = true;
    ///   }
    ///
    ///   void _handleTap() {
    ///     // Do something.
    ///   }
    /// }
    /// ```
    /// {@end-tool}
    virtual void describeSemanticsConfiguration(std::shared_ptr<SemanticsConfiguration> config) {
        // Nothing to do by default.
    }

    void _updateSemantics();

private:
    static void _cleanChildRelayoutBoundary(RenderObject* child);
    static void _propagateRelayoutBoundaryToChild(RenderObject* child);
    bool _debugDisposed = false;
    bool _attached = false;
    bool _debugSubtreeRelayoutRootAlreadyMarkedNeedsLayout();
    void _updateCompositingBits();
};

} // namespace keels
