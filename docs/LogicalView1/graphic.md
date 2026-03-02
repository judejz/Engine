# graphic — 图形与渲染

> 返回 [L1 索引](README.md) · 上级 [L0 总览](../LogicalView0.md) · 模块速查 [Appendix A](../LogicalViewAppendix/A-module-reference.md)

---

## 1. 内部逻辑视图

```mermaid
graph TD
    subgraph G2D["graphic::graphic_2d"]
        RSC["render_service_client<br/>(RSNode / RSTransaction)"]
        RSB["render_service_base<br/>(RSRenderNode / 渲染管线)"]
        DG["2d_graphics<br/>(Drawing::Canvas / Pen / Brush / Path)"]
        TXG["texgine<br/>(字体解析 / 排版)"]
        T2D["2d_engine::rosen_text<br/>(文本布局渲染)"]
        CMP["composer / vsync"]
        EFF["graphics_effect<br/>(Kawase / 水波纹 / 渐变模糊)"]
        PLT["platform<br/>(EventHandler / IPC)"]
        TRC["render_frame_trace"]
        PRF["render_service_profiler"]
        HGM["hyper_graphic_manager<br/>(高刷新率)"]
    end

    subgraph GS["graphic::graphic_surface"]
        SURF["surface<br/>(Producer / Consumer)"]
        FENCE["sync_fence"]
        BH["buffer_handle"]
        FR["frame_report"]
    end

    RSC --> RSB
    RSB --> DG
    DG --> TXG
    TXG --> T2D
    CMP --> RSB
    EFF --> DG
    PLT --> RSB
    TRC --> RSB
    PRF --> RSB
    HGM --> CMP

    RSB --> SURF
    SURF --> FENCE
    SURF --> BH
    SURF --> FR
```

---

## 2. 核心数据结构

### 2.1 双树渲染架构

graphic 子系统的核心设计是**客户端/服务端双树架构**：

- **客户端树**（`RSNode` 族）：运行在 UI 线程（应用进程），是 ArkUI 直接操作的对象
- **服务端树**（`RSRenderNode` 族）：运行在 Render Service 线程/进程，执行实际渲染
- **通信机制**：客户端通过 `RSTransaction` 将变更命令打包提交给服务端

```mermaid
graph LR
    subgraph UI_THREAD["UI 线程 (应用进程)"]
        RSN["RSNode Tree<br/>(RSCanvasNode, RSSurfaceNode...)"]
        TX["RSTransaction<br/>(命令打包)"]
    end

    subgraph RS_THREAD["Render Service (独立线程/进程)"]
        RSRN["RSRenderNode Tree<br/>(RSCanvasRenderNode, RSSurfaceRenderNode...)"]
        PIPE["渲染管线<br/>(Prepare → Process → Draw)"]
    end

    RSN -->|属性变更打包| TX
    TX -->|"Commit()"| RSRN
    RSRN --> PIPE
```

### 2.2 客户端节点体系（RSNode 族）

`RSNode` 是 ArkUI 侧操作渲染树的代理对象。与 ArkUI 的 `RefBase` 体系不同，RSNode 使用 `std::shared_ptr` 管理生命周期。

```mermaid
classDiagram
    class RSNode {
        <<客户端渲染节点基类>>
        +AddChild(child, index)
        +RemoveChild(child)
        +ClearChildren()
        +RemoveFromTree()
        +SetBounds(x, y, w, h)
        +SetAlpha(alpha)
        +SetTranslate(x, y, z)
        +SetRotation(quaternion)
        +SetScale(x, y)
        +AddModifier(modifier)
        +RemoveModifier(modifier)
        +Animate()
        +IsInstanceOf~T~() bool
    }

    class RSCanvasNode {
        <<可录制绘制命令>>
        +Create() RSCanvasNode
        +BeginRecording(w, h) Canvas
        +FinishRecording()
        +DrawOnNode(type, drawFunc)
    }

    class RSSurfaceNode {
        <<独立合成层>>
        +GetSurface() Surface
        +SetBoundsChangedCallback()
    }

    class RSRootNode {
        <<渲染树根>>
        +AttachToSurface(surface)
    }

    class RSDisplayNode {
        <<显示屏节点>>
        +GetScreenRotation()
    }

    class RSProxyNode {
        <<跨进程代理>>
    }

    class RSEffectNode {
        <<特效节点>>
    }

    RSNode <|-- RSCanvasNode
    RSNode <|-- RSSurfaceNode
    RSNode <|-- RSRootNode
    RSNode <|-- RSDisplayNode
    RSNode <|-- RSProxyNode
    RSNode <|-- RSEffectNode
```

