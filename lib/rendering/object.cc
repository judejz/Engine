#include <memory>
#include <map>
#include <algorithm>
#include "object.h"
#include "flutter/lib/ui/painting/canvas.h"

namespace keels {

// extern const bool kFlutterMemoryAllocationsEnabled;

_LocalSemanticsHandle::_LocalSemanticsHandle(PipelineOwner* owner, VoidCallback listener) 
    : listener(listener), _owner(owner) { 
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
        // [TODO]
        // _owner->semanticsOwner()->addListener(listener);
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
        // [TODO] 
        // _owner->semanticsOwner()->removeListener(listener);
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
    // FIXME
    // assert([&]() {
    //     child.debugRegisterRepaintBoundaryPaint(debugAlsoPaintedParent, true);
    //     return true;
    // }());

    // FIXME auto childLayer = std::dynamic_pointer_cast<OffsetLayer>(child._layerHandle.getLayer());
    auto childLayer = std::static_pointer_cast<OffsetLayer>(child._layerHandle.getLayer());
    if (!childLayer) {
        assert(debugAlsoPaintedParent);

        assert(!child._layerHandle.getLayer());
        // FIXME
        // auto layer = child.updateCompositedLayer(nullptr);
        // child._layerHandle = childLayer = layer;
    } else {
        // FIXME
        // assert(debugAlsoPaintedParent || childLayer->attached);
        Offset debugOldOffset;
        // FIXME
        // assert([&]() {
        //     debugOldOffset = childLayer->offset;
        //     return true;
        // }());

        childLayer->removeAllChildren();
        // FIXME
        // auto updatedLayer = child.updateCompositedLayer(childLayer);
        // assert(updatedLayer == childLayer);
        // assert(debugOldOffset == updatedLayer->offset);
    }
    child.setNeedsCompositedLayerUpdate(false);

    assert(child._layerHandle.getLayer() == childLayer);
    // assert(std::dynamic_pointer_cast<OffsetLayer>(child._layerHandle.getLayer()));
    assert(std::static_pointer_cast<OffsetLayer>(child._layerHandle.getLayer()));

    // FIXME
    //  assert([&]() {
    //     childLayer->debugCreator = child.debugCreator ? child.debugCreator : child.runtimeType;
    //     return true;
    // }());

    if (!childContext) {
        childContext = std::make_shared<PaintingContext>(childLayer, child.getPaintBounds());
    }

    // FIXME
    // child._paintWithContext(childContext.get(), Offset::zero);

    assert(child._layerHandle.getLayer() == childLayer);
    childContext->stopRecordingIfNeeded();
}

void PaintingContext::updateLayerProperties(RenderObject& child) {
    assert(child.isRepaintBoundary() && child.getWasRepaintBoundary());
    assert(!child.getNeedsPaint());
    assert(child._layerHandle.getLayer());

    // FIXME auto childLayer = std::dynamic_pointer_cast<OffsetLayer>(child._layerHandle.getLayer());
    auto childLayer = std::static_pointer_cast<OffsetLayer>(child._layerHandle.getLayer());
    Offset debugOldOffset;
    // FIXME
    // assert([&]() {
    //     debugOldOffset = childLayer->offset;
    //     return true;
    // }());

    // FIXME
    // auto updatedLayer = child.updateCompositedLayer(childLayer);
    // assert(updatedLayer == childLayer);
    // assert(debugOldOffset == updatedLayer->offset);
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
        // FIXME
        // assert(std::dynamic_pointer_cast<OffsetLayer>(child._layerHandle.layer));
        // FIXME _layerHandle.layer
        child._layerHandle.getLayer() = nullptr;
        // FIXME
        // child._paintWithContext(this, offset);
    } else {
        // FIXME
        // child._paintWithContext(this, offset);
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

        // FIXME
        // assert([&]() {
        //     child.debugRegisterRepaintBoundaryPaint();
        //     child._layerHandle.layer->debugCreator = child.debugCreator ? child.debugCreator : &child;
        //     return true;
        // }());
    }
    // FIXME assert(std::dynamic_pointer_cast<OffsetLayer>(child._layerHandle.getLayer()));
    assert(std::static_pointer_cast<OffsetLayer>(child._layerHandle.getLayer()));

    // FIXME auto childOffsetLayer = std::dynamic_pointer_cast<OffsetLayer>(child._layerHandle.getLayer());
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
    // TODO fixme
    // _currentLayer = std::make_shared<PictureLayer>(_estimatedBounds);
    _recorder = std::make_shared<flutter::PictureRecorder>();
    // FIXME
    // _canvas = std::make_shared<flutter::Canvas>(_recorder.get());
    // TODO fixme
    // _containerLayer->append(_currentLayer);
    _isRecording = true;
}

void PaintingContext::stopRecordingIfNeeded() {
    if (!_isRecording) {
        return;
    }
    // TODO fixme
    // _currentLayer->picture = _recorder->endRecording();
    // _currentLayer = nullptr;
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

    // FIXME
    // _currentLayer->isComplexHint = true;
}

void PaintingContext::setWillChangeHint() {
    if (!_currentLayer) {
        _startRecording();
    }
    // FIXME
    // _currentLayer->willChangeHint = true;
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
    if (clipBehavior == Clip::None) {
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
        // FIXME
        // clipRectAndPaint(offsetClipRect, clipBehavior, offsetClipRect, [this, &painter, &offset]() {
        //     painter(*this, offset);
        // });
        return nullptr;
    }
}

std::shared_ptr<ClipRRectLayer> PaintingContext::pushClipRRect(bool needsCompositing, const Offset& offset, const Rect& bounds, const RRect& clipRRect, PaintingContextCallback painter, Clip clipBehavior, std::shared_ptr<ClipRRectLayer> oldLayer) {
    if (clipBehavior == Clip::None) {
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
        // FIXME
        // clipRRectAndPaint(offsetClipRRect, clipBehavior, offsetBounds, [this, &painter, &offset]() {
        //     painter(*this, offset);
        // });
        return nullptr;
    }
}

