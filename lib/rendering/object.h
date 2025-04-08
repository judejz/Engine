#ifndef FLUTTER_LIB_RENDERING_OBJECT_H
#define FLUTTER_LIB_RENDERING_OBJECT_H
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
#include "flutter/lib/animation/curves.h"
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/base/matrix4.h"
#include "flutter/lib/foundation/constants.h"
#include "flutter/lib/foundation/change_notifier.h"
#include "flutter/lib/foundation/diagnostics.h"
#include "flutter/lib/foundation/timeline.h"
#include "flutter/lib/gestures/events.h"
#include "flutter/lib/gestures/hit_test.h"
#include "flutter/lib/painting/clip.h"
#include "flutter/lib/rendering/layer.h"
#include "flutter/lib/scheduler/binding.h"
#include "flutter/lib/semantics/binding.h"
#include "flutter/lib/semantics/semantics.h"
#include "flutter/lib/ui/painting.h"
#include "flutter/lib/ui/painting/canvas.h"

namespace keels {

constexpr bool debugPrintMarkNeedsLayoutStacks = false;

enum class RenderObjectKind {
    OBJECT,
    BOX,
    VIEW,
    LIST_WHEEL_VIEWPORT,
    VIEWPORT_BASE,
    VIEWPORT,
    SINGLE_CHILD_VIEWPORT,
    SLIVER_TO_BOXADAPTER,
    TWO_DIMENSIONAL_VIEWPORT
};

bool isRenderBox(RenderObjectKind kind);

enum class ParentDataKind : uint8_t {
    OBJECT,
    BOX,
    SLIVER_GRID,
    SLIVER_LOGICAL,
    SLIVER_MULTI_BOX_ADAPTOR,
    SLIVER_PHYSICAL,
    KEEP_ALIVE_PARENT_DATA_MIXIN,
    SLIVER_PHYSICAL_CONTAINER,
    FLEX,
    TEXT
};

class Constraints {
public:
    // Constructor
    Constraints() = default;

    // Virtual destructor for proper cleanup in derived classes
    virtual ~Constraints() = default;

    // Whether there is exactly one size possible given these constraints
    virtual bool isTight() const { return tight_; };

    // Whether the constraint is expressed in a consistent manner
    virtual bool isNormalized() const { return normalized_; };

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

class RenderObject;

/// Signature for a function that is called for each [RenderObject].
///
/// Used by [RenderObject.visitChildren] and [RenderObject.visitChildrenForSemantics].
using RenderObjectVisitor = std::function<void(std::shared_ptr<RenderObject>)>;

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
class PaintingContext : public ClipContext {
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

    /// Adds a [CompositionCallback] for the current [ContainerLayer] used by this
    /// context.
    VoidCallback addCompositionCallback(CompositionCallback callback) {
        return _containerLayer->addCompositionCallback(callback);
    }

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
    std::shared_ptr<ClipRectLayer> pushClipRect(bool needsCompositing, const Offset& offset, const Rect& clipRect, PaintingContextCallback painter, Clip clipBehavior = Clip::HARD_EDGE, std::shared_ptr<ClipRectLayer> oldLayer = nullptr);
  
    /// Clip further painting using a rounded rectangle.
    std::shared_ptr<ClipRRectLayer> pushClipRRect(bool needsCompositing, const Offset& offset, const Rect& bounds, const RRect& clipRRect, PaintingContextCallback painter, Clip clipBehavior = Clip::ANTI_ALIAS, std::shared_ptr<ClipRRectLayer> oldLayer = nullptr);
    
    /// Clip further painting using a path.
    std::shared_ptr<ClipPathLayer> pushClipPath(bool needsCompositing, const Offset& offset, const Rect& bounds, fml::RefPtr<Path> clipPath, PaintingContextCallback painter, Clip clipBehavior = Clip::ANTI_ALIAS, std::shared_ptr<ClipPathLayer> oldLayer = nullptr);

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
    fml::RefPtr<flutter::PictureRecorder> _recorder;
    fml::RefPtr<flutter::Canvas> _canvas;

    void _startRecording();
    void _compositeChild(RenderObject& child, const Offset& offset);
    static void _repaintCompositedChild(RenderObject& child, bool debugAlsoPaintedParent, std::shared_ptr<PaintingContext> childContext = nullptr);
    bool isRecording() const;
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
class PipelineManifold : public Listenable{
public:
    PipelineManifold() = default;
    virtual ~PipelineManifold() = default;

    virtual bool getSemanticsEnabled() const = 0;

    virtual void requestVisualUpdate() = 0;
    void addListener(const std::shared_ptr<VoidCallback>& listener) override {}
    void removeListener(const std::shared_ptr<VoidCallback>& listener) override {}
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
class PipelineOwner : public DiagnosticableTreeMixin {
public:
    using SemanticsUpdateCallback = std::function<void()>;
    PipelineOwner(
        VoidCallback onNeedVisualUpdate = nullptr,
        VoidCallback onSemanticsOwnerCreated = nullptr,
        SemanticsUpdateCallback onSemanticsUpdate = nullptr,
        VoidCallback onSemanticsOwnerDisposed = nullptr
    );

    ~PipelineOwner();

    void requestVisualUpdate();
    void flushLayout();
    void flushCompositingBits();

    /// Update the display lists for all render objects.
    ///
    /// This function is one of the core stages of the rendering pipeline.
    /// Painting occurs after layout and before the scene is recomposited so that
    /// scene is composited with up-to-date display lists for every render object.
    ///
    /// See [RendererBinding] for an example of how this function is used.
    void flushPaint();
    void flushSemantics();
    void _didDisposeSemanticsHandle();
    void detach();
    void dispose();
    void attach(PipelineManifold* manifold);
    void adoptChild(PipelineOwner* child);
    void dropChild(PipelineOwner* child);
    void visitChildren(PipelineOwnerVisitor visitor);
    void _enableMutationsToDirtySubtrees(std::function<void()> callback);
    int getDebugOutstandingSemanticsHandles() const { return _outstandingSemanticsHandles; }
    bool getDebugDoingLayout() const { return _debugDoingLayout; }
    bool getDebugDoingPaint() const { return _debugDoingPaint; }
    bool getDebugDoingSemantics() const { return _debugDoingSemantics; }
    std::shared_ptr<RenderObject> getRootNode() const { return _rootNode; }
    void setRootNode(std::shared_ptr<RenderObject> node);
    SemanticsOwner* getSemanticsOwner() { return _semanticsOwner; }
    std::vector<RenderObject*> _nodesNeedingCompositingBitsUpdate;
    std::vector<RenderObject*> _nodesNeedingLayout;
    std::set<RenderObject*> _nodesNeedingSemantics;
    std::vector<RenderObject*> _nodesNeedingPaint;

private:
    VoidCallback onNeedVisualUpdate;
    VoidCallback onSemanticsOwnerCreated;
    SemanticsUpdateCallback onSemanticsUpdate;
    VoidCallback onSemanticsOwnerDisposed;

    bool _shouldMergeDirtyNodes = false;
    bool _debugDoingLayout = false;
    bool _debugDoingChildLayout = false;
    bool _debugAllowMutationsToDirtySubtrees = false;
    bool _debugDoingPaint = false;
    bool _debugDoingSemantics = false;
    int _outstandingSemanticsHandles = 0;