**各类型职责：**

| 类型 | 职责 | 典型使用者 |
|------|------|-----------|
| `RSNode` | 渲染节点基类，坐标变换、透明度、裁剪等基础属性 | 所有可渲染实体的基类 |
| `RSCanvasNode` | 可录制绘制命令的画布节点 | ArkUI 的 `FrameNode.RenderContext` 默认持有的渲染节点 |
| `RSSurfaceNode` | 拥有独立 Surface 的合成层节点 | 视频/WebView/独立合成窗口 |
| `RSRootNode` | 渲染树根节点，绑定窗口 Surface | 窗口初始化 |
| `RSDisplayNode` | 代表物理显示屏 | 显示管理 |
| `RSProxyNode` | 跨进程渲染节点代理 | 跨进程 UI 嵌入 |
| `RSEffectNode` | 特效容器节点 | 模糊/阴影等全局特效 |

### 2.3 RSModifier 与 RSTransaction

```mermaid
classDiagram
    class RSModifier {
        <<属性修饰器>>
        +Apply(node)
        +Update(value)
    }

    class RSAnimatableProperty {
        <<可动画化属性>>
        +Set(value)
        +Get() value
    }

    class RSTransaction {
        <<渲染事务>>
        +Begin()
        +Commit()
        +FlushImplicitTransaction()
    }

    RSModifier o-- RSAnimatableProperty : 绑定
    RSModifier --> RSTransaction : 变更打包
    RSNode o-- RSModifier : 挂载
```

- **RSModifier**：封装可动画化的属性变更，附加到 RSNode 上。ArkUI 中的 `RosenRenderContext` 通过 Modifier 将属性变化（背景色、边框、阴影等）同步到 RSNode。
- **RSTransaction**：在帧内批量收集属性变更命令，`Commit()` 后原子提交给服务端。

### 2.4 ArkUI 到 Graphic 的桥接

这是两个子系统的核心衔接点，通过 `RenderContext`（ArkUI 侧）桥接到 `RSNode`（graphic 侧）：

```mermaid
graph LR
    subgraph ArkUI
        FN["FrameNode"]
        RC["RenderContext<br/>(RosenRenderContext 实现)"]
    end

    subgraph Graphic
        RSN["RSCanvasNode"]
        RSMOD["RSModifier"]
        RSP["RSProperty<br/>(Bounds · Alpha · Transform<br/>BackgroundColor · Shadow...)"]
    end

    FN --> RC
    RC -->|"GetRSNode()"| RSN
    RC -->|"SyncGeometryProperties()"| RSP
    RC -->|"添加 Modifier"| RSMOD
    RSN --> RSP
    RSN --> RSMOD
```

桥接操作映射：

| RenderContext 方法 | 对应 RSNode 操作 |
|-------------------|-----------------|
| `SyncGeometryProperties(geometryNode)` | 将 frame rect 写入 RSNode bounds |
| `UpdateBackgroundColor(color)` | 设置背景色属性 |
| `UpdateOpacity(alpha)` | 设置 alpha 属性 |
| `UpdateTransformMatrix(matrix)` | 设置变换矩阵 |
| Content 绘制 | 通过 RSModifier 附加 DrawCmdList |

### 2.5 服务端渲染节点体系（RSRenderNode 族）

服务端独立维护完整的 `RSRenderNode` 树，与客户端 RSNode 一一对应但独立管理。同样使用 `std::shared_ptr`。

```mermaid
classDiagram
    class RSRenderNode {
        <<服务端渲染节点基类>>
        +QuickPrepare(visitor)
        +Prepare(visitor)
        +Process(visitor)
        +CollectSurface()
        +IsDirty() bool
        +IsSubTreeDirty() bool
        +IsContentDirty() bool
    }

    class RSCanvasRenderNode {
        <<画布渲染>>
        +ProcessRenderContents(canvas)
    }

    class RSSurfaceRenderNode {
        <<Surface 渲染>>
        +GetDstRect() RectI
    }

    class RSDisplayRenderNode {
        <<显示屏渲染>>
    }

    class RSEffectRenderNode {
        <<特效渲染>>
    }

    RSRenderNode <|-- RSCanvasRenderNode
    RSRenderNode <|-- RSSurfaceRenderNode
    RSRenderNode <|-- RSDisplayRenderNode
    RSRenderNode <|-- RSEffectRenderNode
```

服务端渲染管线三阶段：

