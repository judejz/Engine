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
#include <set>
#include "external.h"
#include "layer.h"
#include "../base/matrix4.h"
#include "../base/geometry.h"

#include "flutter/lib/base/matrix4.h"
// #include "flutter/lib/semantics/semantics.h"
// #include "flutter/lib/painting/matrix_utils.h"
// #include "flutter/lib/ui/painting/canvas.h"
// #include "flutter/lib/ui/painting/picture_recorder.h"
// #include "flutter/lib/ui/painting/color_filter.h"
#include "flutter/lib/gestures/events.h"
#include "flutter/lib/gestures/hit_test.h"

namespace keels {

constexpr bool kFlutterMemoryAllocationsEnabled = false;

#ifdef NDEBUG
#define DEBUG_ASSERT(expr) ((void)0)
#else
#define DEBUG_ASSERT(expr) do { \
    if (!(expr())) { \
        assert(false && "Debug assertion failed"); \
    } \
} while (0)
#endif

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

// TODO remove later
class SemanticsOwner {

};
/// Signature for a function that is called for each [RenderObject].
///
/// Used by [RenderObject.visitChildren] and [RenderObject.visitChildrenForSemantics].
using RenderObjectVisitor = std::function<void(RenderObject)>;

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

// TODO add listenable
/// Manages a tree of [PipelineOwner]s.
///
/// All [PipelineOwner]s within a tree are attached to the same
/// [PipelineManifold], which gives them access to shared functionality such
/// as requesting a visual update (by calling [requestVisualUpdate]). As such,
/// the [PipelineManifold] gives the [PipelineOwner]s access to functionality
/// usually provided by the bindings without tying the [PipelineOwner]s to a
/// particular binding implementation.
///
/// The root of the [PipelineOwner] tree is attached to a [PipelineManifold] by
/// passing the manifold to [PipelineOwner.attach]. Children are attached to the
/// same [PipelineManifold] as their parent when they are adopted via
/// [PipelineOwner.adoptChild].
///
/// [PipelineOwner]s can register listeners with the [PipelineManifold] to be
/// informed when certain values provided by the [PipelineManifold] change.
class PipelineManifold{
public:
    using VoidCallback = std::function<void()>;

    PipelineManifold() = default;
    virtual ~PipelineManifold() = default;

    virtual bool getSemanticsEnabled() const = 0;

    virtual void requestVisualUpdate() = 0;

protected:
    std::vector<VoidCallback> _listeners;
};

class PipelineOwner;
using PipelineOwnerVisitor = std::function<void(PipelineOwner&)>;

/// The pipeline owner manages the rendering pipeline.
///
/// The pipeline owner provides an interface for driving the rendering pipeline
/// and stores the state about which render objects have requested to be visited
/// in each stage of the pipeline. To flush the pipeline, call the following
/// functions in order:
///
/// 1. [flushLayout] updates any render objects that need to compute their
///    layout. During this phase, the size and position of each render
///    object is calculated. Render objects might dirty their painting or
///    compositing state during this phase.
/// 2. [flushCompositingBits] updates any render objects that have dirty
///    compositing bits. During this phase, each render object learns whether
///    any of its children require compositing. This information is used during
///    the painting phase when selecting how to implement visual effects such as
///    clipping. If a render object has a composited child, it needs to use a
///    [Layer] to create the clip in order for the clip to apply to the
///    composited child (which will be painted into its own [Layer]).
/// 3. [flushPaint] visits any render objects that need to paint. During this
///    phase, render objects get a chance to record painting commands into
///    [PictureLayer]s and construct other composited [Layer]s.
/// 4. Finally, if semantics are enabled, [flushSemantics] will compile the
///    semantics for the render objects. This semantic information is used by
///    assistive technology to improve the accessibility of the render tree.
///
/// The [RendererBinding] holds the pipeline owner for the render objects that
/// are visible on screen. You can create other pipeline owners to manage
/// off-screen objects, which can flush their pipelines independently of the
/// on-screen render objects.
///
/// [PipelineOwner]s can be organized in a tree to manage multiple render trees,
/// where each [PipelineOwner] is responsible for one of the render trees. To
/// build or modify the tree, call [adoptChild] or [dropChild]. During each of
/// the different flush phases described above, a [PipelineOwner] will first
/// perform the phase on the nodes it manages in its own render tree before
/// calling the same flush method on its children. No assumption must be made
/// about the order in which child [PipelineOwner]s are flushed.
///
/// A [PipelineOwner] may also be [attach]ed to a [PipelineManifold], which
/// gives it access to platform functionality usually exposed by the bindings
/// without tying it to a specific binding implementation. All [PipelineOwner]s
/// in a given tree must be attached to the same [PipelineManifold]. This
/// happens automatically during [adoptChild].
class PipelineOwner {
public:
    using VoidCallback = std::function<void()>;
    using SemanticsUpdateCallback = std::function<void()>;

