#include <memory>
#include <map>
#include "object.h"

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

// void RenderObject::reassemble()
// {
//     markNeedsLayout();
//     markNeedsCompositingBitsUpdate();
//     markNeedsPaint();
//     markNeedsSemanticsUpdate();

//     // FIXME: 递归调用可能存在栈溢出风险，深度树结构建议改为迭代实现
//     visitChildren([](RenderObject* child) {
//         child->reassemble();
//     });
// }

// void RenderObject::dispose()
// {
//     assert(!_debugDisposed && "Double dispose detected");
//     if (kFlutterMemoryAllocationsEnabled) {
//         FlutterMemoryAllocations::instance().dispatchObjectDisposed(this);
//     }

//     // 释放图层资源 
//     _layerHandle.reset();

//     // 调试状态更新（仅调试模式编译）
//     auto debugBlock = [this]() -> bool {
//         this->_debugDisposed = true;
//         return true;
//     };
//     assert(debugBlock());
// }

// bool RenderObject::debugDisposed() const
// {
//     bool disposed = false;
// #ifndef NDEBUG
//     disposed = _debugDisposed;
// #endif
//     return disposed;
// }

// void RenderObject::setupParentData(RenderObject* child)
// {
//     assert(_debugCanPerformMutations);
    
//     if (!dynamic_cast<ParentData*>(child->parentData.get())) {
//         // FIXME: 可能涉及多线程安全问题
//         child->parentData = std::make_unique<ParentData>();
//     }
// }

// /// Original Dart comments preserved:
// /// Adjust depth of child nodes in the tree.
// void RenderObject::redepthChild(RenderObject* child)
// {
//     assert(child->owner() == owner());
//     if (child->_depth <= _depth) {
//         child->_depth = _depth + 1;
//         // FIXME: 递归调用可能存在栈溢出风险
//         child->redepthChildren();
//     }
// }

// void RenderObject::adoptChild(RenderObject* child)
// {
//     assert(child->_parent == nullptr);
// #ifndef NDEBUG
//     // 循环引用检测
//     RenderObject* node = this;
//     while (node->_parent != nullptr) {
//         node = node->_parent;
//         assert(node != child); // Prevent cyclic reference
//     }
// #endif

//     setupParentData(child);
//     markNeedsLayout();
//     markNeedsCompositingBitsUpdate();
//     markNeedsSemanticsUpdate();

//     child->_parent = this;
//     if (_attached) {
//         child->attach(_owner);
//     }
//     redepthChild(child);
// }

// /// Original Dart comments preserved:
// /// Removes a child node from the render tree.
// void RenderObject::dropChild(RenderObject* child)
// {
//     assert(child->_parent == this);
//     assert(child->_attached == _attached);

//     child->_cleanRelayoutBoundary();
//     child->parentData->detach();
//     child->parentData.reset();
//     child->_parent = nullptr;

//     if (_attached) {
//         child->detach();
//     }

//     markNeedsLayout();
//     markNeedsCompositingBitsUpdate();
//     markNeedsSemanticsUpdate();
// }

// void RenderObject::attach(PipelineOwner* owner) {
// #ifndef NDEBUG
//     assert(!_debugDisposed);
// #endif
//     assert(_owner == nullptr);
//     _owner = owner;

//     // If the node was dirtied while unattached, add to appropriate lists
//     if (_needsLayout && _relayoutBoundary != nullptr) {
//         _needsLayout = false;
//         markNeedsLayout();
//     }

//     // Similar handling for compositing, paint, semantics...
// }

// void RenderObject::detach() {
//     assert(_owner != nullptr);
//     _owner = nullptr;
//     assert(parent == nullptr || attached() == parent->attached());
// }

// /// Original Dart comments preserved:
// /// Whether layout is needed (debug only).
// bool RenderObject::debugNeedsLayout() const {
//     bool result = false;
// #ifndef NDEBUG
//     result = _needsLayout;
// #endif
//     return result;
// }

// void RenderObject::markNeedsLayout() {
//     assert(_debugCanPerformMutations && "Should not perform mutations during layout");