    std::shared_ptr<RenderObject> _rootNode;
    SemanticsOwner* _semanticsOwner;
    PipelineManifold* _manifold = nullptr;
    PipelineOwner* _debugParent = nullptr;

    void _updateSemanticsOwner();
    void _mergeDirtyNodes();
    bool _debugAllowChildListModifications();
    bool _debugSetParent(PipelineOwner* child, PipelineOwner* parent);
    std::shared_ptr<SemanticsHandle> ensureSemantics(std::function<void()> listener);
    std::set<PipelineOwner*> _children;
    std::vector<std::shared_ptr<DiagnosticsNode>> debugDescribeChildren() override;
    void debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) override;
    std::string _debugRootSuffixForTimelineEventNames();
};


class _LocalSemanticsHandle: public SemanticsHandle { 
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

class ParentData {
public:
    virtual ~ParentData() = default;
    virtual ParentDataKind getParentDataKind() { return parentDataKind; }
    virtual std::string toString() const {
        return "<none>";
    }
    virtual std::string getType() {
        return "ParentData";
    }
    virtual void detach() { }

protected:
    // [NOTE]: mustCallSuper
    ParentDataKind parentDataKind = ParentDataKind::OBJECT;
};

static constexpr const char* _flutterRenderingLibrary = "flutter/rendering";


class _SemanticsFragment;
class _InterestingSemanticsFragment;

/// An object in the render tree.
///
/// The [RenderObject] class hierarchy is the core of the rendering
/// library's reason for being.
///
/// {@youtube 560 315 https://www.youtube.com/watch?v=zmbmrw07qBc}
///
/// [RenderObject]s have a [parent], and have a slot called [parentData] in
/// which the parent [RenderObject] can store child-specific data, for example,
/// the child position. The [RenderObject] class also implements the basic
/// layout and paint protocols.
///
/// The [RenderObject] class, however, does not define a child model (e.g.
/// whether a node has zero, one, or more children). It also doesn't define a
/// coordinate system (e.g. whether children are positioned in Cartesian
/// coordinates, in polar coordinates, etc) or a specific layout protocol (e.g.
/// whether the layout is width-in-height-out, or constraint-in-size-out, or
/// whether the parent sets the size and position of the child before or after
/// the child lays out, etc; or indeed whether the children are allowed to read
/// their parent's [parentData] slot).
///
/// The [RenderBox] subclass introduces the opinion that the layout
/// system uses Cartesian coordinates.
///
/// ## Lifecycle
///
/// A [RenderObject] must [dispose] when it is no longer needed. The creator
/// of the object is responsible for disposing of it. Typically, the creator is
/// a [RenderObjectElement], and that element will dispose the object it creates
/// when it is unmounted.
///
/// [RenderObject]s are responsible for cleaning up any expensive resources
/// they hold when [dispose] is called, such as [Picture] or [Image] objects.
/// This includes any [Layer]s that the render object has directly created. The
/// base implementation of dispose will nullify the [layer] property. Subclasses
/// must also nullify any other layer(s) it directly creates.
///
/// ## Writing a RenderObject subclass
///
/// In most cases, subclassing [RenderObject] itself is overkill, and
/// [RenderBox] would be a better starting point. However, if a render object
/// doesn't want to use a Cartesian coordinate system, then it should indeed
/// inherit from [RenderObject] directly. This allows it to define its own
/// layout protocol by using a new subclass of [Constraints] rather than using
/// [BoxConstraints], and by potentially using an entirely new set of objects
/// and values to represent the result of the output rather than just a [Size].
/// This increased flexibility comes at the cost of not being able to rely on
/// the features of [RenderBox]. For example, [RenderBox] implements an
/// intrinsic sizing protocol that allows you to measure a child without fully
/// laying it out, in such a way that if that child changes size, the parent
/// will be laid out again (to take into account the new dimensions of the
/// child). This is a subtle and bug-prone feature to get right.
///
/// Most aspects of writing a [RenderBox] apply to writing a [RenderObject] as
/// well, and therefore the discussion at [RenderBox] is recommended background
/// reading. The main differences are around layout and hit testing, since those
/// are the aspects that [RenderBox] primarily specializes.
///
/// ### Layout
///
/// A layout protocol begins with a subclass of [Constraints]. See the
/// discussion at [Constraints] for more information on how to write a
/// [Constraints] subclass.
///
/// The [performLayout] method should take the [constraints], and apply them.
/// The output of the layout algorithm is fields set on the object that describe
/// the geometry of the object for the purposes of the parent's layout. For
/// example, with [RenderBox] the output is the [RenderBox.size] field. This
/// output should only be read by the parent if the parent specified
/// `parentUsesSize` as true when calling [layout] on the child.
///
/// Anytime anything changes on a render object that would affect the layout of
/// that object, it should call [markNeedsLayout].
///
/// ### Hit Testing
///
/// Hit testing is even more open-ended than layout. There is no method to
/// override, you are expected to provide one.
///
/// The general behavior of your hit-testing method should be similar to the
/// behavior described for [RenderBox]. The main difference is that the input
/// need not be an [Offset]. You are also allowed to use a different subclass of
/// [HitTestEntry] when adding entries to the [HitTestResult]. When the
/// [handleEvent] method is called, the same object that was added to the
/// [HitTestResult] will be passed in, so it can be used to track information
/// like the precise coordinate of the hit, in whatever coordinate system is
/// used by the new layout protocol.
///
/// ### Adapting from one protocol to another
///
/// In general, the root of a Flutter render object tree is a [RenderView]. This
/// object has a single child, which must be a [RenderBox]. Thus, if you want to
/// have a custom [RenderObject] subclass in the render tree, you have two
/// choices: you either need to replace the [RenderView] itself, or you need to
/// have a [RenderBox] that has your class as its child. (The latter is the much
/// more common case.)
///
/// This [RenderBox] subclass converts from the box protocol to the protocol of
/// your class.
///
/// In particular, this means that for hit testing it overrides
/// [RenderBox.hitTest], and calls whatever method you have in your class for
/// hit testing.
///
/// Similarly, it overrides [performLayout] to create a [Constraints] object
/// appropriate for your class and passes that to the child's [layout] method.
///
/// ### Layout interactions between render objects
///
/// In general, the layout of a render object should only depend on the output of
/// its child's layout, and then only if `parentUsesSize` is set to true in the
/// [layout] call. Furthermore, if it is set to true, the parent must call the
/// child's [layout] if the child is to be rendered, because otherwise the
/// parent will not be notified when the child changes its layout outputs.
///
/// It is possible to set up render object protocols that transfer additional
/// information. For example, in the [RenderBox] protocol you can query your
/// children's intrinsic dimensions and baseline geometry. However, if this is
/// done then it is imperative that the child call [markNeedsLayout] on the
/// parent any time that additional information changes, if the parent used it
/// in the last layout phase. For an example of how to implement this, see the
/// [RenderBox.markNeedsLayout] method. It overrides
/// [RenderObject.markNeedsLayout] so that if a parent has queried the intrinsic
/// or baseline information, it gets marked dirty whenever the child's geometry
/// changes.
class RenderObject : public virtual DiagnosticableTreeMixin, public HitTestTarget, public std::enable_shared_from_this<RenderObject> {
public:
    RenderObject();

    virtual ~RenderObject() = default;