    // PipelineOwner() {}
    // PipelineOwner(std::function<void()> onSemanticsUpdate) : onSemanticsUpdate_(onSemanticsUpdate) {}
    PipelineOwner(
        VoidCallback onNeedVisualUpdate = nullptr,
        VoidCallback onSemanticsOwnerCreated = nullptr,
        SemanticsUpdateCallback onSemanticsUpdate = nullptr,
        VoidCallback onSemanticsOwnerDisposed = nullptr
    );

    ~PipelineOwner();

    void requestVisualUpdate();
    RenderObject* getRootNode() const {
        return _rootNode;
    }
    void setRootNode(RenderObject* node);
    // void onSemanticsUpdate() {
    //     if (onSemanticsUpdate_) {
    //         onSemanticsUpdate_();
    //     }
    // }

    void flushLayout();
    void flushCompositingBits();
    void flushPaint();
    void flushSemantics();

    SemanticsOwner* semanticsOwner() const;
    int debugOutstandingSemanticsHandles() const;
    void _didDisposeSemanticsHandle();

    void attach(PipelineManifold* manifold);
    void detach();
    void adoptChild(PipelineOwner* child);
    void dropChild(PipelineOwner* child);
    void visitChildren(std::function<void(PipelineOwner*)> visitor);
    bool debugDoingLayout() const { return _debugDoingLayout; }
    bool debugDoingPaint() const { return _debugDoingPaint; }
    bool debugDoingSemantics() const { return _debugDoingSemantics; }

    std::vector<RenderObject*> _nodesNeedingCompositingBitsUpdate;
    void dispose();

    SemanticsOwner* getSemanticsOwner();
private:
    VoidCallback onNeedVisualUpdate;
    VoidCallback onSemanticsOwnerCreated;
    SemanticsUpdateCallback onSemanticsUpdate;
    VoidCallback onSemanticsOwnerDisposed;

    RenderObject* _rootNode = nullptr;
    bool _shouldMergeDirtyNodes = false;
    std::vector<RenderObject*> _nodesNeedingLayout;
    bool _debugDoingLayout = false;
    bool _debugDoingChildLayout = false;
    bool _debugAllowMutationsToDirtySubtrees = false;

    std::vector<RenderObject*> _nodesNeedingPaint;
    bool _debugDoingPaint = false;

    SemanticsOwner* _semanticsOwner;
    int _outstandingSemanticsHandles = 0;
    bool _debugDoingSemantics = false;
    std::set<RenderObject*> _nodesNeedingSemantics;

    std::set<PipelineOwner*> _children;
    PipelineManifold* _manifold = nullptr;
    PipelineOwner* _debugParent = nullptr;

    void _updateSemanticsOwner();
    void _enableMutationsToDirtySubtrees(std::function<void()> callback);
    bool _debugAllowChildListModifications();
    void _mergeDirtyNodes();
    int getDebugOutstandingSemanticsHandles();

    // TODO FIXME
    SemanticsHandle* ensureSemantics(std::function<void()> listener);

    std::vector<DiagnosticsNode*> debugDescribeChildren();

    // TODO FIXME
    // void debugFillProperties(DiagnosticPropertiesBuilder properties) {}

    bool _debugSetParent(PipelineOwner* child, PipelineOwner* parent);
    std::string _debugRootSuffixForTimelineEventNames();
    void visitChildren(PipelineOwnerVisitor visitor);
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


class _SemanticsFragment;
class _InterestingSemanticsFragment;

class RenderObject : public DiagnosticableTreeMixin, public HitTestTarget {
public:
    RenderObject();

    virtual ~RenderObject() = default;
    virtual void reassemble();

    bool debugDisposed() const;
    void dispose();

    virtual void setupParentData(RenderObject* child);

