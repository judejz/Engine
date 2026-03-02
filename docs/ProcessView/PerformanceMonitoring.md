# 帧调度与性能监控 (Frame Scheduling & Performance Monitoring)

> **父文档**: [ProcessView.md](../ProcessView.md) §9
>
> 本文档详细描述引擎的帧级性能监控体系，包括卡顿帧报告、分阶段帧报告、
> 场景级性能追踪和组件级监控。

---

## 1. JankFrameReport — 卡顿帧报告 (Jank Frame Report)

**源文件**：`foundation/arkui/ace_engine/frameworks/base/log/jank_frame_report.h`

使用位标志跟踪卡顿来源：

| 标志 | 值 | 场景 |
|------|----|------|
| `JANK_IDLE` | 0 | 空闲 |
| `JANK_RUNNING_SCROLL` | 1 | 滚动中 |
| `JANK_RUNNING_ANIMATOR` | 1 << 1 | 动画执行中 |
| `JANK_RUNNING_SWIPER` | 1 << 2 | Swiper 滑动中 |

`JankFrameReport` 维护 `frameJankRecord_` 向量记录每帧的卡顿计数，通过 `FlushRecord()` 上报。

---

## 2. FrameReport — 分阶段帧报告 (Per-Phase Frame Report)

**源文件**：`foundation/arkui/ace_engine/frameworks/base/log/frame_report.h`

动态加载帧调度库 (`frameSchedHandle_`)，为 FlushVsync 每个阶段提供进入/退出钩子：

| 钩子对 | 对应阶段 |
|--------|----------|
| `BeginFlushAnimation()` / `EndFlushAnimation()` | 动画刷新 |
| `BeginFlushBuild()` / `EndFlushBuild()` | 组件构建 |
| `BeginFlushLayout()` / `EndFlushLayout()` | 布局计算 |
| `BeginFlushRender()` / `EndFlushRender()` | 渲染绘制 |
| `FlushBegin()` / `FlushEnd()` | 整帧开始/结束 |

---

## 3. PerfMonitor — 场景级性能追踪 (Scene-Level Performance Tracking)

**源文件**：`foundation/arkui/ace_engine/frameworks/base/perfmonitor/perf_monitor.h`

| API | 行为 |
|-----|------|
| `Start(sceneId, type, note)` | 开始场景性能追踪 |
| `End(sceneId, isRsRender)` | 结束追踪并上报 |
| `SetFrameTime(vsyncTime, duration, jank, windowName)` | 记录帧时间 |

追踪指标：`maxFrameTime`, `maxHitchTime`, `totalMissed`, `maxSuccessiveFrames`, `totalFrames`。

---

## 4. ArkUIPerfMonitor — 组件级监控 (Component-Level Monitoring)

**源文件**：`foundation/arkui/ace_engine/frameworks/base/log/ace_performance_monitor.h`

按 `MonitorTag` 分类记录每帧耗时：

| Tag | 场景 |
|-----|------|
| `COMPONENT_CREATION` | 组件创建 |
| `COMPONENT_LIFECYCLE` | 组件生命周期 |
| `COMPONENT_UPDATE` | 组件更新 |
| `JS_CALLBACK` | JS 回调 |
| `STATIC_API` | 静态 API 调用 |

同时记录 `LayoutNode` 数量、`RenderNode` 数量和 `DisplaySyncRate`。

---

## 5. AceScopedPerformanceCheck — VSync 超时检查 (VSync Timeout Check)

**源文件**：`foundation/arkui/ace_engine/frameworks/base/log/ace_performance_check.h`

在每个 VSync 周期记录页面节点数、节点深度、ForEach 项数等指标，超阈值时调用 `RecordVsyncTimeout`。