    /// Cause the entire subtree rooted at the given [RenderObject] to be marked
    /// dirty for layout, paint, etc, so that the effects of a hot reload can be
    /// seen, or so that the effect of changing a global debug flag (such as
    /// [debugPaintSizeEnabled]) can be applied.
    ///
    /// This is called by the [RendererBinding] in response to the
    /// `ext.flutter.reassemble` hook, which is used by development tools when the
    /// application code has changed, to cause the widget tree to pick up any
    /// changed implementations.
    ///
    /// This is expensive and should not be called except during development.
    ///
    /// See also:
    ///
    ///  * [BindingBase.reassembleApplication]
    virtual void reassemble();

    virtual RenderObjectKind getRenderObjectKind() const { return RenderObjectKind::OBJECT; }

    /// Whether this has been disposed.
    ///
    /// If asserts are disabled, this property is always null.
    std::optional<bool> getDebugDisposed();

    /// Release any resources held by this render object.
    ///
    /// The object that creates a RenderObject is in charge of disposing it.
    /// If this render object has created any children directly, it must dispose
    /// of those children in this method as well. It must not dispose of any
    /// children that were created by some other object, such as
    /// a [RenderObjectElement]. Those children will be disposed when that
    /// element unmounts, which may be delayed if the element is moved to another
    /// part of the tree.
    ///
    /// Implementations of this method must end with a call to the inherited
    /// method, as in `super.dispose()`.
    ///
    /// The object is no longer usable after calling dispose.
    virtual void dispose();

    /// Override to setup parent data correctly for your children.
    ///
    /// You can call this function to set up the parent data for child before the
    /// child is added to the parent's child list.
    virtual void setupParentData(RenderObject& child);

    /// Adjust the [depth] of the given [child] to be greater than this node's own
    /// [depth].
    ///
    /// Only call this method from overrides of [redepthChildren].
    void redepthChild(std::shared_ptr<RenderObject> child);

    virtual void adoptChild(std::shared_ptr<RenderObject> child);

    virtual void dropChild(std::shared_ptr<RenderObject> child);

    virtual void visitChildren(RenderObjectVisitor visitor) {}

    int64_t depth() const { return _depth; }
 
    RenderObject* getParent() const { return _parent; }
    
    PipelineOwner* getOwner() { return _owner; }

    bool attached() const { return _owner != nullptr; }

    virtual void attach(PipelineOwner* owner);

    virtual void detach();

    bool debugNeedsLayout() const;

    /// Mark this render object's layout information as dirty, and either register
    /// this object with its [PipelineOwner], or defer to the parent, depending on
    /// whether this object is a relayout boundary or not respectively.
    ///
    /// ## Background
    ///
    /// Rather than eagerly updating layout information in response to writes into
    /// a render object, we instead mark the layout information as dirty, which
    /// schedules a visual update. As part of the visual update, the rendering
    /// pipeline updates the render object's layout information.
    ///
    /// This mechanism batches the layout work so that multiple sequential writes
    /// are coalesced, removing redundant computation.
    ///
    /// If a render object's parent indicates that it uses the size of one of its
    /// render object children when computing its layout information, this
    /// function, when called for the child, will also mark the parent as needing
    /// layout. In that case, since both the parent and the child need to have
    /// their layout recomputed, the pipeline owner is only notified about the
    /// parent; when the parent is laid out, it will call the child's [layout]
    /// method and thus the child will be laid out as well.
    ///
    /// Once [markNeedsLayout] has been called on a render object,
    /// [debugNeedsLayout] returns true for that render object until just after
    /// the pipeline owner has called [layout] on the render object.
    ///
    /// ## Special cases
    ///
    /// Some subclasses of [RenderObject], notably [RenderBox], have other
    /// situations in which the parent needs to be notified if the child is
    /// dirtied (e.g., if the child's intrinsic dimensions or baseline changes).
    /// Such subclasses override markNeedsLayout and either call
    /// `super.markNeedsLayout()`, in the normal case, or call
    /// [markParentNeedsLayout], in the case where the parent needs to be laid out
    /// as well as the child.
    ///
    /// If [sizedByParent] has changed, calls
    /// [markNeedsLayoutForSizedByParentChange] instead of [markNeedsLayout].
    virtual void markNeedsLayout();

    /// Mark this render object's layout information as dirty, and then defer to
    /// the parent.
    ///
    /// This function should only be called from [markNeedsLayout] or
    /// [markNeedsLayoutForSizedByParentChange] implementations of subclasses that
    /// introduce more reasons for deferring the handling of dirty layout to the
    /// parent. See [markNeedsLayout] for details.
    ///
    /// Only call this if [parent] is not null.
    void markParentNeedsLayout();

    /// Mark this render object's layout information as dirty (like
    /// [markNeedsLayout]), and additionally also handle any necessary work to
    /// handle the case where [sizedByParent] has changed value.
    ///
    /// This should be called whenever [sizedByParent] might have changed.
    ///
    /// Only call this if [parent] is not null.
    void markNeedsLayoutForSizedByParentChange();

    void scheduleInitialLayout();

    /// Compute the layout for this render object.
    ///
    /// This method is the main entry point for parents to ask their children to
    /// update their layout information. The parent passes a constraints object,
    /// which informs the child as to which layouts are permissible. The child is
    /// required to obey the given constraints.
    ///
    /// If the parent reads information computed during the child's layout, the
    /// parent must pass true for `parentUsesSize`. In that case, the parent will
    /// be marked as needing layout whenever the child is marked as needing layout
    /// because the parent's layout information depends on the child's layout
    /// information. If the parent uses the default value (false) for
    /// `parentUsesSize`, the child can change its layout information (subject to
    /// the given constraints) without informing the parent.
    ///
    /// Subclasses should not override [layout] directly. Instead, they should
    /// override [performResize] and/or [performLayout]. The [layout] method
    /// delegates the actual work to [performResize] and [performLayout].
    ///
    /// The parent's [performLayout] method should call the [layout] of all its
    /// children unconditionally. It is the [layout] method's responsibility (as
    /// implemented here) to return early if the child does not need to do any
    /// work to update its layout information.
    virtual void layout(std::shared_ptr<const Constraints> constraints, bool parentUsesSize = false);

    virtual std::shared_ptr<const Constraints> constraints() const {
        assert(_constraints != nullptr && "A RenderObject does not have any constraints before it has been laid out.");
        return _constraints;
    }

    virtual bool sizedByParent() const { return false; }

    virtual void performLayout() {}
    virtual void performResize() {}

    bool needsCompositing() const {
        assert(!_needsCompositingBitsUpdate); // make sure we don't use this bit when it is dirty 
        return _needsCompositing;
    }

    std::string describeIdentity() const {
        const std::string typeInfo = "RenderObject";
        const void* address = this;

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

        const auto* p = static_cast<const T*>(constraints().get()); 
        assert(p != nullptr);
        assert(getOwner() != nullptr);
        getOwner()->_enableMutationsToDirtySubtrees([&]() { 
            callback(*p); 
        }); 
    }

    /// bool get isRepaintBoundary => false;
    virtual bool isRepaintBoundary() const { return _isRepaintBoundary; }
    void setRepaintBoundary(bool val) { _isRepaintBoundary = val; }
    /// void debugRegisterRepaintBoundaryPaint({ bool includedParent = true, bool includedChild = false }) { }
    virtual void debugRegisterRepaintBoundaryPaint(bool includedParent = true, bool includedChild = false) {
        // 空实现保持Dart代码行为
    }

