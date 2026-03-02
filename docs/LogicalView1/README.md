# CJMP 引擎 L1 子系统逻辑视图索引

> **阅读前提**：请先阅读 [LogicalView0.md](../LogicalView0.md)（L0 架构总览），了解分层架构、子系统边界与全局依赖。

## 文档职责边界

| 层级 | 职责 | 文档 |
|------|------|------|
| **L0** | 分层架构、子系统一句话定位、跨子系统依赖、第三方依赖总览 | [LogicalView0.md](../LogicalView0.md) |
| **L1（本目录）** | 子系统内部结构、核心数据结构职责与协作、关键工作流/数据流、内部子模块关系图、外部接口具体类型与位置 | 下方 7 篇文档 |
| **L2** | 关键算法深入：布局约束求解、渲染优化、动画物理模型、手势仲裁状态机 | [LogicalView2/](../LogicalView2/README.md) |
| **Appendix** | 模块路径速查表、100+ 组件 Pattern 清单、三方库路径详表 | [LogicalViewAppendix/](../LogicalViewAppendix/README.md) |

## 子系统文档

| # | 子系统 | 一句话定位 | L1 文档 |
|---|--------|-----------|---------|
| 1 | `arkui` | 跨平台 UI 引擎：Pipeline NG 渲染管线 → 100+ 组件 → 布局/动画/事件/无障碍 | [arkui.md](arkui.md) |
| 2 | `graphic` | Rosen 2D 渲染框架：双树渲染架构 → 2D 绘图 → 文本排版 → Surface 合成 | [graphic.md](graphic.md) |
| 2a | `graphic` (GPU) | GPU 抽象层：后端选择工厂 → 资源生命周期 → 内存管理 → 平台适配 | [graphic-gpu-abstraction.md](graphic-gpu-abstraction.md) |
| 3 | `appframework` | 应用框架适配：Ability 生命周期 → 窗口管理 → UIContent 启动入口 | [appframework.md](appframework.md) |
| 4 | `multimedia` | 图像编解码：多格式插件 → PixelMap 像素抽象 → 编码输出 | [multimedia.md](multimedia.md) |
| 5 | `distributeddatamgr` | 统一数据管理 (UDMF)：拖拽/剪贴板/跨设备数据交换 | [distributeddatamgr.md](distributeddatamgr.md) |
| 6 | `multimodalinput` | 多模态输入：触摸/键盘/鼠标事件的跨平台抽象与分发 | [multimodalinput.md](multimodalinput.md) |
| 7 | `utils` | 基础设施：引用计数/序列化/并发/日志/资源管理 | [utils.md](utils.md) |

## 建议阅读顺序

1. **`arkui`** → **`graphic`**：理解 UI 节点树如何通过 RenderContext/RSNode 桥接到渲染管线
2. **`appframework`**：理解应用启动到 UI 建立的完整链路
3. **`multimodalinput`** → **`arkui`**：理解输入事件如何从平台到达手势识别器
4. **`multimedia`** / **`distributeddatamgr`**：按需查阅
5. **`utils`**：理解全局基础能力（RefBase/Parcel/ThreadPool）
