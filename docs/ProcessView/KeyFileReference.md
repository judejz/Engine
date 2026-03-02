# 过程视图关键文件索引 (Process View Key File Reference)

> **父文档**: [ProcessView.md](../ProcessView.md)
>
> 本文件索引过程视图涉及的所有关键源文件，按功能分类。

---

## 线程模型 (Thread Model)

| 概念 | 文件路径 |
|------|----------|
| TaskExecutor (抽象, 7 种任务类型) | `foundation/arkui/ace_engine/frameworks/base/thread/task_executor.h` |
| TaskExecutorImpl (具体, 5 个 runner) | `foundation/arkui/ace_engine/frameworks/core/common/task_executor_impl.h` |
| TaskRunnerAdapter (抽象) | `foundation/arkui/ace_engine/frameworks/core/common/task_runner_adapter.h` |
| TaskRunnerAdapterImpl (EventRunner 实现) | `foundation/arkui/ace_engine/frameworks/core/common/task_runner_adapter_impl.h` |
| ThreadModelImpl (线程创建) | `foundation/arkui/ace_engine/frameworks/core/common/thread_model_impl.cpp` |
| ThreadContainer (命名线程) | `foundation/arkui/ace_engine/frameworks/core/common/thread_container.cpp` |
| BackgroundTaskExecutor (线程池) | `foundation/arkui/ace_engine/frameworks/base/thread/background_task_executor.h` |
| CHECK_RUN_ON 宏 | `foundation/arkui/ace_engine/frameworks/core/common/thread_checker.h` |

## 事件循环 (Event Loop)

| 概念 | 文件路径 |
|------|----------|
| EventRunner | `foundation/appframework/.../event_handler/include/event_runner.h` |
| EventHandler | `foundation/appframework/.../event_handler/include/event_handler.h` |

## 渲染管线 (Render Pipeline)

| 概念 | 文件路径 |
|------|----------|
| PipelineContext NG (FlushVsync) | `foundation/arkui/ace_engine/frameworks/core/pipeline_ng/pipeline_context.h` |
| PipelineBase (VSync 回调) | `foundation/arkui/ace_engine/frameworks/core/pipeline/pipeline_base.cpp` |
| UITaskScheduler (脏节点调度) | `foundation/arkui/ace_engine/frameworks/core/pipeline_ng/ui_task_scheduler.h` |

## 渲染服务 (Render Service)

| 概念 | 文件路径 |
|------|----------|
| RSRenderThread (渲染循环) | `foundation/graphic/graphic_2d/rosen/modules/render_service_client/core/pipeline/rs_render_thread.h` |
| RSUIDirector (UI↔RS 桥接) | `foundation/graphic/graphic_2d/rosen/modules/render_service_client/core/ui/rs_ui_director.h` |
| VSyncReceiver | `foundation/graphic/graphic_2d/interfaces/inner_api/composer/vsync_receiver.h` |

## 窗口 (Window)

| 概念 | 文件路径 |
|------|----------|
| Window (Ace 抽象) | `foundation/arkui/ace_engine/frameworks/core/common/window.h` |
| PlatformWindow (抽象) | `foundation/arkui/ace_engine/frameworks/core/common/platform_window.h` |

## 平台适配 (Platform Adaptation)

| 概念 | 文件路径 |
|------|----------|
| Android StageActivity | `foundation/arkui/ace_engine/adapter/android/stage/ability/java/src/StageActivity.java` |
| Android Window (VSync) | `foundation/arkui/ace_engine/adapter/android/entrance/java/jni/virtual_rs_window.cpp` |
| Android AceContainerSG | `foundation/arkui/ace_engine/adapter/android/stage/uicontent/ace_container_sg.h` |
| iOS WindowView | `foundation/arkui/ace_engine/adapter/ios/entrance/WindowView.h` |
| iOS AceContainerSG | `foundation/arkui/ace_engine/adapter/ios/stage/uicontent/ace_container_sg.h` |
| OHOS Keels PipelineInitializer | `foundation/arkui/ace_engine/adapter/ohos_keels/entrance/pipeline_initializer.h` |
| OHOS Keels WindowView | `foundation/arkui/ace_engine/adapter/ohos_keels/entrance/window_view.h` |
| Preview AceContainer | `foundation/arkui/ace_engine/adapter/preview/entrance/ace_container.h` |

## CJ FFI

| 概念 | 文件路径 |
|------|----------|
| CJ 并发 FFI | `foundation/arkui/ace_engine/frameworks/bridge/cj_frontend/interfaces/cj_ffi/concurrency/cj_concurrency_ffi.cpp` |

## 看门狗 (Watchdog)

| 概念 | 文件路径 |
|------|----------|
| WatchDog | `foundation/arkui/ace_engine/frameworks/core/common/watch_dog.h` |
| WatchDog 实现 | `foundation/arkui/ace_engine/frameworks/core/common/watch_dog.cpp` |
| AnrThread | `foundation/arkui/ace_engine/frameworks/core/common/anr_thread.h` |
| AceEngine (WatchDog 注册) | `foundation/arkui/ace_engine/frameworks/core/common/ace_engine.h` |

## 性能监控 (Performance Monitoring)

| 概念 | 文件路径 |
|------|----------|
| JankFrameReport | `foundation/arkui/ace_engine/frameworks/base/log/jank_frame_report.h` |
| FrameReport (分阶段钩子) | `foundation/arkui/ace_engine/frameworks/base/log/frame_report.h` |
| PerfMonitor (场景级) | `foundation/arkui/ace_engine/frameworks/base/perfmonitor/perf_monitor.h` |
| ArkUIPerfMonitor (组件级) | `foundation/arkui/ace_engine/frameworks/base/log/ace_performance_monitor.h` |
| AceScopedPerformanceCheck | `foundation/arkui/ace_engine/frameworks/base/log/ace_performance_check.h` |
| FrameRateManager | `foundation/arkui/ace_engine/frameworks/core/components_ng/manager/frame_rate/frame_rate_manager.h` |
| Container | `foundation/arkui/ace_engine/frameworks/core/common/container.h` |
| ContainerScope | `foundation/arkui/ace_engine/frameworks/core/common/container_scope.h` |
| EventReport (ANR 上报) | `foundation/arkui/ace_engine/frameworks/base/log/event_report.h` |
| AceChecker (VSync 超时) | `foundation/arkui/ace_engine/frameworks/base/log/ace_checker.h` |