    /// ContainerLayer? get debugLayer {
    ContainerLayer* getDebugLayer() const {
        ContainerLayer* result = nullptr;
        assert([&]() {
            result = _layerHandle.getLayer().get();
            return true; // Always return true to allow execution
        }());
        return result;
    }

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

    /// Bootstrap the rendering pipeline by scheduling the very first paint.
    ///
    /// Requires that this render object is attached, is the root of the render
    /// tree, and has a composited layer.
    ///
    /// See [RenderView] for an example of how this function is used.
    void scheduleInitialPaint(std::shared_ptr<ContainerLayer> rootLayer);

    /// Replace the layer. This is only valid for the root of a render
    /// object subtree (whatever object [scheduleInitialPaint] was
    /// called on).
    ///
    /// This might be called if, e.g., the device pixel ratio changed.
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
    virtual void applyPaintTransform(const RenderObject& child, Matrix4& transform) {
        assert(child.getParent() == this);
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
    virtual std::optional<Rect> describeApproximatePaintClip(std::shared_ptr<RenderObject> child) const {
        return std::nullopt;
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
    virtual std::optional<Rect> describeSemanticsClip(RenderObject* child) {
        return std::nullopt;
    }

    virtual Rect getPaintBounds() const { return Rect(); }

    /// Bootstrap the semantics reporting mechanism by marking this node
    /// as needing a semantics update.
    ///
    /// Requires that this render object is attached, and is the root of
    /// the render tree.
    ///
    /// See [RendererBinding] for an example of how this function is used.
    void scheduleInitialSemantics();

    /// Sends a [SemanticsEvent] associated with this render object's [SemanticsNode].
    ///
    /// If this render object has no semantics information, the first parent
    /// render object with a non-null semantic node is used.
    ///
    /// If semantics are disabled, no events are dispatched.
    ///
    /// See [SemanticsNode.sendEvent] for a full description of the behavior.
    void sendSemanticsEvent(const SemanticsEvent& semanticsEvent);

    // // The bounding box of this render object's semantic information
    virtual Rect getSemanticBounds() const { return Rect(); }

    /// Removes all semantics from this render object and its descendants.
    ///
    /// Should only be called on objects whose [parent] is not a [RenderObject].
    ///
    /// Override this method if you instantiate new [SemanticsNode]s in an
    /// overridden [assembleSemanticsNode] method, to dispose of those nodes.
    virtual void clearSemantics();

    /// Mark this node as needing an update to its semantics description.
    ///
    /// This must be called whenever the semantics configuration of this
    /// [RenderObject] as annotated by [describeSemanticsConfiguration] changes in
    /// any way to update the semantics tree.
    void markNeedsSemanticsUpdate();

    void buildRendererChain(RenderObject* ancestor, std::vector<RenderObject*>& renderers);

    // /// Returns the semantics that this node would like to add to its parent. 
    std::shared_ptr<_SemanticsFragment> _getSemanticsForParent(bool mergeIntoParent, bool blockUserActions);

    std::shared_ptr<SemanticsConfiguration> _semanticsConfiguration();

    // // void _marksExplicitInMergeGroup(List<_InterestingSemanticsFragment> mergeGroup, {bool isMergeUp = false}); 
    void _marksExplicitInMergeGroup(std::vector<std::shared_ptr<_InterestingSemanticsFragment>> mergeGroup, bool isMergeUp = false); 
 
    // // void visitChildrenForSemantics(RenderObjectVisitor visitor); 
    virtual void visitChildrenForSemantics(RenderObjectVisitor visitor); 
 
    // // void assembleSemanticsNode( 
    // //   SemanticsNode node, 
    // //   SemanticsConfiguration config, 
    // //   Iterable<SemanticsNode> children, 
    // // ); 
    virtual void assembleSemanticsNode(SemanticsNode& node, SemanticsConfiguration config, std::vector<std::shared_ptr<SemanticsNode>> children);

    // // Override this method to handle pointer events that hit this render object. 
    virtual void handleEvent(std::shared_ptr<PointerEvent> event, const HitTestEntry<HitTestTarget>& entry) {}

    // // Returns a human understandable name. 
    virtual std::string toStringShort() const;

    /// Returns a description of the tree rooted at this node.
    /// If the prefix argument is provided, then every line in the output
    /// will be prefixed by that string.
    virtual std::string toStringDeep(const std::string& prefixLineOne, const std::string* prefixOtherLines, const int minLevel);

    std::string _withDebugActiveLayoutCleared(const std::function<std::string()>& fn);

    /// If a subclass has a "size" (the state controlled by `parentUsesSize`,
    /// whatever it is in the subclass, e.g. the actual `size` property of
    /// [RenderBox]), and the subclass verifies that in debug mode this "size"
    /// property isn't used when [debugCanParentUseSize] isn't set, then that
    /// subclass should override [debugResetSize] to reapply the current values of
    /// [debugCanParentUseSize] to that state.
    virtual void debugResetSize() { }

    bool getDebugDoingThisResize() {
        return _debugDoingThisResize;
    }

    bool getDebugDoingThisLayout() {
        return _debugDoingThisLayout;
    }
 
    void setNeedsCompositedLayerUpdate(bool needsCompositedLayerUpdate);
    // LayerHandle<ContainerLayer> getLayerHandle();
    LayerHandle<ContainerLayer> _layerHandle;
    void _paintWithContext(PaintingContext& context, const Offset& offset);
    bool getNeedsPaint() { return _needsPaint; };
    bool getWasRepaintBoundary() { return _wasRepaintBoundary; };
    bool getNeedsCompositedLayerUpdate() { return _needsCompositedLayerUpdate; };
    bool getNeedsLayout(){ return _needsLayout; };
    bool getNeedsSemanticsUpdate() { return _needsSemanticsUpdate; }
    void _layoutWithoutResize();
    void _updateCompositingBits();

    // Called when flushPaint() tries to make us paint but our layer is detached.
    // To make sure that our subtree is repainted when it's finally reattached,
    // even in the case where some ancestor layer is itself never marked dirty, we
    // have to mark our entire detached subtree as dirty and needing to be
    // repainted. That way, we'll eventually be repainted.
    void _skippedPaintingOnLayer();
    std::shared_ptr<SemanticsNode> getSemantics() { return _semantics; }
    void setSemantics(std::shared_ptr<SemanticsNode> semantics) { _semantics = semantics; }
    void _updateSemantics();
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
    virtual std::shared_ptr<OffsetLayer> updateCompositedLayer(std::shared_ptr<OffsetLayer> oldLayer) {
        assert(isRepaintBoundary() && "Should only be called on repaint boundaries");
        
        // FIXME: 使用std::make_shared可能比直接new更高效，但需确保OffsetLayer构造函数可访问
        return oldLayer ? std::move(oldLayer) : std::make_shared<OffsetLayer>();
    }

    /// Attempt to make (a portion of) this or a descendant [RenderObject] visible
    /// on screen.
    ///
    /// If `descendant` is provided, that [RenderObject] is made visible. If
    /// `descendant` is omitted, this [RenderObject] is made visible.
    ///
    /// The optional `rect` parameter describes which area of that [RenderObject]
    /// should be shown on screen. If `rect` is null, the entire
    /// [RenderObject] (as defined by its [paintBounds]) will be revealed. The
    /// `rect` parameter is interpreted relative to the coordinate system of
    /// `descendant` if that argument is provided and relative to this
    /// [RenderObject] otherwise.
    ///
    /// The `duration` parameter can be set to a non-zero value to bring the
    /// target object on screen in an animation defined by `curve`.
    ///
    /// See also:
    ///
    /// * [RenderViewportBase.showInViewport], which [RenderViewportBase] and
    ///   [SingleChildScrollView] delegate this method to.
    virtual void showOnScreen(
        std::shared_ptr<RenderObject> descendant,
        std::optional<Rect> rect,
        Duration duration = Duration::Zero(),
        Curve curve = Curves::ease
    );

    bool getNeedsLayout() const {
        return _needsLayout;
    }

protected:
    // [TODO]
    std::shared_ptr<ContainerLayer> getLayer() const {
        // [TODO]: debug info
        assert(!isRepaintBoundary() || 
            !_layerHandle.getLayer() || 
            std::static_pointer_cast<OffsetLayer>(_layerHandle.getLayer()));
        return _layerHandle.getLayer();
    }

    void setLayer(std::shared_ptr<ContainerLayer> newLayer) {
        // [TODO]: debug info
        assert(!isRepaintBoundary());

        _layerHandle.setLayer(newLayer);
    }

    PipelineOwner* _owner = nullptr;
    bool _needsLayout = true;
    RenderObject* _relayoutBoundary = nullptr;
    // bool _wasRepaintBoundary = false;

    bool _debugCanPerformMutations = true;
    bool _doingThisLayoutWithCallback = false;
    bool _debugDoingThisLayout = false;
    bool _debugDoingThisPaint = false;

    std::shared_ptr<SemanticsConfiguration> _cachedSemanticsConfiguration;
    std::shared_ptr<SemanticsNode> _semantics;
    bool _needsSemanticsUpdate = true;

    int64_t _depth = 0;
    RenderObject* _parent = nullptr;

    std::shared_ptr<const Constraints> _constraints;

    void _cleanRelayoutBoundary();

    void _propagateRelayoutBoundary();

    bool _debugMutationsLocked = false;

    bool _debugDoingThisResize = false;
    std::optional<bool> _debugCanParentUseSize;

    bool _needsCompositing = false;
    bool _needsCompositingBitsUpdate = false;
    bool _wasRepaintBoundary = false;
    bool _needsPaint = true;
    bool _needsCompositedLayerUpdate = false;

    bool debugProfileLayoutsEnabled = false;
    bool debugEnhanceLayoutTimelineArguments = false;
    bool debugPrintLayouts = false;
    static RenderObject* _debugActiveLayout;
    static RenderObject* _debugActivePaint;

    virtual bool alwaysNeedsCompositing() const { return false; }
    virtual void debugAssertDoesMeetConstraints() const {
    }

    /// OffsetLayer updateCompositedLayer({required covariant OffsetLayer? oldLayer}) {
    // bool _needsCompositing = false;

    /// bool _needsCompositingBitsUpdate = false;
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
    virtual void describeSemanticsConfiguration(SemanticsConfiguration& config) {
        // Nothing to do by default.
    }

private:
    static void _cleanChildRelayoutBoundary(std::shared_ptr<RenderObject>);
    static void _propagateRelayoutBoundaryToChild(std::shared_ptr<RenderObject>);
    bool _debugDisposed = false;
    bool _attached = false;
    bool _isRepaintBoundary = false;
    bool _debugSubtreeRelayoutRootAlreadyMarkedNeedsLayout();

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
    virtual ~_ContainerSemanticsFragment() {}
    void addAll(const std::vector<std::shared_ptr<_InterestingSemanticsFragment>>& fragments);
    std::vector<std::shared_ptr<_InterestingSemanticsFragment>> getMergeUpFragments();
    std::vector<std::shared_ptr<_InterestingSemanticsFragment>> mergeUpFragments;
    std::vector<std::vector<std::shared_ptr<_InterestingSemanticsFragment>>> siblingMergeGroups;
private:
};

/// A [_SemanticsFragment] that describes which concrete semantic information
/// a [RenderObject] wants to add to the [SemanticsNode] of its parent.
///
/// Specifically, it describes which children (as returned by [compileChildren])
/// should be added to the parent's [SemanticsNode] and which [config] should be
/// merged into the parent's [SemanticsNode].
class _InterestingSemanticsFragment : public _SemanticsFragment {
public:
    _InterestingSemanticsFragment(std::shared_ptr<RenderObject> owner, bool dropsSemanticsOfPreviousSiblings);
    virtual ~_InterestingSemanticsFragment() = default;
    std::shared_ptr<RenderObject> getOwner() const;
    void compileChildren(
        std::shared_ptr<Rect> parentSemanticsClipRect,
        std::shared_ptr<Rect> parentPaintClipRect,
        double elevationAdjustment,
        std::vector<SemanticsNode*>& result,
        std::vector<SemanticsNode*>& siblingNodes
    ) {}

    std::shared_ptr<SemanticsConfiguration> getConfig() { return config; }
    void markAsExplicit() {}
    void addAll(const std::vector<std::shared_ptr<_InterestingSemanticsFragment>>& fragments) {}
    bool hasConfigForParent() const { return true; }
    std::vector<std::shared_ptr<_InterestingSemanticsFragment>> mergeUpFragments;
    std::vector<std::shared_ptr<_InterestingSemanticsFragment>> getMergeUpFragments() { return mergeUpFragments; }

    void addTags(const std::vector<SemanticsTag>& tags);
    void addAncestor(RenderObject* ancestor);
    const std::vector<std::shared_ptr<RenderObject>>& getAncestorChain() const;
    void addAncestors(const std::vector<std::shared_ptr<RenderObject>>::iterator& begin, const std::vector<std::shared_ptr<RenderObject>>::iterator& end);


protected:
    std::shared_ptr<RenderObject> owner;
    std::shared_ptr<SemanticsConfiguration> config;
    std::vector<std::shared_ptr<RenderObject>> ancestorChain;
    std::set<SemanticsTag>* tagsForChildren;
};

/// An [_InterestingSemanticsFragment] that produces the root [SemanticsNode] of
/// the semantics tree.
///
/// The root node is available as the only element in the Iterable returned by
/// [children].
class _RootSemanticsFragment : public _InterestingSemanticsFragment {
public:
    _RootSemanticsFragment(std::shared_ptr<RenderObject> owner, bool dropsSemanticsOfPreviousSiblings);
    virtual ~_RootSemanticsFragment() = default;
    void compileChildren(
        std::shared_ptr<Rect> parentSemanticsClipRect,
        std::shared_ptr<Rect> parentPaintClipRect,
        double elevationAdjustment,
        std::vector<SemanticsNode*>& result,
        std::vector<SemanticsNode*>& siblingNodes
    );

    std::shared_ptr<SemanticsConfiguration> getConfig();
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
    _IncompleteSemanticsFragment(SemanticsConfiguration* config, std::shared_ptr<RenderObject> owner);
    virtual ~_IncompleteSemanticsFragment() = default;
    void addAll(const std::vector<std::shared_ptr<_InterestingSemanticsFragment>>& fragments);

    void compileChildren(std::shared_ptr<Rect> parentSemanticsClipRect, std::shared_ptr<Rect> parentPaintClipRect, double elevationAdjustment, std::vector<SemanticsNode*>& result, std::vector<SemanticsNode*>& siblingNodes);

    std::shared_ptr<SemanticsConfiguration> getConfig();

    void markAsExplicit();

private:
    std::shared_ptr<SemanticsConfiguration> config;
};

/// Helper class that keeps track of the geometry of a [SemanticsNode].
///
/// It is used to annotate a [SemanticsNode] with the current information for
/// [SemanticsNode.rect] and [SemanticsNode.transform].
class _SemanticsGeometry {
public:
    _SemanticsGeometry(std::shared_ptr<Rect> parentSemanticsClipRect,
                       std::shared_ptr<Rect> parentPaintClipRect,
                       const std::vector<std::shared_ptr<RenderObject>> ancestors);

    const Matrix4& getTransform() const;
    std::shared_ptr<Rect> getSemanticsClipRect() const;
    std::shared_ptr<Rect> getPaintClipRect() const;
    const Rect& getRect() const;
    bool getMarkAsHidden() const;
    bool getDropFromTree() { return _rect.isEmpty() || _transform.isZero(); }

private:
    std::shared_ptr<Rect> _paintClipRect;
    std::shared_ptr<Rect> _semanticsClipRect;
    Matrix4 _transform;
    Rect _rect;
    bool _markAsHidden;

    void _computeValues(std::shared_ptr<Rect> parentSemanticsClipRect,
                        std::shared_ptr<Rect> parentPaintClipRect,
                        const std::vector<std::shared_ptr<RenderObject>> ancestors);
    static std::shared_ptr<Rect> _transformRect(std::shared_ptr<Rect> rect, Matrix4& transform);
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
        std::shared_ptr<RenderObject> owner,
        bool dropsSemanticsOfPreviousSiblings
    );

    void mergeSiblingGroup(
        std::shared_ptr<Rect> parentSemanticsClipRect,
        std::shared_ptr<Rect> parentPaintClipRect,
        std::vector<SemanticsNode*>& result,
        std::set<int>& usedSemanticsIds
    );

    void compileChildren(
        std::shared_ptr<Rect> parentSemanticsClipRect,
        std::shared_ptr<Rect> parentPaintClipRect,
        double elevationAdjustment,
        std::vector<SemanticsNode*>& result,
        std::vector<SemanticsNode*>& siblingNodes
    );

    std::shared_ptr<SemanticsConfiguration> getConfig();
    void addAll(const std::vector<std::shared_ptr<_InterestingSemanticsFragment>>& fragments);
    void addTags(const std::vector<SemanticsTag>& tags);
    void markAsExplicit();
    bool hasConfigForParent() const;
    bool needsGeometryUpdate() const;

protected:
    // virtual void addTagsInternal(const std::vector<SemanticsTag>& tags);
    void ensureConfigIsWritable();

private:
    bool mergeIntoParent;
    bool _isConfigWritable = false;
    bool mergesToSibling = false;
    std::shared_ptr<SemanticsConfiguration> config;
    std::vector<std::vector<std::shared_ptr<_InterestingSemanticsFragment>>> siblingMergeGroups;
    std::vector<std::shared_ptr<_InterestingSemanticsFragment>> children;
    bool _isExplicit;
    std::shared_ptr<_SemanticsGeometry> _computeSemanticsGeometry(
        std::shared_ptr<Rect>  parentSemanticsClipRect,
        std::shared_ptr<Rect>  parentPaintClipRect
    );
};

// TODO this is fake and parameters are wrong
class DiagnosticsDebugCreator : public DiagnosticsProperty<bool> {
public:
    /// Create a DiagnosticsProperty with its value initialized to the input value.
    /// The property name is set to "debugCreator" and the diagnostic level is set to hidden.
    DiagnosticsDebugCreator(bool value);
};

/// Parent data to support a doubly-linked list of children.
///
/// The children can be traversed using [nextSibling] or [previousSibling],
/// which can be called on the parent data of the render objects
/// obtained via [ContainerRenderObjectMixin.firstChild] or
/// [ContainerRenderObjectMixin.lastChild].
template<typename SuperClass, typename ChildType>
class ContainerParentDataMixin : public SuperClass {
    static_assert(std::is_base_of<RenderObject, ChildType>::value,
        "ChildType must be derived from RenderObject");
    static_assert(std::is_base_of_v<ParentData, SuperClass>);

public:
    /// The previous sibling in the parent's child list.
    std::shared_ptr<ChildType> previousSibling = nullptr;
    
