# arkui — 跨平台 UI 引擎

> 返回 [L1 索引](README.md) · 上级 [L0 总览](../LogicalView0.md) · 组件清单 [Appendix C](../LogicalViewAppendix/C-ng-pattern-inventory.md)

---

## 1. 内部逻辑视图

```mermaid
graph TD
    subgraph ARKUI["arkui::ace_engine"]
        BR["bridge<br/>(cj_frontend · declarative_frontend · plugin_frontend)"]
        CORE["core<br/>(pipeline_ng · components_ng · animation<br/>event/gestures · accessibility/focus · image/text)"]
        BASE["base<br/>(AceType · geometry · thread · utils<br/>json · log · i18n · resource · perf)"]
        ADP["adapter (OSAL)<br/>(android · ios · ohos_keels · preview)"]
    end

    IFACE["arkui::interfaces<br/>(NAPI / CJ FFI 绑定)"]

    IFACE --> BR
    BR --> CORE
    CORE --> BASE
    ADP --> BASE
    CORE --> ADP
```

> 外部跨子系统依赖关系请参阅 [L0 §2 分层架构](../LogicalView0.md#2-分层架构-layered-architecture) 与 [L0 §3 依赖图](../LogicalView0.md#子系统间依赖关系-inter-subsystem-dependencies)。

---

## 2. 核心数据结构

### 2.1 UI 节点树体系

UI 引擎的核心是一棵以 `UINode` 为基类的节点树。每个可渲染区域对应一个 `FrameNode`，它通过组合（而非继承）持有多个职责对象，实现关注点分离。

```mermaid
classDiagram
    class UINode {
        +AddChild()
        +RemoveChild()
        +MountToParent()
        +MarkDirtyNode(dirtyType)
        +AttachContext(PipelineContext)
        +IsAtomicNode()* bool
    }

    class FrameNode {
        +CreateFrameNode() FrameNode$
        +GetOrCreateFrameNode() FrameNode$
        +GetPattern~T~() T*
        +GetGeometryNode() GeometryNode
        +GetRenderContext() RenderContext
        +GetEventHub~T~() T*
    }

    class GeometryNode {
        <<布局结果容器>>
        +GetFrameSize() SizeF
        +GetFrameOffset() OffsetF
        +SetFrameSize(size)
        +SetFrameOffset(offset)
    }

    class LayoutProperty {
        <<声明式布局约束>>
        +GetLayoutConstraint()
        +UpdateCalcLayoutProperty()
    }

    class PaintProperty {
        <<绘制属性输入>>
        +GetPropertyChangeFlag()
    }

    class RenderContext {
        <<渲染后端抽象 → RSNode 桥接>>
        +SyncGeometryProperties(geom)
        +UpdateBackgroundColor()
        +UpdateOpacity()
        +UpdateTransformMatrix()
        +GetRSNode() RSNode
    }

    class EventHub {
        <<事件注册与分发>>
        +GetGestureEventHub()
        +GetFocusHub()
        +GetInputEventHub()
    }

    UINode <|-- FrameNode : 继承
    FrameNode *-- GeometryNode : 几何信息
    FrameNode *-- LayoutProperty : 布局约束
    FrameNode *-- PaintProperty : 绘制属性
    FrameNode *-- RenderContext : 渲染上下文
    FrameNode *-- EventHub : 事件中心
    FrameNode *-- Pattern : 行为模式
```

**各类型职责：**

| 类型 | 职责 | 设计动机 |
|------|------|----------|
| `UINode` | 树基类，管理 parent/children 拓扑、脏标记向上传播 | 与不可渲染的 SyntaxNode（if/forEach）共享树操作 |
| `FrameNode` | 可渲染节点，屏幕上一块渲染区域的完整实体 | 组合 6 个职责对象，避免巨型继承，每个维度可独立演进 |
| `GeometryNode` | 存储 Measure/Layout 计算后的位置、尺寸、内容区域 | 布局结果与布局算法解耦，可被多方读取 |
| `LayoutProperty` | 承载用户声明的宽高、约束、对齐、margin/padding | 声明式输入与计算结果分离 |
| `PaintProperty` | 承载背景色、边框、阴影等影响绘制的属性 | 绘制属性独立于布局，变更只触发重绘 |
| `RenderContext` | 将几何/属性变化同步到 graphic 渲染树（`RSNode`） | ArkUI→Rosen 的**唯一桥接点**，详见 [graphic.md §2.4](graphic.md#24-arkui-到-graphic-的桥接) |
| `EventHub` | 管理手势/焦点/输入事件的回调绑定 | 事件处理与渲染逻辑解耦 |

> **为什么是组合而非继承？** 100+ 组件的差异只在行为逻辑（Pattern），而几何计算、绘制属性、事件系统、渲染上下文是所有可渲染节点的共性需求。组合使得新增组件只需添加 Pattern 子类，无需触碰框架核心。

### 2.2 Pattern — 组件行为策略

`Pattern` 是 NG 架构中"组件行为"的核心抽象。每个 `FrameNode` 持有一个具体 `Pattern` 子类，它定义组件的布局算法、绘制行为和生命周期钩子。

```mermaid
classDiagram
    class Pattern {
        <<abstract · 策略基类>>
        +CreateLayoutAlgorithm() LayoutAlgorithm
        +CreateNodePaintMethod() NodePaintMethod
        +OnAttachToMainTree()
        +OnDetachFromMainTree()
        +OnModifyDone()
        +OnDirtyLayoutWrapperSwap() bool
        +GetHostNode() FrameNode
    }

    class LayoutAlgorithm {
        <<abstract · 布局策略>>
        +Measure(layoutWrapper)
        +Layout(layoutWrapper)
    }

    class NodePaintMethod {
        <<abstract · 绘制策略>>
        +GetContentDrawFunction()
        +GetOverlayDrawFunction()
        +GetForegroundDrawFunction()
    }

    Pattern ..> LayoutAlgorithm : 创建
    Pattern ..> NodePaintMethod : 创建
```

**设计意图：**

- **开闭原则**：新组件 = 新 Pattern 子类 + 对应 LayoutAlgorithm + NodePaintMethod，无需修改管线代码。
- **布局/绘制分离**：`LayoutAlgorithm` 只做测量/布局（在 FlushLayoutTask 阶段调用），`NodePaintMethod` 只做绘制（在 FlushRenderTask 阶段调用）。
- **增量响应**：`OnModifyDone()` 响应属性变化；`OnDirtyLayoutWrapperSwap()` 在布局完成后决定是否需要重绘。

代表性 Pattern 子类（90+ 种，完整清单见 [Appendix C](../LogicalViewAppendix/C-ng-pattern-inventory.md)）：

| 类别 | 代表 Pattern |
|------|-------------|
| 容器 | `FlexPattern`, `ListPattern`, `GridPattern`, `ScrollPattern`, `TabsPattern` |
| 显示 | `TextPattern`, `ImagePattern`, `RichEditorPattern` |
| 输入 | `ButtonPattern`, `TextFieldPattern`, `CheckboxPattern`, `SliderPattern` |
| 导航 | `NavigationPattern`, `SwiperPattern` |
| 叠加 | `DialogPattern`, `OverlayPattern`, `MenuPattern` |

### 2.3 管线与任务调度

#### PipelineContext — 帧调度核心

`PipelineContext`（命名空间 `Keels::Ace::NG`）是管线的中央协调器，持有 UI 根节点和一系列 Manager：

| 持有的 Manager | 职责 |
|---------------|------|
| `UITaskScheduler` | 脏节点管理与任务刷新 |
| `StageManager` | 页面栈管理 |
| `OverlayManager` | 浮层/弹窗管理 |
| `DragDropManager` | 拖拽全局状态 |
| `FocusManager` | 焦点链管理 |
| `SafeAreaManager` | 安全区域 |
| `NavigationManager` | 导航路由 |
| `SelectOverlayManager` | 选择框 |
| `FrameRateManager` | 帧率策略 |
| `RecycleManager` | 节点回收复用 |

#### UITaskScheduler — 脏节点管理

`UITaskScheduler` 维护两组脏节点列表，按优先级调度刷新：

| 方法 | 语义 |
|------|------|
| `AddDirtyLayoutNode(node, priority)` | 将需要重新布局的节点加入脏列表 |
| `AddDirtyRenderNode(node, priority)` | 将需要重绘的节点加入脏列表 |
| `FlushLayoutTask()` | 按优先级遍历脏布局节点，执行 Measure + Layout |
| `FlushRenderTask()` | 按优先级遍历脏渲染节点，同步属性到 RSNode |
| `FlushPredictTask()` | 预测性任务（空闲时间利用） |
| `FlushAfterLayoutTask()` | 布局后钩子 |
| `FlushAfterRenderTask()` | 渲染后钩子 |
| `ExpandSafeArea()` | 安全区域扩展计算 |

任务线程模型：`PLATFORM_TASK(0)`, `MAIN_TASK(1)`, `BACKGROUND_TASK(2)`, `UNDEFINED_TASK(4)`。

#### 脏标记驱动机制

```mermaid
graph LR
    Change["属性变更<br/>(用户代码 / 动画推进)"] --> Mark["FrameNode.MarkDirtyNode(type)"]
    Mark -->|MEASURE| DL["dirtyLayoutNodes<br/>(需重新测量)"]
    Mark -->|LAYOUT| DL
    Mark -->|RENDER| DR["dirtyRenderNodes<br/>(只需重绘)"]
    DL -->|FlushLayoutTask| CalcGeo["Measure + Layout<br/>→ 更新 GeometryNode"]
    CalcGeo -->|布局变化导致需重绘| DR
    DR -->|FlushRenderTask| Sync["SyncGeometryProperties<br/>→ 更新 RSNode"]
```

三种脏标记：

- **MEASURE**：节点尺寸约束变化，需重新测量自身及子树
- **LAYOUT**：子元素摆放位置需重算（尺寸未变但位置变了）
- **RENDER**：视觉属性变化（颜色/透明度/变换），无需重排，只需同步到 RSNode

---

## 3. 关键工作流

### 3.1 完整帧管线时序

```mermaid
sequenceDiagram
    participant VS as VSync Signal
    participant PC as PipelineContext
    participant ANIM as AnimationScheduler
    participant TS as UITaskScheduler
    participant FN as FrameNode Tree
    participant LA as LayoutAlgorithm
    participant RC as RenderContext
    participant RSN as RSNode (graphic)

    VS->>PC: FlushVsync(timestamp)
    PC->>ANIM: FlushAnimation(timestamp)
    Note over ANIM: 推进活跃动画<br/>更新属性值 → MarkDirtyNode

    PC->>PC: FlushBuild()
    Note over PC: 执行延迟构建<br/>(lazy build / if-else 分支构建)

    PC->>TS: FlushLayoutTask()
    loop 按优先级遍历 dirtyLayoutNodes
        TS->>FN: LayoutAlgorithm.Measure(wrapper)
        Note over FN: 自顶向下约束传递<br/>计算节点理想尺寸
        TS->>FN: LayoutAlgorithm.Layout(wrapper)
        Note over FN: 计算子节点偏移<br/>结果写入 GeometryNode
    end

    PC->>TS: FlushRenderTask()
    loop 按优先级遍历 dirtyRenderNodes
        TS->>RC: SyncGeometryProperties(geometryNode)
        RC->>RSN: 更新 RSNode bounds/transform/alpha
        TS->>FN: NodePaintMethod.GetContentDrawFunction()
        RC->>RSN: 附加绘制命令 (RSModifier)
    end

    RSN-->>VS: 提交到 Render Service
```

### 3.2 手势冲突仲裁

```mermaid
classDiagram
    class GestureRecognizer {
        <<abstract>>
        #state : Ready → Detecting → Accepted / Rejected
        +HandleEvent(touchEvent)
        +AcceptGesture()
        +RejectGesture()
    }

    class GestureReferee {
        <<仲裁器>>
        +AddGestureRecognizer(nodeId, recognizer)
        +HandleAcceptDisposal(recognizer)
        +HandleRejectDisposal(recognizer)
    }

    class GestureEventHub {
        +AddGesture(gesture)
        +ProcessTouchEvent(event)
    }

    GestureRecognizer <|-- ClickRecognizer
    GestureRecognizer <|-- PanRecognizer
    GestureRecognizer <|-- LongPressRecognizer
    GestureRecognizer <|-- PinchRecognizer
    GestureRecognizer <|-- RotationRecognizer
    GestureRecognizer <|-- SwipeRecognizer

    GestureReferee o-- GestureRecognizer : 仲裁
    GestureEventHub o-- GestureRecognizer : 持有
```

**仲裁流程：** 当多个 `GestureRecognizer` 同时接收触摸序列时，各自从 Ready → Detecting 推进；`GestureReferee` 按优先级和排他性规则决定哪些 Accept、哪些 Reject。被 Accept 的识别器持续接收后续事件，被 Reject 的停止处理。

### 3.3 动画系统

动画在帧管线的最早阶段执行（FlushAnimation），推进链路：

```
VSync → PipelineContext.FlushAnimation(timestamp)
     → AnimationScheduler.OnFrame()
     → 更新目标属性值
     → MarkDirtyNode(RENDER)
     → FlushRenderTask 中同步到 RSNode
```

关键类型：

| 类型 | 职责 |
|------|------|
| `SpringAnimation` | 弹簧物理动画 |
| `CurveAnimation` | 基于曲线的补间动画 |
| `AnimationProxy` | 属性动画代理，连接动画值到目标属性 |
| `ImplicitAnimationOption` | 隐式动画参数（duration/curve/delay） |

---

## 4. 内部子模块关系

```mermaid
graph TD
    subgraph bridge["bridge"]
        CJF["cj_frontend<br/>(CJ FFI 入口)"]
        DF["declarative_frontend<br/>(NAPI 入口)"]
        PF["plugin_frontend<br/>(插件入口)"]
    end

    subgraph core["core"]
        PIPE["pipeline_ng<br/>(PipelineContext<br/>UITaskScheduler)"]
        COMP["components_ng<br/>(FrameNode · Pattern<br/>LayoutAlgorithm)"]
        ANIM_M["animation<br/>(AnimationScheduler<br/>Spring/Curve)"]
        EVT["event/gestures<br/>(GestureReferee<br/>Recognizers)"]
        ACC["accessibility<br/>focus"]
        IMG_M["image · text<br/>svg · syntax"]
    end

    subgraph base_mod["base"]
        ACE["AceType / RefBase"]
        GEO["geometry"]
        THR["thread<br/>(TaskExecutor)"]
        RES["resource · log<br/>i18n · perf"]
    end

    subgraph adapter["adapter (OSAL)"]
        AND["android"]
        IOS["ios"]
        OH["ohos_keels"]
        PRE["preview"]
    end

    CJF --> PIPE
    DF --> PIPE
    PF --> PIPE

    PIPE --> COMP
    PIPE --> ANIM_M
    PIPE --> EVT
    COMP --> ACC
    COMP --> IMG_M

    COMP --> ACE
    COMP --> GEO
    PIPE --> THR
    ANIM_M --> THR
    EVT --> GEO

    AND --> THR
    IOS --> THR
    OH --> THR
    PRE --> THR

    COMP -.->|RenderContext 桥接| G2D_EXT["graphic::graphic_2d<br/>(RSNode)"]
```

**关键协作链路：**

1. 前端 DSL 经 bridge 转为引擎指令进入 `pipeline_ng`
2. `components_ng` 维护节点树与 Pattern 行为，属性变化通过脏标记反馈给管线
3. 布局（LayoutAlgorithm）、绘制（NodePaintMethod）、动画（AnimationScheduler）在管线内按阶段编排
4. `PipelineContext + UITaskScheduler` 统一调度，`TaskExecutor`（base/thread）处理跨线程任务
5. `RenderContext` 是 core 到 graphic 的唯一出口，将属性/几何变化同步到 `RSNode`
6. adapter 为每个平台提供窗口、输入、IME、无障碍等系统能力封装

---

## 5. 外部接口

### 5.1 对外暴露的接口

| 接口类别 | 关键类型/入口 | 头文件/目录位置 |
|----------|-------------|---------------|
| CJ FFI 绑定 | `ArkUI_NativeNode*` 系列函数 | `foundation/arkui/interfaces/cj_ffi/` |
| NAPI 绑定 | Component registration macros, `napi_create_*` | `foundation/arkui/interfaces/napi/` |
| UIContent 入口 | `UIContent::Create()`, `UIContent::Initialize()` | `foundation/appframework/arkui/uicontent/ui_content.h` |
| 容器作用域 | `ContainerScope`, `ContainerScopeAPI` | `foundation/arkui/interfaces/inner_api/ace/` |
| 声明式组件注册 | 各组件 Pattern 静态注册宏 | `…/core/components_ng/pattern/*/` |
| Inner API | `UIContent`, `FormRender` 等跨模块接口 | `foundation/arkui/interfaces/inner_api/` |

### 5.2 主要外部依赖

| 外部模块 | ArkUI 使用什么 | 使用位置 |
|----------|--------------|---------|
| `graphic::graphic_2d` | `RSNode`, `RSCanvasNode`, `RSModifier`, `Drawing::Canvas` | `core/components_ng/render/`, `RosenRenderContext` |
| `graphic::graphic_surface` | `Surface`, `NativeWindow` | `adapter/*/window/` |
| `multimedia::image_framework` | `PixelMap`, `ImageSource` | `core/image/`, `core/components_ng/image/` |
| `multimodalinput::input` | `PointerEvent`, `KeyEvent` | `core/event/`, `adapter/*/entrance/` |
| `distributeddatamgr::udmf` | `UnifiedData`, `UDType` | `core/event/`（拖拽/剪贴板） |
| `utils::c_utils` | `RefBase`, `Parcel` | `base/` 全局 |
| `utils::hilog` | `HiLog` | `base/log/` |

---

## 6. 命名空间

本子系统的 C++ 代码主要在以下命名空间中：

- `Keels::Ace::NG` — Pipeline NG 管线、Components NG 组件模型
- `Keels::Ace` — 基础类型、旧管线兼容层
- `Keels::Ace::Platform` — 平台适配相关类型
