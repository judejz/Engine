#include <memory>
#include <map>
#include "object.h"
#include "flutter/lib/foundation/memory_allocations.h"
#include "flutter/lib/painting/matrix_utils.h"
#include "flutter/lib/painting/clip.h"

namespace keels {

_LocalSemanticsHandle::_LocalSemanticsHandle(PipelineOwner* owner, VoidCallback listener) 
    : SemanticsHandle(nullptr), listener(listener), _owner(owner) { 
    // TODO(polina-c): stop duplicating code across disposables 
    // https://github.com/flutter/flutter/issues/137435  
    if (kFlutterMemoryAllocationsEnabled) { 
        FlutterMemoryAllocations::instance().dispatchObjectCreated( 
            "package:flutter/rendering.dart",  
            "_LocalSemanticsHandle", 
            this 
        ); 
    } 
 
    if (listener) { 
        // FIXME: 如果 addListener 内部涉及动态内存分配或查找操作，可能会出现性能问题，因为可能存在内存碎片和查找开销。 
        // [TODO] semantics need addListener
        // _owner->getSemanticsOwner()->addListener(listener);
    } 
} 
 
void _LocalSemanticsHandle::dispose() { 
    // TODO(polina-c): stop duplicating code across disposables 
    // https://github.com/flutter/flutter/issues/137435  
    if (kFlutterMemoryAllocationsEnabled) { 
        FlutterMemoryAllocations::instance().dispatchObjectDisposed(this); 
    } 
 
    if (listener) { 
        // FIXME: 如果 removeListener 内部涉及动态内存分配或查找操作，可能会出现性能问题，因为可能存在内存碎片和查找开销。
        // [TODO] semantics need addListener
        // _owner->getSemanticsOwner()->removeListener(listener);
    } 
    _owner->_didDisposeSemanticsHandle();
} 

PaintingContext::PaintingContext(std::shared_ptr<ContainerLayer> containerLayer, const Rect& estimatedBounds)
    : _containerLayer(containerLayer), _estimatedBounds(estimatedBounds) {}

void PaintingContext::repaintCompositedChild(RenderObject& child, bool debugAlsoPaintedParent) {
    assert(child.getNeedsPaint());
    _repaintCompositedChild(child, debugAlsoPaintedParent);
}

void PaintingContext::_repaintCompositedChild(
    RenderObject& child,
    bool debugAlsoPaintedParent,
    std::shared_ptr<PaintingContext> childContext
) {
    assert(child.isRepaintBoundary());
    assert([&]() {
        child.debugRegisterRepaintBoundaryPaint(debugAlsoPaintedParent, true);
        return true;
    }());

    auto childLayer = std::static_pointer_cast<OffsetLayer>(child._layerHandle.getLayer());
    if (!childLayer) {
        assert(debugAlsoPaintedParent);

        assert(!child._layerHandle.getLayer());
        auto layer = child.updateCompositedLayer(nullptr);
        // [TODO] keels::LayerHandle<keels::ContainerLayer> = std::shared_ptr<keels::OffsetLayer>
        // child._layerHandle = childLayer = layer;
    } else {
        assert(debugAlsoPaintedParent || childLayer->getAttached());
        Offset debugOldOffset;
        assert([&]() {
            debugOldOffset = childLayer->getOffset();
            return true;
        }());

        childLayer->removeAllChildren();
        auto updatedLayer = child.updateCompositedLayer(childLayer);
        assert(updatedLayer == childLayer);
        assert(debugOldOffset == updatedLayer->getOffset());
    }
    child.setNeedsCompositedLayerUpdate(false);

    assert(child._layerHandle.getLayer() == childLayer);
    assert(std::static_pointer_cast<OffsetLayer>(child._layerHandle.getLayer()));

    // [TODO] RenderObject need to add debugCreator
    //  assert([&]() {
    //     childLayer->debugCreator = child.debugCreator ? child.debugCreator : child.runtimeType;
    //     return true;
    // }());

    if (!childContext) {
        childContext = std::make_shared<PaintingContext>(childLayer, child.getPaintBounds());
    }

    child._paintWithContext(*childContext, Offset::zero);

    assert(child._layerHandle.getLayer() == childLayer);
    childContext->stopRecordingIfNeeded();
}

void PaintingContext::updateLayerProperties(RenderObject& child) {
    assert(child.isRepaintBoundary() && child.getWasRepaintBoundary());
    assert(!child.getNeedsPaint());
    assert(child._layerHandle.getLayer());

    auto childLayer = std::static_pointer_cast<OffsetLayer>(child._layerHandle.getLayer());
    Offset debugOldOffset;
    assert([&]() {
        debugOldOffset = childLayer->getOffset();
        return true;
    }());

    auto updatedLayer = child.updateCompositedLayer(childLayer);
    assert(updatedLayer == childLayer);
    assert(debugOldOffset == updatedLayer->getOffset());
    child.setNeedsCompositedLayerUpdate(false);
}

void PaintingContext::debugInstrumentRepaintCompositedChild(RenderObject& child, bool debugAlsoPaintedParent, std::shared_ptr<PaintingContext> customContext) {
    assert([&]() {
        _repaintCompositedChild(child, debugAlsoPaintedParent, customContext);
        return true;
    }());
}

void PaintingContext::paintChild(RenderObject& child, const Offset& offset) {
    assert([&]() {
        // debugOnProfilePaint?.call(child);
        return true;
    }());

    if (child.isRepaintBoundary()) {
        stopRecordingIfNeeded();
        _compositeChild(child, offset);
    } else if (child.getWasRepaintBoundary()) {
        assert(std::static_pointer_cast<OffsetLayer>(child._layerHandle.getLayer()));
        child._layerHandle.getLayer() = nullptr;
        child._paintWithContext(*this, offset);
    } else {
        child._paintWithContext(*this, offset);
    }
}

void PaintingContext::_compositeChild(RenderObject& child, const Offset& offset) {
    assert(!_isRecording);
    assert(child.isRepaintBoundary());
    assert(!_canvas || _canvas->getSaveCount() == 1);

    if (child.getNeedsPaint() || !child.getWasRepaintBoundary()) {
        repaintCompositedChild(child, true);
    } else {
        if (child.getNeedsCompositedLayerUpdate()) {
            updateLayerProperties(child);
        }

        // [TODO] renderobject add debugCreator
        // assert([&]() {
        //     child.debugRegisterRepaintBoundaryPaint();
        //     child._layerHandle.getLayer()->debugCreator = child.debugCreator ? child.debugCreator : &child;
        //     return true;
        // }());
    }
    assert(std::static_pointer_cast<OffsetLayer>(child._layerHandle.getLayer()));
    auto childOffsetLayer = std::static_pointer_cast<OffsetLayer>(child._layerHandle.getLayer());
    childOffsetLayer->setOffset(offset);
    appendLayer(childOffsetLayer);
}

void PaintingContext::appendLayer(std::shared_ptr<Layer> layer) {
    assert(!_isRecording);
    layer->remove();
    _containerLayer->append(layer);
}

bool PaintingContext::isRecording() {
    return _isRecording;
}

void PaintingContext::_startRecording() {
    assert(!_isRecording);
    _currentLayer = std::make_shared<PictureLayer>(_estimatedBounds);
    // [TODO] ui.PictureRecorder();
    // _recorder = std::make_shared<flutter::PictureRecorder>();
    // _canvas = std::make_shared<flutter::Canvas>(_recorder.get());
    _containerLayer->append(_currentLayer);
    _isRecording = true;
}

void PaintingContext::stopRecordingIfNeeded() {
    if (!_isRecording) {
        return;
    }

    // [TODO] painting.dart 6435 dart2cpp ffi
    // _currentLayer->setPicture(_recorder->endRecording());
    _currentLayer = nullptr;
    _recorder = nullptr;
    _canvas = nullptr;
    _isRecording = false;
}

flutter::Canvas& PaintingContext::getCanvas() {
    if (!_canvas) {
        _startRecording();
    }

    return *_canvas;
}

void PaintingContext::setIsComplexHint() {
    if (!_currentLayer) {
        _startRecording();
    }

    _currentLayer->setIsComplexHint(true);
}

void PaintingContext::setWillChangeHint() {
    if (!_currentLayer) {
        _startRecording();
    }

    _currentLayer->setWillChangeHint(true);
}

void PaintingContext::pushLayer(
    std::shared_ptr<ContainerLayer> childLayer,
    PaintingContextCallback painter,
    const Offset& offset,
    Rect* childPaintBounds
) {
    if (childLayer->hasChildren()) {
        childLayer->removeAllChildren();
    }

    stopRecordingIfNeeded();
    appendLayer(childLayer);

    auto childContext = createChildContext(childLayer, childPaintBounds ? *childPaintBounds : _estimatedBounds);
    painter(*(childContext.get()), offset);
    childContext->stopRecordingIfNeeded();
}

std::shared_ptr<PaintingContext> PaintingContext::createChildContext(
    std::shared_ptr<ContainerLayer> childLayer,
    const Rect& bounds
) {
    return std::make_shared<PaintingContext>(childLayer, bounds);
}

std::shared_ptr<ClipRectLayer> PaintingContext::pushClipRect(bool needsCompositing, const Offset& offset, const Rect& clipRect, PaintingContextCallback painter, Clip clipBehavior, std::shared_ptr<ClipRectLayer> oldLayer) {
    if (clipBehavior == Clip::NONE) {
        painter(*this, offset);
        return nullptr;
    }

    Rect offsetClipRect = clipRect.shift(offset);

    if (needsCompositing) {
        auto layer = oldLayer ? oldLayer : std::make_shared<ClipRectLayer>();
        layer->setClipRect(offsetClipRect);
        layer->setClipBehavior(clipBehavior);
        pushLayer(layer, painter, offset, &offsetClipRect);
        return layer;
    } else {
        // [TODO] lib/painting/clip
        // clipRectAndPaint(offsetClipRect, clipBehavior, offsetClipRect, [this, &painter, &offset]() {
        //     painter(*this, offset);
        // });
        return nullptr;
    }
}

std::shared_ptr<ClipRRectLayer> PaintingContext::pushClipRRect(bool needsCompositing, const Offset& offset, const Rect& bounds, const RRect& clipRRect, PaintingContextCallback painter, Clip clipBehavior, std::shared_ptr<ClipRRectLayer> oldLayer) {
    if (clipBehavior == Clip::NONE) {
        painter(*this, offset);
        return nullptr;
    }

    Rect offsetBounds = bounds.shift(offset);
    RRect offsetClipRRect = clipRRect.shift(offset);

    if (needsCompositing) {
        auto layer = oldLayer ? oldLayer : std::make_shared<ClipRRectLayer>();
        layer->setClipRRect(offsetClipRRect);
        layer->setClipBehavior(clipBehavior);
        pushLayer(layer, painter, offset, &offsetBounds);
        return layer;
    } else {
        // [TODO] lib/painting/clip
        // clipRRectAndPaint(offsetClipRRect, clipBehavior, offsetBounds, [this, &painter, &offset]() {
        //     painter(*this, offset);
        // });
        return nullptr;
    }
}

std::shared_ptr<ClipPathLayer> PaintingContext::pushClipPath(bool needsCompositing, const Offset& offset, const Rect& bounds, fml::RefPtr<Path> clipPath, PaintingContextCallback painter, Clip clipBehavior, std::shared_ptr<ClipPathLayer> oldLayer) {
    if (clipBehavior == Clip::NONE) {
        painter(*this, offset);
        return nullptr;
    }

    Rect offsetBounds = bounds.shift(offset);
    // [TODO] lib/ui/painting/path.cc CanvasPath::shift
    // Path offsetClipPath = clipPath.shift(offset);
    fml::RefPtr<Path> offsetClipPath = clipPath;
    if (needsCompositing) {
        auto layer = oldLayer ? oldLayer : std::make_shared<ClipPathLayer>();
        layer->setClipPath(offsetClipPath);
        layer->setClipBehavior(clipBehavior);
        pushLayer(layer, painter, offset, &offsetBounds);
        return layer;
    } else {
        // [TODO] lib/painting/clip
        clipPathAndPaint(offsetClipPath, clipBehavior, offsetBounds, [this, &painter, &offset]() {
            painter(*this, offset);
        });
        return nullptr;
    }
}

std::shared_ptr<ColorFilterLayer> PaintingContext::pushColorFilter(const Offset& offset, std::shared_ptr<ColorFilter> colorFilter, PaintingContextCallback painter, std::shared_ptr<ColorFilterLayer> oldLayer) {
    auto layer = oldLayer ? oldLayer : std::make_shared<ColorFilterLayer>();
    layer->setColorFilter(colorFilter);
    pushLayer(layer, painter, offset);
    return layer;
}

std::shared_ptr<TransformLayer> PaintingContext::pushTransform(bool needsCompositing, const Offset& offset, const Matrix4& transform, PaintingContextCallback painter, std::shared_ptr<TransformLayer> oldLayer) {
    Matrix4 effectiveTransform = Matrix4::translationValues(offset.dx(), offset.dy(), 0.0);
    effectiveTransform.multiply(transform);
    effectiveTransform.translate(-offset.dx(), -offset.dy());
    if (needsCompositing) {
        auto layer = oldLayer ? oldLayer : std::make_shared<TransformLayer>(transform, offset);
        layer->setTransform(effectiveTransform);
        // [TODO]: debug compile
        // Rect tempRect = MatrixUtils::inverseTransformRect(effectiveTransform, _estimatedBounds);
        Rect tempRect(0.0, 0.0, 0.0, 0.0);
        pushLayer(layer, painter, offset, &tempRect);
        return layer;
    } else {
        _canvas->save();
        // [TODO] ui/painting/canvas.h Canvas::transform(const tonic::Float64List& matrix4)
        // _canvas->transform(effectiveTransform);
        painter(*this, offset);
        _canvas->restore();
        return nullptr;
    }
}

std::shared_ptr<OpacityLayer> PaintingContext::pushOpacity(const Offset& offset, int alpha, PaintingContextCallback painter, std::shared_ptr<OpacityLayer> oldLayer) {
    auto layer = oldLayer ? oldLayer : std::make_shared<OpacityLayer>();
    layer->setAlpha(alpha);
    layer->setOffset(offset);
    pushLayer(layer, painter, Offset::zero);
    return layer;
}

std::string PaintingContext::toString() const {
    // return "PaintingContext";
    return "PaintingContext#" + std::to_string(reinterpret_cast<uintptr_t>(this)) + "(layer: " + _containerLayer->toString() + ", canvas bounds: " + _estimatedBounds.toString() + ")";
}
// paintingcontext

// pipelineowner
PipelineOwner::PipelineOwner(
    VoidCallback onNeedVisualUpdate,
    VoidCallback onSemanticsOwnerCreated,
    SemanticsUpdateCallback onSemanticsUpdate,
    VoidCallback onSemanticsOwnerDisposed
) : onNeedVisualUpdate(onNeedVisualUpdate),
    onSemanticsOwnerCreated(onSemanticsOwnerCreated),
    onSemanticsUpdate(onSemanticsUpdate),
    onSemanticsOwnerDisposed(onSemanticsOwnerDisposed) {
    if (kFlutterMemoryAllocationsEnabled) {
        FlutterMemoryAllocations::instance().dispatchObjectCreated(
            "package:flutter/rendering.dart",
            "PipelineOwner",
            this
        );
    }
}

PipelineOwner::~PipelineOwner() {
    dispose();
}

void PipelineOwner::requestVisualUpdate() {
    if (onNeedVisualUpdate) {
        (onNeedVisualUpdate)();
    } else if (_manifold) {
        _manifold->requestVisualUpdate();
    }
}

void PipelineOwner::setRootNode(RenderObject* value) {
    if (_rootNode == value) {
        return;
    }

    if (_rootNode != nullptr) {
        _rootNode->detach();
    }

    _rootNode = value;
    if (_rootNode != nullptr) {
        _rootNode->attach(const_cast<PipelineOwner*>(this));
    }
}

static bool compareRenderObjectDepth(RenderObject* a, RenderObject* b) {
    return a->depth() < b->depth();
}

void PipelineOwner::flushLayout() {
    if (!kReleaseMode) {
        // [TODO]: FlutterTimeline in foundation
        // FlutterTimeline->startSync("LAYOUT");
    }

    assert(!_debugDoingLayout);
    _debugDoingLayout = true;
    // TODO try catch
    // try {
        while (!_nodesNeedingLayout.empty()) {
            std::vector<RenderObject*> dirtyNodes;
            std::swap(dirtyNodes, _nodesNeedingLayout);
            std::sort(dirtyNodes.begin(), dirtyNodes.end(), compareRenderObjectDepth);

            for (size_t i = 0; i < dirtyNodes.size(); ++i) {
                if (_shouldMergeDirtyNodes) {
                    _mergeDirtyNodes();
                    break;
                }

                RenderObject* node = dirtyNodes[i];
                if ((node->getNeedsPaint() || node->getNeedsCompositedLayerUpdate()) && node->getOwner() == this) {
                    node->_layoutWithoutResize();
                }
            }
        }

        // manage child layout
        _debugDoingChildLayout = true;
        for (auto child : _children) {
            child->flushLayout();
        }
        _debugDoingChildLayout = false;

    // } catch(...) {
    //     // TODO
    // }
    // TODO
    _debugDoingLayout = false;
    if (!kReleaseMode) {
        // [TODO]: FlutterTimeline in foundation
        // FlutterTimeline::finishSync();
    }
}

void PipelineOwner::_enableMutationsToDirtySubtrees(std::function<void()> callback) {
    assert(_debugDoingLayout);
    bool oldState = _debugAllowMutationsToDirtySubtrees;
    _debugAllowMutationsToDirtySubtrees = true;

    // [TODO]
    // try {
        callback();
    // } catch (...) {
    //     _debugAllowMutationsToDirtySubtrees = oldState;
    //     throw;
    // }

    _shouldMergeDirtyNodes = true;
    _debugAllowMutationsToDirtySubtrees = oldState;
}

void PipelineOwner::_mergeDirtyNodes() {
    _nodesNeedingLayout.insert(
        _nodesNeedingLayout.end(),
        std::make_move_iterator(_nodesNeedingLayout.begin()),
        std::make_move_iterator(_nodesNeedingLayout.end())
    );
    _shouldMergeDirtyNodes = false;
}

/// Updates the [RenderObject.needsCompositing] bits.
///
/// Called as part of the rendering pipeline after [flushLayout] and before
/// [flushPaint].
void PipelineOwner::flushCompositingBits() {
    if (!kReleaseMode) {
        // [TODO]: FlutterTimeline in foundation
    //     FlutterTimeline::startSync("UPDATING COMPOSITING BITS");
    }
    std::sort(_nodesNeedingCompositingBitsUpdate.begin(), _nodesNeedingCompositingBitsUpdate.end(),
              [](RenderObject* a, RenderObject* b) { return a->depth() < b->depth(); });

    for (RenderObject* node : _nodesNeedingCompositingBitsUpdate) {
        if ( node->getNeedsCompositedLayerUpdate() && node->getOwner() == this) {
            node->_updateCompositingBits();
        }
    }

    _nodesNeedingCompositingBitsUpdate.clear();

    for (PipelineOwner* child : _children) {
        child->flushCompositingBits();
    }

    assert(_nodesNeedingCompositingBitsUpdate.empty() && "Child PipelineOwners must not dirty nodes in their parent.");
    // [TODO]: FlutterTimeline in foundation
    // FlutterTimeline::finishSync();

}

void PipelineOwner::flushPaint() {
    if (!kReleaseMode) {
        // [TODO]: FlutterTimeline in foundation
    //     FlutterTimeline::startSync("PAINT");
    }

    assert(!_debugDoingPaint);
    _debugDoingPaint = true;

    // [TODO] try catch block
        // try {
        std::vector<RenderObject*> dirtyNodes = _nodesNeedingPaint;
        _nodesNeedingPaint.clear();
        std::sort(dirtyNodes.begin(), dirtyNodes.end(), [](auto a, auto b) {
            return a->depth() > b->depth(); // reverse order
        });

        for (auto node : dirtyNodes) {
            if ((node->getNeedsPaint() || node->getNeedsCompositedLayerUpdate()) && node->getOwner() == this) {
                if (node->_layerHandle.getLayer()->getAttached()) {
                    assert(node->isRepaintBoundary() && "Node must be a repaint boundary");
                    // fixme
                    if (node->getNeedsPaint()) {
                        PaintingContext::repaintCompositedChild(*node);
                    } else {
                        PaintingContext::updateLayerProperties(*node);
                    }
                } else {
                    node->_skippedPaintingOnLayer();
                }
            }
        }

        // 处理子节点
        for (auto child : _children) {
            child->flushPaint();
        }
    // } catch(...) {
    //
    // }
    // TODO
    _debugDoingPaint = false;
    if (!kReleaseMode) {
        // [TODO]: FlutterTimeline in foundation
    //     FlutterTimeline::finishSync();
    }
}

std::shared_ptr<SemanticsHandle> PipelineOwner::ensureSemantics(std::function<void()> listener) {
    _outstandingSemanticsHandles += 1;
    _updateSemanticsOwner();
    return std::make_shared<_LocalSemanticsHandle>(this, listener);
}

void PipelineOwner::flushSemantics() {
    if (_semanticsOwner == nullptr) {
        return;
    }

    if (!kReleaseMode) {
        // [TODO]: FlutterTimeline in foundation
        // FlutterTimeline::startSync("SEMANTICS" + _debugRootSuffixForTimelineEventNames());
    }

    assert(_semanticsOwner != nullptr);
    _debugDoingSemantics = true;

    // TODO try catch block
    // try {
        std::vector<RenderObject*> nodesToProcess(_nodesNeedingSemantics.begin(), _nodesNeedingSemantics.end());
        std::sort(nodesToProcess.begin(), nodesToProcess.end(), [](RenderObject* a, RenderObject* b) {
            return a->depth() < b->depth();
        });
        _nodesNeedingSemantics.clear();

        for (RenderObject* node : nodesToProcess) {
            // TODO FIXME
            if (node->getNeedsSemanticsUpdate() && node->getOwner() == this) {
                node->_updateSemantics();
            }
        }

        // [TODO] semanticsowner 
        // _semanticsOwner->sendSemanticsUpdate();

        for (PipelineOwner* child : _children) {
            child->flushSemantics();
        }

        assert(_nodesNeedingSemantics.empty() && "Child PipelineOwners must not dirty nodes in their parent.");
    // }
    // catch (...) {
    //     // handle exception
    // }

    _debugDoingSemantics = false;

    // TODO FIXME
    if (!kReleaseMode) {
        // [TODO]: FlutterTimeline in foundation
    //     FlutterTimeline::finishSync();
    }
}

std::vector<DiagnosticsNode*> PipelineOwner::debugDescribeChildren() {
    std::vector<DiagnosticsNode*> nodes;
    for (auto child : _children) {
        // [TODO] toDiagnosticsNode in DiagnosticableTreeMixin
        // nodes.push_back(child->toDiagnosticsNode());
    }
    return nodes;
}

// [TODO] DiagnosticPropertiesBuilder in foudation
// void PipelineOwner::debugFillProperties(DiagnosticPropertiesBuilder& properties) {
//     std::string property = "rootNode: " + (_rootNode ? "RenderObject" : "null");
//     properties.add(property);
// }

void PipelineOwner::attach(PipelineManifold* manifold) {
    assert(_manifold == nullptr);
    _manifold = manifold;
    // [TODO] listenable in foundation
    // _manifold->addListener([this]() { this->_updateSemanticsOwner(); });
    _updateSemanticsOwner();

    for (PipelineOwner* child : _children) {
        child->attach(manifold);
    }
}

// detach from PipelineManifold
void PipelineOwner::detach() {
    assert(_manifold != nullptr);
    // [TODO] listenable  in foundation
    // _manifold->removeListener([this]() { this->_updateSemanticsOwner(); });
    _manifold = nullptr;

    for (PipelineOwner* child : _children) {
        child->detach();
    }
}

void PipelineOwner::adoptChild(PipelineOwner* child) {
    assert(child->_debugParent == nullptr);
    assert(_children.find(child) == _children.end());
    assert(_debugAllowChildListModifications());

    _children.insert(child);
    child->_debugParent = this;

    if (_manifold != nullptr) {
        child->attach(_manifold);
    }
}

void PipelineOwner::dropChild(PipelineOwner* child) {
    assert(child->_debugParent == this);
    assert(_children.find(child) != _children.end());
    assert(_debugAllowChildListModifications() && "Cannot modify child list after layout");

    _children.erase(child);

    _debugSetParent(child, nullptr);

    if (_manifold) {
        child->detach();
    }
}

void PipelineOwner::visitChildren(PipelineOwnerVisitor visitor) {
    for (auto& child : _children) {
        visitor(*child);
    }
}

void PipelineOwner::dispose() {
    assert(_children.empty());
    assert(getRootNode() == nullptr);
    assert(_manifold == nullptr);
    assert(_debugParent == nullptr);

    FlutterMemoryAllocations::instance().dispatchObjectDisposed(this);

    if (_semanticsOwner) {
        // [TODO] semanticsOwner in semantics
        // _semanticsOwner->dispose();
        // _semanticsOwner.reset();
    }

    _nodesNeedingLayout.clear();
    _nodesNeedingCompositingBitsUpdate.clear();
    _nodesNeedingPaint.clear();
    _nodesNeedingSemantics.clear();
}

void PipelineOwner::_updateSemanticsOwner() {
    bool semanticsEnabled = (_manifold != nullptr && _manifold->getSemanticsEnabled()) || _outstandingSemanticsHandles > 0;

    if (semanticsEnabled) {
        if (_semanticsOwner == nullptr) {
            assert(onSemanticsUpdate != nullptr && "Attempted to enable semantics without configuring an onSemanticsUpdate callback.");
            // TODO FIXME
            // _semanticsOwner = std::make_unique<SemanticsOwner>(onSemanticsUpdate);
            if (onSemanticsOwnerCreated) {
                onSemanticsOwnerCreated();
            }
        }
    } else if (_semanticsOwner != nullptr) {
        // [TODO] semanticsOwner in semantics
        // _semanticsOwner->dispose();
        // _semanticsOwner.reset();
        if (onSemanticsOwnerDisposed) {
            onSemanticsOwnerDisposed();
        }
    }
}

void PipelineOwner::_didDisposeSemanticsHandle() {
    assert(_semanticsOwner != nullptr);
    _outstandingSemanticsHandles -= 1;
    _updateSemanticsOwner();
}

bool PipelineOwner::_debugSetParent(PipelineOwner* child, PipelineOwner* parent) {
    child->_debugParent = parent;
    return true;
}

std::string PipelineOwner::_debugRootSuffixForTimelineEventNames() {
    return _debugParent == nullptr ? " (root)" : "";
}

bool PipelineOwner::_debugAllowChildListModifications() {
    return !_debugDoingChildLayout && !_debugDoingPaint && !_debugDoingSemantics;
}
// pipelineowner

RenderObject::RenderObject(RenderObjectKind kind)  : renderObjectKind(kind) {
  if (kFlutterMemoryAllocationsEnabled) { 
    FlutterMemoryAllocations::instance().dispatchObjectCreated( 
        _flutterRenderingLibrary, 
        "RenderObject", 
        this 
    ); 
  } 
  _needsCompositing = isRepaintBoundary() || alwaysNeedsCompositing(); 
  _wasRepaintBoundary = isRepaintBoundary(); 
} 

void RenderObject::reassemble()
{
    markNeedsLayout();
    markNeedsCompositingBitsUpdate();
    markNeedsPaint();
    markNeedsSemanticsUpdate();

    visitChildren([](std::shared_ptr<RenderObject> child) {
        child->reassemble();
    });
}

void RenderObject::dispose()
{
    assert(!_debugDisposed && "Double dispose detected");
    if (kFlutterMemoryAllocationsEnabled) {
        FlutterMemoryAllocations::instance().dispatchObjectDisposed(this);
    }
    _layerHandle.setLayer(nullptr);

    assert([this]() -> bool {
        this->_debugDisposed = true;
        return true;
    }());
}

void RenderObject::setupParentData(std::shared_ptr<RenderObject> child)
{
    // TODO：implement _debugCanPerformMutations()
    assert(_debugCanPerformMutations);
    
    if (!dynamic_cast<ParentData*>(child->parentData.get())) {
        child->parentData = std::make_shared<ParentData>();
    }
}

void RenderObject::redepthChild(std::shared_ptr<RenderObject> child)
{
    assert(child->getOwner() == getOwner());
    if (child->_depth <= _depth) {
        child->_depth = _depth + 1;
        child->redepthChildren();
    }
}

void RenderObject::adoptChild(std::shared_ptr<RenderObject> child)
{
    assert(child->_parent == nullptr);

    assert([&]() -> bool {
        RenderObject* node = this;
        while (node->getParent() != nullptr) {
            node = node->getParent();
        }
        assert(node != child.get());
        return true;
    }());

    setupParentData(child);
    markNeedsLayout();
    markNeedsCompositingBitsUpdate();
    markNeedsSemanticsUpdate();

    child->_parent = this;
    if (attached()) {
        child->attach(_owner);
    }
    redepthChild(child);
}

void RenderObject::dropChild(std::shared_ptr<RenderObject> child)
{
    assert(child->_parent == this);
    assert(child->_attached == _attached);

    child->_cleanRelayoutBoundary();
    // [TODO]
    // child->parentData->detach();
    child->parentData.reset();
    child->_parent = nullptr;

    if (_attached) {
        child->detach();
    }

    markNeedsLayout();
    markNeedsCompositingBitsUpdate();
    markNeedsSemanticsUpdate();
}

void RenderObject::attach(PipelineOwner* owner) {
    assert(!_debugDisposed);
    assert(_owner == nullptr);
    _owner = owner;

    // If the node was dirtied while unattached, add to appropriate lists
    if (_needsLayout && _relayoutBoundary != nullptr) {
        _needsLayout = false;
        markNeedsLayout();
    }
}

void RenderObject::detach() {
    assert(_owner != nullptr);
    _owner = nullptr;
    assert(getParent() == nullptr || attached() == getParent()->attached());
}

bool RenderObject::debugNeedsLayout() {
    bool result = false;
    assert([&]() {
    result = _needsLayout;
        return true;
    }());
    return result;
}

void RenderObject::markNeedsLayout() {
    // TODO: implement _debugCanPerformMutations()
    assert(_debugCanPerformMutations && "Should not perform mutations during layout");

    if (_needsLayout) {
        assert([this]() -> bool {
            return _debugSubtreeRelayoutRootAlreadyMarkedNeedsLayout();
        }());
        return;
    }

    if (_relayoutBoundary == nullptr) {
        _needsLayout = true;
        if (getParent() != nullptr) {
            // _relayoutBoundary is cleaned by an ancestor in RenderObject.layout.
            // Conservatively mark everything dirty until it reaches the closest
            // known relayout boundary.
            markParentNeedsLayout();
        }
        return;
    }

    if (_relayoutBoundary != this) {
        markParentNeedsLayout();
    } else {
        _needsLayout = true;
        if (getOwner() != nullptr) {
            assert([this]() {
                if (debugPrintMarkNeedsLayoutStacks) {
                    std::cerr << "markNeedsLayout() called for " << this << std::endl;
                }
                return true;
            }());

            // FIXME: Direct insertion may cause duplicate entries. It is recommended to use an ordered container for optimization.
            getOwner()->_nodesNeedingLayout.push_back(this);
            getOwner()->requestVisualUpdate();
        }
    }
}

bool RenderObject::_debugSubtreeRelayoutRootAlreadyMarkedNeedsLayout() { 
    if (_relayoutBoundary == nullptr) { 
        // We don't know where our relayout boundary is yet.
        return true; 
    } 
    RenderObject* node = this;
    assert(node != nullptr); 
    while (node != _relayoutBoundary) { 
        assert(node->_relayoutBoundary == _relayoutBoundary); 
        assert(node->getParent() != nullptr); 
        node = node->getParent(); 
        if (!node->_needsLayout && !node->_debugDoingThisLayout) { 
            return false; 
        } 
    } 
    assert(node->_relayoutBoundary == node); 
    return true; 
}

std::optional<bool> RenderObject::getDebugDisposed()
{
    std::optional<bool> disposed;
    assert([&]() {
        disposed = _debugDisposed;
        return true;
    }());
    return disposed;
}

void RenderObject::markParentNeedsLayout() {
    assert(_debugCanPerformMutations);
    _needsLayout = true;
    assert(this->getParent() != nullptr);
    RenderObject* parent = this->getParent();

    if (!_doingThisLayoutWithCallback) {
        parent->markNeedsLayout();
    } else {
        assert(parent->_debugDoingThisLayout);
    }

    assert(parent == this->getParent());
}

void RenderObject::markNeedsLayoutForSizedByParentChange() {
    markNeedsLayout();
    markParentNeedsLayout();
}

void RenderObject::_cleanRelayoutBoundary() {
    if (_relayoutBoundary != this) {
        _relayoutBoundary = nullptr;
        visitChildren(_cleanChildRelayoutBoundary);
    }
}

void RenderObject::_propagateRelayoutBoundary() {
    if (_relayoutBoundary == this) {
        return;
    }

    auto* parentRelayoutBoundary = getParent() ? getParent()->_relayoutBoundary : nullptr;
    assert(parentRelayoutBoundary != nullptr);

    if (parentRelayoutBoundary != _relayoutBoundary) {
        _relayoutBoundary = parentRelayoutBoundary;
        visitChildren(_propagateRelayoutBoundaryToChild);
    }
}

void RenderObject::_cleanChildRelayoutBoundary(std::shared_ptr<RenderObject> child) {
    child->_cleanRelayoutBoundary();
}

void RenderObject::_propagateRelayoutBoundaryToChild(std::shared_ptr<RenderObject> child) {
    child->_propagateRelayoutBoundary();
}

void RenderObject::scheduleInitialLayout() {
    assert(!_debugDisposed);
    assert(attached());
    assert(dynamic_cast<RenderObject*>(getParent()) == nullptr);
    assert(getOwner() != nullptr);
    assert(!getOwner()->getDebugDoingLayout());
    assert(_relayoutBoundary == nullptr);

    _relayoutBoundary = this;

    assert([&]() -> bool {
      _debugCanParentUseSize = false;
      return true;
    }());

    getOwner()->_nodesNeedingLayout.push_back(this);
}

RenderObject* RenderObject::_debugActiveLayout = nullptr;
RenderObject* RenderObject::_debugActivePaint = nullptr;
bool RenderObject::debugCheckingIntrinsics = false;

void RenderObject::_layoutWithoutResize() {
    assert(_relayoutBoundary == this);
    RenderObject* debugPreviousActiveLayout = nullptr;
    assert(!_debugMutationsLocked);
    assert(!_doingThisLayoutWithCallback);
    assert(_debugCanParentUseSize.has_value());

    assert([&]() {
        _debugMutationsLocked = true;
        _debugDoingThisLayout = true;
        debugPreviousActiveLayout = _debugActiveLayout;
        _debugActiveLayout = this;
        if (debugPrintLayouts) {
            printf("Laying out (without resize) %p\n", this);
        }
        return true;
    }());

    // [TODO]: try-catch do not support now
    performLayout();
    markNeedsSemanticsUpdate();

    assert([&]() {
        _debugActiveLayout = debugPreviousActiveLayout;
        _debugDoingThisLayout = false;
        _debugMutationsLocked = false;
        return true;
    }());

    _needsLayout = false;
    markNeedsPaint();
}

void RenderObject::layout(std::shared_ptr<const Constraints> constraints, bool parentUsesSize) {
    assert(!_debugDisposed);

    // [TODO]: debug do not support now
    // if (!kReleaseMode && debugProfileLayoutsEnabled) {
    //     DEBUG_ASSERT([&]() {
    //         if (debugEnhanceLayoutTimelineArguments) {
    //             // FIXME: 需要实现诊断参数生成逻辑
    //         }
    //         return true;
    //     }());
    //     FlutterTimeline_startSync(typeid(*this).name());
    // }

    // [TODO]: debug do not support now
    // constraints().debugAssertIsValid([this]() {
    //     auto stack = collectDebugStackInfo();
    //     const std::regex layoutFrameRegex(R"(^#[0-9]+ +Render(?:Object|Box)\.layout \()");
    //     const std::regex targetFrameRegex(R"(^#[0-9]+ +(.+)$)");

    //     for (size_t i = 0; i < stack.size(); ++i) {
    //         if (std::regex_search(stack[i], layoutFrameRegex)) {
    //             size_t targetFrame = i + 1;
    //             if (targetFrame < stack.size()) {
    //                 std::smatch match;
    //                 if (std::regex_match(stack[targetFrame], match, targetFrameRegex)) {
    //                     return std::vector<std::string>{
    //                         "These invalid constraints were provided to " + 
    //                         std::string(typeid(*this).name()) +
    //                         "'s layout() function by:\n" +
    //                         (match.size() > 1 ? match[1].str() : stack[targetFrame])
    //                     };
    //                 }
    //             }
    //         }
    //     }
    //     return std::vector<std::string>{};
    // });

    assert(!_debugDoingThisResize);
    assert(!_debugDoingThisLayout);

    const bool isRelayoutBoundary = !parentUsesSize || sizedByParent() || 
                                  constraints->isTight() || 
                                  dynamic_cast<RenderObject*>(getParent()) == nullptr;
    assert(getParent() != nullptr);
    RenderObject* relayoutBoundary = isRelayoutBoundary ? 
        this : 
        getParent()->_relayoutBoundary;

    assert([&]() {
        _debugCanParentUseSize = parentUsesSize;
        return true;
    }());

    if (!_needsLayout && constraints.get() == _constraints.get()) {
        assert([&]() {
            // in case parentUsesSize changed since the last invocation, set size
            // to itself, so it has the right internal debug values.
            _debugDoingThisResize = sizedByParent();
            _debugDoingThisLayout = !sizedByParent();
            auto debugPreviousActiveLayout = _debugActiveLayout;
            _debugActiveLayout = this;
            debugResetSize();
            _debugActiveLayout = debugPreviousActiveLayout;
            _debugDoingThisLayout = false;
            _debugDoingThisResize = false;
            return true;
        }());

        if (relayoutBoundary != _relayoutBoundary) {
            _relayoutBoundary = relayoutBoundary;
            visitChildren(_propagateRelayoutBoundaryToChild);
        }

        if (!kReleaseMode && debugProfileLayoutsEnabled) {
            // [TODO]: FlutterTimeline in foundation
            // FlutterTimeline_finishSync();
        }
        return;
    }

    _constraints = constraints;
    if (_relayoutBoundary && relayoutBoundary != _relayoutBoundary) {
        // The local relayout boundary has changed, must notify children in case
        // they also need updating. Otherwise, they will be confused about what
        // their actual relayout boundary is later.
        visitChildren(_cleanChildRelayoutBoundary);
    }
    _relayoutBoundary = relayoutBoundary;

    assert([&]() {
        _debugMutationsLocked = true;
        // [TODO]: debug do not support now
        // if (debugPrintLayouts) {
        //     printf("Laying out (%s) %p\n", 
        //           sizedByParent ? "with separate resize" : "with resize allowed", 
        //           this);
        // }
        return true;
    }());

    if (sizedByParent()) {
        assert([&]() {
            _debugDoingThisResize = true;
            return true;
        }());
        performResize();
        assert([&]() {
            debugAssertDoesMeetConstraints();
            return true;
        }());
        assert([&]() {
            _debugDoingThisResize = false;
            return true;
        }());
    }

    RenderObject* debugPreviousActiveLayout = nullptr;
    assert([&]() {
        _debugDoingThisLayout = true;
        debugPreviousActiveLayout = _debugActiveLayout;
        _debugActiveLayout = this;
        return true;
    }());

    performLayout();
    markNeedsSemanticsUpdate();
    assert([&]() {
        debugAssertDoesMeetConstraints();
        return true;
    }());
    assert([&]() {
        _debugActiveLayout = debugPreviousActiveLayout;
        _debugDoingThisLayout = false;
        _debugMutationsLocked = false;
        return true;
    }());

    _needsLayout = false;
    markNeedsPaint();

    // [TODO]: debug do not support now
    // if (!kReleaseMode && debugProfileLayoutsEnabled) {
    //     FlutterTimeline_finishSync();
    // }
}

void RenderObject::_updateCompositingBits() {
    if (!_needsCompositingBitsUpdate) return;

    const bool oldNeedsCompositing = _needsCompositing;
    _needsCompositing = false;

    visitChildren([this](std::shared_ptr<RenderObject> child) {
        child->_updateCompositingBits();
        if (child->needsCompositing()) {
            _needsCompositing = true;
        }
    });

    if (isRepaintBoundary() || alwaysNeedsCompositing()) {
        _needsCompositing = true;
    }

    // If a node was previously a repaint boundary, but no longer is one, then
    // regardless of its compositing state we need to find a new parent to
    // paint from. To do this, we mark it clean again so that the traversal
    // in markNeedsPaint is not short-circuited. It is removed from _nodesNeedingPaint
    // so that we do not attempt to paint from it after locating a parent.
    if (!isRepaintBoundary() && _wasRepaintBoundary) {
        _needsPaint = false;
        _needsCompositedLayerUpdate = false;
        if (getOwner()) {
            getOwner()->_nodesNeedingPaint.erase(std::remove(
                getOwner()->_nodesNeedingPaint.begin(), getOwner()->_nodesNeedingPaint.end(), this), getOwner()->_nodesNeedingPaint.end());
        }
        _needsCompositingBitsUpdate = false;
        markNeedsPaint();
    } else if (oldNeedsCompositing != _needsCompositing) {
        _needsCompositingBitsUpdate = false;
        markNeedsPaint();
    } else {
        _needsCompositingBitsUpdate = false;
    }
}

void RenderObject::markNeedsPaint() {
    assert(!_debugDisposed);
    assert(getOwner() == nullptr || getOwner()->getDebugDoingPaint());
    if (_needsPaint) return;
    _needsPaint = true;

    if (isRepaintBoundary() && _wasRepaintBoundary) {
        assert([&]() {
            // [TODO]: debug do not support now
            // if (debugPrintMarkNeedsPaintStacks) {
            //     debugPrintStack("markNeedsPaint() called for " + describeForError());
            // }
            return true;
        }());
        
    assert(static_cast<OffsetLayer*>(_layerHandle.getLayer().get()) != nullptr);
    
    if (getOwner()) {
        getOwner()->_nodesNeedingPaint.push_back(this);
        getOwner()->requestVisualUpdate();
    }
    } else if (auto parentObj = dynamic_cast<RenderObject*>(getParent())) {
        parentObj->markNeedsPaint();
    } else {
        assert([&]() {
            // [TODO]: debug do not support now
            // if (debugPrintMarkNeedsPaintStacks) {
            //     debugPrintStack("markNeedsPaint() called for " + describeForError());
            // }
            return true;
        }());
        
        if (getOwner()) {
            getOwner()->requestVisualUpdate();
        }
    }
}

void RenderObject::markNeedsCompositedLayerUpdate() {
    assert(!_debugDisposed);
    assert(getOwner() == nullptr || !getOwner()->getDebugDoingPaint());
    
    if (_needsCompositedLayerUpdate || _needsPaint) return;
    _needsCompositedLayerUpdate = true;

    // If this was not previously a repaint boundary it will not have
    // a layer we can paint from.
    if (isRepaintBoundary() && _wasRepaintBoundary) {
        // If we always have our own layer, then we can just repaint
        // ourselves without involving any other nodes.
        assert(_layerHandle.getLayer() != nullptr);
        
        if (getOwner()) {
            getOwner()->_nodesNeedingPaint.push_back(this);
            getOwner()->requestVisualUpdate();
        }
    } else {
        markNeedsPaint();
    }
}

void RenderObject::_skippedPaintingOnLayer() {
    assert(attached());
    assert(isRepaintBoundary());
    assert(_needsPaint || _needsCompositedLayerUpdate);
    assert(_layerHandle.getLayer() && !_layerHandle.getLayer()->getAttached());

    RenderObject* node = getParent();
    while (dynamic_cast<RenderObject*>(node) != nullptr) {
        if (node->isRepaintBoundary()) {
            if (!node->_layerHandle.getLayer()) break;
            if (node->_layerHandle.getLayer()->getAttached()) break;
            node->_needsPaint = true;
        }
        node = node->getParent();
    }
}

void RenderObject::scheduleInitialPaint(std::shared_ptr<ContainerLayer> rootLayer) {
    assert(rootLayer->getAttached());
    assert(attached());
    assert(dynamic_cast<RenderObject*>(getParent()) == nullptr);
    assert(!getOwner()->getDebugDoingPaint());
    assert(isRepaintBoundary());
    assert(!_layerHandle.getLayer());
    
    _layerHandle.getLayer() = rootLayer;
    assert(_needsPaint);
    getOwner()->_nodesNeedingPaint.push_back(this);
}

void RenderObject::replaceRootLayer(std::shared_ptr<OffsetLayer> rootLayer) {
    assert(!_debugDisposed);
    assert(rootLayer->getAttached());
    assert(attached());
    assert(dynamic_cast<RenderObject*>(getParent()) == nullptr);
    assert(!getOwner()->getDebugDoingPaint());
    assert(isRepaintBoundary());
    assert(_layerHandle.getLayer() != nullptr);
    
    _layerHandle.getLayer()->detach();
    _layerHandle.setLayer(rootLayer);
    markNeedsPaint();
}

void RenderObject::_paintWithContext(PaintingContext& context, const Offset& offset) {
    assert(!_debugDisposed);

// [TODO]: debug do not support now
//     assert(([this]() {
//         if (_debugDoingThisPaint) {
//             std::vector<std::unique_ptr<DiagnosticsNode>> nodes;
//             nodes.emplace_back(new ErrorSummary(
//                 "Tried to paint a RenderObject reentrantly."));
//             nodes.emplace_back(describeForError(
//                 "The following RenderObject was already being painted when it was "
//                 "painted again"));
//             nodes.emplace_back(new ErrorDescription(
//                 "Since this typically indicates an infinite recursion, it is "
//                 "disallowed."));
//             throw FlutterError(std::move(nodes));
//         }
//         return true;
//     })());

    // If we still need layout, then that means that we were skipped in the
    // layout phase and therefore don't need painting. We might not know that
    // yet (that is, our layer might not have been detached yet), because the
    // same node that skipped us in layout is above us in the tree (obviously)
    // and therefore may not have had a chance to paint yet (since the tree
    // paints in reverse order). In particular this will happen if they have
    // a different layer, because there's a repaint boundary between us.
    if (_needsLayout) {
        return;
    }

// [TODO]: debug do not support now
//     bool debugProfilePaintsEnabled = !kReleaseMode && debugProfilePaintsEnabled;
//     std::map<std::string, std::string> debugTimelineArguments;
//     if (debugProfilePaintsEnabled) {
//         assert(([this, &debugTimelineArguments]() {
//             if (debugEnhancePaintTimelineArguments) {
//                 debugTimelineArguments = toDiagnosticsNode()->toTimelineArguments();
//             }
//             return true;
//         })());
//         FlutterTimeline::startSync(
//             typeid(*this).name(),
//             debugTimelineArguments
//         );
//     }

    assert(([this]() {
        if (_needsCompositingBitsUpdate) {
            if (auto parent = dynamic_cast<RenderObject*>(this->getParent())) {
                bool visitedByParent = false;
                parent->visitChildren([this, &visitedByParent](std::shared_ptr<RenderObject> child) {
                    if (child.get() == this) {
                        visitedByParent = true;
                    }
                });
                if (!visitedByParent) {
                    // [TODO]: debug do not support now
                    // std::vector<std::unique_ptr<DiagnosticsNode>> nodes;
                    // nodes.emplace_back(new ErrorSummary(
                    //     "A RenderObject was not visited by the parent's visitChildren "
                    //     "during paint."));
                    // nodes.emplace_back(parent->describeForError("The parent was"));
                    // nodes.emplace_back(describeForError("The child that was not visited was"));
                    // nodes.emplace_back(new ErrorDescription(
                    //     "A RenderObject with children must implement visitChildren and "
                    //     "call the visitor exactly once for each child; it also should not "
                    //     "paint children that were removed with dropChild."));
                    // nodes.emplace_back(new ErrorHint(
                    //     "This usually indicates an error in the Flutter framework itself."));
                    // throw FlutterError(std::move(nodes));
                }
            }
            // [TODO]: debug do not support now
            // std::vector<std::unique_ptr<DiagnosticsNode>> nodes;
            // nodes.emplace_back(new ErrorSummary(
            //     "Tried to paint a RenderObject before its compositing bits were "
            //     "updated."));
            // nodes.emplace_back(describeForError(
            //     "The following RenderObject was marked as having dirty compositing "
            //     "bits at the time that it was painted"));
            // nodes.emplace_back(new ErrorDescription(
            //     "A RenderObject that still has dirty compositing bits cannot be "
            //     "painted because this indicates that the tree has not yet been "
            //     "properly configured for creating the layer tree."));
            // nodes.emplace_back(new ErrorHint(
            //     "This usually indicates an error in the Flutter framework itself."));
            // throw FlutterError(std::move(nodes));
        }
        return true;
    })());

    RenderObject* debugLastActivePaint = nullptr;
    assert(([this, &debugLastActivePaint]() {
        _debugDoingThisPaint = true;
        debugLastActivePaint = _debugActivePaint;
        _debugActivePaint = this;
        assert(!isRepaintBoundary() || _layerHandle.getLayer() != nullptr);
        return true;
    })());

    _needsPaint = false;
    _needsCompositedLayerUpdate = false;
    _wasRepaintBoundary = isRepaintBoundary();

    // [TODO]: try-catch do not support now
    paint(context, offset);
    assert(!_needsLayout); // check that the paint() method didn't mark us dirty again
    assert(!_needsPaint); // check that the paint() method didn't mark us dirty again
    assert(([this, &debugLastActivePaint, &context, &offset]() {
        debugPaint(context, offset);
        _debugActivePaint = debugLastActivePaint;
        _debugDoingThisPaint = false;
        return true;
    })());

    // [TODO]: debug do not support now
    // if (debugProfilePaintsEnabled) {
    //     FlutterTimeline::finishSync();
    // }
}

Matrix4 RenderObject::getTransformTo(RenderObject* ancestor) {
    const bool ancestorSpecified = (ancestor != nullptr);
    assert(attached());

    if (ancestor == nullptr) {
        if (getOwner() && getOwner()->getRootNode()) {
            ancestor = dynamic_cast<RenderObject*>(getOwner()->getRootNode());
        }
    }

    std::vector<RenderObject*> renderers;
    RenderObject* current = this;
    while (current != ancestor) {
        renderers.push_back(current);
        assert(current->getParent() != nullptr);
        current = current->getParent();
    }

    // Add ancestor if specified
    if (ancestorSpecified && ancestor != nullptr) {
        renderers.push_back(ancestor);
    }

    Matrix4 transform = Matrix4::identity();
    for (int64_t index = static_cast<int64_t>(renderers.size()) - 1; index > 0; --index) {
        renderers[index]->applyPaintTransform(renderers[index - 1], transform);
    }

    return transform;
}

void RenderObject::scheduleInitialSemantics() {
    assert(!_debugDisposed);
    assert(attached());
    assert(dynamic_cast<RenderObject*>(getParent()) == nullptr);
    assert(getOwner() && !getOwner()->getDebugDoingSemantics());
    assert(_semantics == nullptr);
    assert(_needsSemanticsUpdate);
    assert(getOwner()->getSemanticsOwner() != nullptr);

    getOwner()->_nodesNeedingSemantics.insert(this);
    getOwner()->requestVisualUpdate();
}

void RenderObject::sendSemanticsEvent(const SemanticsEvent& semanticsEvent) {
    if (!getOwner() || !getOwner()->getSemanticsOwner()) {
        return;
    }

    if (_semantics && !_semantics->isMergedIntoParent()) {
        _semantics->sendEvent(semanticsEvent);
    } else if (getParent()) {
        getParent()->sendSemanticsEvent(semanticsEvent);
    }
}

std::shared_ptr<SemanticsConfiguration> RenderObject::_semanticsConfiguration() {
    if (!_cachedSemanticsConfiguration) {
        _cachedSemanticsConfiguration = std::make_unique<SemanticsConfiguration>();
        describeSemanticsConfiguration(_cachedSemanticsConfiguration);
        // [TODO] semantics.h
        // assert(!_cachedSemanticsConfiguration->explicitChildNodes || 
        //        _cachedSemanticsConfiguration->getChildSemanticsConfigurationsDelegate() == nullptr &&
        //        "A SemanticsConfiguration with explicitChildNode set to true cannot have a non-null childConfigsDelegate.");
    }
    return _cachedSemanticsConfiguration;
}

void RenderObject::clearSemantics() {
    _needsSemanticsUpdate = true;
    _semantics = nullptr;

    visitChildren([](std::shared_ptr<RenderObject> child) {
        child->clearSemantics();
    });
}

void RenderObject::markNeedsSemanticsUpdate() {
    assert(!_debugDisposed);
    assert(!attached() || getOwner()->getDebugDoingSemantics());

    if (!attached() || getOwner()->getSemanticsOwner() == nullptr) {
        _cachedSemanticsConfiguration = nullptr;
        return;
    }

    // Dirty the semantics tree starting at `this` until we have reached a
    // RenderObject that is a semantics boundary. All semantics past this
    // RenderObject are still up-to date. Therefore, we will later only rebuild
    // the semantics subtree starting at the identified semantics boundary.

    const bool wasSemanticsBoundary = _semantics && 
        (_cachedSemanticsConfiguration ? 
         _cachedSemanticsConfiguration->isSemanticBoundary() : 
         false);

    bool mayProduceSiblingNodes = 
        (_cachedSemanticsConfiguration != nullptr);
        // [TODO] semantics.h
        // && _cachedSemanticsConfiguration->getChildSemanticsConfigurationsDelegate()) ||
        // _semanticsConfiguration()->getChildSemanticsConfigurationsDelegate();

    _cachedSemanticsConfiguration = nullptr;

    bool isEffectiveSemanticsBoundary = 
        _semanticsConfiguration()->isSemanticBoundary() && 
        wasSemanticsBoundary;

    RenderObject* node = this;

    // The sibling nodes will be attached to the parent of immediate semantics
    // node, thus marking this semantics boundary dirty is not enough, it needs
    // to find the first parent semantics boundary that does not have any
    // possible sibling node.
    while (node->getParent() != nullptr && 
          (mayProduceSiblingNodes || !isEffectiveSemanticsBoundary)) {
        if (node != this && node->_needsSemanticsUpdate) {
            break;
        }
        node->_needsSemanticsUpdate = true;
        
        // Since this node is a semantics boundary, the produced sibling nodes will
        // be attached to the parent semantics boundary. Thus, these sibling nodes
        // will not be carried to the next loop.
        if (isEffectiveSemanticsBoundary) {
            mayProduceSiblingNodes = false;
        }

        node = node->getParent();
        isEffectiveSemanticsBoundary = 
            node->_semanticsConfiguration()->isSemanticBoundary();

        if (isEffectiveSemanticsBoundary && !node->_semantics) {
            // We have reached a semantics boundary that doesn't own a semantics node.
            // That means the semantics of this branch are currently blocked and will
            // not appear in the semantics tree. We can abort the walk here.
            return;
        }
    }

    if (node != this && _semantics && _needsSemanticsUpdate) {
        // If `this` node has already been added to [owner._nodesNeedingSemantics]
        // remove it as it is no longer guaranteed that its semantics
        // node will continue to be in the tree. If it still is in the tree, the
        // ancestor `node` added to [owner._nodesNeedingSemantics] at the end of
        // this block will ensure that the semantics of `this` node actually gets
        // updated.
        // (See semantics_10_test.dart for an example why this is required).
        getOwner()->_nodesNeedingSemantics.erase(this);
    }

    if (!node->_needsSemanticsUpdate) {
        node->_needsSemanticsUpdate = true;
        if (node->getOwner()) {
            assert(node->_semanticsConfiguration()->isSemanticBoundary() || 
                  node->getParent() == nullptr);
            node->getOwner()->_nodesNeedingSemantics.insert(node);
            node->getOwner()->requestVisualUpdate();
        }
    }
}

/// Updates the semantic information of the render object.
void RenderObject::_updateSemantics() {
    assert(_semanticsConfiguration()->isSemanticBoundary() || getParent() == nullptr);
    
    if (_needsLayout) {
        // There's not enough information in this subtree to compute semantics.
        // The subtree is probably being kept alive by a viewport but not laid out.
        return;
    }

    if (!kReleaseMode) {
        // [TODO]: FlutterTimeline in foundation
        // FlutterTimeline.startSync('Semantics.GetFragment');
    }

    // [TODO]: SemanticsNode do not support now
    // auto fragment = _getSemanticsForParent(
    //     _semantics ? _semantics->parent->isPartOfNodeMerging : false,
    //     _semantics ? _semantics->areUserActionsBlocked : false
    // );
    auto fragment = _getSemanticsForParent(
        false,
        false
    );

    // [TODO]: debug do not support now
    // if (!kReleaseMode) {
    //   FlutterTimeline.finishSync();
    // }

    // [TODO]:  fragment is not defined
    auto* interestingFragment = static_cast<_InterestingSemanticsFragment*>(fragment.get());
    assert(interestingFragment != nullptr && "Fragment must be interesting type");

    std::vector<SemanticsNode*> result;
    std::vector<SemanticsNode*> siblingNodes;

    // [TODO]: debug do not support now
    // if (!kReleaseMode) {
    //   FlutterTimeline.startSync('Semantics.compileChildren');
    // }

    // [TODO]:  SemanticsNode do not support now
    // interestingFragment->compileChildren(
    //     _semantics ? &_semantics->parentSemanticsClipRect : nullptr,
    //     _semantics ? &_semantics->parentPaintClipRect : nullptr,
    //     _semantics ? _semantics->elevationAdjustment : 0.0f,
    //     result,
    //     siblingNodes
    // );

    // [TODO]: debug do not support now
    // if (!kReleaseMode) {
    //   FlutterTimeline.finishSync();
    // }

    assert(interestingFragment->getConfig() == nullptr && 
        std::any_of(result.begin(), result.end(), 
            [this](auto* node) { return node == _semantics.get(); }));
}

// [TODO]: _SemanticsFragment do not support now
std::shared_ptr<_SemanticsFragment> RenderObject::_getSemanticsForParent(bool mergeIntoParent, bool blockUserActions) {
    assert(!_needsLayout && "Updated layout information required for this to calculate semantics."); 
 
    const SemanticsConfiguration& config = *_semanticsConfiguration(); 
    // [TODO] SemanticsConfig
    bool dropSemanticsOfPreviousSiblings = false;
    bool producesForkingFragment = false;
    const bool blockChildInteractions = blockUserActions;
    const bool childrenMergeIntoParent = mergeIntoParent;
    // bool dropSemanticsOfPreviousSiblings = config.isBlockingSemanticsOfPreviouslyPaintedNodes;  
    // bool producesForkingFragment =!config.hasBeenAnnotated  &&!config.isSemanticBoundary();  
    // const bool blockChildInteractions = blockUserActions || config.isBlockingUserActions;  
    // const bool childrenMergeIntoParent = mergeIntoParent || config.isMergingSemanticsOfDescendants;  
    std::vector<std::shared_ptr<SemanticsConfiguration>> childConfigurations; 
    // [TODO] parent not sure
    // const bool explicitChildNode = config.explicitChildNodes  || parent == nullptr;
    const bool explicitChildNode = false;
    const ChildSemanticsConfigurationsDelegate* childConfigurationsDelegate = nullptr;
    // const bool explicitChildNode = config.explicitChildNodes;
    // const ChildSemanticsConfigurationsDelegate* childConfigurationsDelegate = config._childConfigurationsDelegate;  
    std::unordered_map<std::shared_ptr<SemanticsConfiguration>, _InterestingSemanticsFragment> configToFragment; 
    std::vector<_InterestingSemanticsFragment> mergeUpFragments; 
    std::vector<std::vector<std::shared_ptr<_InterestingSemanticsFragment>>> siblingMergeFragmentGroups;
    // [TODO] SemanticsConfiguration needs tagsForChildren
    // const bool hasTags = config.tagsForChildren!=  nullptr &&!config.tagsForChildren->empty();
    const bool hasTags = false;
 
    visitChildrenForSemantics([&](std::shared_ptr<RenderObject> renderChild) {
        assert(!_needsLayout); 
        std::shared_ptr<_SemanticsFragment> parentFragment = renderChild->_getSemanticsForParent( 
            childrenMergeIntoParent, 
            blockChildInteractions 
        ); 
        if (parentFragment->dropsSemanticsOfPreviousSiblings)  { 
            childConfigurations.clear();  
            mergeUpFragments.clear();  
            siblingMergeFragmentGroups.clear();  
            if (!config.isSemanticBoundary())  { 
                dropSemanticsOfPreviousSiblings = true; 
            } 
        } 
        for (const auto& fragment : parentFragment->getMergeUpFragments())  { 
            fragment->addAncestor(shared_from_this());  
            if (hasTags) { 
                // [TODO] SemanticsConfiguration needs tagsForChildren
                // fragment->addTags(*config.tagsForChildren);  
            } 
            if (childConfigurationsDelegate!= nullptr && fragment->getConfig()!=  nullptr) { 
                // This fragment need to go through delegate to determine whether it 
                // merge up or not. 
                childConfigurations.push_back(fragment->getConfig());  
                // configToFragment[fragment->getConfig()] = fragment; 
            } else { 
                // mergeUpFragments.push_back(fragment);  
            } 
        } 
        auto containerFragment = std::static_pointer_cast<_ContainerSemanticsFragment>(parentFragment);
        if (containerFragment) { 
            // Container fragments needs to propagate sibling merge group to be 
            // compiled by _SwitchableSemanticsFragment. 
            for (const auto& siblingMergeGroup : containerFragment->siblingMergeGroups) {
                std::vector<_InterestingSemanticsFragment> interestingFragments;
                for (auto& siblingMergingFragment : siblingMergeGroup) { 
                    siblingMergingFragment->addAncestor(shared_from_this());
                    // siblingMergingFragment->addAncestor(shared_from_this());  
                    if (hasTags) { 
                        // [TODO] SemanticsConfiguration needs tagsForChildren
                        // siblingMergingFragment.addTags(*config.tagsForChildren);  
                    } 
                } 
                siblingMergeFragmentGroups.push_back(siblingMergeGroup);  
            } 
        } 
    }); 
 
    // assert(childConfigurationsDelegate!= null || configToFragment.isEmpty);  
    assert(childConfigurationsDelegate!= nullptr || configToFragment.empty());  
 
    if (explicitChildNode) { 
        for (auto& fragment : mergeUpFragments) { 
            fragment.markAsExplicit();  
        } 
    } else if (childConfigurationsDelegate!= nullptr) { 
        // [TODO] ChildSemanticsConfigurationsResult
        // const ChildSemanticsConfigurationsResult result = (*childConfigurationsDelegate)(childConfigurations); 
        // for (const auto& config : result.mergeUp)  { 
        //     auto it = configToFragment.find(config);  
        //     if (it == configToFragment.end())  { 
        //         // Parent fragment of Incomplete fragments can't be a forking 
        //         // fragment since they need to be merged. 
        //         producesForkingFragment = false; 
        //         mergeUpFragments.emplace_back(_IncompleteSemanticsFragment(config,  this)); 
        //     } else { 
        //         mergeUpFragments.push_back(it->second);  
        //     } 
        // } 
        // for (const auto& group : result.siblingMergeGroups)  { 
        //     std::vector<_InterestingSemanticsFragment> groupFragments; 
        //     for (const auto& config : group) { 
        //         auto it = configToFragment.find(config);  
        //         if (it == configToFragment.end())  { 
        //             groupFragments.emplace_back(_IncompleteSemanticsFragment(config,  this)); 
        //         } else { 
        //             groupFragments.push_back(it->second);  
        //         } 
        //     } 
        //     siblingMergeFragmentGroups.push_back(groupFragments);  
        // } 
    } 
 
    _needsSemanticsUpdate = false; 
 
    std::unique_ptr<_SemanticsFragment> result;
    // if (parent == nullptr) { 
    //     // assert(!config.hasBeenAnnotated);  
    //     assert(!config.hasBeenAnnotated  && "Configuration should not be annotated."); 
    //     // assert(!mergeIntoParent); 
    //     assert(!mergeIntoParent && "Should not merge into parent."); 
    //     // assert(siblingMergeFragmentGroups.isEmpty);  
    //     assert(siblingMergeFragmentGroups.empty()  && "Sibling merge groups should be empty."); 
    //     _marksExplicitInMergeGroup(mergeUpFragments, true); 
    //     for (auto& group : siblingMergeFragmentGroups) { 
    //         _marksExplicitInMergeGroup(group, false); 
    //     } 
    //     result = std::make_unique<_RootSemanticsFragment>( 
    //         this, 
    //         dropSemanticsOfPreviousSiblings 
    //     ); 
    // } else if (producesForkingFragment) { 
    //     result = std::make_unique<_ContainerSemanticsFragment>( 
    //         siblingMergeFragmentGroups, 
    //         dropSemanticsOfPreviousSiblings 
    //     ); 
    // } else { 
    //     _marksExplicitInMergeGroup(mergeUpFragments, true); 
    //     for (auto& group : siblingMergeFragmentGroups) { 
    //         _marksExplicitInMergeGroup(group, false); 
    //     } 
    //     result = std::make_unique<_SwitchableSemanticsFragment>( 
    //         config, 
    //         blockUserActions, 
    //         mergeIntoParent, 
    //         siblingMergeFragmentGroups, 
    //         this, 
    //         dropSemanticsOfPreviousSiblings 
    //     ); 
    //     if (config.isSemanticBoundary())  { 
    //         auto fragment = dynamic_cast<_SwitchableSemanticsFragment*>(result.get());  
    //         if (fragment) { 
    //             fragment->markAsExplicit(); 
    //         } 
    //     } 
    // } 
    // result->addAll(mergeUpFragments); 
    // return *result; // 这里会调用复制构造函数，可能有性能问题 FIXME: 复制对象会增加性能开销，可考虑使用引用或智能指针避免复制 
    // TODO return type '_SemanticsFragment' is an abstract class
    return result;
}

// [TODO]
void RenderObject::_marksExplicitInMergeGroup(std::vector<std::shared_ptr<_InterestingSemanticsFragment>> mergeGroup, bool isMergeUp) { 
    std::set<std::shared_ptr<_InterestingSemanticsFragment>> toBeExplicit; 
 
    for (size_t i = 0; i < mergeGroup.size();  ++i) { 
        auto fragment = mergeGroup[i]; 
 
        if (!fragment->hasConfigForParent()) { 
            continue; 
        } 
 
        // [TODO]: SemanticsConfiguration
        // if (isMergeUp &&!_semanticsConfiguration()->isCompatibleWith(fragment->getConfig()))  { 
        if (isMergeUp)  { 
            toBeExplicit.insert(fragment);  
        } 
 
        const size_t siblingLength = i;
        for (size_t j = 0; j < siblingLength; ++j) {
            auto siblingFragment = mergeGroup[j]; 
 
            // [TODO]: SemanticsConfiguration
            // if (!fragment->getConfig()->isCompatibleWith(siblingFragment->getConfig())) { 
            //     toBeExplicit.insert(fragment);  
            //     toBeExplicit.insert(siblingFragment);  
            // } 
        } 
    } 
 
    for (const auto& fragment : toBeExplicit) { 
        fragment->markAsExplicit(); 
    } 
} 

/// Called when collecting the semantics of this node.
///
/// The implementation has to return the children in paint order skipping all
/// children that are not semantically relevant (e.g. because they are
/// invisible).
///
/// The default implementation mirrors the behavior of
/// [visitChildren] (which is supposed to walk all the children).
void RenderObject::visitChildrenForSemantics(RenderObjectVisitor visitor) { 
    visitChildren(visitor); 
} 

/// Assemble the [SemanticsNode] for this [RenderObject].
///
/// If [describeSemanticsConfiguration] sets
/// [SemanticsConfiguration.isSemanticBoundary] to true, this method is called
/// with the `node` created for this [RenderObject], the `config` to be
/// applied to that node and the `children` [SemanticsNode]s that descendants
/// of this RenderObject have generated.
///
/// By default, the method will annotate `node` with `config` and add the
/// `children` to it.
///
/// Subclasses can override this method to add additional [SemanticsNode]s
/// to the tree. If new [SemanticsNode]s are instantiated in this method
/// they must be disposed in [clearSemantics].
void RenderObject::assembleSemanticsNode(SemanticsNode& node, SemanticsConfiguration config, std::vector<std::shared_ptr<SemanticsNode>> children) { 
    // // assert(node == _semantics); 
    // assert(&node == _semantics); 
 
    // // TODO(a14n): remove the following cast by updating type of parameter in either updateWith or assembleSemanticsNode 
    // std::vector<std::shared_ptr<SemanticsNode>> childrenList = children; 
    // node.updateWith(config,  childrenList); 
}

// HIT TESTING

// RenderObject subclasses are expected to have a method like the following
// (with the signature being whatever passes for coordinates for this
// particular class):
//
// bool hitTest(HitTestResult result, { Offset position }) {
//   // If the given position is not inside this node, then return false.
//   // Otherwise:
//   // For each child that intersects the position, in z-order starting from
//   // the top, call hitTest() for that child, passing it /result/, and the
//   // coordinates converted to the child's coordinate origin, and stop at
//   // the first child that returns true.
//   // Then, add yourself to /result/, and return true.
// }
//
// If you add yourself to /result/ and still return false, then that means you
// will see events but so will objects below you.

/// Returns a human understandable name.
std::string RenderObject::toStringShort() { 
    std::string header = this->describeIdentity();

    #ifndef NDEBUG
        if (_debugDisposed) { 
        header += " DISPOSED"; 
        return header; 
        } 
        if (_relayoutBoundary!= nullptr && _relayoutBoundary!= this) { 
        int count = 1; 
        RenderObject* target = getParent(); 
        // FIXME: This while loop may cause performance issues if the render object tree is very deep. 
        // As the loop depends on traversing up the tree, the time complexity will be O(n), 
        // where n is the number of nodes from the current object to the relayout boundary. 
        while (target!= nullptr && target!= _relayoutBoundary) { 
            target = target->getParent(); 
            count += 1; 
        } 
        header += " relayoutBoundary=up" + std::to_string(count); 
        } 
        if (_needsLayout) { 
        header += " NEEDS-LAYOUT"; 
        } 
        if (_needsPaint) { 
        header += " NEEDS-PAINT"; 
        } 
        if (_needsCompositingBitsUpdate) { 
        header += " NEEDS-COMPOSITING-BITS-UPDATE"; 
        } 
        if (!attached()) { 
        header += " DETACHED"; 
        } 
    #endif
    return header; 
} 

// [TODO]
/// Returns a description of the tree rooted at this node.
/// If the prefix argument is provided, then every line in the output
/// will be prefixed by that string.
// std::string RenderObject::toString(const int minLevel) { 
//   return toStringShort(); 
// } 

// [TODO]
// std::string RenderObject::_withDebugActiveLayoutCleared(const std::function<std::string()>& fn) { 
    // Here we don't have an actual implemenataion for clearing debug active layout. 
    // In a full implementation, this would handle the required clearing operation. 
    // return fn(); 
// } 

// [TODO]
// std::string RenderObject::toStringDeep(const std::string& prefixLineOne, 
//                                        const std::string* prefixOtherLines, 
//                                        const int minLevel) { 
//   return _withDebugActiveLayoutCleared([this, &prefixLineOne, prefixOtherLines, minLevel]() { 
//     // Normally, super.toStringDeep  would be called here in the full context. 
//     // For simplicity, we'll just simulate the call structure. 
//     std::ostringstream oss; 
//     oss << prefixLineOne; 
//     if (prefixOtherLines!= nullptr) { 
//       oss << *prefixOtherLines; 
//     } 
//     oss << toStringShort(); // Simplified call, should call actual super method 
//     return oss.str();  
//   }); 
// } 

// [TODO]
// std::string RenderObject::toStringShallow(const std::string& joiner, const int minLevel) { 
//   return _withDebugActiveLayoutCleared([this, &joiner, minLevel]() { 
//     return toStringShort(); // Simplified call, should call actual super method 
//   }); 
// }

void RenderObject::setNeedsCompositedLayerUpdate(bool needsCompositedLayerUpdate) {
    _needsCompositedLayerUpdate = needsCompositedLayerUpdate;
}

void RenderObject::showOnScreen(
    std::shared_ptr<RenderObject> descendant,
    std::optional<Rect> rect,
    Duration duration,
    Curve curve
) {
    if (dynamic_cast<RenderObject*>(getParent()) != nullptr) {
        getParent()->showOnScreen(
            descendant ? descendant : shared_from_this(),
            rect, duration, curve
        );
    }
}

_SemanticsFragment::_SemanticsFragment(bool dropsSemanticsOfPreviousSiblings)
    : dropsSemanticsOfPreviousSiblings(dropsSemanticsOfPreviousSiblings) {}

_ContainerSemanticsFragment::_ContainerSemanticsFragment(
    bool dropsSemanticsOfPreviousSiblings,
    const std::vector<std::vector<std::shared_ptr<_InterestingSemanticsFragment>>>& siblingMergeGroups)
    : _SemanticsFragment(dropsSemanticsOfPreviousSiblings), siblingMergeGroups(siblingMergeGroups) {}

void _ContainerSemanticsFragment::addAll(const std::vector<std::shared_ptr<_InterestingSemanticsFragment>>& fragments) {
    mergeUpFragments.insert(mergeUpFragments.end(), fragments.begin(), fragments.end());
}

std::vector<std::shared_ptr<_InterestingSemanticsFragment>> _ContainerSemanticsFragment::getMergeUpFragments() {
    return mergeUpFragments;
}

_InterestingSemanticsFragment::_InterestingSemanticsFragment(std::shared_ptr<RenderObject> owner, bool dropsSemanticsOfPreviousSiblings)
    : _SemanticsFragment(dropsSemanticsOfPreviousSiblings), owner(owner) {
    ancestorChain.push_back(owner);
}

std::shared_ptr<RenderObject> _InterestingSemanticsFragment::getOwner() const {
    return owner;
}

const std::vector<std::shared_ptr<RenderObject>>& _InterestingSemanticsFragment::getAncestorChain() const {
    return ancestorChain;
}

void _InterestingSemanticsFragment::addAncestor(std::shared_ptr<RenderObject> ancestor) {
    ancestorChain.push_back(ancestor);
}

void _InterestingSemanticsFragment::addAncestors(const std::vector<std::shared_ptr<RenderObject>>::iterator& begin, const std::vector<std::shared_ptr<RenderObject>>::iterator& end) {
    ancestorChain.insert(ancestorChain.end(), begin, end);
}

void _InterestingSemanticsFragment::addTags(const std::vector<SemanticsTag>& tags) {
    if (tagsForChildren == nullptr) {
        tagsForChildren = new std::set<SemanticsTag>();
    }
    // TODO FIXME error: invalid operands to binary expression ('const keels::SemanticsTag' and 'const keels::SemanticsTag')
    // tagsForChildren->insert(tags.begin(), tags.end());
}

_RootSemanticsFragment::_RootSemanticsFragment(std::shared_ptr<RenderObject> owner, bool dropsSemanticsOfPreviousSiblings)
    : _InterestingSemanticsFragment(owner, dropsSemanticsOfPreviousSiblings) {}

void _RootSemanticsFragment::compileChildren(
    std::shared_ptr<Rect> parentSemanticsClipRect,
    std::shared_ptr<Rect> parentPaintClipRect,
    double elevationAdjustment,
    std::vector<SemanticsNode*>& result,
    std::vector<SemanticsNode*>& siblingNodes
) {
    // [TODO] SemanticsNode don't have createRoot, setRect, compileChildren, updateWith
    // if (owner->getSemantics() == nullptr) {
    //     owner->setSemantics(SemanticsNode::createRoot(owner->showOnScreen(), owner->getOwner()->getSemanticsOwner()));
    // }
    std::shared_ptr<SemanticsNode>  node = owner->getSemantics();
    // node->setRect(owner->getSemanticBounds());

    // std::vector<SemanticsNode*> children;
    // for (const auto& fragment : children) {
    //     fragment->compileChildren(parentSemanticsClipRect, parentPaintClipRect, 0.0, children, siblingNodes);
    // }

    // node->updateWith(nullptr, children);
    // result.push_back(node);
}

std::shared_ptr<SemanticsConfiguration> _RootSemanticsFragment::getConfig() {
    return nullptr;
}

void _RootSemanticsFragment::markAsExplicit() {}

bool _RootSemanticsFragment::hasConfigForParent() const {
    return false;
}

void _RootSemanticsFragment::addAll(const std::vector<std::shared_ptr<_InterestingSemanticsFragment>>& fragments) {
    children.insert(children.end(), fragments.begin(), fragments.end());
}

_IncompleteSemanticsFragment::_IncompleteSemanticsFragment(SemanticsConfiguration* config, std::shared_ptr<RenderObject> owner)
    : _InterestingSemanticsFragment(owner, false), config(config) {}

void _IncompleteSemanticsFragment::addAll(const std::vector<std::shared_ptr<_InterestingSemanticsFragment>>& fragments) {
    assert(false && "This fragment must be a leaf node");
}

void _IncompleteSemanticsFragment::compileChildren(std::shared_ptr<Rect> parentSemanticsClipRect, std::shared_ptr<Rect> parentPaintClipRect, double elevationAdjustment, std::vector<SemanticsNode*>& result, std::vector<SemanticsNode*>& siblingNodes) {
    // There is nothing to do because this fragment must be a leaf node and
    // must not be explicit.
}

std::shared_ptr<SemanticsConfiguration> _IncompleteSemanticsFragment::getConfig() {
    return config;
}

void _IncompleteSemanticsFragment::markAsExplicit() {
    assert(false && "SemanticsConfiguration created in SemanticsConfiguration.childConfigurationsDelegate must not produce its own semantics node");
}

_SwitchableSemanticsFragment::_SwitchableSemanticsFragment(
    bool mergeIntoParent,
    bool blockUserActions,
    SemanticsConfiguration* config,
    const std::vector<std::vector<std::shared_ptr<_InterestingSemanticsFragment>>>& siblingMergeGroups,
    std::shared_ptr<RenderObject> owner,
    bool dropsSemanticsOfPreviousSiblings
) : _InterestingSemanticsFragment(owner, dropsSemanticsOfPreviousSiblings),
    mergeIntoParent(mergeIntoParent),
    _isConfigWritable(false),
    config(config),
    siblingMergeGroups(siblingMergeGroups),
    _isExplicit(false) {
    // [TODO] SemanticsConfiguration need to add isBlockingUserActions func
    // if (blockUserActions && !config->isBlockingUserActions()) {
    //     config->setBlockingUserActions(true);
    // }
}

void _SwitchableSemanticsFragment::compileChildren(
    std::shared_ptr<Rect> parentSemanticsClipRect,
    std::shared_ptr<Rect> parentPaintClipRect,
    double elevationAdjustment,
    std::vector<SemanticsNode*>& result,
    std::vector<SemanticsNode*>& siblingNodes
) {
    std::set<int> usedSemanticsIds;
    std::vector<std::shared_ptr<_InterestingSemanticsFragment>> compilingFragments = children;
    for (const auto& siblingGroup : siblingMergeGroups) {
        compilingFragments.insert(compilingFragments.end(), siblingGroup.begin(), siblingGroup.end());
    }

    if (!_isExplicit) {
        if (!mergesToSibling) {
            owner->setSemantics(nullptr);
        }
        mergeSiblingGroup(parentSemanticsClipRect, parentPaintClipRect, siblingNodes, usedSemanticsIds);
        for (const auto& fragment : compilingFragments) {
            assert(ancestorChain.front() == fragment->getAncestorChain().back());

            if (auto switchableFragment = std::static_pointer_cast<_SwitchableSemanticsFragment>(fragment)) {
                if (switchableFragment->_isExplicit &&
                    switchableFragment->getOwner()->getSemantics() != nullptr &&
                    usedSemanticsIds.find(switchableFragment->getOwner()->getSemantics()->getId()) != usedSemanticsIds.end()) {
                    switchableFragment->getOwner()->setSemantics(nullptr);
                }
            }
            fragment->addAncestors(ancestorChain.begin() + 1, ancestorChain.end());
            fragment->compileChildren(
                parentSemanticsClipRect,
                parentPaintClipRect,
                elevationAdjustment,
                // [TODO] SemanticConfiguration
                // elevationAdjustment + config->getElevation(),
                result,
                siblingNodes
            );
        }
        return;
    }

    std::shared_ptr<_SemanticsGeometry> geometry = _computeSemanticsGeometry(parentSemanticsClipRect, parentPaintClipRect);
    if (!mergeIntoParent && geometry->getDropFromTree()) {
        return; // Drop the node, it's not going to be visible.
    }
    std::shared_ptr<SemanticsNode> node = owner->getSemantics();
    if (node == nullptr) {
        // [TODO] showOnScreen in renderobject is needed
        // node = new SemanticsNode(owner->showOnScreen());
        owner->setSemantics(node);
    }

    // [TODO] SemanticsNode needs  setTags&setElevationAdjustment func
    // node->setTags(tagsForChildren);
    // node->setElevationAdjustment(elevationAdjustment);
    if (elevationAdjustment != 0.0) {
        // [TODO] SemanticsConfiguration neds setElevation
        // config->setElevation(config->getElevation() + elevationAdjustment);
    }

    if (geometry != nullptr) {
        // [TODO] SemanticsNode needs  flollowing func
        // node->setRect(geometry.getRect());
        // node->setTransform(geometry.getTransform());
        // node->setParentSemanticsClipRect(geometry.getSemanticsClipRect());
        // node->setParentPaintClipRect(geometry.getPaintClipRect());
        if (!mergeIntoParent && geometry->getMarkAsHidden()) {
            // TODO SemanticsConfiguration needs setHidden
            // config->setHidden(true);
        }
    }

    std::vector<SemanticsNode*> childrenNodes;
    // [TODO] SemanticsNode need flollowing func
    // mergeSiblingGroup(node->getParentSemanticsClipRect(), node->getParentPaintClipRect(), siblingNodes, usedSemanticsIds);
    // for (const auto& fragment : compilingFragments) {
    //     std::vector<SemanticsNode*> childSiblingNodes;
    //     fragment->compileChildren(
    //         node->getParentSemanticsClipRect(),
    //         node->getParentPaintClipRect(),
    //         0.0,
    //         childrenNodes,
    //         childSiblingNodes
    //     );
    //     siblingNodes.insert(siblingNodes.end(), childSiblingNodes.begin(), childSiblingNodes.end());
    // }

    // if (config->isSemanticBoundary()) {
    //     owner->assembleSemanticsNode(node, config, childrenNodes);
    // } else {
    //     node->updateWith(config, childrenNodes);
    // }
    // result.push_back(node);

    // for (auto siblingNode : siblingNodes) {
    //     siblingNode->setTransform(node->getTransform());
    //     if (tagsForChildren != nullptr) {
    //         siblingNode->setTags(*tagsForChildren);
    //     }
    // }
    // result.insert(result.end(), siblingNodes.begin(), siblingNodes.end());
    // siblingNodes.clear();
}

void _SwitchableSemanticsFragment::mergeSiblingGroup(
    std::shared_ptr<Rect> parentSemanticsClipRect,
    std::shared_ptr<Rect> parentPaintClipRect,
    std::vector<SemanticsNode*>& result,
    std::set<int>& usedSemanticsIds
) { 
    // [TODO] SemanticsConfiguration need flollowing func
    // for (const auto& group : siblingMergeGroups) {
    //     Rect rect;
    //     Rect semanticsClipRect;
    //     Rect paintClipRect;
    //     SemanticsConfiguration configuration;
    //     std::set<SemanticsTag> tags;
    //     SemanticsNode* node = nullptr;

    //     for (const auto& fragment : group) {
    //         if (fragment->getConfig() != nullptr) {
    //             auto switchableFragment = std::dynamic_pointer_cast<_SwitchableSemanticsFragment>(fragment);
    //             switchableFragment->mergesToSibling = true;
    //             node = fragment->getOwner()->getSemantics();
    //             configuration.absorb(switchableFragment->getConfig());
    //             SemanticsGeometry geometry(
    //                 parentSemanticsClipRect,
    //                 parentPaintClipRect,
    //                 switchableFragment->getAncestorChain()
    //             );
    //             Rect fragmentRect = geometry.getRect();
    //             rect = rect.isEmpty ? fragmentRect : rect.expandToInclude(fragmentRect);
    //             if (geometry.getSemanticsClipRect() != nullptr) {
    //                 semanticsClipRect = semanticsClipRect.isEmpty
    //                     ? *geometry.getSemanticsClipRect()
    //                     : semanticsClipRect.intersect(*geometry.getSemanticsClipRect());
    //             }
    //             if (geometry.getPaintClipRect() != nullptr) {
    //                 paintClipRect = paintClipRect.isEmpty
    //                     ? *geometry.getPaintClipRect()
    //                     : paintClipRect.intersect(*geometry.getPaintClipRect());
    //             }
    //             if (switchableFragment->tagsForChildren != nullptr) {
    //                 tags.insert(switchableFragment->tagsForChildren->begin(), switchableFragment->tagsForChildren->end());
    //             }
    //         }
    //     }

    //     if (!configuration.isEmpty() && !rect.isEmpty) {
    //         if (node == nullptr || usedSemanticsIds.find(node->getId()) != usedSemanticsIds.end()) {
    //             node = new SemanticsNode(owner->showOnScreen());
    //         }
    //         usedSemanticsIds.insert(node->getId());
    //         node->setTags(tags);
    //         node->setRect(rect);
    //         node->setTransform(nullptr); // Will be set when compiling immediate parent node.
    //         node->setParentSemanticsClipRect(semanticsClipRect.isEmpty ? nullptr : &semanticsClipRect);
    //         node->setParentPaintClipRect(paintClipRect.isEmpty ? nullptr : &paintClipRect);
    //         for (const auto& fragment : group) {
    //             if (fragment->getConfig() != nullptr) {
    //                 fragment->getOwner()->setSemantics(node);
    //             }
    //         }
    //         node->updateWith(&configuration);
    //         result.push_back(node);
    //     }
    // }
}

std::shared_ptr<SemanticsConfiguration> _SwitchableSemanticsFragment::getConfig() {
    return _isExplicit ? nullptr : config;
}

void _SwitchableSemanticsFragment::markAsExplicit() {
    _isExplicit = true;
}

bool _SwitchableSemanticsFragment::hasConfigForParent() const {
    return !_isExplicit;
}

void _SwitchableSemanticsFragment::addAll(const std::vector<std::shared_ptr<_InterestingSemanticsFragment>>& fragments) {
    for (const auto& fragment : fragments) {
        children.push_back(fragment);
        if (fragment->getConfig() != nullptr) {
            ensureConfigIsWritable();

            // [TODO] SemanticsConfiguration need absorb func
            // config->absorb(fragment->getConfig());
        }
    }
}

void _SwitchableSemanticsFragment::addTags(const std::vector<SemanticsTag>& tags) {

}

void _SwitchableSemanticsFragment::ensureConfigIsWritable() {
     if (!_isConfigWritable) {
        // [TODO] no member named 'copy' in 'keels::SemanticsConfiguration'
        // config = config->copy();
        _isConfigWritable = true;
    }
}

std::shared_ptr<_SemanticsGeometry> _SwitchableSemanticsFragment::_computeSemanticsGeometry(
    std::shared_ptr<Rect> parentSemanticsClipRect,
    std::shared_ptr<Rect> parentPaintClipRect
) {
    std::vector<std::shared_ptr<RenderObject>> temp = std::vector<std::shared_ptr<RenderObject>> ();
    return needsGeometryUpdate()
            ? std::make_shared<_SemanticsGeometry>(parentSemanticsClipRect, parentPaintClipRect, temp)
            : nullptr;
}

bool _SwitchableSemanticsFragment::needsGeometryUpdate() const {
    return ancestorChain.size() > 1;
}

Matrix4 _SemanticsGeometry::_temporaryTransformHolder = Matrix4::zero();

_SemanticsGeometry::_SemanticsGeometry(std::shared_ptr<Rect> parentSemanticsClipRect,
                                       std::shared_ptr<Rect> parentPaintClipRect,
                                       const std::vector<std::shared_ptr<RenderObject>> ancestors) {
    _computeValues(parentSemanticsClipRect, parentPaintClipRect, ancestors);
}

const Matrix4& _SemanticsGeometry::getTransform() const {
    return _transform;
}

std::shared_ptr<Rect> _SemanticsGeometry::getSemanticsClipRect() const {
    return _semanticsClipRect;
}

std::shared_ptr<Rect> _SemanticsGeometry::getPaintClipRect() const {
    return _paintClipRect;
}

const Rect& _SemanticsGeometry::getRect() const {
    return _rect;
}

bool _SemanticsGeometry::getMarkAsHidden() const {
    return _markAsHidden;
}

void _SemanticsGeometry::_computeValues(std::shared_ptr<Rect> parentSemanticsClipRect,
                                        std::shared_ptr<Rect> parentPaintClipRect,
                                        const std::vector<std::shared_ptr<RenderObject>> ancestors) {
    assert(ancestors.size() > 1);

    _transform = Matrix4::identity();
    _semanticsClipRect = parentSemanticsClipRect;
    _paintClipRect = parentPaintClipRect;

    for (int index = ancestors.size() - 1; index > 0; --index) {
        const auto& semanticsParent = ancestors[index];
        const auto& semanticsChild = ancestors[index - 1];
        _applyIntermediatePaintTransforms(semanticsParent, semanticsChild, _transform);

        if (semanticsParent.get() == semanticsChild->getParent()) {
            _computeClipRect(semanticsParent, semanticsChild, _semanticsClipRect, _paintClipRect);
        } else {
            std::vector<std::shared_ptr<RenderObject>> clipPath;
            clipPath.push_back(semanticsChild);

            RenderObject* ancestor = semanticsChild->getParent();
            // TODO FIXME renderobject semantics
            std::shared_ptr<RenderObject> sharedPtr(ancestor);

            while (ancestor != nullptr && ancestor->getSemantics() == nullptr) {
                // [TODO] no known conversion from 'RenderObject *' to 'const value_type' (aka 'const std::shared_ptr<keels::RenderObject>')
                // clipPath.push_back(ancestor);
                // ancestor = ancestor->getParent();
            }
            // [TODO] SemanticsNode needs parentPaintClipRect & parentSemanticsClipRect
            // _paintClipRect = ancestor? ancestor->getSemantics()->parentPaintClipRect : nullptr;
            // _semanticsClipRect = ancestor? ancestor->getSemantics()->parentSemanticsClipRect : nullptr;
            // if (ancestor != nullptr) {
            //     assert(ancestor->getSemantics() != nullptr);
            //     assert(!ancestor->getNeedsSemanticsUpdate());
            //     auto parent = ancestor;
            //     for (int i = clipPath.size() - 1; i >= 0; --i) {
            //         _computeClipRect(parent, clipPath[i], _semanticsClipRect, _paintClipRect);
            //         parent = clipPath[i].get();
            //     }
            // }
        }
    }

    const auto& owner = ancestors.front();
    _rect = _semanticsClipRect? _semanticsClipRect->intersect(owner->getSemanticBounds()) : owner->getSemanticBounds();
    if (_paintClipRect) {
        const Rect paintRect = _paintClipRect->intersect(_rect);
        _markAsHidden = paintRect.isEmpty() && !_rect.isEmpty();
        if (!_markAsHidden) {
            _rect = paintRect;
        }
    }
}

std::shared_ptr<Rect> _SemanticsGeometry::_transformRect(std::shared_ptr<Rect> rect, Matrix4& transform) {
    if (!rect) {
        return nullptr;
    }

    if (rect->isEmpty() || transform.isZero()) {
        return std::make_shared<Rect>(Rect::zero);
    }

    // [TODO]: debug compile
    // Rect a = MatrixUtils::inverseTransformRect(transform, *rect);
    // return std::make_shared<Rect>(a);
    return std::make_shared<Rect>(0.0, 0.0, 0.0, 0.0);
}

void _SemanticsGeometry::_applyIntermediatePaintTransforms(const std::shared_ptr<RenderObject>& parentFragmentOwner,
                                                           const std::shared_ptr<RenderObject>& childFragmentOwner,
                                                           Matrix4& transform) {
    std::shared_ptr<Matrix4> parentToCommonAncestorTransform;
    auto from = childFragmentOwner;
    auto to = parentFragmentOwner;

    while (from.get() != to.get()) {
        const int fromDepth = from->depth();
        const int toDepth = to->depth();

        // TODO need to unify * and shared_ptr
        if (fromDepth >= toDepth) {
            assert(from->getParent() != nullptr);
            auto fromParent = from->getParent();
            fromParent->applyPaintTransform(from.get(), transform);
            std::shared_ptr<keels::RenderObject> sharedPtr;
            sharedPtr.reset(fromParent);
            from = sharedPtr;
        }
        if (fromDepth <= toDepth) {
            assert(to->getParent() != nullptr);
            auto toParent = to->getParent();
            // [TODO] parentToCommonAncestorTransform
            // toParent->applyPaintTransform(to.get(), parentToCommonAncestorTransform? *parentToCommonAncestorTransform : (parentToCommonAncestorTransform = std::make_shared<Matrix4>(Matrix4::identity())));
            toParent->applyPaintTransform(to.get(), transform);
            std::shared_ptr<keels::RenderObject> sharedPtr;
            sharedPtr.reset(toParent);
            to = sharedPtr;
        }
    }

    if (parentToCommonAncestorTransform) {
        // TODO NEED FIXME
        // if (parentToCommonAncestorTransform->inverse() != 0) {
        //     transform *= *parentToCommonAncestorTransform;
        // } else {
        //     transform.setZero();
        // }
    }
}

void _SemanticsGeometry::_computeClipRect(const std::shared_ptr<RenderObject>& parent,
                                          const std::shared_ptr<RenderObject>& child,
                                          std::shared_ptr<Rect> parentSemanticsClipRect,
                                          std::shared_ptr<Rect> parentPaintClipRect) {
    // FIXME 
    // assert(child->parent() == parent.get());
    // _temporaryTransformHolder.setIdentity();
    // parent->applyPaintTransform(child, _temporaryTransformHolder);

    // auto additionalPaintClip = parent->describeApproximatePaintClip(child);
    // _paintClipRect = _transformRect(
    //     _intersectRects(additionalPaintClip, parentPaintClipRect),
    //     _temporaryTransformHolder
    // );

    // if (!_paintClipRect) {
    //     _semanticsClipRect = nullptr;
    // } else {
    //     auto semanticsClip = parent->describeSemanticsClip(child)? parent->describeSemanticsClip(child) : _intersectRects(parentSemanticsClipRect, additionalPaintClip);
    //     _semanticsClipRect = _transformRect(semanticsClip, _temporaryTransformHolder);
    // }
}

std::shared_ptr<Rect> _SemanticsGeometry::_intersectRects(std::shared_ptr<Rect> a, std::shared_ptr<Rect> b) {
    if (!b) {
        return a;
    }
    // TODO FIXME
    // return a? a->intersect(*b) : b;
    return a;
}
// TODO setting diags level to DiagnosticLevel::HIDDEN
DiagnosticsDebugCreator::DiagnosticsDebugCreator(bool value)
    : DiagnosticsProperty<bool>("debugCreator", value) {}

// template<typename ChildType>
// void ContainerParentDataMixin<ChildType>::detach() {
//     // Pointers to siblings must be nulled before detaching ParentData.
//     assert(previousSibling == nullptr && 
//         "Pointers to siblings must be nulled before detaching ParentData.");
//     assert(nextSibling == nullptr && 
//         "Pointers to siblings must be nulled before detaching ParentData.");
        
//     ParentData::detach();
// }

// template <typename ChildType, typename ParentDataType>
// bool ContainerRenderObjectMixin<ChildType, ParentDataType>::debugValidateChild(std::shared_ptr<ChildType> child) {
//     assert(([this, child]() -> bool {
//         if (std::static_pointer_cast<ChildType>(child) == nullptr) {
//             assert(false && "Child type mismatch");
//         }
//         return true;
//     })());
//     return true;
// }

// template <typename ChildType, typename ParentDataType>
// bool ContainerRenderObjectMixin<ChildType, ParentDataType>::_debugUltimatePreviousSiblingOf(
//     std::shared_ptr<ChildType> child, std::shared_ptr<ChildType> equals) 
// {
//     std::shared_ptr<ParentDataType> childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
//     while (childParentData->previousSibling != nullptr) {
//         assert(childParentData->previousSibling != child);
//         child = childParentData->previousSibling;
//         childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
//     }
//     return child == equals;
// }

// template <typename ChildType, typename ParentDataType>
// bool ContainerRenderObjectMixin<ChildType, ParentDataType>::_debugUltimateNextSiblingOf(
//     std::shared_ptr<ChildType> child, std::shared_ptr<ChildType> equals) 
// {
//     std::shared_ptr<ParentDataType> childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
//     while (childParentData->nextSibling != nullptr) {
//         assert(childParentData->nextSibling != child);
//         child = childParentData->nextSibling;
//         childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
//     }
//     return child == equals;
// }

// template <typename ChildType, typename ParentDataType>
// void ContainerRenderObjectMixin<ChildType, ParentDataType>::_insertIntoChildList(
//     std::shared_ptr<ChildType> child, std::shared_ptr<ChildType> after) 
// {
//     std::shared_ptr<ParentDataType> childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
//     assert(childParentData->nextSibling == nullptr);
//     assert(childParentData->previousSibling == nullptr);

//     _childCount += 1;
//     assert(_childCount > 0);

//     if (after == nullptr) {
//         // insert at the start (_firstChild)
//         childParentData->nextSibling = _firstChild;
//         if (_firstChild != nullptr) {
//             std::shared_ptr<ParentDataType> firstChildParentData = 
//                 std::static_pointer_cast<ParentDataType>(_firstChild->parentData);
//             firstChildParentData->previousSibling = child;
//         }
//         _firstChild = child;
//         if (_lastChild == nullptr) {
//             _lastChild = child;
//         }
//     } else {
//         assert(_firstChild != nullptr);
//         assert(_lastChild != nullptr);
//         assert(_debugUltimatePreviousSiblingOf(after, _firstChild));
//         assert(_debugUltimateNextSiblingOf(after, _lastChild));

//         std::shared_ptr<ParentDataType>afterParentData = 
//             std::static_pointer_cast<ParentDataType>(after->parentData);
//         if (afterParentData->nextSibling == nullptr) {
//             // insert at the end (_lastChild); we'll end up with two or more children
//             assert(after == _lastChild);
//             childParentData->previousSibling = after;
//             afterParentData->nextSibling = child;
//             _lastChild = child;
//         } else {
//             // insert in the middle; we'll end up with three or more children
//             // set up links from child to siblings
//             std::shared_ptr<ParentDataType> childPreviousSiblingParentData = afterParentData;
//             std::shared_ptr<ParentDataType> childNextSiblingParentData = 
//                 std::static_pointer_cast<ParentDataType>(afterParentData->nextSibling->parentData);
//             // set up links from siblings to child
//             childParentData->nextSibling = afterParentData->nextSibling;
//             childParentData->previousSibling = after;

//             childPreviousSiblingParentData->nextSibling = child;
//             childNextSiblingParentData->previousSibling = child;

//             assert(afterParentData->nextSibling == child);
//         }
//     }
// }

// template <typename ChildType, typename ParentDataType>
// void ContainerRenderObjectMixin<ChildType, ParentDataType>::insert(std::shared_ptr<ChildType> child, std::shared_ptr<ChildType> after)
// {
//     assert(child.get() != this && "A RenderObject cannot be inserted into itself.");
//     assert(after.get() != this && "A RenderObject cannot be both parent and sibling.");
//     assert(child != after && "Cannot insert after itself.");
//     assert(child != _firstChild);
//     assert(child != _lastChild);

//     adoptChild(child.get());
//     _insertIntoChildList(child, after);
// }

// template <typename ChildType, typename ParentDataType>
// void ContainerRenderObjectMixin<ChildType, ParentDataType>::add(std::shared_ptr<ChildType> child)
// {
//     insert(child, _lastChild);
// }

// template <typename ChildType, typename ParentDataType>
// void ContainerRenderObjectMixin<ChildType, ParentDataType>::addAll(std::vector<std::shared_ptr<ChildType>>& children)
// {
//     if (!children.empty()) {
//         for (auto& child : children) {
//             add(child);
//         }
//     }
// }

// template <typename ChildType, typename ParentDataType>
// void ContainerRenderObjectMixin<ChildType, ParentDataType>::remove(std::shared_ptr<ChildType> child)
// {
//     _removeFromChildList(child);
//     dropChild(child);
// }

// template <typename ChildType, typename ParentDataType>
// void ContainerRenderObjectMixin<ChildType, ParentDataType>::removeAll()
// {
//     std::shared_ptr<ChildType> child = _firstChild;
//     while (child) {
//         std::shared_ptr<ParentDataType> childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
//         std::shared_ptr<ChildType> next = childParentData->nextSibling;
//         childParentData->previousSibling = nullptr;
//         childParentData->nextSibling = nullptr;
        
//         dropChild(child.get());
//         child = next;
//     }
//     _firstChild = nullptr;
//     _lastChild = nullptr;
//     _childCount = 0;
// }

// template <typename ChildType, typename ParentDataType>
// void ContainerRenderObjectMixin<ChildType, ParentDataType>::_removeFromChildList(std::shared_ptr<ChildType> child)
// {
//     std::shared_ptr<ParentDataType> childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
//     assert(_debugUltimatePreviousSiblingOf(child, _firstChild));
//     assert(_debugUltimateNextSiblingOf(child, _lastChild));
//     assert(_childCount > 0);

//     if (childParentData->previousSibling) {
//         std::shared_ptr<ParentDataType> prevData = std::static_pointer_cast<ParentDataType>(
//             childParentData->previousSibling->parentData);
//         prevData->nextSibling = childParentData->nextSibling;
//     } else {
//         _firstChild = childParentData->nextSibling;
//     }

//     if (childParentData->nextSibling) {
//         std::shared_ptr<ParentDataType> nextData = std::static_pointer_cast<ParentDataType>(
//             childParentData->nextSibling->parentData);
//         nextData->previousSibling = childParentData->previousSibling;
//     } else {
//         _lastChild = childParentData->previousSibling;
//     }

//     childParentData->previousSibling = nullptr;
//     childParentData->nextSibling = nullptr;
//     --_childCount;
// }

// template <typename ChildType, typename ParentDataType>
// void ContainerRenderObjectMixin<ChildType, ParentDataType>::move(std::shared_ptr<ChildType> child, std::shared_ptr<ChildType> after)
// {
//     assert(child.get() != this);
//     assert(after.get() != this);
//     assert(child != after);
//     assert(child->getParent() == this);
    
//     std::shared_ptr<ParentDataType> childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
//     assert(childParentData != nullptr);
    
//     if (childParentData->previousSibling == after) {
//       return;
//     }
    
//     _removeFromChildList(child);
//     _insertIntoChildList(child, after);
    
//     markNeedsLayout();
// }

// template <typename ChildType, typename ParentDataType>
// void ContainerRenderObjectMixin<ChildType, ParentDataType>::attach(PipelineOwner* owner) {
//   RenderObject::attach(owner);
//   std::shared_ptr<ChildType> child = _firstChild;
//   while (child != nullptr) {
//     child->attach(owner);
//     std::shared_ptr<ParentDataType> childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
//     assert(childParentData != nullptr);
//     child = childParentData->nextSibling;
//   }
// }

// template <typename ChildType, typename ParentDataType>
// void ContainerRenderObjectMixin<ChildType, ParentDataType>::detach() {
//   RenderObject::detach();
//   std::shared_ptr<ChildType> child = _firstChild;
//   while (child != nullptr) {
//     child->detach();
//     std::shared_ptr<ParentDataType> childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
//     assert(childParentData != nullptr);
//     child = childParentData->nextSibling;
//   }
// }

// template <typename ChildType, typename ParentDataType>
// void ContainerRenderObjectMixin<ChildType, ParentDataType>::redepthChildren() {
//   std::shared_ptr<ChildType> child = _firstChild;
//   while (child != nullptr) {
//     redepthChild(child);
//     std::shared_ptr<ParentDataType> childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
//     assert(childParentData != nullptr);
//     child = childParentData->nextSibling;
//   }
// }

// template <typename ChildType, typename ParentDataType>
// void ContainerRenderObjectMixin<ChildType, ParentDataType>::visitChildren(RenderObjectVisitor visitor) {
//   std::shared_ptr<ChildType> child = _firstChild;
//   while (child != nullptr) {
//     visitor(child);
//     std::shared_ptr<ParentDataType> childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
//     assert(childParentData != nullptr);
//     child = childParentData->nextSibling;
//   }
// }

// template <typename ChildType, typename ParentDataType>
// std::shared_ptr<ChildType> ContainerRenderObjectMixin<ChildType, ParentDataType>::childBefore(std::shared_ptr<ChildType> child)
// {
//     assert(child->getParent() == this);
//     std::shared_ptr<ParentDataType> childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
//     assert(childParentData != nullptr);
//     return childParentData->previousSibling;
// }

// template <typename ChildType, typename ParentDataType>
// std::shared_ptr<ChildType> ContainerRenderObjectMixin<ChildType, ParentDataType>::childAfter(std::shared_ptr<ChildType> child)
// {
//     assert(child->getParent() == this);
//     std::shared_ptr<ParentDataType> childParentData = std::static_pointer_cast<ParentDataType>(child->parentData);
//     assert(childParentData != nullptr);
//     return childParentData->nextSibling;
// }

} // namespace keels