    /// The next sibling in the parent's child list.
    std::shared_ptr<ChildType> nextSibling = nullptr;

    /// Clear the sibling pointers.
    void detach() override {
        // Pointers to siblings must be nulled before detaching ParentData.
        assert(previousSibling == nullptr && 
            "Pointers to siblings must be nulled before detaching ParentData.");
        assert(nextSibling == nullptr && 
            "Pointers to siblings must be nulled before detaching ParentData.");
            
        ParentData::detach();
    }
};

template <typename SuperClass, typename ChildType, typename ParentDataType>
class ContainerRenderObjectMixin : public SuperClass {
    // static_assert(std::is_base_of_v<ContainerParentDataMixin<SuperClass, ChildType>, ParentDataType>,
    //               "ParentDataType must extend ContainerParentDataMixin<ChildType>");
    static_assert(std::is_base_of_v<RenderObject, ChildType>,
        "ChildType must be derived from RenderObject");
public:
    /// The number of children.
    int64_t getChildCount() const { return _childCount; }

    /// Checks whether the given render object has the correct [runtimeType] to be
    /// a child of this render object.
    ///
    /// Does nothing if assertions are disabled.
    ///
    /// Always returns true.
    bool debugValidateChild(std::shared_ptr<ChildType> child) {
        assert(([this, child]() -> bool {
            if (std::static_pointer_cast<ChildType>(child) == nullptr) {
                assert(false && "Child type mismatch");
            }
            return true;
        })());
        return true;
    }