//     // 实现细节注释：快速返回优化
//     if (_needsLayout) {
//         assert([this]() {
//             // 调试专用断言逻辑
//             return _debugSubtreeRelayoutRootAlreadyMarkedNeedsLayout();
//         }() && "Subtree relayout root already marked");
//         return;
//     }

//     // 实现细节注释：处理无重布局边界的情况
//     if (_relayoutBoundary == nullptr) {
//         _needsLayout = true;
//         if (parent != nullptr) {
//             // _relayoutBoundary is cleaned by an ancestor in RenderObject.layout.
//             // Conservatively mark everything dirty until it reaches the closest
//             // known relayout boundary.
//             markParentNeedsLayout();
//         }
//         return;
//     }

//     // 实现细节注释：根据重布局边界决定传播策略
//     if (_relayoutBoundary != this) {
//         markParentNeedsLayout();
//     } else {
//         _needsLayout = true;
//         if (owner() != nullptr) {
//             assert([this]() {
//                 if (debugPrintMarkNeedsLayoutStacks) {
//                     std::cerr << "markNeedsLayout() called for " << this << std::endl;
//                     // FIXME: 这里可能需要实现更完整的堆栈打印逻辑
//                 }
//                 return true;
//             }());

//             // FIXME: 直接添加可能造成重复插入，建议使用有序容器优化
//             owner()->_nodesNeedingLayout.push_back(this);
//             owner()->requestVisualUpdate();
//         }
//     }
// }

// void RenderObject::markParentNeedsLayout() {
//     assert(_debugCanPerformMutations && "Should not perform mutations during layout");
//     _needsLayout = true;
//     assert(parent() != nullptr && "Parent must not be null");

//     // 实现细节注释：处理布局回调期间的边界情况
//     if (!_doingThisLayoutWithCallback) {
//         parent->markNeedsLayout();
//     } else {
//         assert(parent()->_debugDoingThisLayout && "Parent should be in layout");
//     }

//     // 双重检查父节点一致性
//     assert(parent() == this->parent() && "Parent changed during layout propagation");
// }

// void RenderObject::markNeedsLayoutForSizedByParentChange() {
//     markNeedsLayout();
//     markParentNeedsLayout();
// }

// void RenderObject::_cleanRelayoutBoundary() {
//     if (_relayoutBoundary != this) {
//         _relayoutBoundary = nullptr;
//         visitChildren(_cleanChildRelayoutBoundary);
//     }
// }

// void RenderObject::_propagateRelayoutBoundary() {
//     if (_relayoutBoundary == this) {
//         return;
//     }

//     // 实现细节注释：从父节点继承重布局边界
//     auto* parentRelayoutBoundary = parent ? parent->_relayoutBoundary : nullptr;
//     assert(parentRelayoutBoundary != nullptr && "Parent relayout boundary must exist");

//     if (parentRelayoutBoundary != _relayoutBoundary) {
//         _relayoutBoundary = parentRelayoutBoundary;
//         visitChildren(_propagateRelayoutBoundaryToChild);
//     }
// }

// void RenderObject::_cleanChildRelayoutBoundary(RenderObject* child) {
//     child->_cleanRelayoutBoundary();
// }

// void RenderObject::_propagateRelayoutBoundaryToChild(RenderObject* child) {
//     child->_propagateRelayoutBoundary();
// }

// void RenderObject::scheduleInitialLayout() {
//     assert(!_debugDisposed);
//     assert(attached);
//     // 原Dart代码：assert(parent is! RenderObject)
//     assert(dynamic_cast<RenderObject*>(parent) == nullptr);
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
//     owner()->_nodesNeedingLayout.add(this);  // 假设Owner类有对应的add方法
// }

// void RenderObject::_layoutWithoutResize() {
//     assert(relayoutBoundary_ == this && "布局边界校验失败");
//     RenderObject* debugPreviousActiveLayout = nullptr;

//     // 调试断言区块
//     DEBUG_ASSERT([&]() {
//         debugMutationsLocked_ = true;
//         doingThisLayoutWithCallback_ = true;
//         debugPreviousActiveLayout = debugActiveLayout;
//         debugActiveLayout = this;
//         if (debugPrintLayouts) {
//             printf("Laying out (without resize) %p\n", this);
//         }
//         return true;
//     }());

