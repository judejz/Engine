# FlushVsync 详解 (FlushVsync Deep-Dive)

> **父文档**: [ProcessView.md](../ProcessView.md) §4
>
> 本文档详细描述 `PipelineContext::FlushVsync()` 的 18 个执行阶段、
> `UITaskScheduler` 脏节点调度机制以及帧率管理。

---

## 1. FlushVsync — 18 阶段帧处理 (18-Phase Frame Processing)

`PipelineContext::FlushVsync()` 是引擎最关键的函数，在 UI 线程上执行完整的帧处理。

**源文件**：`foundation/arkui/ace_engine/frameworks/core/pipeline_ng/pipeline_context.cpp`

```
FlushVsync(nanoTimestamp, frameCount)               CHECK_RUN_ON(UI)

 1.  window_->Lock()                              // 获取帧锁
 2.  ProcessDelayTasks()                           // 执行到期的延迟任务
 3.  DispatchDisplaySync(nanoTimestamp)             // DisplaySync 刷新率管理
 4.  FlushAnimation(nanoTimestamp)                  // ACE 级动画 tick
 5.  FlushFrameCallback(nanoTimestamp)              // 帧回调
 6.  window_->FlushAnimation(nanoTimestamp)         // RSUIDirector RS 动画
 7.  FlushTouchEvents()                            // 延迟触摸事件处理
 8.  FlushBuild()                                  // 组件树 Build 阶段
 9.  taskScheduler_->FlushTask()                   // Layout + Render 阶段
       FlushLayoutTask()                           //   测量 + 布局脏节点
       FlushAfterLayoutTask()                      //   布局后回调
       FlushRenderTask()                           //   绘制脏节点
10.  FlushPersistAfterLayoutTask()                 // 持久化布局后任务
11.  FlushNodeChangeFlag()                         // 节点变更追踪
12.  FlushAnimationClosure()                       // 动画闭包
13.  window_->FlushModifier()                      // RSUIDirector flush RS modifier
14.  FlushFrameRate()                              // 帧率管理
15.  FlushMessages()                               // RSUIDirector::SendMessages → RS
16.  FlushFocus*()                                 // 焦点管理 (View/Focus/Scroll)
17.  Handle*ChangeEvent()                          // Area/Visibility 变更回调
18.  window_->Unlock()                             // 释放帧锁
```

> **硬性规则 (Hard Rule)**：阶段 4–12（动画→布局→绘制核心路径）内**禁止堆分配、禁止阻塞调用、禁止同步跨线程等待**。违反将导致帧丢失（jank）或 ANR。

---

## 2. UITaskScheduler — 脏节点调度 (Dirty Node Scheduling)

**源文件**：`foundation/arkui/ace_engine/frameworks/core/pipeline_ng/ui_task_scheduler.h`

| 方法 | 行为 |
|------|------|
| `AddDirtyLayoutNode()` | 标记节点需要重新布局 |
| `AddDirtyRenderNode()` | 标记节点需要重新绘制 |
| `FlushLayoutTask()` | 遍历布局脏节点，执行 Measure + Layout |
| `FlushRenderTask()` | 遍历渲染脏节点，生成绘制命令 |
| `FlushPredictTask(deadline)` | 空闲时间预测性工作 |

---

## 3. 帧率管理 (Frame Rate Management)

`FrameRateManager`（`foundation/arkui/ace_engine/frameworks/core/components_ng/manager/frame_rate/frame_rate_manager.h`）管理：
- DisplaySync 刷新率
- 动画期望帧率
- 通过 `Rosen::Window::FlushFrameRate()` 向平台报告帧率
