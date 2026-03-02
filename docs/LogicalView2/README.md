# CJMP 引擎 L2 关键算法逻辑视图索引 (Key Algorithm Logical View Index)

> **阅读前提**：请先阅读 [LogicalView0.md](../LogicalView0.md)（L0 架构总览）和 [LogicalView1/](../LogicalView1/README.md)（L1 子系统结构），了解分层架构与子系统边界。

## 文档职责边界

| 层级 | 职责 | 文档 |
|------|------|------|
| **L0** | 分层架构、子系统一句话定位、跨子系统依赖、第三方依赖总览 | [LogicalView0.md](../LogicalView0.md) |
| **L1** | 子系统内部结构、核心数据结构职责与协作、关键工作流/数据流 | [LogicalView1/](../LogicalView1/README.md) |
| **L2（本目录）** | **关键算法的内部逻辑**：L1 描述"是什么、谁调用谁"，L2 描述"怎么做" — 算法步骤、数学模型、状态机、复杂度分析 | 下方 4 篇文档 |
| **Appendix** | 模块路径速查表、100+ 组件 Pattern 清单、三方库路径详表 | [LogicalViewAppendix/](../LogicalViewAppendix/README.md) |

## 选题原则 (Selection Criteria)

并非每个子系统都有值得单独文档化的算法。L2 只收录满足以下条件的内容：

1. **算法复杂度 ≥ O(n)**：简单的查找链或工厂方法不收录
2. **包含数学模型或多步决策逻辑**：物理公式、迭代求解、状态机
3. **对引擎性能或正确性有关键影响**：布局准确性、渲染帧率、交互响应
4. **引擎自研或深度定制**：纯第三方库封装（如 ASTC 编解码、Skia 排版）不收录

基于以上原则，以下子系统 **不设 L2 文档**：

| 子系统 | 原因 |
|--------|------|
| `appframework` | 生命周期管理和窗口适配为流程编排，无独立算法 |
| `multimedia` | 图像编解码核心算法在第三方库（FFmpeg/libpng/Skia），引擎层为插件调度 |
| `distributeddatamgr` | 类型系统与数据传递协议，无计算密集型算法 |
| `multimodalinput` | 事件抽象与分发管道，策略简单 |
| `utils` | 基础工具库，引用计数、线程池为标准实现 |

## L2 文档清单

| # | 主题 | 涉及子系统 | 一句话描述 | 文档 |
|---|------|-----------|-----------|------|
| 1 | 布局算法 | `arkui` | Flex grow/shrink 分配、Grid 轨道大小计算、约束传播两遍遍历 | [layout-algorithms.md](layout-algorithms.md) |
| 2 | 渲染优化 | `graphic`, `arkui` | 脏区域合并、批量绘制命令优化、图层属性保存/恢复省略、Kawase 模糊管线 | [rendering-optimization.md](rendering-optimization.md) |
| 3 | 动画与插值 | `arkui` | 弹簧阻尼振动物理模型、三次贝塞尔 Newton-Raphson 求解、动画组合调度 | [animation-interpolation.md](animation-interpolation.md) |
| 4 | 手势仲裁 | `arkui` | 递归触摸测试（Hit-Test）、GestureReferee 优先级仲裁、Tap 识别器状态机 | [gesture-arbitration.md](gesture-arbitration.md) |
| 5 | 场景图生命周期与优化 | `graphic`, `arkui` | RSNode 双树生命周期、脏标记传播、栈剔除/遮挡剔除、脏区域管理、事务批处理 | [scene-graph-lifecycle.md](scene-graph-lifecycle.md) |

## 建议阅读顺序

1. **布局算法** — 理解组件树如何从声明式描述变为像素坐标
2. **渲染优化** — 理解布局产出如何被高效绘制
3. **动画与插值** — 理解属性如何随时间平滑变化
4. **手势仲裁** — 理解用户输入如何精准匹配到目标组件和手势类型

## 文档格式约定

每篇 L2 文档遵循统一模板：

```
# {主题} (English Title)
## 1. 概述 — 算法在引擎中的位置和作用
## 2. 算法 A
   ### 问题定义
   ### 算法描述 (伪代码 / Mermaid 流程图 / 状态图)
   ### 复杂度与关键性质
## 3. 算法 B ...
## N. 参考 — L1 文档链接、源码路径、外部规范
```

---

*L0 → L1 → L2 → Appendix 四层对应关系：[L0](../LogicalView0.md) 描述分层架构与子系统边界；[L1](../LogicalView1/README.md) 展开每个子系统的内部类图与数据流；本目录 (L2) 深入关键算法的计算逻辑；[Appendix](../LogicalViewAppendix/README.md) 提供速查表、组件清单与第三方依赖详表。*