    /// Insert child into this render object's child list after the given child.
    ///
    /// If `after` is null, then this inserts the child at the start of the list,
    /// and the child becomes the new [firstChild].
    virtual void insert(std::shared_ptr<ChildType> child, std::shared_ptr<ChildType> after = nullptr) {
        // [TODO] : assert需要进一步修改
        // assert(child.get() != this && "A RenderObject cannot be inserted into itself.");
        // assert(after.get() != this && "A RenderObject cannot be both parent and sibling.");
        assert(child != after && "Cannot insert after itself.");
        assert(child != _firstChild);
        assert(child != _lastChild);
    
        this->adoptChild(child);
        _insertIntoChildList(child, after);
    }

    /// Append child to the end of this render object's child list.
    void add(std::shared_ptr<ChildType> child) {
        insert(child, _lastChild);
    }


    /// Add all the children to the end of this render object's child list.
    void addAll(const std::vector<std::shared_ptr<ChildType>>& children) {
        if (!children.empty()) {
            for (auto& child : children) {
                add(child);
            }
        }
    }

    /// Remove this child from the child list.
    ///
    /// Requires the child to be present in the child list.
    virtual void remove(std::shared_ptr<ChildType> child) {
        _removeFromChildList(child);
        this->dropChild(child);
    }