    void redepthChild(RenderObject* child);

    virtual void adoptChild(RenderObject* child);

    virtual void dropChild(RenderObject* child);

    virtual void visitChildren(std::function<void(RenderObject*)> visitor) {}

    int64_t depth() const { return _depth; }
 
    RenderObject* getParent() const { return _parent; }
    
    PipelineOwner* owner() { return _owner; }

    bool attached() const { return _owner != nullptr; }

    virtual void attach(PipelineOwner* owner);

    virtual void detach();

    bool debugNeedsLayout();

    virtual void markNeedsLayout();

    void markParentNeedsLayout();

    void markNeedsLayoutForSizedByParentChange();

    void scheduleInitialLayout();

    void layout(const Constraints& constraints, bool parentUsesSize = false);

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

    // [TODO]
    // struct FinallyGuard { 
    //     bool& flag; 
    //     explicit FinallyGuard(bool& f) : flag(f) {} 
    //     ~FinallyGuard() { flag = false; } 
    // }; 

    // [TODO]
    // template<typename T>
    // void invokeLayoutCallback(std::function<void(const T&)> callback) { 
    //     assert(_debugMutationsLocked && "Mutations should be locked during layout"); 
    //     assert(_debugDoingThisLayout && "Must be in layout phase"); 
    //     assert(!_doingThisLayoutWithCallback && "Reentrant layout callback detected"); 
 
    //     _doingThisLayoutWithCallback = true; 
 
    //     // 使用智能指针进行RAII管理 
    //     FinallyGuard guard(_doingThisLayoutWithCallback); 
 
    //     // 手动类型检查 
    //     const auto* p = dynamic_cast<const T*>(&constraints()); 
    //     if (p == nullptr) { 
    //         assert(false && "Constraint type mismatch in layout callback"); 
    //         std::terminate(); // Align with Dart's unreachable error behavior 
    //     } 
 
    //     owner()->_enableMutationsToDirtySubtrees([&]() { 
    //         // 使用静态指针解引用代替dynamic_cast 
    //         callback(*p); 
    //     }); 
    // }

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


        PipelineOwner* owner = this->owner();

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

    // // Main painting method to be implemented by subclasses
    virtual void paint(PaintingContext& context, const Offset& offset) {}

    // // Applies the paint transform for the given child
    virtual void applyPaintTransform(RenderObject* child, Matrix4& transform) {
        assert(child->getParent() == this);
    }

    // // Whether this render object paints the given child
    virtual bool paintsChild(RenderObject* child) {
        assert(child->getParent() == this);
        return true;
    }

    // // Computes the transform from this node's coordinate system to the ancestor's
    Matrix4 getTransformTo(RenderObject* ancestor);

    // // Returns an approximate clip rect for the given child
    virtual std::unique_ptr<Rect> describeApproximatePaintClip(RenderObject* child) {
        return nullptr;
    }

