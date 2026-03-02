# 布局算法 (Layout Algorithms)

> **上游文档**：[L1 arkui.md §2.1 UI 节点树体系](../LogicalView1/arkui.md) 描述了 `LayoutAlgorithm` 在节点树中的位置；本文档深入其内部计算逻辑。
>
> **关键源码路径**：`foundation/arkui/ace_engine/frameworks/core/components_ng/layout/`

---

## 1. 概述 (Overview)

CJMP 引擎的布局系统负责将声明式 UI 描述转换为精确的像素坐标。整个布局采用**约束传播两遍遍历**模型：

1. **Measure 遍（自顶向下）**：父节点向子节点传递约束（最大/最小宽高），子节点计算期望尺寸
2. **Layout 遍（自顶向下）**：父节点确定子节点最终位置

每种容器组件实现特定的 `LayoutAlgorithm`，其中 **Flex** 和 **Grid** 是最复杂的两个。

```mermaid
flowchart TD
    A["Parent LayoutWrapper"] -->|"传递 LayoutConstraint<br/>(minSize, maxSize)"| B["Child.Measure()"]
    B -->|"返回 GeometryNode<br/>(desiredSize)"| A
    A -->|"计算最终 offset"| C["Child.Layout(offset)"]
    C --> D["递归处理子节点"]
```

---

## 2. Flex 布局算法 (Flex Layout Algorithm)

### 问题定义

给定一个容器（主轴方向、交叉轴方向、容器尺寸）和 N 个子项（各带 `flexGrow`、`flexShrink`、`flexBasis` 属性），确定每个子项在主轴上的最终尺寸和交叉轴上的位置。