    /// Remove all children from this render object's child list.
    ///
    /// More efficient than removing them individually.
    virtual void removeAll() {
        std::shared_ptr<ChildType> child = _firstChild;
        while (child) {
            std::shared_ptr<ParentDataType> childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
            std::shared_ptr<ChildType> next = childParentData->nextSibling;
            childParentData->previousSibling = nullptr;
            childParentData->nextSibling = nullptr;
            
            this->dropChild(child);
            child = next;
        }
        _firstChild = nullptr;
        _lastChild = nullptr;
        _childCount = 0;
    }

    /// Move the given `child` in the child list to be after another child.
    ///
    /// More efficient than removing and re-adding the child. Requires the child
    /// to already be in the child list at some position. Pass null for `after` to
    /// move the child to the start of the child list.
    virtual void move(std::shared_ptr<ChildType> child, std::shared_ptr<ChildType> after = nullptr) {
        // [TODO]: 类型不匹配
        // assert(child.get() != this);
        // assert(after.get() != this);
        assert(child != after);
        assert(child->getParent() == this);
        
        std::shared_ptr<ParentDataType> childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
        assert(childParentData != nullptr);
        
        if (childParentData->previousSibling == after) {
          return;
        }
        
        _removeFromChildList(child);
        _insertIntoChildList(child, after);
        
        this->markNeedsLayout();
    }

    void attach(PipelineOwner* owner) override {
        RenderObject::attach(owner);
        std::shared_ptr<ChildType> child = _firstChild;
        while (child != nullptr) {
          child->attach(owner);
          std::shared_ptr<ParentDataType> childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
          assert(childParentData != nullptr);
          child = childParentData->nextSibling;
        }
    }

    void detach() override {
        RenderObject::detach();
        std::shared_ptr<ChildType> child = _firstChild;
        while (child != nullptr) {
          child->detach();
          std::shared_ptr<ParentDataType> childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
          assert(childParentData != nullptr);
          child = childParentData->nextSibling;
        }
    }

    void redepthChildren() override {
        std::shared_ptr<ChildType> child = _firstChild;
        while (child != nullptr) {
          this->redepthChild(child);
          std::shared_ptr<ParentDataType> childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
          assert(childParentData != nullptr);
          child = childParentData->nextSibling;
        }
    }

    void visitChildren(RenderObjectVisitor visitor) override {
        std::shared_ptr<ChildType> child = _firstChild;
        while (child != nullptr) {
            visitor(child);
            std::shared_ptr<ParentDataType> childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
            assert(childParentData != nullptr);
            child = childParentData->nextSibling;
        }
    }

    // [TODO]: debug do not support now
    // std::vector<DiagnosticsNode> debugDescribeChildren() override;
    std::shared_ptr<ChildType> getFirstChild() const {return _firstChild;}
    std::shared_ptr<ChildType> getLastChild() const {return _lastChild;}

    /// The previous child before the given child in the child list.
    std::shared_ptr<ChildType> childBefore(std::shared_ptr<ChildType> child) {
        assert(child->getParent() == this);
        std::shared_ptr<ParentDataType> childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
        assert(childParentData != nullptr);
        return childParentData->previousSibling;
    }

    /// The next child after the given child in the child list.
    std::shared_ptr<ChildType> childAfter(std::shared_ptr<ChildType> child){
        assert(child->getParent() == this);
        std::shared_ptr<ParentDataType> childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
        assert(childParentData != nullptr);
        return childParentData->nextSibling;
    }

protected:
    bool _debugUltimatePreviousSiblingOf(std::shared_ptr<ChildType> child, std::shared_ptr<ChildType> equals = nullptr) {
        std::shared_ptr<ParentDataType> childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
        while (childParentData->previousSibling != nullptr) {
            assert(childParentData->previousSibling != child);
            child = childParentData->previousSibling;
            childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
        }
        return child == equals;
    }

    bool _debugUltimateNextSiblingOf(std::shared_ptr<ChildType> child, std::shared_ptr<ChildType> equals = nullptr) {
        std::shared_ptr<ParentDataType> childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
        while (childParentData->nextSibling != nullptr) {
            assert(childParentData->nextSibling != child);
            child = childParentData->nextSibling;
            childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
        }
        return child == equals;
    }

    void _insertIntoChildList(std::shared_ptr<ChildType> child, std::shared_ptr<ChildType> after = nullptr) {
        std::shared_ptr<ParentDataType> childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
        assert(childParentData->nextSibling == nullptr);
        assert(childParentData->previousSibling == nullptr);
    
        _childCount += 1;
        assert(_childCount > 0);
    
        if (after == nullptr) {
            // insert at the start (_firstChild)
            childParentData->nextSibling = _firstChild;
            if (_firstChild != nullptr) {
                std::shared_ptr<ParentDataType> firstChildParentData = 
                    std::static_pointer_cast<ParentDataType>(_firstChild->parentData);
                firstChildParentData->previousSibling = child;
            }
            _firstChild = child;
            if (_lastChild == nullptr) {
                _lastChild = child;
            }
        } else {
            assert(_firstChild != nullptr);
            assert(_lastChild != nullptr);
            assert(_debugUltimatePreviousSiblingOf(after, _firstChild));
            assert(_debugUltimateNextSiblingOf(after, _lastChild));
    
            std::shared_ptr<ParentDataType>afterParentData = 
                std::static_pointer_cast<ParentDataType>(after->parentData);
            if (afterParentData->nextSibling == nullptr) {
                // insert at the end (_lastChild); we'll end up with two or more children
                assert(after == _lastChild);
                childParentData->previousSibling = after;
                afterParentData->nextSibling = child;
                _lastChild = child;
            } else {
                // insert in the middle; we'll end up with three or more children
                // set up links from child to siblings
                std::shared_ptr<ParentDataType> childPreviousSiblingParentData = afterParentData;
                std::shared_ptr<ParentDataType> childNextSiblingParentData = 
                    std::static_pointer_cast<ParentDataType>(afterParentData->nextSibling->parentData);
                // set up links from siblings to child
                childParentData->nextSibling = afterParentData->nextSibling;
                childParentData->previousSibling = after;
    
                childPreviousSiblingParentData->nextSibling = child;
                childNextSiblingParentData->previousSibling = child;
    
                assert(afterParentData->nextSibling == child);
            }
        }
    }
    
