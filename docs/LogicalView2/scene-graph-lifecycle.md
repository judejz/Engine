# 场景图生命周期与优化 (Scene Graph Lifecycle & Optimization)

## 1. 概述 (Overview)

CJMP 引擎的渲染系统采用**客户端/服务端双树架构**：

| 维度 | 客户端树 | 服务端树 |
|------|---------|---------|
| 进程 | UI 线程（应用进程） | Render Service（独立线程/进程） |
| 节点基类 | `RSNode` | `RSRenderNode` |
| 命名空间 | `Keels::Rosen` | `Keels::Rosen` |
| 生命周期管理 | `std::shared_ptr` | `std::shared_ptr` |
| 职责 | 接收 ArkUI 属性变更，打包为命令 | 执行渲染管线：Prepare → Process → Draw |

**双树存在的原因**：

1. **IPC 隔离** — 应用进程崩溃不会影响显示服务
2. **安全边界** — 渲染数据由命令序列化传递，应用进程无法直接操控 GPU 资源
3. **独立调度** — 服务端可以独立于 UI 线程进行合成与帧率管理

```mermaid
graph LR
    subgraph APP["UI 线程 (应用进程)"]
        RSN["RSNode Tree"]
        TX["RSTransactionProxy"]
    end

    subgraph RS["Render Service"]
        RSRN["RSRenderNode Tree"]
        PIPE["Prepare → Process → Draw"]
    end

    RSN -->|"属性变更 → AddCommand()"| TX
    TX -->|"FlushImplicitTransaction()"| RSRN
    RSRN --> PIPE
```

---

## 2. 节点类层次 (Node Class Hierarchy)

### 2.1 客户端节点（RSNode 族）

源文件：`render_service_client/core/ui/`

```
RSNode                              // 渲染节点基类 (rs_node.h)
├── RSCanvasNode                    // 可录制绘制命令的画布节点 (rs_canvas_node.h)
│   └── RSCanvasDrawingNode         // 可获取 Bitmap/PixelMap (rs_canvas_drawing_node.h)
├── RSSurfaceNode                   // 独立合成层，拥有 Surface (rs_surface_node.h)
├── RSRootNode                      // 渲染树根节点 (rs_root_node.h)
├── RSDisplayNode                   // 物理显示屏节点 (rs_display_node.h)
├── RSProxyNode                     // 跨进程渲染代理 (rs_proxy_node.h)
└── RSEffectNode                    // 特效容器节点 (rs_effect_node.h)
```

**各类型职责**（详见 [L1 graphic.md §2.2](../LogicalView1/graphic.md)）：

| 类型 | 职责 | 典型使用者 |
|------|------|-----------|
| `RSNode` | 基类；坐标变换、透明度、裁剪等基础属性 | 所有可渲染实体 |
| `RSCanvasNode` | `BeginRecording()` / `FinishRecording()` 录制绘制命令 | ArkUI `FrameNode.RenderContext` |
| `RSCanvasDrawingNode` | 增加 `GetBitmap()` / `GetPixelmap()` / `ResetSurface()` | 自定义画布 |
| `RSSurfaceNode` | 拥有独立 `Surface`，独立合成层 | 视频/WebView/独立窗口 |
| `RSRootNode` | `AttachToSurface()` 绑定窗口 | 窗口初始化 |
| `RSDisplayNode` | 代表物理显示屏 | 显示管理 |
| `RSProxyNode` | 跨进程渲染节点代理 | 跨进程 UI 嵌入 |
| `RSEffectNode` | 特效容器 | 模糊/阴影等全局特效 |

### 2.2 服务端节点（RSRenderNode 族）

源文件：`render_service_base/include/pipeline/`

```
RSRenderNode                        // 服务端基类 (rs_render_node.h)
├── RSCanvasRenderNode              // 画布渲染 (rs_canvas_render_node.h)
│   └── RSCanvasDrawingRenderNode   // 画布绘制 (rs_canvas_drawing_render_node.h)
├── RSSurfaceRenderNode             // Surface 渲染 (rs_surface_render_node.h)
├── RSRootRenderNode                // 根渲染 (rs_root_render_node.h)
├── RSDisplayRenderNode             // 显示屏渲染 (rs_display_render_node.h)
├── RSProxyRenderNode               // 代理渲染 (rs_proxy_render_node.h)
└── RSEffectRenderNode              // 特效渲染 (rs_effect_render_node.h)
```

