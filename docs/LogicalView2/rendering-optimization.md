# 渲染优化算法 (Rendering Optimization Algorithms)

> **上游文档**：[L1 graphic.md §2.6 RSDirtyRegionManager](../LogicalView1/graphic.md) 和 [L1 arkui.md §3.1 帧管线时序](../LogicalView1/arkui.md) 描述了渲染管线架构；本文档深入优化算法的计算逻辑。
>
> **关键源码路径**：
> - `foundation/graphic/graphic_2d/rosen/modules/render_service_base/include/pipeline/`
> - `foundation/graphic/graphic_2d/rosen/modules/2d_graphics/src/drawing/recording/`
> - `foundation/graphic/graphic_2d/rosen/modules/render_service_base/src/property/`
> - `foundation/graphic/graphic_2d/rosen/modules/graphics_effect/`

---

## 1. 概述 (Overview)

CJMP 引擎的渲染优化贯穿六阶段管线（Build → Layout → Paint → AnimationClosure → Modifier → Display），核心目标是**最小化每帧 GPU 工作量**。本文档覆盖四个关键优化算法：

| 优化 | 作用阶段 | 效果 |
|------|---------|------|
| 脏区域合并 | Paint 前判断 | 跳过未变化区域的绘制 |
| 批量绘制命令 | Paint 阶段 | 减少 Canvas 状态切换和 GPU draw call |
| 图层属性省略 | Paint 阶段 | 避免不必要的 Canvas Save/Restore |
| Kawase 模糊 | 特效绘制 | 高效实现大半径高斯模糊近似 |

---

## 2. 脏区域跟踪与合并 (Dirty Region Tracking & Merge)

### 问题定义

每帧只有部分 UI 发生变化。全屏重绘浪费 GPU 算力。需要精确追踪变化区域（脏区域），仅重绘这些区域。

### 脏区域分类

引擎将脏区域分为 9 种类型，按语义分类追踪：

| 类型 | 语义 |
|------|------|
| `UPDATE_DIRTY_REGION` | UI 属性变更 |
| `OVERLAY_RECT` | 覆盖层（弹窗等） |
| `FILTER_RECT` | 滤镜效果影响区域 |
| `SHADOW_RECT` | 阴影区域 |
| `CANVAS_NODE_SKIP_RECT` | 画布节点跳过区域 |
| `FORCE_REDRAW_RECT` | 强制重绘 |
| `DRAG_RECT` | 拖拽操作 |
| `ROTATE_RECT` | 旋转变换 |
| `ARKTS_CARD_DISMISS_RECT` | ArkTS 卡片消失 |

### 合并算法

```mermaid
flowchart TD
    S["开始: MergeDirtyRegions"] --> A["收集所有 9 类脏区域<br/>→ allDirtyRects[]"]
    A --> B["初始化 merged[] = false"]
    B --> C["对每个未合并的 rect[i]"]
    C --> D["currentRect = rect[i]"]
    D --> E{"遍历 rect[j>i]:<br/>currentRect ∩ rect[j] ≠ ∅?"}
    E -->|"是"| F["currentRect = Union(currentRect, rect[j])<br/>标记 merged[j] = true"]
    F --> E
    E -->|"全部检查完"| G["输出 currentRect 到 mergedRects"]
    G --> C
    C -->|"所有 rect 处理完"| H["去除被包含的小矩形<br/>→ finalDirtyRegions"]
    H --> I["结束"]
```

```
FUNCTION MergeDirtyRegions():
    allRects = 收集所有 9 类脏区域
    merged = [false] × len(allRects)
    mergedRects = []

    对 i = 0 到 len(allRects)-1:
        若 merged[i]: 跳过
        current = allRects[i]
        
        // 迭代合并：重复扫描直到无新交集
        REPEAT:
            hasIntersection = false
            对 j = i+1 到 len(allRects)-1:
                若 merged[j]: 跳过
                若 current.Intersect(allRects[j]):
                    current = Union(current, allRects[j])
                    merged[j] = true
                    hasIntersection = true
        UNTIL NOT hasIntersection
        
        mergedRects.append(current)

    // 后处理：去除被完全包含的矩形
    finalDirtyRegions = []
    对每个 rect in mergedRects:
        若 不存在 other ≠ rect 使得 other.Contains(rect):
            finalDirtyRegions.append(rect)
```

### 渲染跳过决策

```
FUNCTION ShouldSkipRender(nodeBounds):
    对每个 dirtyRect in finalDirtyRegions:
        若 nodeBounds.Intersect(dirtyRect):
            返回 false  // 需要渲染
    返回 true  // 可以跳过
```

### 复杂度

- **合并**：最坏 $O(N^2)$（N = 总脏矩形数），但实践中每帧脏区域 < 20，开销可控
- **跳过判断**：$O(D)$ per node（D = 合并后脏区域数，通常 < 5）

---

## 3. 批量绘制命令优化 (Batch Draw Command Optimization)

### 问题定义

多个绘制操作可能频繁切换 Canvas 状态（裁剪区、变换矩阵）。将空间相邻的绘制命令分组执行，可减少状态切换开销。

### 算法描述

```mermaid
flowchart TD
    A["收集 DrawOpItem 列表"] --> B["尝试合并相邻同类命令<br/>(CanMergeWith 检查)"]
    B --> C["提取每个命令的 bounds"]
    C --> D["MergeDrawAreas:<br/>合并相邻/相交区域"]
    D --> E["按合并区域分组"]
    E --> F["对每个区域:<br/>Save → ClipRect → 执行组内命令 → Restore"]
```

#### 添加时合并