| 阶段 | 方法 | 语义 |
|------|------|------|
| **QuickPrepare** | `QuickPrepare(visitor)` | 快速预处理，跳过不变节点 |
| **Prepare** | `Prepare(visitor)` | 计算脏区、可见性、裁剪区域 |
| **Process** | `Process(visitor)` | 执行绘制命令、合成输出 |

### 2.6 RSDirtyRegionManager

增量渲染的核心——只重绘变化的区域：

| 脏区类型 | 含义 |
|---------|------|
| `UPDATE_DIRTY_REGION` | 属性变更导致的脏区 |
| `OVERLAY_RECT` | 浮层覆盖区域 |
| `FILTER_RECT` | 滤镜影响区域 |
| `SHADOW_RECT` | 阴影影响区域 |
| `PREPARE_CLIP_RECT` | 准备阶段裁剪区域 |
| `REMOVE_CHILD_RECT` | 子节点移除的脏区 |

关键方法：`MergeDirtyRect()`、`IntersectDirtyRect()`、`ClipDirtyRectWithinSurface()`。脏区按 32 像素对齐（`ALIGNED_BITS = 32`）。

### 2.7 2D 绘图 API（Drawing 命名空间）

`Drawing::Canvas` 是所有绘制命令的入口，提供与 Skia 对标的 2D 绘图能力：

```mermaid
classDiagram
    class Canvas {
        <<绘制命令入口>>
        +DrawRect() +DrawRoundRect()
        +DrawCircle() +DrawPath()
        +DrawImage() +DrawTextBlob()
        +Save() +Restore()
        +ClipRect() +Concat(matrix)
        +AttachPen() +AttachBrush()
        +DetachPen() +DetachBrush()
    }

    class Pen {
        <<描边样式>>
        +SetColor() +SetWidth()
        +SetAntiAlias()
        +SetCapStyle() +SetJoinStyle()
    }

    class Brush {
        <<填充样式>>
        +SetColor()
        +SetShaderEffect()
        +SetAntiAlias()
    }

    class Path {
        <<路径定义>>
        +MoveTo() +LineTo()
        +QuadTo() +CubicTo()
        +ArcTo() +Close()
    }

    Canvas ..> Pen : 描边
    Canvas ..> Brush : 填充
    Canvas ..> Path : 路径绘制
```

---

## 3. 关键工作流：端到端渲染数据流

```mermaid
graph TD
    subgraph APP["UI 线程 (应用进程)"]
        FN["FrameNode 属性变更"]
        RC["RosenRenderContext"]
        RSN["RSCanvasNode (客户端)"]
        TX["RSTransaction 打包命令"]
    end

    subgraph RS["Render Service"]
        CMD["Command 解析与应用"]
        RSRN["RSCanvasRenderNode (服务端)"]
        DIRTY["RSDirtyRegionManager<br/>脏区计算"]
        CULL["遮挡剔除"]
        DRAW["DrawCmdList.Playback()<br/>→ Skia → GPU"]
    end

    subgraph DISP["显示链路"]
        COMP["Composer 合成"]
        SURFBUF["Surface Buffer + Sync Fence"]
    end

    FN -->|"MarkDirtyNode(RENDER)"| RC
    RC -->|"SyncGeometryProperties / UpdateXXX"| RSN
    RSN -->|"AddCommand"| TX
    TX -->|"Commit()"| CMD
    CMD -->|"应用到"| RSRN
    RSRN --> DIRTY
    DIRTY --> CULL
    CULL --> DRAW
    DRAW --> SURFBUF
    SURFBUF --> COMP
    COMP -->|"VSync 循环"| FN
```

---

## 4. 内部子模块关系