    // // Returns a semantics clip rect for the given child
    virtual std::unique_ptr<Rect> describeSemanticsClip(RenderObject* child) {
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

    // SemanticsConfiguration& RenderObject::_semanticsConfiguration();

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

    // [TODO]
    // // Returns a human understandable name. 
    // virtual std::string toStringShort(); 
    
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
 
//     // // void _reportException(String method, Object exception, StackTrace stack) 
//     // void _reportException(const std::string& method, const std::string& exception, const std::string& stack); 
 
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
    bool getNeedsLayout();
    void _layoutWithoutResize();
    void _updateCompositingBits();

    std::shared_ptr<ParentData> parentData;

protected:
    PipelineOwner* _owner = nullptr;
    bool _needsLayout = true;
    RenderObject* _relayoutBoundary = nullptr;
    // bool _wasRepaintBoundary = false;

    bool _debugCanPerformMutations = true;
    bool _doingThisLayoutWithCallback = false;
    bool _debugDoingThisLayout = false;

    int64_t _depth = 0;
    RenderObject* _parent = nullptr;

    std::unique_ptr<Constraints> _constraints;

    void _cleanRelayoutBoundary();

    void _propagateRelayoutBoundary();

    bool _debugMutationsLocked = false;
    bool _debugDoingThisResize = false;
    bool _debugCanParentUseSize = false;
    // bool sizedByParent = false;

    bool _needsCompositing = false; // initialized in the constructor 
    bool _needsCompositingBitsUpdate = true;
    bool _wasRepaintBoundary = false;
    bool _needsPaint = false;
    bool _needsCompositedLayerUpdate = false;

    bool debugProfileLayoutsEnabled = false;
    bool debugEnhanceLayoutTimelineArguments = false;
    bool debugPrintLayouts = false;
//     // static thread_local RenderObject* _debugActiveLayout;

    /// @protected bool get alwaysNeedsCompositing => false;
    virtual bool alwaysNeedsCompositing() const { return false; }
    virtual void debugAssertDoesMeetConstraints() const {
    }


//     /// OffsetLayer updateCompositedLayer({required covariant OffsetLayer? oldLayer}) {
//     virtual std::shared_ptr<OffsetLayer> updateCompositedLayer(std::shared_ptr<OffsetLayer> oldLayer) {
//         assert(isRepaintBoundary() && "Should only be called on repaint boundaries");
        
//         // FIXME: 使用std::make_shared可能比直接new更高效，但需确保OffsetLayer构造函数可访问
//         return oldLayer ? std::move(oldLayer) : std::make_shared<OffsetLayer>();
//     }

    /// late bool _needsCompositing;
    // bool _needsCompositing = false;

    /// bool _needsCompositingBitsUpdate = false;
    // bool _needsCompositingBitsUpdate = false;

    void _skippedPaintingOnLayer();



//     // Describe the semantics configuration for this node
//     // 
//     // Subclasses should override this method to configure the semantics
//     // properties of this node. The default implementation does nothing.
    virtual void describeSemanticsConfiguration(SemanticsConfiguration& config) {
        
    }

    void _updateSemantics();

private:
//     // FIXME: Recursive calls may cause stack overflow in deep trees
    static void _cleanChildRelayoutBoundary(RenderObject* child);
    static void _propagateRelayoutBoundaryToChild(RenderObject* child);

    // RenderObject* _relayoutBoundary = nullptr;
    // std::unique_ptr<Layer> _layerHandle;
    // Constraints* _constraints = nullptr;

    /// final LayerHandle<ContainerLayer> _layerHandle = LayerHandle<ContainerLayer>();

    bool _debugDisposed = false;
    bool _attached = false;

    // Debug helpers
    // [TODO]
    // bool _debugSubtreeRelayoutRootAlreadyMarkedNeedsLayout() const;
};

class _InterestingSemanticsFragment;

/// Describes the semantics information a [RenderObject] wants to add to its
/// parent.
///
/// It has two notable subclasses:
///  * [_InterestingSemanticsFragment] describing actual semantic information to
///    be added to the parent.
///  * [_ContainerSemanticsFragment]: a container class to transport the semantic
///    information of multiple [_InterestingSemanticsFragment] to a parent.
class _SemanticsFragment {
public:
    _SemanticsFragment(bool dropsSemanticsOfPreviousSiblings);
    virtual ~_SemanticsFragment() = default;
    virtual void addAll(const std::vector<std::shared_ptr<_InterestingSemanticsFragment>>& fragments) = 0;
    virtual std::vector<std::shared_ptr<_InterestingSemanticsFragment>> getMergeUpFragments() = 0;
    const bool dropsSemanticsOfPreviousSiblings;
protected:
    std::vector<std::shared_ptr<_InterestingSemanticsFragment>> mergeUpFragments;
};

/// A container used when a [RenderObject] wants to add multiple independent
/// [_InterestingSemanticsFragment] to its parent.
///
/// The [_InterestingSemanticsFragment] to be added to the parent can be
/// obtained via [mergeUpFragments].
class _ContainerSemanticsFragment : public _SemanticsFragment {
public:
    _ContainerSemanticsFragment(bool dropsSemanticsOfPreviousSiblings, const std::vector<std::vector<std::shared_ptr<_InterestingSemanticsFragment>>>& siblingMergeGroups);