//     try {
//         performLayout();
//         markNeedsSemanticsUpdate();
//     } catch (const std::exception& e) {
//         // FIXME: stacktrace捕获在C++23前非标准，需确认跨平台实现方式
//         reportException("performLayout", e, std::stacktrace::current());
//     }

//     // 调试状态恢复
//     DEBUG_ASSERT([&]() {
//         debugActiveLayout = debugPreviousActiveLayout;
//         doingThisLayoutWithCallback_ = false;
//         debugMutationsLocked_ = false;
//         return true;
//     }());

//     _needsLayout = false;
//     markNeedsPaint();
// }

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

// void RenderObject::_updateCompositingBits() {
//     if (!_needsCompositingBitsUpdate) return;

//     const bool oldNeedsCompositing = _needsCompositing;
//     _needsCompositing = false;

//     visitChildren([this](RenderObject* child) {
//         child->_updateCompositingBits();
//         if (child->needsCompositing()) {
//             _needsCompositing = true;
//         }
//     });

//     if (isRepaintBoundary() || alwaysNeedsCompositing()) {
//         _needsCompositing = true;
//     }

//     if (!isRepaintBoundary() && _wasRepaintBoundary) {
//         _needsPaint = false;
//         _needsCompositedLayerUpdate = false;
//         if (owner_) {
//             auto& nodes = owner_->_nodesNeedingPaint;
//             nodes.erase(std::remove(nodes.begin(), nodes.end(), this), nodes.end());
//         }
//         _needsCompositingBitsUpdate = false;
//         markNeedsPaint();
//     } else if (oldNeedsCompositing != _needsCompositing) {
//         _needsCompositingBitsUpdate = false;
//         markNeedsPaint();
//     } else {
//         _needsCompositingBitsUpdate = false;
//     }
// }

// void RenderObject::markNeedsPaint() {
//     assert(!_debugDisposed);
//     assert(owner == nullptr || !owner->debugDoingPaint);
    
//     if (_needsPaint) return;
//     _needsPaint = true;

//     if (isRepaintBoundary && _wasRepaintBoundary) {
//         // Debug assertion block
//         if (debugPrintMarkNeedsPaintStacks) {
//             debugPrintStack("markNeedsPaint() called for " + describeForError());
//         }
        
//         assert(_layerHandle.is<OffsetLayer>());
        
//         if (owner) {
//             owner->_nodesNeedingPaint.push_back(this);
//             owner->requestVisualUpdate();
//         }
//     } else if (auto parentObj = dynamic_cast<RenderObject*>(parent)) {
//         parentObj->markNeedsPaint();
//     } else {
//         if (debugPrintMarkNeedsPaintStacks) {
//             debugPrintStack("markNeedsPaint() called for " + describeForError() + " (root of render tree)");
//         }
        
//         if (owner) {
//             owner->requestVisualUpdate();
//         }
//     }
// }

// void RenderObject::markNeedsCompositedLayerUpdate() {
//     assert(!_debugDisposed);
//     assert(owner == nullptr || !owner->debugDoingPaint);
    
//     if (_needsCompositedLayerUpdate || _needsPaint) return;
//     _needsCompositedLayerUpdate = true;

//     if (isRepaintBoundary && _wasRepaintBoundary) {
//         assert(_layerHandle.layer != nullptr);
        
//         if (owner) {
//             owner->_nodesNeedingPaint.push_back(this);
//             owner->requestVisualUpdate();
//         }
//     } else {
//         markNeedsPaint();
//     }
// }

// void RenderObject::_skippedPaintingOnLayer() {
//     assert(attached);
//     assert(isRepaintBoundary);
//     assert(_needsPaint || _needsCompositedLayerUpdate);
//     assert(_layerHandle.layer && !_layerHandle.layer->attached);