std::shared_ptr<ClipPathLayer> PaintingContext::pushClipPath(bool needsCompositing, const Offset& offset, const Rect& bounds, Path& clipPath, PaintingContextCallback painter, Clip clipBehavior, std::shared_ptr<ClipPathLayer> oldLayer) {
    if (clipBehavior == Clip::None) {
        painter(*this, offset);
        return nullptr;
    }
    Rect offsetBounds = bounds.shift(offset);
    // FIXME
    // Path offsetClipPath = clipPath.shift(offset);
    if (needsCompositing) {
        auto layer = oldLayer ? oldLayer : std::make_shared<ClipPathLayer>();
        // FIXME
        // layer->setClipPath(offsetClipPath);
        layer->setClipBehavior(clipBehavior);
        pushLayer(layer, painter, offset, &offsetBounds);
        return layer;
    } else {
        // FIXME
        // clipPathAndPaint(offsetClipPath, clipBehavior, offsetBounds, [this, &painter, &offset]() {
        //     painter(*this, offset);
        // });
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
        // FIXME
        // pushLayer(layer, painter, offset, &MatrixUtils::inverseTransformRect(effectiveTransform, _estimatedBounds));
        return layer;
    } else {
        _canvas->save();
        // FIXME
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
    return "PaintingContext";
    // TODO
    // return "PaintingContext#" + std::to_string(reinterpret_cast<uintptr_t>(this)) + "(layer: " + _containerLayer->toString() + ", canvas bounds: " + _estimatedBounds.toString() + ")";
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

// Setter
void PipelineOwner::setRootNode(RenderObject* value) {
    if (_rootNode == value) {
        return;
    }
    if (_rootNode != nullptr) {
        _rootNode->detach();
    }
    _rootNode = value;
    if (_rootNode != nullptr) {
        _rootNode->attach(this);
    }
}

static bool compareRenderObjectDepth(RenderObject* a, RenderObject* b) {
    return a->depth() < b->depth();
}

void PipelineOwner::flushLayout() {
    // FIXME
    // if (!kReleaseMode) {
    //     FlutterTimeline::startSync("LAYOUT");
    // }

    assert(!_debugDoingLayout);
    _debugDoingLayout = true;
    // TODO FIXME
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
                if ((node->getNeedsPaint() || node->getNeedsCompositedLayerUpdate()) && node->owner() == this) {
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
    // if (!kReleaseMode) {
    //     FlutterTimeline::finishSync();
    // }
}

void PipelineOwner::_enableMutationsToDirtySubtrees(std::function<void()> callback) {
    assert(_debugDoingLayout);
    bool oldState = _debugAllowMutationsToDirtySubtrees;
    _debugAllowMutationsToDirtySubtrees = true;

    // TODO FIXME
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
    // TODO FIXME
    // if (!kReleaseMode) {
    //     FlutterTimeline::startSync("UPDATING COMPOSITING BITS");
    // }
    std::sort(_nodesNeedingCompositingBitsUpdate.begin(), _nodesNeedingCompositingBitsUpdate.end(),
              [](RenderObject* a, RenderObject* b) { return a->depth() < b->depth(); });

    for (RenderObject* node : _nodesNeedingCompositingBitsUpdate) {
        if ( node->getNeedsCompositedLayerUpdate() && node->owner() == this) {
            node->_updateCompositingBits();
        }
    }

    _nodesNeedingCompositingBitsUpdate.clear();

    for (PipelineOwner* child : _children) {
        child->flushCompositingBits();
    }

    assert(_nodesNeedingCompositingBitsUpdate.empty() && "Child PipelineOwners must not dirty nodes in their parent.");
    // TODO FIXME
    // FlutterTimeline::finishSync();

}

/// Update the display lists for all render objects.
///
/// This function is one of the core stages of the rendering pipeline.
/// Painting occurs after layout and before the scene is recomposited so that
/// scene is composited with up-to-date display lists for every render object.
///
/// See [RendererBinding] for an example of how this function is used.
void PipelineOwner::flushPaint() {
    // TODO
    // if (!kReleaseMode) {
    //     FlutterTimeline::startSync("PAINT");
    // }

    assert(!_debugDoingPaint);
    _debugDoingPaint = true;

    // TODO FIXME
    // try {
        std::vector<RenderObject*> dirtyNodes = _nodesNeedingPaint;
        _nodesNeedingPaint.clear();
        // TODO use set later
        std::sort(dirtyNodes.begin(), dirtyNodes.end(), [](auto a, auto b) {
            return a->depth() > b->depth(); // 反向排序
        });

        for (auto node : dirtyNodes) {
            if ((node->getNeedsPaint() || node->getNeedsCompositedLayerUpdate()) && node->owner() == this) {
                // TODO layer have no attached
                // if (node->_layerHandle.getLayer()->attached) {
                if (node->_layerHandle.getLayer()) {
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
    // if (!kReleaseMode) {
    //     FlutterTimeline::finishSync();
    // }
}

SemanticsOwner* PipelineOwner::getSemanticsOwner() {
    return _semanticsOwner;
}

int PipelineOwner::getDebugOutstandingSemanticsHandles() {
    return _outstandingSemanticsHandles;
}

// TODO FIXME
// _LocalSemanticsHandle* PipelineOwner::ensureSemantics(std::function<void()> listener) {
//     _outstandingSemanticsHandles += 1;
//     _updateSemanticsOwner();
//     return new _LocalSemanticsHandle(this, listener);
// }

void PipelineOwner::flushSemantics() {
    if (_semanticsOwner == nullptr) {
        return;
    }

    // TODO FIXME
    // if (!kReleaseMode) {
    //     FlutterTimeline::startSync("SEMANTICS" + _debugRootSuffixForTimelineEventNames());
    // }

    assert(_semanticsOwner != nullptr);
    _debugDoingSemantics = true;

    // TODO FIXME
    // try {
        std::vector<RenderObject*> nodesToProcess(_nodesNeedingSemantics.begin(), _nodesNeedingSemantics.end());
        std::sort(nodesToProcess.begin(), nodesToProcess.end(), [](RenderObject* a, RenderObject* b) {
            return a->depth() < b->depth();
        });
        _nodesNeedingSemantics.clear();

        for (RenderObject* node : nodesToProcess) {
            // TODO FIXME
            // if (node->_needsSemanticsUpdate && node->owner == this) {
            //     node->_updateSemantics();
            // }
        }

        // TODO FIXME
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
    // if (!kReleaseMode) {
    //     FlutterTimeline::finishSync();
    // }
}

std::vector<DiagnosticsNode*> PipelineOwner::debugDescribeChildren() {
    std::vector<DiagnosticsNode*> nodes;
    for (auto child : _children) {
        // TODO FIXME
        // nodes.push_back(child->toDiagnosticsNode());
    }
    return nodes;
}

// TODO FIXME
// void PipelineOwner::debugFillProperties(DiagnosticPropertiesBuilder& properties) {
//     std::string property = "rootNode: " + (rootNode ? "RenderObject" : "null");
//     properties.add(property);
// }

// attach to PipelineManifold
void PipelineOwner::attach(PipelineManifold* manifold) {
    assert(_manifold == nullptr);
    _manifold = manifold;
    // TODO FIXME
    // _manifold->addListener([this]() { this->_updateSemanticsOwner(); });
    _updateSemanticsOwner();

    for (PipelineOwner* child : _children) {
        child->attach(manifold);
    }
}

// detach from PipelineManifold
void PipelineOwner::detach() {
    assert(_manifold != nullptr);
    // TODO FIXME 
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
        // TODO FIXME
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
        // TODO FIXME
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

RenderObject::RenderObject() { 
  // 如果启用了 Flutter 内存分配记录功能 
  if (kFlutterMemoryAllocationsEnabled) { 
    // 调用 FlutterMemoryAllocations 实例的 dispatchObjectCreated 方法，记录对象创建信息 
    FlutterMemoryAllocations::instance().dispatchObjectCreated( 
        _flutterRenderingLibrary, 
        "RenderObject", 
        this 
    ); 
  } 
  // 根据 isRepaintBoundary 和 alwaysNeedsCompositing 属性的值，确定 _needsCompositing 的值 
  _needsCompositing = isRepaintBoundary() || alwaysNeedsCompositing(); 
  // 记录当前对象是否为重绘边界 
  _wasRepaintBoundary = isRepaintBoundary(); 
} 

void RenderObject::reassemble()
{
    markNeedsLayout();
    markNeedsCompositingBitsUpdate();
    markNeedsPaint();
    markNeedsSemanticsUpdate();

    // FIXME: 递归调用可能存在栈溢出风险，深度树结构建议改为迭代实现
    visitChildren([](RenderObject* child) {
        child->reassemble();
    });
}

void RenderObject::dispose()
{
    assert(!_debugDisposed && "Double dispose detected");
    if (kFlutterMemoryAllocationsEnabled) {
        FlutterMemoryAllocations::instance().dispatchObjectDisposed(this);
    }

    // 释放图层资源 
    // [TODO]
    // _layerHandle.reset();

    // 调试状态更新（仅调试模式编译）
    auto debugBlock = [this]() -> bool {
        this->_debugDisposed = true;
        return true;
    };
    assert(debugBlock());
}

bool RenderObject::debugDisposed() const
{
    bool disposed = false;
#ifndef NDEBUG
    disposed = _debugDisposed;
#endif
    return disposed;
}

void RenderObject::setupParentData(RenderObject* child)
{
    assert(_debugCanPerformMutations);
    
    if (!dynamic_cast<ParentData*>(child->parentData.get())) {
        // FIXME: 可能涉及多线程安全问题
        child->parentData = std::make_unique<ParentData>();
    }
}

/// Original Dart comments preserved:
/// Adjust depth of child nodes in the tree.
void RenderObject::redepthChild(RenderObject* child)
{
    assert(child->owner() == owner());
    if (child->_depth <= _depth) {
        child->_depth = _depth + 1;
        // FIXME: 递归调用可能存在栈溢出风险
        // [TODO]
        // child->redepthChildren();
    }
}

void RenderObject::adoptChild(RenderObject* child)
{
    assert(child->_parent == nullptr);
#ifndef NDEBUG
    // 循环引用检测
    RenderObject* node = this;
    while (node->_parent != nullptr) {
        node = node->_parent;
        assert(node != child); // Prevent cyclic reference
    }
#endif

    setupParentData(child);
    markNeedsLayout();
    markNeedsCompositingBitsUpdate();
    markNeedsSemanticsUpdate();

    child->_parent = this;
    if (_attached) {
        // [TODO]
        // child->attach(_owner);
    }
    redepthChild(child);
}

// /// Original Dart comments preserved:
// /// Removes a child node from the render tree.
void RenderObject::dropChild(RenderObject* child)
{
    assert(child->_parent == this);
    assert(child->_attached == _attached);

    child->_cleanRelayoutBoundary();
    // [TODO]
    // child->parentData->detach();
    child->parentData.reset();
    child->_parent = nullptr;

    if (_attached) {
        // [TODO]
        // child->detach();
    }

    markNeedsLayout();
    markNeedsCompositingBitsUpdate();
    markNeedsSemanticsUpdate();
}

void RenderObject::attach(PipelineOwner* owner) {
#ifndef NDEBUG
    assert(!_debugDisposed);
#endif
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

// /// Original Dart comments preserved:
// /// Whether layout is needed (debug only).
bool RenderObject::debugNeedsLayout() {
    bool result = false;
#ifndef NDEBUG
    result = _needsLayout;
#endif
    return result;
}

void RenderObject::markNeedsLayout() {
    assert(_debugCanPerformMutations && "Should not perform mutations during layout");

    // 实现细节注释：快速返回优化
    if (_needsLayout) {
        // [TODO]
        // assert([this]() {
        //     // 调试专用断言逻辑
        //     return _debugSubtreeRelayoutRootAlreadyMarkedNeedsLayout();
        // }() && "Subtree relayout root already marked");
        return;
    }

    // 实现细节注释：处理无重布局边界的情况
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

    // 实现细节注释：根据重布局边界决定传播策略
    if (_relayoutBoundary != this) {
        markParentNeedsLayout();
    } else {
        _needsLayout = true;
        // [TODO]
        // if (owner() != nullptr) {
        //     assert([this]() {
        //         if (debugPrintMarkNeedsLayoutStacks) {
        //             std::cerr << "markNeedsLayout() called for " << this << std::endl;
        //             // FIXME: 这里可能需要实现更完整的堆栈打印逻辑
        //         }
        //         return true;
        //     }());

        //     // FIXME: 直接添加可能造成重复插入，建议使用有序容器优化
        //     owner()->_nodesNeedingLayout.push_back(this);
        //     owner()->requestVisualUpdate();
        // }
    }
}

void RenderObject::markParentNeedsLayout() {
    assert(_debugCanPerformMutations && "Should not perform mutations during layout");
    _needsLayout = true;
    assert(getParent() != nullptr && "Parent must not be null");

    // 实现细节注释：处理布局回调期间的边界情况
    if (!_doingThisLayoutWithCallback) {
        getParent()->markNeedsLayout();
    } else {
        assert(getParent()->_debugDoingThisLayout && "Parent should be in layout");
    }

    // 双重检查父节点一致性
    assert(getParent() == this->getParent() && "Parent changed during layout propagation");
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

    // 实现细节注释：从父节点继承重布局边界
    auto* parentRelayoutBoundary = getParent() ? getParent()->_relayoutBoundary : nullptr;
    assert(parentRelayoutBoundary != nullptr && "Parent relayout boundary must exist");

    if (parentRelayoutBoundary != _relayoutBoundary) {
        _relayoutBoundary = parentRelayoutBoundary;
        visitChildren(_propagateRelayoutBoundaryToChild);
    }
}

void RenderObject::_cleanChildRelayoutBoundary(RenderObject* child) {
    child->_cleanRelayoutBoundary();
}

void RenderObject::_propagateRelayoutBoundaryToChild(RenderObject* child) {
    child->_propagateRelayoutBoundary();
}

void RenderObject::scheduleInitialLayout() {
// [TODO]
//     assert(!_debugDisposed);
//     assert(attached);
//     // 原Dart代码：assert(parent is! RenderObject)
//     assert(dynamic_cast<RenderObject*>(getParent()) == nullptr);
//     assert(owner() != nullptr);
// #ifdef DEBUG
//     assert(!owner()->_debugDoingLayout);
// #endif
//     assert(_relayoutBoundary == nullptr);

//     _relayoutBoundary = this;

// #ifdef DEBUG
//     // 原Dart assert闭包内的代码
//     _debugCanParentUseSize = false;
// #endif

//     // FIXME：直接操作容器可能影响性能，考虑使用更高效的数据结构
//     // [TODO]
//     // owner()->_nodesNeedingLayout.add(this);  // 假设Owner类有对应的add方法
}

void RenderObject::_layoutWithoutResize() {
    assert(_relayoutBoundary == this && "布局边界校验失败");
    RenderObject* debugPreviousActiveLayout = nullptr;

    // 调试断言区块
    // [TODO]
    // DEBUG_ASSERT([&]() {
    //     _debugMutationsLocked = true;
    //     _doingThisLayoutWithCallback = true;
    //     debugPreviousActiveLayout = debugActiveLayout;
    //     debugActiveLayout = this;
    //     if (debugPrintLayouts) {
    //         printf("Laying out (without resize) %p\n", this);
    //     }
    //     return true;
    // }());

    // try {
    //     performLayout();
    //     markNeedsSemanticsUpdate();
    // } catch (const std::exception& e) {
    //     // FIXME: stacktrace捕获在C++23前非标准，需确认跨平台实现方式
    //     // [TODO]
    //     // _reportException("performLayout", e, std::stacktrace::current());
    // }

    // 调试状态恢复
    // [TODO]
    // DEBUG_ASSERT([&]() {
    //     debugActiveLayout = debugPreviousActiveLayout;
    //     doingThisLayoutWithCallback_ = false;
    //     debugMutationsLocked_ = false;
    //     return true;
    // }());

    _needsLayout = false;
    markNeedsPaint();
}

// [TODO]
// void RenderObject::layout(const Constraints& constraints, bool parentUsesSize) {
//     assert(!_debugDisposed && "对象已被释放");

//     // 性能分析区块
//     if (!kReleaseMode && debugProfileLayoutsEnabled) {
//         DEBUG_ASSERT([&]() {
//             if (debugEnhanceLayoutTimelineArguments) {
//                 // FIXME: 需要实现诊断参数生成逻辑
//             }
//             return true;
//         }());
//         FlutterTimeline_startSync(typeid(*this).name());
//     }

//     // 约束验证
//     constraints().debugAssertIsValid([this]() {
//         auto stack = collectDebugStackInfo();
//         const std::regex layoutFrameRegex(R"(^#[0-9]+ +Render(?:Object|Box)\.layout \()");
//         const std::regex targetFrameRegex(R"(^#[0-9]+ +(.+)$)");

//         for (size_t i = 0; i < stack.size(); ++i) {
//             if (std::regex_search(stack[i], layoutFrameRegex)) {
//                 size_t targetFrame = i + 1;
//                 if (targetFrame < stack.size()) {
//                     std::smatch match;
//                     if (std::regex_match(stack[targetFrame], match, targetFrameRegex)) {
//                         return std::vector<std::string>{
//                             "These invalid constraints were provided to " + 
//                             std::string(typeid(*this).name()) +
//                             "'s layout() function by:\n" +
//                             (match.size() > 1 ? match[1].str() : stack[targetFrame])
//                         };
//                     }
//                 }
//             }
//         }
//         return std::vector<std::string>{};
//     });

//     assert(!_debugDoingThisResize);
//     assert(!_debugDoingThisLayout);

//     const bool isRelayoutBoundary = !parentUsesSize || sizedByParent || 
//                                   constraints.isTight() || 
//                                   dynamic_cast<RenderObject*>(parent) == nullptr;
//     RenderObject* relayoutBoundary = isRelayoutBoundary ? 
//         this : 
//         static_cast<RenderObject*>(parent)->_relayoutBoundary;

//     DEBUG_ASSERT([&]() {
//         _debugCanParentUseSize = parentUsesSize;
//         return true;
//     }());

//     if (!_needsLayout && constraints() == *_constraints) {
//         DEBUG_ASSERT([&]() {
//             _debugDoingThisResize = sizedByParent;
//             _debugDoingThisLayout = !sizedByParent;
//             auto* prevLayout = _debugActiveLayout;
//             _debugActiveLayout = this;
//             debugResetSize();
//             _debugActiveLayout = prevLayout;
//             _debugDoingThisLayout = false;
//             _debugDoingThisResize = false;
//             return true;
//         }());

//         if (relayoutBoundary != _relayoutBoundary) {
//             _relayoutBoundary = relayoutBoundary;
//             visitChildren([this](RenderObject* child) {
//                 _propagateRelayoutBoundaryToChild(child);
//             });
//         }

//         if (!kReleaseMode && debugProfileLayoutsEnabled) {
//             FlutterTimeline_finishSync();
//         }
//         return;
//     }

//     _constraints = std::make_unique<Constraints>(constraints);
//     if (_relayoutBoundary && relayoutBoundary != _relayoutBoundary) {
//         visitChildren([this](RenderObject* child) {
//             _cleanChildRelayoutBoundary(child);
//         });
//     }
//     _relayoutBoundary = relayoutBoundary;

//     DEBUG_ASSERT([&]() {
//         _debugMutationsLocked = true;
//         if (debugPrintLayouts) {
//             printf("Laying out (%s) %p\n", 
//                   sizedByParent ? "with separate resize" : "with resize allowed", 
//                   this);
//         }
//         return true;
//     }());

//     if (sizedByParent) {
//         DEBUG_ASSERT([&]() {
//             _debugDoingThisResize = true;
//             return true;
//         }());
//         try {
//             performResize();
//             DEBUG_ASSERT([&]() {
//                 debugAssertDoesMeetConstraints();
//                 return true;
//             }());
//         } catch (const std::exception& e) {
//             _reportException("performResize", e, std::stacktrace::current());
//         }
//         DEBUG_ASSERT([&]() {
//             _debugDoingThisResize = false;
//             return true;
//         }());
//     }

//     RenderObject* debugPreviousActiveLayout = nullptr;
//     DEBUG_ASSERT([&]() {
//         _debugDoingThisLayout = true;
//         debugPreviousActiveLayout = _debugActiveLayout;
//         _debugActiveLayout = this;
//         return true;
//     }());

//     try {
//         performLayout();
//         markNeedsSemanticsUpdate();
//         DEBUG_ASSERT([&]() {
//             debugAssertDoesMeetConstraints();
//             return true;
//         }());
//     } catch (const std::exception& e) {
//         _reportException("performLayout", e, std::stacktrace::current());
//     }

//     DEBUG_ASSERT([&]() {
//         _debugActiveLayout = debugPreviousActiveLayout;
//         _debugDoingThisLayout = false;
//         _debugMutationsLocked = false;
//         return true;
//     }());

//     _needsLayout = false;
//     markNeedsPaint();

//     if (!kReleaseMode && debugProfileLayoutsEnabled) {
//         FlutterTimeline_finishSync();
//     }
// }

// // 辅助方法实现
// std::vector<std::string> RenderObject::collectDebugStackInfo() const {
//     std::stringstream ss;
//     ss << std::stacktrace::current();
//     return splitStackTrace(ss.str());
// }

// std::vector<std::string> RenderObject::splitStackTrace(const std::string& stack) {
//     std::vector<std::string> lines;
//     std::string line;
//     std::istringstream iss(stack);
//     while (std::getline(iss, line)) {
//         lines.push_back(line);
//     }
//     return lines;
// }

void RenderObject::_updateCompositingBits() {
    if (!_needsCompositingBitsUpdate) return;

    const bool oldNeedsCompositing = _needsCompositing;
    _needsCompositing = false;

    visitChildren([this](RenderObject* child) {
        child->_updateCompositingBits();
        if (child->needsCompositing()) {
            _needsCompositing = true;
        }
    });

    if (isRepaintBoundary() || alwaysNeedsCompositing()) {
        _needsCompositing = true;
    }

    if (!isRepaintBoundary() && _wasRepaintBoundary) {
        _needsPaint = false;
        _needsCompositedLayerUpdate = false;
        if (owner()) {
            // [TODO]
            // auto& nodes = owner()->_nodesNeedingPaint;
            // nodes.erase(std::remove(nodes.begin(), nodes.end(), this), nodes.end());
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
    // [TODO]
    // assert(owner() == nullptr || owner()->debugDoingPaint);
    // if (_needsPaint) return;
    // _needsPaint = true;

    // if (isRepaintBoundary && _wasRepaintBoundary) {
    //     // Debug assertion block
    //     if (debugPrintMarkNeedsPaintStacks) {
    //         debugPrintStack("markNeedsPaint() called for " + describeForError());
    //     }
        
    //     assert(_layerHandle.is<OffsetLayer>());
        
    //     if (owner) {
    //         owner->_nodesNeedingPaint.push_back(this);
    //         owner->requestVisualUpdate();
    //     }
    // } else if (auto parentObj = dynamic_cast<RenderObject*>(parent)) {
    //     parentObj->markNeedsPaint();
    // } else {
    //     if (debugPrintMarkNeedsPaintStacks) {
    //         debugPrintStack("markNeedsPaint() called for " + describeForError() + " (root of render tree)");
    //     }
        
    //     if (owner) {
    //         owner->requestVisualUpdate();
    //     }
    // }
}

void RenderObject::markNeedsCompositedLayerUpdate() {
    // [TODO]
    // assert(!_debugDisposed);
    // assert(owner() == nullptr || !owner()->debugDoingPaint);
    
    // if (_needsCompositedLayerUpdate || _needsPaint) return;
    // _needsCompositedLayerUpdate = true;

    // if (isRepaintBoundary() && _wasRepaintBoundary) {
    //     assert(_layerHandle.layer != nullptr);
        
    //     if (owner()) {
    //         owner()->_nodesNeedingPaint.push_back(this);
    //         owner()->requestVisualUpdate();
    //     }
    // } else {
    //     markNeedsPaint();
    // }
}

void RenderObject::_skippedPaintingOnLayer() {
    // [TODO]
    // assert(attached);
    // assert(isRepaintBoundary);
    // assert(_needsPaint || _needsCompositedLayerUpdate);
    // assert(_layerHandle.layer && !_layerHandle.layer->attached);

    // RenderObject* node = parent;
    // while (node) {
    //     if (node->isRepaintBoundary) {
    //         if (!node->_layerHandle.layer) break;
    //         if (node->_layerHandle.layer->attached) break;
    //         node->_needsPaint = true;
    //     }
    //     node = node->parent;
    // }
}

void RenderObject::scheduleInitialPaint(std::shared_ptr<ContainerLayer> rootLayer) {
// [TODO]
//     assert(rootLayer->attached);
//     assert(attached);
//     assert(dynamic_cast<RenderObject*>(parent) == nullptr);
//     assert(!owner->debugDoingPaint);
//     assert(isRepaintBoundary);
//     assert(!_layerHandle.layer);
    
//     _layerHandle.layer = std::move(rootLayer);
//     assert(_needsPaint);
//     owner->_nodesNeedingPaint.push_back(this);
}

void RenderObject::replaceRootLayer(std::shared_ptr<OffsetLayer> rootLayer) {
// [TODO]
//     assert(!_debugDisposed);
//     assert(rootLayer->attached);
//     assert(attached);
//     assert(dynamic_cast<RenderObject*>(parent) == nullptr);
//     assert(!owner->debugDoingPaint);
//     assert(isRepaintBoundary);
//     assert(_layerHandle.layer);
    
//     _layerHandle.layer->detach();
//     _layerHandle.layer = std::move(rootLayer);
//     markNeedsPaint();
}

void RenderObject::_paintWithContext(PaintingContext& context, const Offset& offset) {
// [TODO]
//     // Assert that the object has not been disposed
//     assert(!_debugDisposed);

//     // Check for reentrant painting
//     // FIXME: 异常构造可能影响性能，建议在release模式下移除错误信息构造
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

//     if (_needsLayout) {
//         return;
//     }

//     // Profile painting in debug mode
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

//     // Validate compositing bits
//     // FIXME: 多层嵌套断言可能影响性能
//     assert(([this]() {
//         if (_needsCompositingBitsUpdate) {
//             if (auto parent = dynamic_cast<RenderObject*>(this->parent)) {
//                 bool visitedByParent = false;
//                 parent->visitChildren([this, &visitedByParent](RenderObject* child) {
//                     if (child == this) {
//                         visitedByParent = true;
//                     }
//                 });
//                 if (!visitedByParent) {
//                     std::vector<std::unique_ptr<DiagnosticsNode>> nodes;
//                     nodes.emplace_back(new ErrorSummary(
//                         "A RenderObject was not visited by the parent's visitChildren "
//                         "during paint."));
//                     nodes.emplace_back(parent->describeForError("The parent was"));
//                     nodes.emplace_back(describeForError("The child that was not visited was"));
//                     nodes.emplace_back(new ErrorDescription(
//                         "A RenderObject with children must implement visitChildren and "
//                         "call the visitor exactly once for each child; it also should not "
//                         "paint children that were removed with dropChild."));
//                     nodes.emplace_back(new ErrorHint(
//                         "This usually indicates an error in the Flutter framework itself."));
//                     throw FlutterError(std::move(nodes));
//                 }
//             }
//             std::vector<std::unique_ptr<DiagnosticsNode>> nodes;
//             nodes.emplace_back(new ErrorSummary(
//                 "Tried to paint a RenderObject before its compositing bits were "
//                 "updated."));
//             nodes.emplace_back(describeForError(
//                 "The following RenderObject was marked as having dirty compositing "
//                 "bits at the time that it was painted"));
//             nodes.emplace_back(new ErrorDescription(
//                 "A RenderObject that still has dirty compositing bits cannot be "
//                 "painted because this indicates that the tree has not yet been "
//                 "properly configured for creating the layer tree."));
//             nodes.emplace_back(new ErrorHint(
//                 "This usually indicates an error in the Flutter framework itself."));
//             throw FlutterError(std::move(nodes));
//         }
//         return true;
//     })());

//     RenderObject* debugLastActivePaint = nullptr;
//     assert(([this, &debugLastActivePaint]() {
//         _debugDoingThisPaint = true;
//         debugLastActivePaint = _debugActivePaint;
//         _debugActivePaint = this;
//         assert(!isRepaintBoundary() || _layerHandle.layer != nullptr);
//         return true;
//     })());

//     _needsPaint = false;
//     _needsCompositedLayerUpdate = false;
//     _wasRepaintBoundary = isRepaintBoundary();

//     try {
//         paint(context, offset);
//         assert(!_needsLayout); // Verify paint() didn't mark us dirty again
//         assert(!_needsPaint);  // Verify paint() didn't mark us dirty again
//     } catch (const std::exception& e) {
//         _reportException("paint", e, nullptr);
//     }

//     assert(([this, &debugLastActivePaint, &context, &offset]() {
//         debugPaint(context, offset);
//         _debugActivePaint = debugLastActivePaint;
//         _debugDoingThisPaint = false;
//         return true;
//     })());

//     if (debugProfilePaintsEnabled) {
//         FlutterTimeline::finishSync();
//     }
}

// Matrix4 RenderObject::getTransformTo(RenderObject* ancestor) {
// [TODO]
//     const bool ancestorSpecified = (ancestor != nullptr);
//     assert(attached);

//     // Handle default ancestor case
//     if (ancestor == nullptr) {
//         if (owner && owner->getRootNode()) {
//             ancestor = dynamic_cast<RenderObject*>(owner->getRootNode());
//         }
//     }

//     std::vector<RenderObject*> renderers;
//     buildRendererChain(ancestor, renderers);

//     // Add ancestor if specified
//     if (ancestorSpecified && ancestor != nullptr) {
//         renderers.push_back(ancestor);
//     }

//     Matrix4 transform = Matrix4::identity();
//     // FIXME: 反向遍历可能影响缓存局部性，考虑优化遍历顺序
//     for (int64_t index = static_cast<int64_t>(renderers.size()) - 1; index > 0; --index) {
//         renderers[index]->applyPaintTransform(renderers[index - 1], transform);
//     }

//     return transform;
// }

void RenderObject::buildRendererChain(RenderObject* ancestor, std::vector<RenderObject*>& renderers) {
// [TODO]
//     RenderObject* current = this;
//     while (current != ancestor) {
//         renderers.push_back(current);
//         assert(current->parent != nullptr && "Failed to find ancestor in parent chain");
//         current = current->parent;
//     }
}

void RenderObject::scheduleInitialSemantics() {
// [TODO]
//     assert(!_debugDisposed);
//     assert(attached);
//     assert(dynamic_cast<RenderObject*>(parent) == nullptr); // parent is not RenderObject
//     assert(owner() && !owner()->_debugDoingSemantics);
//     assert(_semantics == nullptr);
//     assert(_needsSemanticsUpdate);
//     assert(owner()->_semanticsOwner != nullptr);

//     owner()->_nodesNeedingSemantics.push_back(this);
//     owner()->requestVisualUpdate();
}

void RenderObject::sendSemanticsEvent(const SemanticsEvent& semanticsEvent) {
// [TODO]
//     if (!owner() || !owner()->semanticsOwner) {
//         return;
//     }

//     if (_semantics && !_semantics->isMergedIntoParent()) {
//         _semantics->sendEvent(semanticsEvent);
//     } else if (parent) {
//         parent->sendSemanticsEvent(semanticsEvent);
//     }
}

// SemanticsConfiguration& RenderObject::_semanticsConfiguration() {
// [TODO]
//     if (!_cachedSemanticsConfiguration) {
//         _cachedSemanticsConfiguration = std::make_unique<SemanticsConfiguration>();
//         describeSemanticsConfiguration(*_cachedSemanticsConfiguration);
//         assert(!_cachedSemanticsConfiguration->explicitChildNodes || 
//                _cachedSemanticsConfiguration->childConfigurationsDelegate == nullptr &&
//                "A SemanticsConfiguration with explicitChildNode set to true cannot have a non-null childConfigsDelegate.");
//     }
//     return *_cachedSemanticsConfiguration;
// }

void RenderObject::clearSemantics() {
// [TODO]
//     _needsSemanticsUpdate = true;
//     _semantics.reset();
    
//     // FIXME: 递归遍历可能引发栈溢出，建议改为迭代实现
//     visitChildren([](RenderObject* child) {
//         child->clearSemantics();
//     });
}

void RenderObject::markNeedsSemanticsUpdate() {
    // [TODO]
    // assert(!_debugDisposed);
    // assert(!attached || owner()->_debugDoingSemantics);

    // if (!attached || owner->_semanticsOwner == nullptr) {
    //     _cachedSemanticsConfiguration.reset();
    //     return;
    // }

    // const bool wasSemanticsBoundary = _semantics && 
    //     (_cachedSemanticsConfiguration ? 
    //      _cachedSemanticsConfiguration->isSemanticBoundary : 
    //      false);

    // bool mayProduceSiblingNodes = 
    //     (_cachedSemanticsConfiguration && 
    //      _cachedSemanticsConfiguration->childConfigurationsDelegate) ||
    //     _semanticsConfiguration().childConfigurationsDelegate;

    // _cachedSemanticsConfiguration.reset();

    // bool isEffectiveSemanticsBoundary = 
    //     _semanticsConfiguration().isSemanticBoundary && 
    //     wasSemanticsBoundary;

    // RenderObject* node = this;

    // while (node->parent != nullptr && 
    //       (mayProduceSiblingNodes || !isEffectiveSemanticsBoundary)) {
    //     if (node != this && node->_needsSemanticsUpdate) {
    //         break;
    //     }
    //     node->_needsSemanticsUpdate = true;
        
    //     if (isEffectiveSemanticsBoundary) {
    //         mayProduceSiblingNodes = false;
    //     }

    //     node = node->parent;
    //     isEffectiveSemanticsBoundary = 
    //         node->_semanticsConfiguration().isSemanticBoundary;

    //     if (isEffectiveSemanticsBoundary && !node->_semantics) {
    //         return;
    //     }
    // }

    // if (node != this && _semantics && _needsSemanticsUpdate) {
    //     auto& nodes = owner->_nodesNeedingSemantics;
    //     nodes.erase(std::remove(nodes.begin(), nodes.end(), this), nodes.end());
    // }

    // if (!node->_needsSemanticsUpdate) {
    //     node->_needsSemanticsUpdate = true;
    //     if (node->owner) {
    //         assert(node->_semanticsConfiguration().isSemanticBoundary || 
    //               node->parent == nullptr);
    //         node->owner->_nodesNeedingSemantics.push_back(node);
    //         node->owner->requestVisualUpdate();
    //     }
    // }
}

void RenderObject::_updateSemantics() {
//     assert(_semanticsConfiguration().isSemanticBoundary || parent == nullptr);
    
//     if (_needsLayout) {
//         // There's not enough information in this subtree to compute semantics.
//         // The subtree is probably being kept alive by a viewport but not laid out.
//         return;
//     }

// #ifndef NDEBUG
//     // FIXME: 频繁的Timeline同步可能影响性能，建议批量处理
//     FlutterTimeline::startSync("Semantics.GetFragment");
// #endif

//     auto fragment = _getSemanticsForParent(
//         _semantics ? _semantics->parent->isPartOfNodeMerging : false,
//         _semantics ? _semantics->areUserActionsBlocked : false
//     );

// #ifndef NDEBUG
//     FlutterTimeline::finishSync();
// #endif

//     // 类型安全转换
//     auto* interestingFragment = dynamic_cast<_InterestingSemanticsFragment*>(fragment.get());
//     assert(interestingFragment != nullptr && "Fragment must be interesting type");

//     std::vector<SemanticsNode*> result;
//     std::vector<SemanticsNode*> siblingNodes;

// #ifndef NDEBUG
//     FlutterTimeline::startSync("Semantics.compileChildren");
// #endif

//     interestingFragment->compileChildren(
//         _semantics ? &_semantics->parentSemanticsClipRect : nullptr,
//         _semantics ? &_semantics->parentPaintClipRect : nullptr,
//         _semantics ? _semantics->elevationAdjustment : 0.0f,
//         result,
//         siblingNodes
//     );

// #ifndef NDEBUG
//     FlutterTimeline::finishSync();
// #endif

//     // 验证结果有效性
//     assert(interestingFragment->config == nullptr && 
//         std::any_of(result.begin(), result.end(), 
//             [this](auto* node) { return node == _semantics.get(); }));
}

// [TODO]
// _SemanticsFragment RenderObject::_getSemanticsForParent(bool mergeIntoParent, bool blockUserActions) { 
//     // assert(!_needsLayout, 'Updated layout information required for $this to calculate semantics.'); 
//     assert(!_needsLayout && "Updated layout information required for this to calculate semantics."); 
 
//     const SemanticsConfiguration& config = _semanticsConfiguration; 
//     bool dropSemanticsOfPreviousSiblings = config.isBlockingSemanticsOfPreviouslyPaintedNodes;  
//     bool producesForkingFragment =!config.hasBeenAnnotated  &&!config.isSemanticBoundary;  
//     const bool blockChildInteractions = blockUserActions || config.isBlockingUserActions;  
//     const bool childrenMergeIntoParent = mergeIntoParent || config.isMergingSemanticsOfDescendants;  
//     std::vector<std::shared_ptr<SemanticsConfiguration>> childConfigurations; 
//     const bool explicitChildNode = config.explicitChildNodes  || parent == nullptr; 
//     const ChildSemanticsConfigurationsDelegate* childConfigurationsDelegate = config.childConfigurationsDelegate;  
//     std::unordered_map<std::shared_ptr<SemanticsConfiguration>, _InterestingSemanticsFragment> configToFragment; 
//     std::vector<_InterestingSemanticsFragment> mergeUpFragments; 
//     std::vector<std::vector<_InterestingSemanticsFragment>> siblingMergeFragmentGroups; 
//     const bool hasTags = config.tagsForChildren!=  nullptr &&!config.tagsForChildren->empty();  
 
//     // 遍历子元素以获取语义信息 
//     visitChildrenForSemantics([&](RenderObject* renderChild) { 
//         // assert(!_needsLayout); 
//         assert(!_needsLayout && "Updated layout information required."); 
//         const _SemanticsFragment parentFragment = renderChild->_getSemanticsForParent( 
//             childrenMergeIntoParent, 
//             blockChildInteractions 
//         ); 
//         if (parentFragment.dropsSemanticsOfPreviousSiblings)  { 
//             childConfigurations.clear();  
//             mergeUpFragments.clear();  
//             siblingMergeFragmentGroups.clear();  
//             if (!config.isSemanticBoundary)  { 
//                 dropSemanticsOfPreviousSiblings = true; 
//             } 
//         } 
//         for (const auto& fragment : parentFragment.mergeUpFragments)  { 
//             fragment.addAncestor(this);  
//             if (hasTags) { 
//                 fragment.addTags(*config.tagsForChildren);  
//             } 
//             if (childConfigurationsDelegate!= nullptr && fragment.config!=  nullptr) { 
//                 // This fragment need to go through delegate to determine whether it 
//                 // merge up or not. 
//                 childConfigurations.push_back(fragment.config);  
//                 configToFragment[fragment.config] = fragment; 
//             } else { 
//                 mergeUpFragments.push_back(fragment);  
//             } 
//         } 
//         if (auto containerFragment = dynamic_cast<const _ContainerSemanticsFragment*>(&parentFragment)) { 
//             // Container fragments needs to propagate sibling merge group to be 
//             // compiled by _SwitchableSemanticsFragment. 
//             for (const auto& siblingMergeGroup : containerFragment->siblingMergeGroups) { 
//                 for (auto& siblingMergingFragment : siblingMergeGroup) { 
//                     siblingMergingFragment.addAncestor(this);  
//                     if (hasTags) { 
//                         siblingMergingFragment.addTags(*config.tagsForChildren);  
//                     } 
//                 } 
//                 siblingMergeFragmentGroups.push_back(siblingMergeGroup);  
//             } 
//         } 
//     }); 
 
//     // assert(childConfigurationsDelegate!= null || configToFragment.isEmpty);  
//     assert(childConfigurationsDelegate!= nullptr || configToFragment.empty());  
 
//     if (explicitChildNode) { 
//         for (auto& fragment : mergeUpFragments) { 
//             fragment.markAsExplicit();  
//         } 
//     } else if (childConfigurationsDelegate!= nullptr) { 
//         const ChildSemanticsConfigurationsResult result = (*childConfigurationsDelegate)(childConfigurations); 
//         for (const auto& config : result.mergeUp)  { 
//             auto it = configToFragment.find(config);  
//             if (it == configToFragment.end())  { 
//                 // Parent fragment of Incomplete fragments can't be a forking 
//                 // fragment since they need to be merged. 
//                 producesForkingFragment = false; 
//                 mergeUpFragments.emplace_back(_IncompleteSemanticsFragment(config,  this)); 
//             } else { 
//                 mergeUpFragments.push_back(it->second);  
//             } 
//         } 
//         for (const auto& group : result.siblingMergeGroups)  { 
//             std::vector<_InterestingSemanticsFragment> groupFragments; 
//             for (const auto& config : group) { 
//                 auto it = configToFragment.find(config);  
//                 if (it == configToFragment.end())  { 
//                     groupFragments.emplace_back(_IncompleteSemanticsFragment(config,  this)); 
//                 } else { 
//                     groupFragments.push_back(it->second);  
//                 } 
//             } 
//             siblingMergeFragmentGroups.push_back(groupFragments);  
//         } 
//     } 
 
//     _needsSemanticsUpdate = false; 
 
//     std::unique_ptr<_SemanticsFragment> result; 
//     if (parent == nullptr) { 
//         // assert(!config.hasBeenAnnotated);  
//         assert(!config.hasBeenAnnotated  && "Configuration should not be annotated."); 
//         // assert(!mergeIntoParent); 
//         assert(!mergeIntoParent && "Should not merge into parent."); 
//         // assert(siblingMergeFragmentGroups.isEmpty);  
//         assert(siblingMergeFragmentGroups.empty()  && "Sibling merge groups should be empty."); 
//         _marksExplicitInMergeGroup(mergeUpFragments, true); 
//         for (auto& group : siblingMergeFragmentGroups) { 
//             _marksExplicitInMergeGroup(group, false); 
//         } 
//         result = std::make_unique<_RootSemanticsFragment>( 
//             this, 
//             dropSemanticsOfPreviousSiblings 
//         ); 
//     } else if (producesForkingFragment) { 
//         result = std::make_unique<_ContainerSemanticsFragment>( 
//             siblingMergeFragmentGroups, 
//             dropSemanticsOfPreviousSiblings 
//         ); 
//     } else { 
//         _marksExplicitInMergeGroup(mergeUpFragments, true); 
//         for (auto& group : siblingMergeFragmentGroups) { 
//             _marksExplicitInMergeGroup(group, false); 
//         } 
//         result = std::make_unique<_SwitchableSemanticsFragment>( 
//             config, 
//             blockUserActions, 
//             mergeIntoParent, 
//             siblingMergeFragmentGroups, 
//             this, 
//             dropSemanticsOfPreviousSiblings 
//         ); 
//         if (config.isSemanticBoundary)  { 
//             auto fragment = dynamic_cast<_SwitchableSemanticsFragment*>(result.get());  
//             if (fragment) { 
//                 fragment->markAsExplicit(); 
//             } 
//         } 
//     } 
//     result->addAll(mergeUpFragments); 
//     return *result; // 这里会调用复制构造函数，可能有性能问题 FIXME: 复制对象会增加性能开销，可考虑使用引用或智能指针避免复制 
// }

// [TODO]
// // void _marksExplicitInMergeGroup(List<_InterestingSemanticsFragment> mergeGroup, {bool isMergeUp = false}); 
void RenderObject::_marksExplicitInMergeGroup(std::vector<std::shared_ptr<_InterestingSemanticsFragment>> mergeGroup, bool isMergeUp) { 
//     // final Set<_InterestingSemanticsFragment> toBeExplicit = <_InterestingSemanticsFragment>{}; 
//     std::set<std::shared_ptr<_InterestingSemanticsFragment>> toBeExplicit; 
 
//     // for (int i = 0; i < mergeGroup.length;  i += 1) { 
//     for (size_t i = 0; i < mergeGroup.size();  ++i) { 
//         // final _InterestingSemanticsFragment fragment = mergeGroup[i]; 
//         auto fragment = mergeGroup[i]; 
 
//         // if (!fragment.hasConfigForParent)  { 
//         if (!fragment->hasConfigForParent()) { 
//             continue; 
//         } 
 
//         // if (isMergeUp &&!_semanticsConfiguration.isCompatibleWith(fragment.config))  { 
//         if (isMergeUp &&!_semanticsConfiguration.isCompatibleWith(fragment->config()))  { 
//             toBeExplicit.insert(fragment);  
//         } 
 
//         // final int siblingLength = i; 
//         const size_t siblingLength = i; 
 
//         // for (int j = 0; j < siblingLength; j += 1) { 
//         for (size_t j = 0; j < siblingLength; ++j) { 
//             // final _InterestingSemanticsFragment siblingFragment = mergeGroup[j]; 
//             auto siblingFragment = mergeGroup[j]; 
 
//             // if (!fragment.config!.isCompatibleWith(siblingFragment.config))  { 
//             if (!fragment->config()->isCompatibleWith(siblingFragment->config())) { 
//                 toBeExplicit.insert(fragment);  
//                 toBeExplicit.insert(siblingFragment);  
//             } 
//         } 
//     } 
 
//     // for (final _InterestingSemanticsFragment fragment in toBeExplicit) { 
//     for (const auto& fragment : toBeExplicit) { 
//         fragment->markAsExplicit(); 
//     } 
} 

// [TODO]
// void visitChildrenForSemantics(RenderObjectVisitor visitor); 
void RenderObject::visitChildrenForSemantics(RenderObjectVisitor visitor) { 
    // visitChildren(visitor); 
} 

// [TODO]
// // void assembleSemanticsNode( 
// //   SemanticsNode node, 
// //   SemanticsConfiguration config, 
// //   Iterable<SemanticsNode> children, 
// // ); 
void RenderObject::assembleSemanticsNode(SemanticsNode& node, SemanticsConfiguration config, std::vector<std::shared_ptr<SemanticsNode>> children) { 
    // // assert(node == _semantics); 
    // assert(&node == _semantics); 
 
    // // TODO(a14n): remove the following cast by updating type of parameter in either updateWith or assembleSemanticsNode 
    // std::vector<std::shared_ptr<SemanticsNode>> childrenList = children; 
    // node.updateWith(config,  childrenList); 
}

// [TODO]
// std::string RenderObject::toStringShort() { 
//   // Returns a human understandable name. 
//   std::ostringstream headerStream; 
//   headerStream << static_cast<void*>(this); 
//   std::string header = headerStream.str();  
 
//   if (!kReleaseMode) { 
//     if (_debugDisposed) { 
//       header += " DISPOSED"; 
//       return header; 
//     } 
//     if (_relayoutBoundary!= nullptr && _relayoutBoundary!= this) { 
//       int count = 1; 
//       RenderObject* target = parent; 
//       // FIXME: This while loop may cause performance issues if the render object tree is very deep. 
//       // As the loop depends on traversing up the tree, the time complexity will be O(n), 
//       // where n is the number of nodes from the current object to the relayout boundary. 
//       while (target!= nullptr && target!= _relayoutBoundary) { 
//         target = target->parent; 
//         count += 1; 
//       } 
//       header += " relayoutBoundary=up" + std::to_string(count); 
//     } 
//     if (_needsLayout) { 
//       header += " NEEDS-LAYOUT"; 
//     } 
//     if (_needsPaint) { 
//       header += " NEEDS-PAINT"; 
//     } 
//     if (_needsCompositingBitsUpdate) { 
//       header += " NEEDS-COMPOSITING-BITS-UPDATE"; 
//     } 
//     if (!attached) { 
//       header += " DETACHED"; 
//     } 
//   } 
//   return header; 
// } 

// [TODO]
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
 
// std::string RenderObject::toStringShallow(const std::string& joiner, const int minLevel) { 
//   return _withDebugActiveLayoutCleared([this, &joiner, minLevel]() { 
//     return toStringShort(); // Simplified call, should call actual super method 
//   }); 
// }

bool RenderObject::getNeedsPaint() {
    return _needsPaint;
}

void RenderObject::setNeedsCompositedLayerUpdate(bool needsCompositedLayerUpdate) {
    _needsCompositedLayerUpdate = needsCompositedLayerUpdate;
}

bool RenderObject::getWasRepaintBoundary() {
    return _wasRepaintBoundary;
};

bool RenderObject::getNeedsCompositedLayerUpdate() {
    return _needsCompositedLayerUpdate;
};

bool RenderObject::getNeedsLayout() {
    return _needsLayout;
};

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

_InterestingSemanticsFragment::_InterestingSemanticsFragment(RenderObject* owner, bool dropsSemanticsOfPreviousSiblings)
    : _SemanticsFragment(dropsSemanticsOfPreviousSiblings), owner(owner) {
    ancestorChain.push_back(owner);
}

RenderObject* _InterestingSemanticsFragment::getOwner() const {
    return owner;
}

const std::vector<RenderObject*>& _InterestingSemanticsFragment::getAncestorChain() const {
    return ancestorChain;
}

void _InterestingSemanticsFragment::addAncestor(RenderObject* ancestor) {
    ancestorChain.push_back(ancestor);
}

std::vector<std::shared_ptr<_InterestingSemanticsFragment>> _InterestingSemanticsFragment::getMergeUpFragments() {
    return mergeUpFragments;
}

void _InterestingSemanticsFragment::addAncestors(const std::vector<RenderObject*>::iterator& begin, const std::vector<RenderObject*>::iterator& end) {
    ancestorChain.insert(ancestorChain.end(), begin, end);
}

void _InterestingSemanticsFragment::addTags(const std::vector<SemanticsTag>& tags) {
    if (tagsForChildren == nullptr) {
        tagsForChildren = new std::set<SemanticsTag>();
    }
    // TODO FIXME error: invalid operands to binary expression ('const keels::SemanticsTag' and 'const keels::SemanticsTag')
    // tagsForChildren->insert(tags.begin(), tags.end());
}

_RootSemanticsFragment::_RootSemanticsFragment(RenderObject* owner, bool dropsSemanticsOfPreviousSiblings)
    : _InterestingSemanticsFragment(owner, dropsSemanticsOfPreviousSiblings) {}

void _RootSemanticsFragment::compileChildren(
    const Rect* parentSemanticsClipRect,
    const Rect* parentPaintClipRect,
    double elevationAdjustment,
    std::vector<SemanticsNode*>& result,
    std::vector<SemanticsNode*>& siblingNodes
) {
    // TODO
    // if (owner->getSemantics() == nullptr) {
    //     owner->setSemantics(SemanticsNode::createRoot(owner->showOnScreen(), owner->getOwner()->getSemanticsOwner()));
    // }
    // SemanticsNode* node = owner->getSemantics();
    // node->setRect(owner->getSemanticBounds());

    // std::vector<SemanticsNode*> children;
    // for (const auto& fragment : children) {
    //     fragment->compileChildren(parentSemanticsClipRect, parentPaintClipRect, 0.0, children, siblingNodes);
    // }
    // TODO FIXME
    // node->updateWith(nullptr, children);
    // result.push_back(node);
}

SemanticsConfiguration* _RootSemanticsFragment::getConfig() {
    return nullptr;
}

void _RootSemanticsFragment::markAsExplicit() {}

bool _RootSemanticsFragment::hasConfigForParent() const {
    return false;
}

void _RootSemanticsFragment::addAll(const std::vector<std::shared_ptr<_InterestingSemanticsFragment>>& fragments) {
    children.insert(children.end(), fragments.begin(), fragments.end());
}

_IncompleteSemanticsFragment::_IncompleteSemanticsFragment(SemanticsConfiguration* config, RenderObject* owner)
    : _InterestingSemanticsFragment(owner, false), config(config) {}

void _IncompleteSemanticsFragment::addAll(const std::vector<std::shared_ptr<_InterestingSemanticsFragment>>& fragments) {
    assert(false && "This fragment must be a leaf node");
}

void _IncompleteSemanticsFragment::compileChildren(const Rect* parentSemanticsClipRect, const Rect* parentPaintClipRect, double elevationAdjustment, std::vector<SemanticsNode*>& result, std::vector<SemanticsNode*>& siblingNodes) {
    // 无需操作，因为此片段必须是叶节点且不能是显式的
}

SemanticsConfiguration* _IncompleteSemanticsFragment::getConfig() {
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
    RenderObject* owner,
    bool dropsSemanticsOfPreviousSiblings
) : _InterestingSemanticsFragment(owner, dropsSemanticsOfPreviousSiblings),
    mergeIntoParent(mergeIntoParent),
    isConfigWritable(false),
    config(config),
    siblingMergeGroups(siblingMergeGroups),
    isExplicit(false) {
    // TODO SemanticsConfiguration need to add isBlockingUserActions func
    // if (blockUserActions && !config->isBlockingUserActions()) {
    //     config->setBlockingUserActions(true);
    // }
}

void _SwitchableSemanticsFragment::compileChildren(
    const Rect* parentSemanticsClipRect,
    const Rect* parentPaintClipRect,
    double elevationAdjustment,
    std::vector<SemanticsNode*>& result,
    std::vector<SemanticsNode*>& siblingNodes
) {
    std::set<int> usedSemanticsIds;
    std::vector<std::shared_ptr<_InterestingSemanticsFragment>> compilingFragments = children;
    for (const auto& siblingGroup : siblingMergeGroups) {
        compilingFragments.insert(compilingFragments.end(), siblingGroup.begin(), siblingGroup.end());
    }
    // TODO FIXME
    // if (!isExplicit) {
    //     if (!mergesToSibling) {
    //         // owner->setSemantics(nullptr);
    //     }
    //     mergeSiblingGroup(parentSemanticsClipRect, parentPaintClipRect, siblingNodes, usedSemanticsIds);
    //     for (const auto& fragment : compilingFragments) {
    //         assert(ancestorChain.front() == fragment->getAncestorChain().back());
    //         if (auto switchableFragment = std::dynamic_pointer_cast<_SwitchableSemanticsFragment>(fragment)) {
    //             // if (switchableFragment->isExplicit &&
    //             //     switchableFragment->getOwner()->getSemantics() != nullptr &&
    //             //     usedSemanticsIds.find(switchableFragment->getOwner()->getSemantics()->getId()) != usedSemanticsIds.end()) {
    //             //     switchableFragment->getOwner()->setSemantics(nullptr);
    //             // }
    //         }
    //         fragment->addAncestors(ancestorChain.begin() + 1, ancestorChain.end());
    //         fragment->compileChildren(
    //             parentSemanticsClipRect,
    //             parentPaintClipRect,
    //             elevationAdjustment + config->getElevation(),
    //             result,
    //             siblingNodes
    //         );
    //     }
    //     return;
    // }

    // SemanticsGeometry geometry(parentSemanticsClipRect, parentPaintClipRect, ancestorChain);
    // if (!mergeIntoParent && geometry.dropFromTree()) {
    //     return; // Drop the node, it's not going to be visible.
    // }
    // SemanticsNode* node = owner->getSemantics();
    // if (node == nullptr) {
    //     node = new SemanticsNode(owner->showOnScreen());
    //     owner->setSemantics(node);
    // }

    // node->setTags(tagsForChildren);
    // node->setElevationAdjustment(elevationAdjustment);
    // if (elevationAdjustment != 0.0) {
    //     config->setElevation(config->getElevation() + elevationAdjustment);
    // }

    // if (geometry.needsGeometryUpdate()) {
    //     node->setRect(geometry.getRect());
    //     node->setTransform(geometry.getTransform());
    //     node->setParentSemanticsClipRect(geometry.getSemanticsClipRect());
    //     node->setParentPaintClipRect(geometry.getPaintClipRect());
    //     if (!mergeIntoParent && geometry.markAsHidden()) {
    //         config->setHidden(true);
    //     }
    // }

    // std::vector<SemanticsNode*> childrenNodes;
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
    const Rect* parentSemanticsClipRect,
    const Rect* parentPaintClipRect,
    std::vector<SemanticsNode*>& result,
    std::set<int>& usedSemanticsIds
) { 
    // TODO FIXME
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

SemanticsConfiguration* _SwitchableSemanticsFragment::getConfig() {
    return isExplicit ? nullptr : config;
}

void _SwitchableSemanticsFragment::markAsExplicit() {
    isExplicit = true;
}

bool _SwitchableSemanticsFragment::hasConfigForParent() const {
    return !isExplicit;
}

void _SwitchableSemanticsFragment::addAll(const std::vector<std::shared_ptr<_InterestingSemanticsFragment>>& fragments) {
    for (const auto& fragment : fragments) {
        children.push_back(fragment);
        if (fragment->getConfig() != nullptr) {
            if (!isConfigWritable) {
                config = new SemanticsConfiguration(*config);
                isConfigWritable = true;
            }

            // TODO SemanticsConfiguration need absorb func
            // config->absorb(fragment->getConfig());
        }
    }
}

Matrix4 _SemanticsGeometry::_temporaryTransformHolder = Matrix4::zero();

_SemanticsGeometry::_SemanticsGeometry(std::shared_ptr<Rect> parentSemanticsClipRect,
                                       std::shared_ptr<Rect> parentPaintClipRect,
                                       const std::vector<std::shared_ptr<RenderObject>>& ancestors) {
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

bool _SemanticsGeometry::getDropFromTree() const {
    return _rect.isEmpty() || _transform == Matrix4::zero();
}

bool _SemanticsGeometry::getMarkAsHidden() const {
    return _markAsHidden;
}

void _SemanticsGeometry::_computeValues(std::shared_ptr<Rect> parentSemanticsClipRect,
                                        std::shared_ptr<Rect> parentPaintClipRect,
                                        const std::vector<std::shared_ptr<RenderObject>>& ancestors) {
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

            auto ancestor = semanticsChild->getParent();
            // TODO FIXME renderobject semantics

            // while (ancestor != nullptr && ancestor->_semantics == nullptr) {
            //     clipPath.push_back(ancestor);
            //     ancestor = ancestor->getParent();
            // }
            // _paintClipRect = ancestor? ancestor->_semantics->parentPaintClipRect : nullptr;
            // _semanticsClipRect = ancestor? ancestor->_semantics->parentSemanticsClipRect : nullptr;
            // if (ancestor != nullptr) {
            //     assert(ancestor->_semantics != nullptr);
            //     assert(!ancestor->_needsSemanticsUpdate);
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

std::shared_ptr<Rect> _SemanticsGeometry::_transformRect(std::shared_ptr<Rect> rect, const Matrix4& transform) {
    if (!rect) {
        return nullptr;
    }
    if (rect->isEmpty() || transform == Matrix4::zero()) {
        return std::make_shared<Rect>(Rect::zero);
    }

    // TODO * and shared_ptr
    // return MatrixUtils::inverseTransformRect(transform, *rect);
    return rect;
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
            // TODO FIXME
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
// TODO fixme parameters are wrong
DiagnosticsDebugCreator::DiagnosticsDebugCreator(bool value)
    : DiagnosticsProperty<bool>(true) {}

} // namespace keels