### 2.3 RSNode 关键属性

| 属性类别 | 关键方法 |
|---------|---------|
| 几何 | `SetBounds(x,y,w,h)`, `SetFrame(...)`, `SetPivot(...)` |
| 变换 | `SetTranslate(x,y,z)`, `SetRotation(...)`, `SetScale(...)`, `SetSkew(...)`, `SetPersp(...)` |
| 视觉 | `SetAlpha(float)`, `SetAlphaOffscreen(bool)`, `SetForegroundColor(...)`, `SetBackgroundColor(...)` |
| 裁剪 | `SetCornerRadius(...)`, `SetClipBounds(bool)` |
| 滤镜 | `SetBackgroundFilter(...)`, `SetFilter(...)`, `SetForegroundEffectRadius(...)` |
| 修饰器 | `AddModifier(modifier)`, `RemoveModifier(modifier)` |

---

## 3. 节点生命周期状态 (Node Lifecycle States)

### 3.1 完整生命周期

```mermaid
stateDiagram-v2
    [*] --> Created: RSCanvasNode::Create() / new RSNode
    Created --> Attached: parent->AddChild(child, index)
    Attached --> Updated: 属性修改 → 隐式事务
    Updated --> Updated: 连续帧更新
    Updated --> Animating: Animate()
    Animating --> Updated: 动画结束
    Updated --> Detached: RemoveChild() / RemoveFromTree()
    Detached --> Attached: 重新 AddChild()
    Detached --> Destroyed: shared_ptr 引用归零
    Destroyed --> [*]
```

### 3.2 创建 (Creation)

客户端节点通过工厂方法创建：

```cpp
auto node = RSCanvasNode::Create(isRenderServiceNode, isTextureExportNode);
auto surfaceNode = RSSurfaceNode::Create(config);
```

创建时引擎为节点分配唯一 `NodeId`（`id_`），同时通过命令通知服务端创建对应的 `RSRenderNode`。

### 3.3 挂载 (Attachment)

```cpp
parent->AddChild(child, index);             // index = -1 追加末尾
parent->MoveChild(child, newIndex);
parent->AddCrossParentChild(child, index);  // 跨多屏场景
```

**服务端回调**：`RSRenderNode::SetIsOnTheTree(true, instanceRootNodeId, firstLevelNodeId, cacheNodeId, uifirstRootNodeId)` → 触发 `OnTreeStateChanged()` 虚函数。

- `RSSurfaceRenderNode`、`RSCanvasRenderNode`、`RSProxyRenderNode` 各自重写 `OnTreeStateChanged()` 执行特定逻辑

**ArkUI 层事件**：`KEELS_NODE_EVENT_ON_ATTACH`（定义在 `arkoala_api.h`）

### 3.4 属性更新 (Update)

属性修改产生隐式事务：

```
SetBounds() / SetAlpha() / SetTranslate() / ...
  → RSModifier::Update(value)
    → RSTransactionProxy::AddCommand(command)
      → 本帧结束时 FlushImplicitTransaction() 批量提交
```

### 3.5 卸载 (Detachment)

```cpp
parent->RemoveChild(child);
child->RemoveFromTree();
parent->ClearChildren();
parent->RemoveCrossParentChild(child, newParentId);
```

**服务端回调**：`SetIsOnTheTree(false, ...)` → `OnTreeStateChanged()`
**ArkUI 层事件**：`KEELS_NODE_EVENT_ON_DETACH`

### 3.6 销毁 (Destruction)

使用 `std::shared_ptr` 管理生命周期。父子关系中 children 列表持有 `NodeId`（非强引用子节点 `shared_ptr`），子节点通过 `weak_ptr` 引用父节点，避免循环引用。

服务端 `RSRenderNode` 中，已卸载但仍在执行过渡动画的子节点保存在 `disappearingChildren_`（`std::list<std::pair<SharedPtr, uint32_t>>`），过渡完成后释放。

---

## 4. 脏标记传播系统 (Dirty Propagation System)

### 4.1 服务端 NodeDirty 标记

定义在 `rs_render_node.h`（L754）：