```mermaid
graph TD
    subgraph client["render_service_client"]
        RSN2["RSNode 族"]
        RST["RSTransaction"]
        RSMOD2["RSModifier"]
    end

    subgraph base["render_service_base"]
        RSRN2["RSRenderNode 族"]
        CMDSYS["Command System"]
        DRMGR["RSDirtyRegionManager"]
        VISITOR["RSRenderVisitor<br/>(Prepare → Process)"]
    end

    subgraph drawing["2d_graphics"]
        CVS["Drawing::Canvas"]
        PEN_B["Pen / Brush / Path"]
        DIMG["Drawing::Image"]
    end

    subgraph text["texgine + rosen_text"]
        FONT["FontParser"]
        TYPO["Typography"]
        TXTL["TextLayout"]
    end

    subgraph effect["graphics_effect"]
        KAWASE["KawaseBlur"]
        RIPPLE["WaterRipple / GradientBlur"]
    end

    subgraph surface["graphic_surface"]
        PROD["BufferQueue Producer"]
        CONS["BufferQueue Consumer"]
        SFENCE["SyncFence"]
    end

    RSN2 -->|打包| RST
    RST -->|提交| CMDSYS
    CMDSYS -->|应用| RSRN2
    RSRN2 --> VISITOR
    VISITOR --> DRMGR
    VISITOR --> CVS
    CVS --> PEN_B
    CVS --> DIMG
    RSRN2 --> FONT
    FONT --> TYPO
    TYPO --> TXTL
    VISITOR --> KAWASE
    VISITOR --> RIPPLE
    VISITOR --> PROD
    PROD --> SFENCE
    CONS --> SFENCE

    composer["composer / vsync"] --> VISITOR
    HGM2["hyper_graphic_manager"] --> composer
```

---

## 5. 外部接口

### 5.1 对外暴露的接口

| 接口类别 | 关键类型 | 头文件/目录位置 |
|----------|---------|---------------|
| 客户端渲染节点 | `RSNode`, `RSCanvasNode`, `RSSurfaceNode`, `RSRootNode`, `RSDisplayNode`, `RSProxyNode`, `RSEffectNode` | `graphic_2d/rosen/modules/render_service_client/core/ui/` |
| 属性与修饰器 | `RSModifier`, `RSProperty`, `RSAnimatableProperty` | `graphic_2d/rosen/modules/render_service_client/core/modifier/` |
| 事务提交 | `RSTransaction` | `graphic_2d/rosen/modules/render_service_client/core/transaction/` |
| UI 管理器 | `RSUIDirector`, `RSFrameRateLinker`, `RSFrameRatePolicy` | `graphic_2d/rosen/modules/render_service_client/core/ui/` |
| 2D 绘图 | `Drawing::Canvas`, `Pen`, `Brush`, `Path`, `Image`, `TextBlob` | `graphic_2d/rosen/modules/2d_graphics/include/draw/` |
| 文本排版 | `Typography`, `TypographyCreate`, `FontCollection` | `graphic_2d/rosen/modules/2d_engine/rosen_text/export/` |
| Surface/Buffer | `Surface`, `SurfaceBuffer`, `NativeWindow`, `SyncFence` | `graphic_surface/interfaces/inner_api/surface/`, `graphic_surface/interfaces/inner_api/common/` |
| 帧同步 | `VSyncReceiver`, `VSyncDistributor` | `graphic_2d/rosen/modules/composer/vsync/include/` |
| HDR | `RSHDRManager` | `graphic_2d/rosen/modules/render_service_client/core/ui/` |
| 纹理导出 | `RSTextureExport`, `RSSurfaceExtractor` | `graphic_2d/rosen/modules/render_service_client/core/ui/` |

### 5.2 主要外部依赖

| 外部模块 | 依赖内容 | 使用位置 |
|----------|---------|---------|
| `utils::c_utils` | `RefBase`, `Parcel`, `ThreadPool` | 全局 |
| `utils::hilog` | `HiLog` | 全局日志 |
| `multimedia::image_framework` | `PixelMap`（纹理上传） | `render_service_base/`, `2d_graphics/` |
| Skia（三方） | GPU 后端、路径/字体光栅化 | `2d_graphics/` 核心实现 |
| `libpng` / `libjpeg` | 图像格式编解码 | `2d_graphics/` |
| `icu` | Unicode 文本处理 | `texgine/` |

---

## 6. 命名空间

- `Keels::Rosen` — RSNode / RSRenderNode / RSTransaction / Drawing 全套
- `Keels::Rosen::Drawing` — 2D 绘图原语（Canvas/Pen/Brush/Path）

---

## 7. 深入文档 (Deep-Dive Docs)

| 主题 | 层级 | 文档 |
|------|------|------|
| GPU 抽象层架构（后端选择 / 资源生命周期 / 内存管理 / 构建开关） | L1 | [graphic-gpu-abstraction.md](graphic-gpu-abstraction.md) |
| 场景图生命周期与优化（节点生命周期 / 脏传播 / 剔除 / 脏区域） | L2 | [../LogicalView2/scene-graph-lifecycle.md](../LogicalView2/scene-graph-lifecycle.md) |
| 渲染优化算法（脏区域合并 / 批量绘制 / Kawase 模糊） | L2 | [../LogicalView2/rendering-optimization.md](../LogicalView2/rendering-optimization.md) |