//     RenderObject* node = parent;
//     while (node) {
//         if (node->isRepaintBoundary) {
//             if (!node->_layerHandle.layer) break;
//             if (node->_layerHandle.layer->attached) break;
//             node->_needsPaint = true;
//         }
//         node = node->parent;
//     }
// }

// void RenderObject::scheduleInitialPaint(std::shared_ptr<ContainerLayer> rootLayer) {
//     assert(rootLayer->attached);
//     assert(attached);
//     assert(dynamic_cast<RenderObject*>(parent) == nullptr);
//     assert(!owner->debugDoingPaint);
//     assert(isRepaintBoundary);
//     assert(!_layerHandle.layer);
    
//     _layerHandle.layer = std::move(rootLayer);
//     assert(_needsPaint);
//     owner->_nodesNeedingPaint.push_back(this);
// }

// void RenderObject::replaceRootLayer(std::shared_ptr<OffsetLayer> rootLayer) {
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
// }

// void _paintWithContext(PaintingContext& context, const Offset& offset) {
//     assert(!_debugDisposed);
//     if (_needsLayout) return;

//     // Debug profiling setup
//     if constexpr (kProfilePaints) {
//         if (debugEnhancePaintTimelineArguments) {
//             // Timeline instrumentation
//         }
//     }

//     // Composition bits validation
//     assert([this]() {
//         if (_needsCompositingBitsUpdate) {
//             // ... validation logic
//         }
//         return true;
//     }());
// }

// void RenderObject::_paintWithContext(PaintingContext& context, const Offset& offset) {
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
// }

// Matrix4 RenderObject::getTransformTo(RenderObject* ancestor) {
//     const bool ancestorSpecified = (ancestor != nullptr);
//     assert(attached);

//     // Handle default ancestor case
//     if (ancestor == nullptr) {
//         if (owner && owner->rootNode) {
//             ancestor = dynamic_cast<RenderObject*>(owner->rootNode);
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

// void RenderObject::buildRendererChain(RenderObject* ancestor, std::vector<RenderObject*>& renderers) {
//     RenderObject* current = this;
//     while (current != ancestor) {
//         renderers.push_back(current);
//         assert(current->parent != nullptr && "Failed to find ancestor in parent chain");
//         current = current->parent;
//     }
// }

// void RenderObject::scheduleInitialSemantics() {
//     assert(!_debugDisposed);
//     assert(attached);
//     assert(dynamic_cast<RenderObject*>(parent) == nullptr); // parent is not RenderObject
//     assert(owner() && !owner()->_debugDoingSemantics);
//     assert(_semantics == nullptr);
//     assert(_needsSemanticsUpdate);
//     assert(owner()->_semanticsOwner != nullptr);

//     owner()->_nodesNeedingSemantics.push_back(this);
//     owner()->requestVisualUpdate();
// }

// void RenderObject::describeSemanticsConfiguration(SemanticsConfiguration& config) {
//     // Nothing to do by default
// }

// void RenderObject::sendSemanticsEvent(const SemanticsEvent& semanticsEvent) {
//     if (!owner() || !owner()->semanticsOwner) {
//         return;
//     }

//     if (_semantics && !_semantics->isMergedIntoParent()) {
//         _semantics->sendEvent(semanticsEvent);
//     } else if (parent) {
//         parent->sendSemanticsEvent(semanticsEvent);
//     }
// }

// SemanticsConfiguration& RenderObject::_semanticsConfiguration() {
//     if (!_cachedSemanticsConfiguration) {
//         _cachedSemanticsConfiguration = std::make_unique<SemanticsConfiguration>();
//         describeSemanticsConfiguration(*_cachedSemanticsConfiguration);
//         assert(!_cachedSemanticsConfiguration->explicitChildNodes || 
//                _cachedSemanticsConfiguration->childConfigurationsDelegate == nullptr &&
//                "A SemanticsConfiguration with explicitChildNode set to true cannot have a non-null childConfigsDelegate.");
//     }
//     return *_cachedSemanticsConfiguration;
// }

// void RenderObject::clearSemantics() {
//     _needsSemanticsUpdate = true;
//     _semantics.reset();
    
