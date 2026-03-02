# CJMP 引擎过程视图 (Process View)

## 1. 概述 (Overview)

过程视图描述了 CJMP 引擎（跨平台 UI 渲染引擎）的**运行时并发模型**：线程架构、VSync 驱动的渲染循环、线程间通信机制以及平台进程模型。

CJMP 引擎在所有目标平台(Android / iOS / HarmonyOS ohos_keels / Preview)上均作为**单进程、多线程**应用运行。引擎没有独立的渲染进程或 GPU 进程——所有线程都位于宿主应用进程内。

---

## 目录

1. [概述 (Overview)](#1-概述-overview)
2. [线程模型 (Thread Model)](#2-线程模型-thread-model)
3. [事件循环架构 (Event Loop Architecture)](#3-事件循环架构-event-loop-architecture)
4. [VSync 驱动渲染循环 (VSync-Driven Render Loop)](#4-vsync-驱动渲染循环-vsync-driven-render-loop)
5. [渲染服务线程 (Render Service Thread)](#5-渲染服务线程-render-service-thread)
6. [线程间通信 (Inter-Thread Communication)](#6-线程间通信-inter-thread-communication)
7. [平台进程模型 (Platform Process Models)](#7-平台进程模型-platform-process-models)
8. [看门狗与 ANR 检测 (Watchdog & ANR Detection)](#8-看门狗与-anr-检测-watchdog--anr-detection)
9. [帧调度与性能监控 (Frame Scheduling & Performance Monitoring)](#9-帧调度与性能监控-frame-scheduling--performance-monitoring)
10. [仓颉 FFI 线程边界 (Cangjie FFI Thread Boundary)](#10-仓颉-ffi-线程边界-cangjie-ffi-thread-boundary)
11. [线程架构总图 (Complete Thread Architecture)](#11-线程架构总图-complete-thread-architecture)
12. [相关文档导航 (Related Documents)](#12-相关文档导航-related-documents)

---

## 2. 线程模型 (Thread Model)

### 2.1 线程模型总览 (Thread Model at a Glance)

引擎采用 **4+1+1+1** 命名线程模型，加上一个可伸缩的后台线程池：

| 线程 | 类型 | 优先级 | 职责 |
|------|------|--------|------|
| Platform | 主线程 | 系统默认 | 平台生命周期、原生 UI 调用 |
| UI | 专用线程 | -15 (高) | Pipeline NG FlushVsync：Build / Layout / Paint / 动画 / 事件 |
| GPU | 专用线程 | -10 | OpenGL / Vulkan 上下文、Skia GPU 提交 |
| IO | 专用线程 | 默认 | 文件 I/O、图像加载、网络请求 |
| JS | 专用线程 | 默认 | V8 / ArkTS / 仓颉脚本执行 |
| RSRenderThread | 单例线程 | 默认 | Rosen 渲染线程：命令处理、RS 动画、渲染树遍历 |
| ANR | 专用线程 | 默认 | 看门狗检测，独立于 UI/JS 运行 |
| Background | 线程池 (N) | 低 | 低优先级后台任务、GC |

> **关键规则**：`FlushVsync` 六个阶段内禁止堆分配、禁止阻塞调用。参见 [ProjectRule.md](ProjectRule.md)。

### 2.2 与逻辑视图的映射 (Mapping to Logical View)

```
逻辑层                     运行线程
─────────────────────────  ──────────────────────
Application                Platform Thread
Frontend DSL (CJ/ArkTS)   JS Thread (-> post to UI)
Framework Core             UI Thread (FlushVsync)
Render Service             RSRenderThread + GPU Thread
Platform Adaptation        Platform Thread
```

参见 [LogicalView0.md](LogicalView0.md) 获取完整的分层架构描述。

### 2.3 TaskExecutor — 统一线程抽象 (Unified Thread Abstraction)

`TaskExecutor` 是引擎所有线程调度的抽象基类，定义了 7 种任务类型，每种映射到一个专用线程或线程池。

**源文件**：`foundation/arkui/ace_engine/frameworks/base/thread/task_executor.h`

```
enum class TaskType : uint32_t {
    PLATFORM = 0,   // 平台主线程
    UI,              // Pipeline NG UI 线程
    IO,              // 文件/网络 IO 线程
    GPU,             // GPU 渲染提交线程
    JS,              // JS/CJ 脚本线程
    BACKGROUND,      // 后台线程池
    UNKNOWN,
};
```

### 2.4 TaskExecutorImpl — 五个命名 Runner (Five Named Runners)

`TaskExecutorImpl` 是 `TaskExecutor` 的具体实现，持有 5 个 `TaskRunnerAdapter` 引用：

**源文件**：`foundation/arkui/ace_engine/frameworks/core/common/task_executor_impl.h`

```
platformRunner_  →  平台事件循环 (复用宿主主线程)
uiRunner_        →  UI 线程事件循环
ioRunner_        →  IO 线程事件循环
gpuRunner_       →  GPU 线程事件循环
jsRunner_        →  JS 线程事件循环
```

初始化方法：

| 方法 | 行为 |
|------|------|
| `InitPlatformThread()` | 创建或复用平台主线程 EventRunner |
| `InitJsThread(bool newThread)` | `newThread=true` 时创建独立线程；`false` 时 JS 与 UI 共享线程 |
| `InitOtherThreads(ThreadModelImpl*)` | 从 `ThreadModelImpl` 获取 UI / IO / GPU runner |

线程优先级通过 `setpriority()` 设置：UI = -15，GPU = -10。

### 2.5 ThreadModelImpl — 灵活的线程创建 (Flexible Thread Creation)

`ThreadModelImpl::CreateThreadModel()` 支持多种线程配置模式：

**源文件**：`foundation/arkui/ace_engine/frameworks/core/common/thread_model_impl.cpp`

| 参数 | true | false |
|------|------|-------|
| `hasUiThread` | 创建独立 `<N>.ui` 线程 | UI runner 别名为 Platform runner（单线程模式）|
| `hasGpuThread` | 创建独立 `<N>.gpu` 线程 | GPU runner 别名为 UI runner |

`ThreadContainer`（`foundation/arkui/ace_engine/frameworks/core/common/thread_container.cpp`）使用位掩码 `ThreadType::Platform|UI|GPU|IO` 创建命名线程（如 `"1.ui"`, `"1.gpu"`, `"1.io"`）。

### 2.6 BackgroundTaskExecutor — 后台线程池 (Background Thread Pool)

**源文件**：`foundation/arkui/ace_engine/frameworks/base/thread/background_task_executor.h`

单例线程池，特性：
- 双优先级队列：`tasks_`（默认优先级）和 `lowPriorityTasks_`
- `std::condition_variable` 唤醒工作线程
- 惰性线程创建：随负载增加动态创建新线程
- `TriggerGarbageCollection()` 用于 V8/ArkTS 运行时 GC

### 2.7 线程架构图 (Thread Architecture Diagram)

```mermaid
graph TD
    subgraph Process["应用进程 Application Process"]
        PT["Platform Thread<br/>主线程<br/>生命周期 / 原生 UI"]
        UT["UI Thread<br/>priority -15<br/>FlushVsync / Build / Layout / Paint"]
        GT["GPU Thread<br/>priority -10<br/>GL/Vulkan Context"]
        IOT["IO Thread<br/>文件 IO / 图像加载"]
        JST["JS Thread<br/>V8 / ArkTS / 仓颉"]
        RST["RSRenderThread<br/>singleton<br/>Rosen 渲染循环"]
        ANRT["ANR Thread<br/>看门狗检测"]
        BGP["Background Pool<br/>N threads<br/>低优先级任务 / GC"]
    end

    PT -- "TaskExecutor PostTask UI" --> UT
    UT -- "RSUIDirector SendMessages" --> RST
    RST -- "RecvMessages UI callback" --> UT
    JST -- "PostTask UI" --> UT
    UT -- "PostTask IO" --> IOT
    UT -- "PostTask GPU" --> GT
    UT -- "PostTask BACKGROUND" --> BGP
    ANRT -. "监控心跳" .-> UT
    ANRT -. "监控心跳" .-> JST
```

---

## 3. 事件循环架构 (Event Loop Architecture)

### 3.1 EventRunner / EventHandler / EventQueue

引擎的事件循环基于 OHOS 事件处理框架，跨平台适配于 `appframework`。

**源文件目录**：`foundation/appframework/ability/ability_runtime/cross_platform/frameworks/native/base/event_handler/`

| 类 | 职责 |
|----|------|
| `EventRunner` | 创建并拥有消息循环，可运行于新线程或当前线程 |
| `EventHandler` | 向 `EventQueue` 投递带优先级的任务 |
| `EventQueue` | 优先级排序的任务队列，支持延迟任务 |

**EventRunner 工厂方法**：

| 方法 | 行为 |
|------|------|
| `Create(bool inNewThread)` | 在新线程或当前线程创建 runner |
| `Create(const std::string& threadName)` | 创建指定名称的新线程 runner |
| `Current()` | 获取当前线程的 runner |
| `GetMainEventRunner()` | 获取平台主线程 runner |

### 3.2 任务优先级 (Task Priority Levels)

```
VIP > IMMEDIATE > HIGH > LOW > IDLE
```

`TaskRunnerAdapterImpl`（`foundation/arkui/ace_engine/frameworks/core/common/task_runner_adapter_impl.cpp`）将 `PriorityType` 映射到 `EventQueue::Priority`，实现统一的优先级语义。

### 3.3 平台事件循环集成 (Platform Event Loop Integration)

| 平台 | 事件循环 | 集成方式 |
|------|----------|----------|
| Android | Android `Looper` | `platformRunner_` 复用 Android 主线程 Looper |
| iOS | `CFRunLoop` | `platformRunner_` 复用 iOS 主线程 RunLoop |
| OHOS Keels | `libuv` (`uv_loop_t`) | `PipelineInitializer::SetUVLoop()` 注入 uv\_loop |
| Preview | 自建 `EventRunner` | 独立事件循环 |

---

## 4. VSync 驱动渲染循环 (VSync-Driven Render Loop)

VSync 信号是引擎帧渲染的唯一驱动力。每一帧的处理均由 VSync 回调触发，在 **UI 线程**上执行。

### 4.1 VSync 请求链 (VSync Request Chain)

```mermaid
sequenceDiagram
    participant Pipeline as PipelineBase
    participant AceWin as Ace::Window
    participant PlatWin as PlatformWindow
    participant VSR as VSyncReceiver

    Pipeline->>AceWin: RequestFrame()
    AceWin->>PlatWin: RequestFrame()
    PlatWin->>VSR: RequestNextVSync()
    Note over VSR: 等待 VSync 信号
    VSR-->>AceWin: OnVsync(nanoTimestamp, frameCount)
    AceWin-->>Pipeline: OnVsyncEvent(nanoTimestamp, frameCount)
    Pipeline->>Pipeline: FlushVsync(nanoTimestamp, frameCount)
```

### 4.2 FlushVsync — 帧处理概览 (Frame Processing Overview)

`PipelineContext::FlushVsync()` 在 UI 线程执行完整的 18 阶段帧处理：

| 阶段 | 函数 | 职责 |
|------|------|------|
| 1 | `window_->Lock()` | 获取帧锁 |
| 2–3 | `ProcessDelayTasks()`, `DispatchDisplaySync()` | 延迟任务 + 刷新率 |
| 4–6 | `FlushAnimation()`, `FlushFrameCallback()`, `window_->FlushAnimation()` | 动画 tick |
| 7 | `FlushTouchEvents()` | 延迟触摸事件 |
| 8 | `FlushBuild()` | 组件树 Build |
| 9 | `FlushTask()` — Layout + Render | 脏节点测量 / 布局 / 绘制 |
| 10–12 | Persist / NodeChange / AnimationClosure | 后续处理 |
| 13–15 | `FlushModifier()`, `FlushFrameRate()`, `FlushMessages()` | RS 同步 |
| 16–17 | `FlushFocus*()`, `Handle*ChangeEvent()` | 焦点 + 变更回调 |
| 18 | `window_->Unlock()` | 释放帧锁 |

> **硬性规则**：阶段 4–12 内**禁止堆分配、禁止阻塞调用、禁止同步跨线程等待**。

**详细的 18 阶段描述、UITaskScheduler 脏节点调度和帧率管理**见 [ProcessView/FlushVsyncPhases.md](ProcessView/FlushVsyncPhases.md)。

---

## 5. 渲染服务线程 (Render Service Thread)

### 5.1 RSRenderThread — Rosen 渲染循环 (Rosen Render Loop)

`RSRenderThread` 是一个**单例**，运行独立于 UI 线程的渲染循环。

**源文件**：`foundation/graphic/graphic_2d/rosen/modules/render_service_client/core/pipeline/rs_render_thread.h`

生命周期：
1. `Start()` — 创建 `std::thread`，运行 `RenderLoop()`
2. `RenderLoop()` — 设置线程名 `"RSRenderThread"`，创建 `EventRunner` + `EventHandler`，初始化 VSync 接收器和 GL/Vulkan 渲染上下文
3. 进入 `runner_->Run()` 事件循环

每帧渲染序列（由 VSync 触发）：

```
OnVsync(timestamp, frameCount)
    → mainFunc_()
        ├── ProcessCommands()    // 应用 UI 线程的事务命令
        ├── Animate(timestamp)   // RS 侧动画
        ├── Render()             // RSRenderThreadVisitor 遍历渲染树
        │   ├── Prepare()        //   准备渲染节点
        │   └── Process()        //   执行 Skia 绘制
        └── SendCommands()       // 接收 UI 线程新消息
```

### 5.2 RSUIDirector — UI↔Render 桥接 (UI–Render Bridge)

`RSUIDirector` 是 UI 线程与 `RSRenderThread` 之间的中介。

**源文件**：`foundation/graphic/graphic_2d/rosen/modules/render_service_client/core/ui/rs_ui_director.h`

| 方法 | 方向 | 行为 |
|------|------|------|
| `SendMessages()` | UI → RS | 将 `RSTransactionProxy` 隐式事务 flush 到渲染线程 |
| `RecvMessages()` | RS → UI | 处理渲染线程到 UI 的消息 |
| `FlushAnimation()` | UI 线程 | 在 UI 线程运行 RS 动画 |
| `FlushModifier()` | UI → RS | 刷新 RS modifier 变更 |
| `SetUITaskRunner()` | 配置 | 注册回调以将任务投递回 UI 线程 |

### 5.3 事务数据流 (Transaction Data Flow)

```mermaid
flowchart LR
    subgraph UI["UI Thread"]
        RSN["RSNode 属性变更"]
        TXP["RSTransactionProxy"]
        FIT["FlushImplicitTransaction"]
    end

    subgraph RS["RSRenderThread"]
        RCV["RecvTransactionData"]
        CMD["ProcessCommands"]
        ANI["Animate"]
        RND["Render via Skia"]
    end

    RSN --> TXP --> FIT
    FIT -- "transactionData" --> RCV
    RCV --> CMD --> ANI --> RND
```

---

## 6. 线程间通信 (Inter-Thread Communication)

CJMP 引擎是单进程架构，不使用 Binder / Socket 等 IPC 机制。所有线程间通信通过以下模式实现：

### 6.1 任务投递 (Task Posting) — 主要模式

通过 `TaskExecutor` 接口进行跨线程任务投递：

| API | 行为 | 阻塞 |
|-----|------|------|
| `PostTask(task, type)` | 异步投递到目标线程 | 否 |
| `PostSyncTask(task, type)` | 同步等待任务完成（debug 模式有死锁检测）| 是 |
| `PostDelayedTask(task, type, delay)` | 延迟异步投递 | 否 |

优先级：`VIP > IMMEDIATE > HIGH > LOW > IDLE`

### 6.2 RS 事务 (RS Transactions) — UI → Render

UI 线程对 `RSNode` 的属性修改通过 `RSTransactionProxy::FlushImplicitTransaction()` 批量提交到 `RSRenderThread`。这是 UI 线程与渲染线程之间的**唯一数据通道**。

### 6.3 ContainerScope — 容器上下文传递 (Container Context Propagation)

**源文件**：`foundation/arkui/ace_engine/frameworks/core/common/container_scope.h`

在多实例场景下，跨线程回调必须使用 `ContainerScope` 恢复正确的容器上下文：

```cpp
// 典型用法：CJ FFI 回调投递到 UI 线程
executor->PostTask(
    [task, instanceId] {
        ContainerScope scope(instanceId);  // 恢复容器上下文
        task();
    },
    TaskExecutor::TaskType::UI, "TaskName");
```

### 6.4 同步原语 (Synchronization Primitives)

| 原语 | 使用场景 |
|------|----------|
| `std::mutex` / `std::lock_guard` | 数据保护（广泛使用）|
| `std::shared_mutex` | `PipelineBase` 中的读写锁模式 |
| `std::condition_variable` | `BackgroundTaskExecutor` 线程池唤醒 |
| `std::atomic` | 标志位：`RSRenderThread::running_`、`activeWindowCnt_` 等 |
| `Window::Lock()` / `Unlock()` | FlushVsync 帧锁，保护渲染状态 |

### 6.5 线程安全检查 (Thread Safety Check)

**源文件**：`foundation/arkui/ace_engine/frameworks/core/common/thread_checker.h`

```cpp
#define CHECK_RUN_ON(threadType) \
    ACE_DCHECK(CheckThread(TaskExecutor::TaskType::threadType))
```

此宏在 debug 模式断言当前线程匹配预期的 `TaskType`。在 `FlushVsync` 及所有关键路径函数中广泛使用。

---

## 7. 平台进程模型 (Platform Process Models)

### 7.1 容器层次结构 (Container Hierarchy)

每个应用实例由一个 `Container` 管理，拥有完整的运行时上下文：

```mermaid
graph TD
    C["Container abstract<br/>frameworks/core/common/container.h"]
    CSA["AceContainerSG Android<br/>adapter/android/stage/uicontent/"]
    CSI["AceContainerSG iOS<br/>adapter/ios/stage/uicontent/"]
    CSO["AceContainerSG OHOS Keels<br/>adapter/ohos_keels/stage/uicontent/"]
    CSP["AceContainer Preview<br/>adapter/preview/entrance/"]

    C --> CSA
    C --> CSI
    C --> CSO
    C --> CSP
```

每个 Container 拥有：
- `TaskExecutor` — 该实例的线程模型
- `PipelineContext` (NG) — 渲染管线
- `Frontend` — CJ FFI 或 NAPI 桥接
- `Window` — 平台窗口抽象

### 7.2 窗口抽象层 (Window Abstraction Layers)

```
Ace::PlatformWindow (abstract)     → RequestFrame(), RegisterVsyncCallback()
    ↑
Ace::Window                        → 封装 PlatformWindow, 管理 VSync 回调列表
    ↑                                Lock()/Unlock() 帧同步
Rosen::Window (per-platform)       → 平台特定窗口 + VSyncReceiver
                                     创建 RSSurfaceNode 渲染输出
```

### 7.3 Android 进程模型

```
StageActivity (android.app.Activity)
    └── StageActivityDelegate
        ├── WindowView (android.view.View, 渲染宿主)
        ├── AcePlatformPlugin
        ├── BridgeManager
        └── AceContainerSG
            ├── TaskExecutorImpl (5 runners)
            ├── PipelineContext NG
            └── Rosen::Window
                └── VSyncReceiver ("Window_Android")
```

### 7.4 iOS 进程模型

```
WindowView (UIView)
    └── Rosen::Window
        ├── VSyncReceiver
        └── AceContainerSG
            ├── TaskExecutorImpl
            └── PipelineContext NG
```

### 7.5 OHOS Keels 进程模型

```
WindowView (native C++ view)
    └── PipelineInitializer
        ├── SetUVLoop(uv_loop_t*)    ← 集成 HarmonyOS libuv 事件循环
        ├── StartRSRenderThread()
        └── AceContainerSG
            ├── TaskExecutorImpl
            └── PipelineContext NG
```

OHOS Keels 的独特之处在于使用 `libuv` 作为平台事件循环。`PipelineInitializer` 提供显式的 RSRenderThread 控制。

### 7.6 Preview 进程模型

`AceContainer`（`foundation/arkui/ace_engine/adapter/preview/entrance/ace_container.h`）提供简化的桌面预览生命周期，适用于开发调试。

---

## 8. 看门狗与 ANR 检测 (Watchdog & ANR Detection)

`WatchDog` 监控 **UI 线程**和 **JS 线程**的响应性，由 `AceEngine` 单例管理。`ThreadWatcher` 使用三级状态机检测线程卡死：

```mermaid
stateDiagram-v2
    [*] --> NORMAL
    NORMAL --> WARNING : 3s 无响应
    WARNING --> FREEZE : 2s 仍无响应
    FREEZE --> NORMAL : 线程恢复响应
    FREEZE --> ANR : 输入阻塞 > 5s
```

ANR 检测运行在独立的 `AnrThread` 上，确保不受 UI/JS 线程卡死影响。

**详细的 WatchDog 架构、检测算法和 VSync 超时检查**见 [ProcessView/WatchdogANR.md](ProcessView/WatchdogANR.md)。

---

## 9. 帧调度与性能监控 (Frame Scheduling & Performance Monitoring)

引擎提供多层次的帧性能监控体系：

| 监控器 | 粒度 | 职责 |
|--------|------|------|
| `JankFrameReport` | 帧级 | 位标志追踪卡顿来源（滚动/动画/Swiper） |
| `FrameReport` | FlushVsync 阶段级 | 为每个阶段提供进入/退出性能钩子 |
| `PerfMonitor` | 场景级 | 追踪用户交互场景的帧时间与掉帧率 |
| `ArkUIPerfMonitor` | 组件级 | 按 MonitorTag 记录组件创建/更新/回调耗时 |

**详细的各监控器 API、标志定义和追踪指标**见 [ProcessView/PerformanceMonitoring.md](ProcessView/PerformanceMonitoring.md)。

---

## 10. 仓颉 FFI 线程边界 (Cangjie FFI Thread Boundary)

仓颉 (CJ) 代码通过 FFI 边界与 C++ 核心交互，所有 FFI 调用必须正确处理线程切换。

### 10.1 核心投递函数

**源文件**：`foundation/arkui/ace_engine/frameworks/bridge/cj_frontend/interfaces/cj_ffi/concurrency/cj_concurrency_ffi.cpp`

```cpp
void FfiOHOSAceFrameworkPostTaskToMainThread(void (*callback)())
{
    auto currentObj = Container::CurrentSafely();
    executor->PostTask(
        [task = CJLambda::Create(callback),
         instanceId = currentObj->GetInstanceId()] {
            ContainerScope scope(instanceId);
            task();
        },
        TaskExecutor::TaskType::UI, "CJSPAWNMAIN");
}
```

### 10.2 CJ FFI 线程模式汇总

| 源线程 | 目标线程 | 模式 | 示例 |
|--------|----------|------|------|
| CJ 线程 | UI | `PostTask(UI, "CJSPAWNMAIN")` | 组件创建、属性修改 |
| CJ 线程 | JS | `PostTask(JS, "CJFrontend*")` | 对话框回调、事件回调 |
| UI | CJ 回调 | `CJLambda::Create()` 包装 | 异步结果通知 |

### 10.3 FFI 安全规则

1. **所有 CJ FFI 入口**必须使用 `ContainerScope scope{Container::CurrentIdSafely()};` 建立容器上下文
2. **`CJLambda::Create()`** 用于将仓颉回调包装为 C++ 安全闭包，处理生命周期和线程安全
3. FFI 边界必须验证 **null / size / type**（参见 [ProjectRule.md](ProjectRule.md)）

---

## 11. 线程架构总图 (Complete Thread Architecture)

```mermaid
graph TB
    subgraph Host["宿主平台"]
        VS["VSync Signal"]
        DISP["Native Display"]
    end

    subgraph AppProcess["应用进程 Single Process"]
        subgraph PlatThread["Platform Thread 主线程"]
            LIFE["Activity / UIView / Ability<br/>生命周期"]
            PLUGIN["AcePlatformPlugin"]
        end

        subgraph UIThread["UI Thread priority -15"]
            PIPE["PipelineContext NG"]
            FV["FlushVsync"]
            BUILD["FlushBuild"]
            LAYOUT["FlushLayout"]
            PAINT["FlushRender"]
            SCHED["UITaskScheduler"]
        end

        subgraph JSThread["JS Thread"]
            V8["V8 / ArkTS Runtime"]
            CJ["Cangjie FFI Bridge"]
        end

        subgraph RSThread["RSRenderThread singleton"]
            RSCMD["ProcessCommands"]
            RSANI["Animate"]
            RSRND["Render Skia"]
        end

        subgraph GPUThread["GPU Thread priority -10"]
            GL["OpenGL / Vulkan Context"]
        end

        subgraph IOThread["IO Thread"]
            IMG["Image Loading / File IO"]
        end

        subgraph BGPool["Background Pool"]
            BGN["Worker 1..N"]
        end

        subgraph ANRThread_["ANR Thread"]
            WD["WatchDog ThreadWatcher"]
        end
    end

    VS --> FV
    LIFE -- "PostTask UI" --> PIPE
    FV --> BUILD --> LAYOUT --> PAINT
    PAINT -- "SendMessages" --> RSCMD
    RSCMD --> RSANI --> RSRND
    RSRND --> GL
    RSRND --> DISP
    JSThread -- "PostTask UI" --> UIThread
    UIThread -- "PostTask IO" --> IOThread
    WD -. "heartbeat" .-> UIThread
    WD -. "heartbeat" .-> JSThread
```