算法基于 [CSS Flexbox 规范](https://www.w3.org/TR/css-flexbox-1/#layout-algorithm) 实现。

### 算法描述

```mermaid
flowchart TD
    S["开始: PerformLayout"] --> A["收集 FlexItem 列表"]
    A --> B["确定主轴/交叉轴方向"]
    B --> C["计算每项 flexBasis → baseSize"]
    C --> D["按 flex-wrap 切分为多行<br/>(flexLines)"]
    D --> E{"每行剩余空间 > 0?"}
    E -->|"是"| F["ProcessFlexGrow:<br/>按 flexGrow 比例分配剩余空间"]
    E -->|"否"| G["ProcessFlexShrink:<br/>按 flexShrink×flexBasis 加权收缩"]
    F --> H["AlignItems: 交叉轴对齐"]
    G --> H
    H --> I["PositionItems: 计算最终坐标"]
    I --> J["结束"]
```

#### 2.1 Flex Grow 分配

当一行中所有项目的 `baseSize` 之和小于容器主轴尺寸时，剩余空间按 `flexGrow` 比例分配：

```
输入: items[], containerMainSize
remainingSpace = containerMainSize - Σ(item.mainSize)  // 仅计算 unfrozen 项
totalGrow = Σ(item.flexGrow)  // 仅 unfrozen 且 flexGrow > 0

对每个 unfrozen 项:
    growRatio = item.flexGrow / totalGrow
    item.mainSize += remainingSpace × growRatio
```

**关键性质**：分配是**一次性**的 — frozen 项（达到 min/max 约束的项）不参与分配，剩余项重新计算比例直到全部 frozen 或空间分配完毕。

#### 2.2 Flex Shrink 收缩

当一行溢出时，按 `flexShrink × flexBasis` 的**加权比例**收缩：

```
输入: items[], containerMainSize
overflow = Σ(item.mainSize) - containerMainSize
totalWeightedShrink = Σ(item.flexShrink × item.flexBasis)  // 加权收缩因子

对每个 unfrozen 项:
    shrinkRatio = (item.flexShrink × item.flexBasis) / totalWeightedShrink
    item.mainSize -= overflow × shrinkRatio
    item.mainSize = max(item.mainSize, 0)  // 确保非负
```

**为什么用加权而非直接比例**：`flexBasis` 大的项占比也大，加权后收缩量更公平 — 一个 `basis=200` 的项比 `basis=50` 的项承受更多绝对收缩量。

#### 2.3 交叉轴对齐 (Cross-Axis Alignment)

交叉轴对齐通过 `align-items` 属性控制，对每行内的项目应用偏移：

| align-items | 偏移量 |
|-------------|--------|
| `flex-start` | 0 |
| `center` | `(lineCrossSize - itemCrossSize) / 2` |
| `flex-end` | `lineCrossSize - itemCrossSize` |
| `stretch` | 将 `itemCrossSize` 拉伸至 `lineCrossSize` |

### 复杂度

- **时间**：$O(N)$ per flex line（N = 行内项目数），总复杂度 $O(M \times N_{avg})$（M = 行数）
- **空间**：$O(N)$（FlexItem 临时数组）
- **遍历数**：每行最多迭代 N 次（逐项 freeze），最坏 $O(N^2)$ per line

---

## 3. Grid 轨道大小计算 (Grid Track Sizing Algorithm)

### 问题定义

给定行/列模板定义（固定像素、百分比、`fr` 分数、`auto`）和容器尺寸，确定每条轨道的计算大小。

### 算法描述

```mermaid
flowchart TD
    S["开始: CalculateTrackSizes"] --> A["Phase 1: 解析固定轨道<br/>PIXEL → 直接赋值<br/>PERCENT → containerSize × value"]
    A --> B["计算 fixedSize = Σ(已确定轨道)"]
    B --> C["remainingSize = containerSize - fixedSize"]
    C --> D{"有 FR 轨道?"}
    D -->|"是"| E["Phase 2: FR 分配<br/>flexUnitSize = remainingSize / totalFr<br/>每条 FR 轨道 = flexUnitSize × fr值"]
    D -->|"否"| F{"有 AUTO 轨道?"}
    F -->|"是"| G["Phase 3: AUTO 均分<br/>autoSize = remainingSize / autoCount"]
    F -->|"否"| H["结束: 空间未分配完"]
    E --> I["结束"]
    G --> I
```

#### 三阶段解析

```
输入: tracks[], containerSize

// Phase 1: 固定轨道
对每条 track:
    若 PIXEL: track.computedSize = track.value
    若 PERCENT: track.computedSize = containerSize × track.value / 100

fixedSize = Σ(已计算轨道的 computedSize)
remainingSize = containerSize - fixedSize

// Phase 2: FR 轨道（优先于 AUTO）
若 totalFr > 0:
    flexUnit = remainingSize / totalFr
    对每条 FR track: track.computedSize = flexUnit × track.value
    返回

// Phase 3: AUTO 轨道（平分剩余空间）
若 autoCount > 0:
    autoSize = remainingSize / autoCount
    对每条 AUTO track: track.computedSize = autoSize
```

**FR 优先于 AUTO 的设计**：当 FR 和 AUTO 轨道共存时，FR 轨道先消耗剩余空间，AUTO 轨道只得到 FR 分配后的剩余 — 这与 CSS Grid 规范一致。

### Grid Item 放置

```
对每个 GridItem:
    x = Σ(columns[0..columnStart-1].computedSize)   // 列偏移
    y = Σ(rows[0..rowStart-1].computedSize)          // 行偏移
    width = Σ(columns[columnStart..columnEnd-1].computedSize)
    height = Σ(rows[rowStart..rowEnd-1].computedSize)
```

跨越多轨道的项目（`rowEnd - rowStart > 1`）的尺寸为所跨轨道之和。

### 复杂度

- **时间**：$O(T + I)$（T = 轨道数，I = 项目数）— 三阶段各遍历一次轨道数组
- **空间**：$O(T)$（轨道计算结果数组）

---

## 4. 约束传播两遍模型 (Two-Pass Constraint Propagation)

### 问题定义

UI 树中每个节点的尺寸和位置取决于：向下的**父约束**和向上的**子需求**。单遍遍历无法同时解决两个方向的依赖。

### 算法描述

```mermaid
sequenceDiagram
    participant P as Parent
    participant C as Child
    participant G as Grandchild

    Note over P: Measure Pass (Top-Down)
    P->>C: Measure(constraint{min, max})
    C->>G: Measure(derived constraint)
    G-->>C: desiredSize
    C-->>P: desiredSize

    Note over P: Layout Pass (Top-Down)
    P->>C: Layout(offset)
    C->>G: Layout(offset)
```

```
FUNCTION Measure(node, constraint):
    若 node 是叶子节点:
        node.desiredSize = clamp(node.intrinsicSize, constraint.min, constraint.max)
        返回

    对每个 child in node.children:
        childConstraint = node.layoutAlgorithm.DeriveChildConstraint(constraint, child)
        Measure(child, childConstraint)

    node.desiredSize = node.layoutAlgorithm.ComputeSize(constraint, children.desiredSizes)

FUNCTION Layout(node, offset):
    node.position = offset
    offsets = node.layoutAlgorithm.ComputeChildOffsets(node.children)

    对每个 (child, childOffset) in zip(node.children, offsets):
        Layout(child, childOffset)
```

**关键性质**：
- Measure 结果缓存在 `GeometryNode` 中，未标记 dirty 的子树跳过重新测量
- `PropertyChangeFlag` 位掩码控制 dirty 传播粒度：`PROPERTY_UPDATE_MEASURE` vs `PROPERTY_UPDATE_LAYOUT`

### 复杂度

- **时间**：$O(N)$（树节点总数），跳过 clean 子树后实际为 $O(D)$（D = dirty 节点数）
- **遍历数**：严格 2 遍（Measure + Layout），不会出现多轮迭代

---

## 5. 参考 (References)

- **L1 上游**：[arkui.md §2.1 UI 节点树体系](../LogicalView1/arkui.md)、[arkui.md §3.1 完整帧管线时序](../LogicalView1/arkui.md)
- **源码**：
  - `foundation/arkui/ace_engine/frameworks/core/components_ng/layout/flex_layout_algorithm.h`
  - `foundation/arkui/ace_engine/frameworks/core/components_ng/layout/grid_layout_algorithm.h`
  - `foundation/arkui/ace_engine/frameworks/core/pipeline_ng/ui_task_scheduler.cpp`
- **外部规范**：
  - [CSS Flexible Box Layout Module Level 1](https://www.w3.org/TR/css-flexbox-1/)
  - [CSS Grid Layout Module Level 1](https://www.w3.org/TR/css-grid-1/)