    void addAll(const std::vector<std::shared_ptr<_InterestingSemanticsFragment>>& fragments);
    std::vector<std::shared_ptr<_InterestingSemanticsFragment>> getMergeUpFragments();
    std::vector<std::shared_ptr<_InterestingSemanticsFragment>> mergeUpFragments;
private:
    std::vector<std::vector<std::shared_ptr<_InterestingSemanticsFragment>>> siblingMergeGroups;
};

/// A [_SemanticsFragment] that describes which concrete semantic information
/// a [RenderObject] wants to add to the [SemanticsNode] of its parent.
///
/// Specifically, it describes which children (as returned by [compileChildren])
/// should be added to the parent's [SemanticsNode] and which [config] should be
/// merged into the parent's [SemanticsNode].
class _InterestingSemanticsFragment : public _SemanticsFragment {
public:
    _InterestingSemanticsFragment(RenderObject* owner, bool dropsSemanticsOfPreviousSiblings);
    virtual ~_InterestingSemanticsFragment() = default;
    RenderObject* getOwner() const;
    virtual void compileChildren(
        const Rect* parentSemanticsClipRect,
        const Rect* parentPaintClipRect,
        double elevationAdjustment,
        std::vector<SemanticsNode*>& result,
        std::vector<SemanticsNode*>& siblingNodes
    ) = 0;

    virtual SemanticsConfiguration* getConfig() = 0;
    virtual void markAsExplicit() = 0;
    virtual void addAll(const std::vector<std::shared_ptr<_InterestingSemanticsFragment>>& fragments) = 0;
    virtual bool hasConfigForParent() const = 0;
    std::vector<std::shared_ptr<_InterestingSemanticsFragment>> mergeUpFragments;
    std::vector<std::shared_ptr<_InterestingSemanticsFragment>> getMergeUpFragments();

    virtual void addTags(const std::vector<SemanticsTag>& tags);
    void addAncestor(RenderObject* ancestor);
    const std::vector<RenderObject*>& getAncestorChain() const;
    void addAncestors(const std::vector<RenderObject*>::iterator& begin, const std::vector<RenderObject*>::iterator& end);


protected:
    RenderObject* owner;
    std::shared_ptr<SemanticsConfiguration> config;
    std::vector<RenderObject*> ancestorChain;
    std::set<SemanticsTag>* tagsForChildren;
};

/// An [_InterestingSemanticsFragment] that produces the root [SemanticsNode] of
/// the semantics tree.
///
/// The root node is available as the only element in the Iterable returned by
/// [children].
class _RootSemanticsFragment : public _InterestingSemanticsFragment {
public:
    _RootSemanticsFragment(RenderObject* owner, bool dropsSemanticsOfPreviousSiblings);

    void compileChildren(
        const Rect* parentSemanticsClipRect,
        const Rect* parentPaintClipRect,
        double elevationAdjustment,
        std::vector<SemanticsNode*>& result,
        std::vector<SemanticsNode*>& siblingNodes
    );

    SemanticsConfiguration* getConfig();
    void markAsExplicit();
    bool hasConfigForParent() const;
    void addAll(const std::vector<std::shared_ptr<_InterestingSemanticsFragment>>& fragments);

private:
    std::vector<std::shared_ptr<_InterestingSemanticsFragment>> children;
};

/// A fragment with partial information that must not form an explicit
/// semantics node without merging into another _SwitchableSemanticsFragment.
///
/// This fragment is generated from synthetic SemanticsConfiguration returned from
/// [SemanticsConfiguration.childConfigurationsDelegate].
class _IncompleteSemanticsFragment : public _InterestingSemanticsFragment {
public:
    _IncompleteSemanticsFragment(SemanticsConfiguration* config, RenderObject* owner);

    void addAll(const std::vector<std::shared_ptr<_InterestingSemanticsFragment>>& fragments);

    void compileChildren(const Rect* parentSemanticsClipRect, const Rect* parentPaintClipRect, double elevationAdjustment, std::vector<SemanticsNode*>& result, std::vector<SemanticsNode*>& siblingNodes);

    SemanticsConfiguration* getConfig();