    void _removeFromChildList(std::shared_ptr<ChildType> child) {
        std::shared_ptr<ParentDataType> childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
        assert(_debugUltimatePreviousSiblingOf(child, _firstChild));
        assert(_debugUltimateNextSiblingOf(child, _lastChild));
        assert(_childCount > 0);
    
        if (childParentData->previousSibling) {
            std::shared_ptr<ParentDataType> prevData = std::static_pointer_cast<ParentDataType>(
                childParentData->previousSibling->parentData);
            prevData->nextSibling = childParentData->nextSibling;
        } else {
            _firstChild = childParentData->nextSibling;
        }
    
        if (childParentData->nextSibling) {
            std::shared_ptr<ParentDataType> nextData = std::static_pointer_cast<ParentDataType>(
                childParentData->nextSibling->parentData);
            nextData->previousSibling = childParentData->previousSibling;
        } else {
            _lastChild = childParentData->previousSibling;
        }
    
        childParentData->previousSibling = nullptr;
        childParentData->nextSibling = nullptr;
        --_childCount;
    }

private:
    int64_t _childCount = 0;
    std::shared_ptr<ChildType> _firstChild = nullptr;
    std::shared_ptr<ChildType> _lastChild = nullptr;
};

/// Generic mixin for render objects with one child.
///
/// Provides a child model for a render object subclass that has
/// a unique child, which is accessible via the [child] getter.
///
/// This mixin is typically used to implement render objects created
/// in a [SingleChildRenderObjectWidget].
template<typename SuperClass, typename ChildType>
class RenderObjectWithChildMixin : public SuperClass {

static_assert(std::is_base_of_v<RenderObject, ChildType>, "RenderObject Child must be a subclass of RenderObject");
static_assert(std::is_base_of_v<RenderObject, SuperClass>);

public:
    /// Checks whether the given render object has the correct [runtimeType] to be
    /// a child of this render object.
    ///
    /// Does nothing if assertions are disabled.
    ///
    /// Always returns true.
    bool debugValidateChild(const RenderObject& child) {
        // [TODO]: debug info
        // assert(() {
        //   if (child is! ChildType) {
        //     throw FlutterError.fromParts(<DiagnosticsNode>[
        //       ErrorSummary(
        //         'A $runtimeType expected a child of type $ChildType but received a '
        //         'child of type ${child.runtimeType}.',
        //       ),
        //       ErrorDescription(
        //         'RenderObjects expect specific types of children because they '
        //         'coordinate with their children during layout and paint. For '
        //         'example, a RenderSliver cannot be the child of a RenderBox because '
        //         'a RenderSliver does not understand the RenderBox layout protocol.',
        //       ),
        //       ErrorSpacer(),
        //       DiagnosticsProperty<Object?>(
        //         'The $runtimeType that expected a $ChildType child was created by',
        //         debugCreator,
        //         style: DiagnosticsTreeStyle.errorProperty,
        //       ),
        //       ErrorSpacer(),
        //       DiagnosticsProperty<Object?>(
        //         'The ${child.runtimeType} that did not match the expected child type '
        //         'was created by',
        //         child.debugCreator,
        //         style: DiagnosticsTreeStyle.errorProperty,
        //       ),
        //     ]);
        //   }
        //   return true;
        // }());
        return true;
    }

    /// The render object's unique child.
    const std::shared_ptr<ChildType>& getChild() { return _child; }

    void setChild(std::shared_ptr<ChildType> value) {
        if (_child) {
            this->dropChild(_child);
        }
        _child = value;
        if (_child) {
            this->adoptChild(_child);
        }
    }

    void attach(PipelineOwner* owner) override {
        RenderObject::attach(owner);
        if (_child) {
            _child->attach(owner);
        }
    }

    void detach() override {
        RenderObject::detach();
        if (_child) {
            _child->detach();
        }
    }

    void redepthChildren() override {
        if (_child) {
          this->redepthChild(_child);
        }
    }

    void visitChildren(RenderObjectVisitor visitor) override {
        if (_child) {
          visitor(_child);
        }
    }

    // [TODO] debug info
    // @override
    // List<DiagnosticsNode> debugDescribeChildren() {
    //   return child != null ? <DiagnosticsNode>[child!.toDiagnosticsNode(name: 'child')] : <DiagnosticsNode>[];
    // }

protected:
    std::shared_ptr<ChildType> _child;
};

/// Mixin for [RenderObject] that will call [systemFontsDidChange] whenever the
/// system fonts change.
///
/// System fonts can change when the OS installs or removes a font. Use this
/// mixin if the [RenderObject] uses [TextPainter] or [Paragraph] to correctly
/// update the text when it happens.
// [TODO] 组合RenderObject而不是继承
template<typename SuperClass>
class RelayoutWhenSystemFontsChangeMixin : public SuperClass {
static_assert(std::is_base_of_v<RenderObject, SuperClass>);
public:
    explicit RelayoutWhenSystemFontsChangeMixin() {}

protected:
    /// A callback that is called when system fonts have changed.
    ///
    /// The framework defers the invocation of the callback to the
    /// [SchedulerPhase.transientCallbacks] phase to ensure that the
    /// [RenderObject]'s text layout is still valid when user interactions are in
    /// progress (which usually take place during the [SchedulerPhase.idle] phase).
    ///
    /// By default, [markNeedsLayout] is called on the [RenderObject]
    /// implementing this mixin.
    ///
    /// Subclass should override this method to clear any extra cache that depend
    /// on font-related metrics.
    virtual void systemFontsDidChange() {
        this->markNeedsLayout();
    }


    /// Attaches the object to the pipeline owner.
    void attach(PipelineOwner* owner) override {
        // Call the base class implementation.
        SuperClass::attach(owner);

        // If there's a pending callback, it implies this node was detached
        // between the idle phase and the next transientCallbacks phase. The tree
        // cannot be mutated between those two phases, so this should never happen.
        assert(!_hasPendingSystemFontsDidChangeCallBack);

        // [TODO] : depend on class PaintingBinding
        // Register the listener for system fonts changes.
        // PaintingBinding::getInstance().systemFonts().addListener([this]() {
        //     _scheduleSystemFontsUpdate();
        // });
    }

    /// Detaches the object from the pipeline owner.
    void detach() override {
        assert(!_hasPendingSystemFontsDidChangeCallBack);

        // [TODO] : depend on class PaintingBinding
        // Remove the listener for system fonts changes.
        // PaintingBinding::getInstance().systemFonts().removeListener([this]() {
        //     _scheduleSystemFontsUpdate();
        // });

        // Call the base class implementation.
        SuperClass::detach();
    }

private:
    /// Schedules a system fonts update callback.
    // [TODO] : SchedulerBinding.instance和scheduleFrameCallback暂未实现
    void _scheduleSystemFontsUpdate() {
        // [TODO] : SchedulerBinding.instance暂未实现
        assert(
            SchedulerBinding::getInstance().getSchedulerPhase() == SchedulerPhase::IDLE &&
            "RelayoutWhenSystemFontsChangeMixin::_scheduleSystemFontsUpdate() called during an invalid phase."
        );

        if (_hasPendingSystemFontsDidChangeCallBack) {
            return;
        }

        _hasPendingSystemFontsDidChangeCallBack = true;

        SchedulerBinding::getInstance().scheduleFrameCallback([this](Duration timeStamp) {
            assert(_hasPendingSystemFontsDidChangeCallBack);
            _hasPendingSystemFontsDidChangeCallBack = false;

            assert(
                this->attached() || (this->getDebugDisposed() != std::nullopt ? this->getDebugDisposed() : true) &&
                "Object is detached but not disposed."
            );

            if (this->attached()) {
                systemFontsDidChange();
            }
        });
    }


    bool _hasPendingSystemFontsDidChangeCallBack = false;
};
} // namespace keels

namespace std {
    template <>
    struct hash<keels::_LocalSemanticsHandle> {
        std::size_t operator()(const keels::_LocalSemanticsHandle& obj) const {
            return std::hash<const void*>()(&obj);
        }
    };

    template <>
    struct hash<keels::PipelineOwner> {
        std::size_t operator()(const keels::PipelineOwner& obj) const {
            return std::hash<const void*>()(&obj);
        }
    };

    template <>
    struct hash<keels::RenderObject> {
        std::size_t operator()(const keels::RenderObject& obj) const {
            return std::hash<const void*>()(&obj);
        }
    };
} // namespace std
#endif // FLUTTER_LIB_RENDERING_OBJECT_H