```cpp
enum class NodeDirty {
    CLEAN = 0,
    DIRTY,
};

NodeDirty dirtyStatus_ = NodeDirty::CLEAN;
NodeDirty curDirtyStatus_ = NodeDirty::CLEAN;  // 帧内暂存
```

### 4.2 脏标记设置与传播

```mermaid
flowchart TD
    A["属性修改 / RSCommand"] --> B["RSRenderNode::SetDirty()"]
    B --> C["dirtyStatus_ = DIRTY"]
    B --> D["SetContentDirty()"]
    B --> E["AddDirtyType(RSModifierType)"]
    E --> F["dirtyTypes_.set(type, true)"]
    C --> G["SetParentSubTreeDirty()"]
    G --> H["向上传播: parent->SetSubTreeDirty(true)"]
    H --> I["递归至根节点"]
```

关键方法：

| 方法 | 语义 |
|------|------|
| `SetDirty(forceAddToActiveList)` | 标记节点脏，触发向上传播 |
| `SetContentDirty()` | 标记内容（DrawCmd）变化 |
| `SetSubTreeDirty(val)` | 标记子树存在脏节点 |
| `SetParentSubTreeDirty()` | 向父节点传播子树脏标记 |
| `AddDirtyType(RSModifierType)` | 记录哪种 Modifier 导致变脏（`dirtyTypes_` bitset） |
| `IsDirty()` / `IsSubTreeDirty()` / `IsContentDirty()` | 查询脏状态 |

帧末清理：`SetClean()` 重置 `dirtyStatus_`、`isContentDirty_`、`isNewOnTree_`。

### 4.3 UITaskScheduler 脏节点调度（ArkUI 层）

源文件：`ace_engine/frameworks/core/pipeline_ng/ui_task_scheduler.h`

在 `PipelineContext::FlushVsync()` 阶段 9 中执行：

```
taskScheduler_->FlushTask()
  ├── FlushLayoutTask()      // 遍历布局脏节点，执行 Measure + Layout
  ├── FlushAfterLayoutTask() // 布局后回调
  └── FlushRenderTask()      // 遍历渲染脏节点，生成绘制命令
```

| 方法 | 行为 |
|------|------|
| `AddDirtyLayoutNode()` | 将节点加入布局脏节点列表 |
| `AddDirtyRenderNode()` | 将节点加入渲染脏节点列表 |
| `FlushLayoutTask(forceUseMainThread)` | 遍历布局脏节点 |
| `FlushRenderTask(forceUseMainThread)` | 遍历渲染脏节点 |
| `FlushPredictTask(deadline)` | 空闲时间预测性布局 |

**时序约束**：`FlushLayoutTask` 必须在 `FlushRenderTask` 之前完成，确保渲染使用最新布局结果。详见 [FlushVsync Phases §1–§2](../ProcessView/FlushVsyncPhases.md)。

---

## 5. 事务与命令批处理 (Transaction & Command Batching)

### 5.1 命令体系

源文件：`render_service_base/include/command/rs_command.h`

```cpp
class RSCommand : public Parcelable {
    virtual void Process(RSContext& context) = 0;  // 服务端执行
    virtual uint16_t GetType() const;
    virtual uint16_t GetSubType() const;
};
```

命令类型（`RSCommandType`）：

| 枚举值 | 对应节点 |
|--------|---------|
| `BASE_NODE` | 基础节点命令 |
| `RS_NODE` | RSNode 属性命令 |
| `CANVAS_NODE` | RSCanvasNode 命令 |
| `SURFACE_NODE` | RSSurfaceNode 命令 |
| `ROOT_NODE` | RSRootNode 命令 |
| `DISPLAY_NODE` | RSDisplayNode 命令 |
| `EFFECT_NODE` | RSEffectNode 命令 |
| `ANIMATION` | 动画命令 |
| `FRAME_RATE_LINKER` | 帧率链接器命令 |

### 5.2 RSTransactionProxy — 事务代理

源文件：`render_service_base/include/transaction/rs_transaction_proxy.h`