    void markAsExplicit();

private:
    SemanticsConfiguration* config;
};

/// An [_InterestingSemanticsFragment] that can be told to only add explicit
/// [SemanticsNode]s to the parent.
///
/// If [markAsExplicit] was not called before this fragment is added to
/// another fragment it will merge [config] into the parent's [SemanticsNode]
/// and add its [children] to it.
///
/// If [markAsExplicit] was called before adding this fragment to another
/// fragment it will create a new [SemanticsNode]. The newly created node will
/// be annotated with the [SemanticsConfiguration] that - without the call to
/// [markAsExplicit] - would have been merged into the parent's [SemanticsNode].
/// Similarly, the new node will also take over the children that otherwise
/// would have been added to the parent's [SemanticsNode].
///
/// After a call to [markAsExplicit] the only element returned by [children]
/// is the newly created node and [config] will return null as the fragment
/// no longer wants to merge any semantic information into the parent's
/// [SemanticsNode].
class _SwitchableSemanticsFragment : public _InterestingSemanticsFragment {
public:
    _SwitchableSemanticsFragment(
        bool mergeIntoParent,
        bool blockUserActions,
        SemanticsConfiguration* config,
        const std::vector<std::vector<std::shared_ptr<_InterestingSemanticsFragment>>>& siblingMergeGroups,
        RenderObject* owner,
        bool dropsSemanticsOfPreviousSiblings
    );

    void mergeSiblingGroup(
        const Rect* parentSemanticsClipRect,
        const Rect* parentPaintClipRect,
        std::vector<SemanticsNode*>& result,
        std::set<int>& usedSemanticsIds
    );

    void compileChildren(
        const Rect* parentSemanticsClipRect,
        const Rect* parentPaintClipRect,
        double elevationAdjustment,
        std::vector<SemanticsNode*>& result,
        std::vector<SemanticsNode*>& siblingNodes
    );

    SemanticsConfiguration* getConfig();
    void addAll(const std::vector<std::shared_ptr<_InterestingSemanticsFragment>>& fragments);
    void addTags(const std::vector<SemanticsTag>& tags);
    void markAsExplicit();
    bool hasConfigForParent() const;

private:
    bool mergeIntoParent;
    bool isConfigWritable = false;
    bool mergesToSibling = false;
    SemanticsConfiguration* config;
    std::vector<std::vector<std::shared_ptr<_InterestingSemanticsFragment>>> siblingMergeGroups;
    std::vector<std::shared_ptr<_InterestingSemanticsFragment>> children;
    bool isExplicit;
};

/// Helper class that keeps track of the geometry of a [SemanticsNode].
///
/// It is used to annotate a [SemanticsNode] with the current information for
/// [SemanticsNode.rect] and [SemanticsNode.transform].
class _SemanticsGeometry {
public:
    _SemanticsGeometry(std::shared_ptr<Rect> parentSemanticsClipRect,
                       std::shared_ptr<Rect> parentPaintClipRect,
                       const std::vector<std::shared_ptr<RenderObject>>& ancestors);

    const Matrix4& getTransform() const;
    std::shared_ptr<Rect> getSemanticsClipRect() const;
    std::shared_ptr<Rect> getPaintClipRect() const;
    const Rect& getRect() const;
    bool getDropFromTree() const;
    bool getMarkAsHidden() const;

private:
    std::shared_ptr<Rect> _paintClipRect;
    std::shared_ptr<Rect> _semanticsClipRect;
    Matrix4 _transform;
    Rect _rect;
    bool _markAsHidden;

    void _computeValues(std::shared_ptr<Rect> parentSemanticsClipRect,
                        std::shared_ptr<Rect> parentPaintClipRect,
                        const std::vector<std::shared_ptr<RenderObject>>& ancestors);
    static std::shared_ptr<Rect> _transformRect(std::shared_ptr<Rect> rect, const Matrix4& transform);
    static void _applyIntermediatePaintTransforms(const std::shared_ptr<RenderObject>& parentFragmentOwner,
                                                  const std::shared_ptr<RenderObject>& childFragmentOwner,
                                                  Matrix4& transform);
    static Matrix4 _temporaryTransformHolder;
    void _computeClipRect(const std::shared_ptr<RenderObject>& parent,
                          const std::shared_ptr<RenderObject>& child,
                          std::shared_ptr<Rect> parentSemanticsClipRect,
                          std::shared_ptr<Rect> parentPaintClipRect);
    static std::shared_ptr<Rect> _intersectRects(std::shared_ptr<Rect> a, std::shared_ptr<Rect> b);
};

// TODO this is fake and parameters are wrong
class DiagnosticsDebugCreator : public DiagnosticsProperty<bool> {
public:
    /// Create a DiagnosticsProperty with its value initialized to the input value.
    /// The property name is set to "debugCreator" and the diagnostic level is set to hidden.
    DiagnosticsDebugCreator(bool value);
};

} // namespace keels