```
FUNCTION AddDrawCommand(newCmd):
    commands.append(newCmd)
    若 commands.size > 1:
        lastCmd = commands[-2]
        若 lastCmd.type == newCmd.type AND lastCmd.CanMergeWith(newCmd):
            lastCmd.MergeWith(newCmd)
            commands.removeLast()  // 合并后移除冗余
```

#### 区域合并

```
FUNCTION MergeDrawAreas(areas[]):
    merged = [false] × len(areas)
    result = []

    对 i = 0 到 len(areas)-1:
        若 merged[i]: 跳过
        current = areas[i]
        
        REPEAT:
            mergedAny = false
            对 j = i+1 到 len(areas)-1:
                若 merged[j]: 跳过
                若 IsAdjacentOrIntersecting(current, areas[j]):
                    current = Union(current, areas[j])
                    merged[j] = true
                    mergedAny = true
        UNTIL NOT mergedAny
        
        result.append(current)
    返回 result

FUNCTION IsAdjacentOrIntersecting(a, b):
    expandedA = a.Inflate(1px, 1px)  // 扩展 1 像素检查相邻
    返回 expandedA.Intersect(b)
```

**1px 扩展检查**：两个矩形相邻但不相交（间距 ≤ 1px）时也合并，避免为单像素间隙多切换一次 Canvas 状态。

### 复杂度

- **命令合并**：顺序扫描 $O(N)$
- **区域合并**：最坏 $O(N^2)$，实践中同一帧命令数有限

---

## 4. 图层属性保存/恢复省略 (Layer Save/Restore Elision)

### 问题定义

绘制管线中每个节点默认执行 `Canvas.Save()` → 设置属性 → 绘制 → `Canvas.Restore()`。当节点没有需要隔离的属性变化时，Save/Restore 对是冗余开销。

### 算法描述

`OptimizeBoundsSaveRestore` 通过位标志检测哪些节点真正需要 Save/Restore：

```mermaid
flowchart TD
    A["扫描节点 DrawableVec"] --> B{"节点有 clip/alpha/transform<br/>等需要隔离的属性?"}
    B -->|"有"| C["保留 SaveRestore 操作"]
    B -->|"无"| D["移除冗余 SaveRestore<br/>→ drawableVec 中置空"]
    C --> E["继续下一节点"]
    D --> E
```

```
FUNCTION OptimizeBoundsSaveRestore(content, drawableVec, flags):
    needsSave = false

    若 flags 包含 HAS_CLIP:          needsSave = true
    若 flags 包含 HAS_ALPHA (< 1.0):  needsSave = true
    若 flags 包含 HAS_TRANSFORM:       needsSave = true
    若 flags 包含 HAS_FILTER:          needsSave = true

    若 NOT needsSave:
        drawableVec[SAVE_SLOT] = null   // 省略 Save
        drawableVec[RESTORE_SLOT] = null // 省略 Restore
```

### 效果

对于纯文本节点、纯色背景等无变换无裁剪的叶子节点（占 UI 树多数），每个节点省去一对 Save/Restore 调用。

---

## 5. Kawase 模糊管线 (Kawase Blur Pipeline)

### 问题定义

高斯模糊计算复杂度与半径成正比 $O(r^2)$，对大半径（如 20px+）的背景模糊不可接受。Kawase 算法用多次小核降采样-上采样近似高斯模糊，复杂度与半径无关。

### 算法描述

```mermaid
flowchart LR
    A["原始图像"] --> B["Downsample Pass 1<br/>½ 分辨率"]
    B --> C["Downsample Pass 2<br/>¼ 分辨率"]
    C --> D["Downsample Pass N<br/>..."]
    D --> E["Upsample Pass N<br/>..."]
    E --> F["Upsample Pass 2<br/>½ 分辨率"]
    F --> G["Upsample Pass 1<br/>原始分辨率"]
    G --> H["输出模糊图像"]
```

```
输入: sourceImage, radius, sigma

// 1. 计算 pass 数量（基于半径）
passes = ceil(log2(radius))
offset = sigma × 0.5

// 2. 降采样 (Downsample)
current = sourceImage
对 i = 0 到 passes-1:
    current = DownsampleWithOffset(current, offset)
    // 每次分辨率减半，使用偏移采样实现模糊

// 3. 上采样 (Upsample)
对 i = passes-1 到 0:
    current = UpsampleWithOffset(current, offset)
    // 每次分辨率翻倍，叠加模糊效果

返回 current
```

**关键性质**：
- 每个 pass 的着色器只采样 4 个邻近像素（固定开销），不随 radius 增长
- 总 pass 数 = $O(\log r)$，总复杂度 = $O(W \times H \times \log r)$（远优于直接高斯的 $O(W \times H \times r^2)$）
- 引擎通过 `GEKawaseBlurShaderFilter` 实现，参数 `radius` 和 `sigma` 控制模糊强度

---

## 6. 参考 (References)

- **L1 上游**：[graphic.md §2.6 RSDirtyRegionManager](../LogicalView1/graphic.md)、[graphic.md §3 端到端渲染数据流](../LogicalView1/graphic.md)
- **源码**：
  - `foundation/graphic/graphic_2d/rosen/modules/render_service_base/include/pipeline/rs_dirty_region_manager.h`
  - `foundation/graphic/graphic_2d/rosen/modules/2d_graphics/src/drawing/recording/draw_cmd_list.h`
  - `foundation/graphic/graphic_2d/rosen/modules/render_service_base/src/property/rs_property_drawable.cpp`
  - `foundation/graphic/graphic_2d/rosen/modules/graphics_effect/src/ge_kawase_blur_shader_filter.cpp`
- **外部参考**：
  - Kawase, M. (2003). "Frame Buffer Postprocessing Effects in DOUBLE-S.T.E.A.L" — GDC 2003