//     // FIXME: 递归遍历可能引发栈溢出，建议改为迭代实现
//     visitChildren([](RenderObject* child) {
//         child->clearSemantics();
//     });
// }

// void RenderObject::markNeedsSemanticsUpdate() {
//     assert(!_debugDisposed);
//     assert(!attached || !owner->_debugDoingSemantics);

//     if (!attached || owner->_semanticsOwner == nullptr) {
//         _cachedSemanticsConfiguration.reset();
//         return;
//     }

//     const bool wasSemanticsBoundary = _semantics && 
//         (_cachedSemanticsConfiguration ? 
//          _cachedSemanticsConfiguration->isSemanticBoundary : 
//          false);

//     bool mayProduceSiblingNodes = 
//         (_cachedSemanticsConfiguration && 
//          _cachedSemanticsConfiguration->childConfigurationsDelegate) ||
//         _semanticsConfiguration().childConfigurationsDelegate;

//     _cachedSemanticsConfiguration.reset();

//     bool isEffectiveSemanticsBoundary = 
//         _semanticsConfiguration().isSemanticBoundary && 
//         wasSemanticsBoundary;

//     RenderObject* node = this;

//     while (node->parent != nullptr && 
//           (mayProduceSiblingNodes || !isEffectiveSemanticsBoundary)) {
//         if (node != this && node->_needsSemanticsUpdate) {
//             break;
//         }
//         node->_needsSemanticsUpdate = true;
        
//         if (isEffectiveSemanticsBoundary) {
//             mayProduceSiblingNodes = false;
//         }

//         node = node->parent;
//         isEffectiveSemanticsBoundary = 
//             node->_semanticsConfiguration().isSemanticBoundary;

//         if (isEffectiveSemanticsBoundary && !node->_semantics) {
//             return;
//         }
//     }

//     if (node != this && _semantics && _needsSemanticsUpdate) {
//         auto& nodes = owner->_nodesNeedingSemantics;
//         nodes.erase(std::remove(nodes.begin(), nodes.end(), this), nodes.end());
//     }

//     if (!node->_needsSemanticsUpdate) {
//         node->_needsSemanticsUpdate = true;
//         if (node->owner) {
//             assert(node->_semanticsConfiguration().isSemanticBoundary || 
//                   node->parent == nullptr);
//             node->owner->_nodesNeedingSemantics.push_back(node);
//             node->owner->requestVisualUpdate();
//         }
//     }
// }

// void RenderObject::_updateSemantics() {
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
// }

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

// // void _marksExplicitInMergeGroup(List<_InterestingSemanticsFragment> mergeGroup, {bool isMergeUp = false}); 
// void RenderObject::_marksExplicitInMergeGroup(std::vector<std::shared_ptr<_InterestingSemanticsFragment>> mergeGroup, bool isMergeUp) { 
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
// } 
 
// // void visitChildrenForSemantics(RenderObjectVisitor visitor); 
// void RenderObject::visitChildrenForSemantics(RenderObjectVisitor visitor) { 
//     visitChildren(visitor); 
// } 
 
// // void assembleSemanticsNode( 
// //   SemanticsNode node, 
// //   SemanticsConfiguration config, 
// //   Iterable<SemanticsNode> children, 
// // ); 
// void RenderObject::assembleSemanticsNode(SemanticsNode& node, SemanticsConfiguration config, std::vector<std::shared_ptr<SemanticsNode>> children) { 
//     // assert(node == _semantics); 
//     assert(&node == _semantics); 
 
//     // TODO(a14n): remove the following cast by updating type of parameter in either updateWith or assembleSemanticsNode 
//     std::vector<std::shared_ptr<SemanticsNode>> childrenList = children; 
//     node.updateWith(config,  childrenList); 
// }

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
 
// std::string RenderObject::toString(const int minLevel) { 
//   return toStringShort(); 
// } 
 
// std::string RenderObject::_withDebugActiveLayoutCleared(const std::function<std::string()>& fn) { 
//     // Here we don't have an actual implemenataion for clearing debug active layout. 
//     // In a full implementation, this would handle the required clearing operation. 
//     return fn(); 
// } 
 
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



} // namespace keels