```mermaid
sequenceDiagram
    participant ArkUI as ArkUI (UI 线程)
    participant RSNode as RSNode
    participant Proxy as RSTransactionProxy
    participant RS as Render Service

    ArkUI->>RSNode: SetAlpha(0.5) / SetBounds(...)
    RSNode->>Proxy: AddCommand(RSCommand)
    Note over Proxy: 帧内持续累积命令
    ArkUI->>Proxy: FlushImplicitTransaction(timestamp)
    Proxy->>RS: 序列化命令 → IPC 传输
    RS->>RS: 逐条 Command::Process(RSContext)
```

关键方法：

| 方法 | 语义 |
|------|------|
| `AddCommand(command, isRenderServiceCommand, followType, nodeId)` | 将命令加入隐式事务 |
| `FlushImplicitTransaction(timestamp, abilityName)` | 本帧命令全部提交 |
| `Begin()` / `Commit(timestamp)` | 显式事务控制 |
| `CommitSyncTransaction(timestamp)` | 同步事务提交（阻塞等服务端） |

### 5.3 RSUIDirector — UI 指挥器

`RSUIDirector::SendMessages()` 在 `FlushVsync` 阶段 15 被调用，将 `RSTransactionProxy` 隐式事务 flush 到渲染线程，是 UI 线程与渲染线程之间的**唯一数据通道**。

---

## 6. 剔除与遮挡 (Culling & Occlusion)

### 6.1 栈剔除 (Stack Culling)

编译宏：`RS_ENABLE_STACK_CULLING`（`graphic_config.gni`）。启用后 `RSRenderNode` 增加：

```cpp
bool isFullSurfaceOpaquCanvasNode_ = false;      // 本节点完全不透明覆盖
bool hasChildFullSurfaceOpaquCanvasNode_ = false; // 子节点中有完全不透明覆盖
bool isCoveredByOtherNode_ = false;              // 被其他节点遮挡
int32_t coldDownCounter_ = 0;                    // 冷却计数器 (MAX_COLD_DOWN_NUM = 20)
```

**工作原理**：Prepare 阶段从后往前遍历同层级节点。若某节点满足「不透明 + 完全覆盖父区域」，则标记前面兄弟节点 `isCoveredByOtherNode_ = true`，跳过其 Process 阶段。冷却计数器（20 帧）避免状态频繁切换。

### 6.2 遮挡剔除 (Occlusion Culling)

运行时开关：`RSSystemProperties::GetViewOcclusionCullingEnabled()`

`RSOcclusionConfig`（`rs_occlusion_config.h`）定义需特殊处理的窗口类型：`IsLeashWindow`, `IsStartingWindow`, `IsAlphaWindow`, `IsDividerBar`。

### 6.3 QuickReject

`RSRenderNodeDrawableAdapter::QuickReject(canvas, rectF)`：绘制前检查节点区域是否完全在 Canvas 裁剪区域之外。若是则跳过整个 DrawCmdList 回放。

### 6.4 子树跳过优化

`IsSubTreeNeedPrepare(filterInGlobal, isOccluded)` 判断子树是否需要 Prepare。若子树未脏 + 无全局滤镜 + 未被遮挡，则 `SubTreeSkipPrepare()` 跳过整棵子树遍历。`lastFrameSubTreeSkipped_` 记录上帧跳过状态，用于帧间恢复。

---

## 7. 脏区域管理 (Damage Region Management)

源文件：`render_service_base/include/pipeline/rs_dirty_region_manager.h`

### 7.1 脏区域分类

`DirtyRegionType` 枚举覆盖 10 种脏化原因：

| 枚举值 | 语义 |
|--------|------|
| `UPDATE_DIRTY_REGION` | UI 属性变更 |
| `OVERLAY_RECT` | 浮层覆盖区域 |
| `FILTER_RECT` | 滤镜效果影响区域 |
| `SHADOW_RECT` | 阴影区域 |
| `PREPARE_CLIP_RECT` | 准备阶段裁剪区域 |
| `REMOVE_CHILD_RECT` | 子节点移除脏区 |
| `RENDER_PROPERTIES_RECT` | 渲染属性变化区域 |
| `CANVAS_NODE_SKIP_RECT` | 画布节点跳过区域 |
| `OUTLINE_RECT` | 外描边区域 |
| `SUBTREE_SKIP_RECT` | 子树跳过区域 |

### 7.2 合并算法

```mermaid
flowchart TD
    S["帧开始"] --> A["各节点 UpdateDrawRectAndDirtyRegion()"]
    A --> B["MergeDirtyRect(rect)<br/>扩展当前帧脏区域"]
    B --> C["ClipDirtyRectWithinSurface()<br/>裁剪到 Surface 边界"]
    C --> D["UpdateDirty(enableAligned)<br/>合并历史脏区域"]
    D --> E["对齐到 32 像素边界<br/>(ALIGNED_BITS = 32)"]
    E --> F["推入 dirtyHistory_ 队列<br/>(HISTORY_QUEUE_MAX_SIZE = 10)"]
    F --> G["根据 bufferAge_ 计算<br/>最终 dirtyRegion_"]
```

### 7.3 Buffer Age 与增量渲染

`dirtyHistory_` 维护最近 10 帧脏区历史。`MergeHistory(age, rect)` 根据 buffer age 合并最近 N 帧脏区域，确保多缓冲环境下不丢失变化。

脏区域坐标系转换通过 `GetDirtyRegionFlipWithinSurface()` 支持 OpenGL 左下角原点。

详细合并算法见 [渲染优化算法 §2](rendering-optimization.md)。

---

## 8. 触摸测试 (Hit-Testing)

### 8.1 入口

触摸测试在 ArkUI `FrameNode` 层执行，于 `FlushVsync` 阶段 7（`FlushTouchEvents`）处理。

**入口**：`PipelineContext::OnTouchTargetHitTest(touchPoint)`

### 8.2 HitTestMode 枚举

定义在 `ace_engine/frameworks/core/components/common/layout/constants.h`：

| 模式 | 行为 |
|------|------|
| `HTMDEFAULT` | 自身和子节点响应，阻止被覆盖的其他节点 |
| `HTMBLOCK` | 仅自身响应，阻止子节点和被覆盖节点 |
| `HTMTRANSPARENT` | 自身和子节点响应，穿透到被覆盖节点 |
| `HTMNONE` | 自身不响应，子节点响应 |

### 8.3 遍历顺序

逆绘制顺序（Z-Order 高的先测试），递归遍历 `FrameNode` 树：
1. 计算触摸点在节点局部坐标系中的位置（矩阵逆变换）
2. 检查触摸点是否在节点 bounds 内
3. 按子节点逆序递归（最上层优先）
4. 根据 `HitTestMode` 决定是否继续冒泡

详细算法见 [手势仲裁算法 §2](gesture-arbitration.md)。

---

## 9. 性能约束 (Performance Constraints)

### 9.1 VSync 热路径禁令

> 引用：[ProjectRule.md §3](../ProjectRule.md) / [CodingConventionsRule.md §1](../rules/CodingConventionsRule.md)

`FlushVsync` 六阶段内**禁止堆分配、禁止阻塞调用、禁止同步跨线程等待**。脏传播路径上的所有方法仅操作位标记和原子变量，无动态内存分配。

### 9.2 脏传播开销

- `SetParentSubTreeDirty()` 递归至根节点，复杂度 O(树深度)
- `dirtyTypes_` 使用 `std::bitset`（`ModifierDirtyTypes`），单次 `set()` 操作 O(1)
- 子树跳过（`SubTreeSkipPrepare`）可将未变化子树遍历降到 O(1)

### 9.3 批处理效率

- `RSTransactionProxy` 帧内累积所有命令，`FlushImplicitTransaction()` 一次性序列化 + IPC
- 命令使用 `Parcel` 序列化（`RSCommand : public Parcelable`），避免多次 IPC 往返
- 同步事务（`CommitSyncTransaction`）用于需要严格时序的场景（如窗口动画），会阻塞 UI 线程

### 9.4 剔除收益

| 优化 | 跳过条件 | 节省 |
|------|---------|------|
| SubTree Skip | `!IsSubTreeDirty()` 且无全局滤镜 | 跳过子树 Prepare 遍历 |
| Stack Culling | 兄弟节点完全不透明覆盖 | 跳过被遮挡节点 Process |
| QuickReject | 绘制区域在 Canvas clip 之外 | 跳过 DrawCmdList 回放 |
| 脏区域裁剪 | 节点不在 `dirtyRegion_` 内 | 跳过该区域 GPU 工作 |
