# Engine Thread Model

## Core Architecture

The engine's thread model is built around a composition of `ThreadModelImpl`, `ThreadContainer`, and `TaskRunners`. It abstracts the underlying platform's threading mechanisms to provide a consistent task execution environment for the engine.

### ThreadModelImpl
`ThreadModelImpl` is the central class that manages the thread model. It initializes and holds the `ThreadContainer` and `TaskRunners`. It provides a factory method `CreateThreadModel` to instantiate the appropriate threading configuration based on the platform and engine requirements (e.g., whether to use an existing event runner, if a GPU thread is needed).

### ThreadContainer
`ThreadContainer` manages the lifecycle and identification of the key threads:
- **Platform Thread**: The main thread interacting with the OS.
- **UI Thread**: The thread where the UI tree (ArkUI component tree) is constructed and manipulated. It is driven by the **VSync Signal** (from Rosen Window Manager).
    - **VSync Mechanism**: The system's VSync thread invokes a callback (e.g., in `RosenWindow`), which then posts a task to the `UI` thread to trigger the next frame's animation and rendering pipeline (`OnVsync`).
  - **GPU Thread**: The thread responsible for rasterization and submitting draw commands to the GPU.
- **IO Thread**: A dedicated, serial thread primarily used for **animated image decoding** (GIF/APNG) to prevent UI blocking. While named "IO", its current usage is limited, but its serial nature is critical for thread-unsafe decoding tasks, distinguishing it from the concurrent `BACKGROUND` pool.

### Background Thread Pool
The `BACKGROUND` task type is handled by a separate mechanism distinct from the key threads above.
- **Role**: Executes low-priority, independent tasks (e.g., image cache writing, GC triggers) that do not require UI access or thread affinity.
- **Mechanism**: Managed by the `BackgroundTaskExecutor` singleton, utilizing a **thread pool** (default 4 threads) instead of a single event loop.
- **Usage**: Accessed via `TaskExecutor` with `TaskType::BACKGROUND`.
- **Constraints**: Does not support synchronous tasks (`PostSyncTask`) and does not guarantee execution order or thread affinity.

### TaskRunners
`TaskRunners` is a holder class that provides access to the `TaskRunnerAdapter` for each of the key threads (Platform, UI, GPU, IO). It ensures that tasks can be posted to the correct thread from anywhere in the engine.

### TaskExecutor
`TaskExecutor` (and its implementation `TaskExecutorImpl`) is the high-level interface used by the engine components to post tasks. It uses `TaskRunnerAdapter` internally but provides a more semantic API (using `TaskType` enum like `UI`, `BACKGROUND`, `IO`, `GPU`).

### TaskWrapper
`TaskWrapper` is an interface that allows wrapping tasks before they are executed. This is primarily used for:
- **Containerization**: Setting up `ContainerScope` so that tasks know which instance they belong to.
- **Tracing**: Adding trace markers for performance analysis.
- **Interception**: Custom logic required before/after task execution.

While concrete implementations are often context-specific (e.g. created via lambdas in `TaskExecutorImpl`), the interface enables flexible task decoration.

## Low-Level Event Loop Abstraction

The `TaskRunnerAdapter` relies on a lower-level event loop mechanism provided by `AppExecFwk`.

### TaskRunnerAdapter
`TaskRunnerAdapter` is an abstraction over the underlying platform's event loop or thread mechanism. It provides a common interface for posting tasks, supporting delayed tasks and tasks with different priorities.

### TaskRunnerAdapterImpl
`TaskRunnerAdapterImpl` is the concrete implementation of `TaskRunnerAdapter`. It wraps the lower-level `EventRunner` and `EventHandler` to execute tasks.

### EventRunner
`EventRunner` is a low-level class responsible for managing the event loop for a thread. It acts as a facade, delegating the actual work to an `EventInnerRunner`. It can create a new thread or run on an existing one.

### EventInnerRunner
`EventInnerRunner` is the abstract base class for the internal implementation of `EventRunner`. It defines the interface for running and stopping the event loop and managing the `EventQueue`.

### EventRunnerImpl
`EventRunnerImpl` is a concrete implementation of `EventInnerRunner` for generic threads. It implements the standard event loop logic, fetching events from the `EventQueue` and dispatching them to `EventHandler`s.

### PlatformEventRunner
`PlatformEventRunner` is a concrete implementation of `EventInnerRunner` that integrates with the platform's native event loop.
- **Example**: On iOS, it wraps `IOSMessageLoop` to ensure that engine tasks can coexist with the native iOS main loop.
- **Role**: Allows the engine to run on the system's main thread without blocking native platform events.

### EventQueue
`EventQueue` holds the pending events (tasks) to be executed by the `EventRunner`. It supports priority-based scheduling and delayed execution. It uses an `IoWaiter` to wait for new events or IO readiness.

### ThreadCollector
`ThreadCollector` is a singleton helper class responsible for reclaiming resources of threads that have finished execution, ensuring clean shutdown and resource management.

## Event Handler Hierarchies

There are distinct `EventHandler` hierarchies for different purposes:

### 1. Task Dispatching (AppExecFwk)
*   **EventHandler**: The primary class used by `TaskRunnerAdapterImpl` to post tasks to an `EventRunner`.

### 2. UI Event Handling (ArkUI)
*   **AceEventHandler**: An abstract class in the ArkUI layer for handling frontend events (e.g., touch, gestures). It is **not** for thread task dispatching but for routing UI events.
*   **CJEventHandler**: A concrete implementation of `AceEventHandler` for the CJ (Cangjie) frontend.

### 3. IO/Timer Handling (Utils)
*   **Keels::Utils::EventHandler**: A base class for low-level IO/Timer events.
*   **IOEventHandler**: Handles file descriptor events (part of `EventReactor`).
*   **TimerEventHandler**: Handles timer-based events.

## Render Service Threads vs. Engine Threads

### GPU Thread (Engine Layer)
**[DEPRECATED]** The "GPU Thread" managed by `ThreadModelImpl` (and `ThreadContainer`) is part of the **Engine (ArkUI) layer**.
- **Role**: Historically responsible for **rasterization**—converting the render tree (DisplayList) into GPU draw commands (e.g., via Skia/Drawing).
- **Current Status**: In the modern **Stage Model**, this thread is **deprecated** and effectively disabled. Tasks posted to `TaskType::GPU` are routed to the **UI Thread** to avoid thread switching overhead and simplify synchronization.
- **Mechanism**: It uses the standard **Task Runner** model (`TaskRunnerAdapter`, `EventRunner`). It processes tasks posted via `TaskExecutor` (TaskType::GPU).
- **Usage**: Previously used for offloading heavy drawing operations. Currently, `TaskType::GPU` is an alias for `TaskType::UI` in most configurations.

### RSRenderThread (Rosen Layer)
The `RSRenderThread` (often referred to as `RSMainThread` or `RSUniRenderThread` in the code) belongs to the **Rosen Render Service** layer (a lower-level graphics subsystem).
- **Role**: It acts as the **Compositor**. It takes the drawn content (surfaces/layers) produced by the Engine's GPU thread (and other processes) and composites them onto the screen.
- **Mechanism**:
    - It uses `EventRunner` and `EventHandler` for its loop.
    - **Key Difference**: It is heavily driven by **VSync** signals (`RequestNextVSync`).
    - Unlike a pure task worker, its execution flow is synchronized with the hardware display refresh rate. It has a specialized `Render()` loop that runs every VSync frame.
- **Implementations**:
    - `RSMainThread`: The singleton managing the main render service loop.
    - `RSUniRenderThread`: A specialized thread for Unified Rendering mode.

## Class Diagram

```mermaid
classDiagram
    class ThreadModelImpl {
        -ThreadContainer threadContainer_
        -TaskRunners taskRunners_
        +CreateThreadModel(bool useCurrentEventRunner, bool hasUiThread, bool useGpuThread) ThreadModelImpl
        +GetTaskRunners() TaskRunners
    }

    class ThreadContainer {
        +RefPtr~TaskRunnerAdapter~ platformThread
        +RefPtr~TaskRunnerAdapter~ uiThread
        +RefPtr~TaskRunnerAdapter~ gpuThread
        +RefPtr~TaskRunnerAdapter~ ioThread
    }

    class TaskExecutor {
        <<interface>>
        +PostTask(Task&& task, TaskType type) bool
    }

    class TaskExecutorImpl {
        -RefPtr~TaskRunnerAdapter~ platformRunner_
        -RefPtr~TaskRunnerAdapter~ uiRunner_
        -RefPtr~TaskRunnerAdapter~ gpuRunner_
        -shared_ptr~TaskWrapper~ taskWrapper_
    }
    
    class TaskWrapper {
        <<interface>>
        +Call(Task& task)
        +WillRunOnCurrentThread()
    }

    class TaskRunnerAdapter {
        <<interface>>
        +PostTask(function~void()~ task)
    }

    class TaskRunnerAdapterImpl {
        -shared_ptr~EventHandler~ eventHandler_
        -shared_ptr~EventRunner~ eventRunner_
    }

    class EventRunner {
        -shared_ptr~EventInnerRunner~ innerRunner_
        +Create(bool inNewThread)
        +Run()
    }

    class EventInnerRunner {
        <<abstract>>
        +Run()*
        #shared_ptr~EventQueue~ queue_
    }

    class EventRunnerImpl {
        +Run()
    }

    class PlatformEventRunner {
        -shared_ptr~PlatformIoWaiter~ ioWaiter_
        +Run()
    }

    class EventHandler {
        +PostTask(function~void()~ task)
    }
    
    class AceEventHandler {
        <<abstract>>
        +HandleAsyncEvent(EventMarker& marker)
    }
    
    class CJEventHandler {
        +HandleAsyncEvent(EventMarker& marker)
    }

    ThreadModelImpl *-- ThreadContainer
    ThreadModelImpl *-- TaskRunners
    ThreadContainer o-- TaskRunnerAdapter
    TaskExecutor <|-- TaskExecutorImpl
    TaskExecutorImpl --> TaskRunnerAdapter : uses
    TaskExecutorImpl --> TaskWrapper : uses
    TaskRunnerAdapter <|-- TaskRunnerAdapterImpl
    TaskRunnerAdapterImpl *-- EventRunner
    TaskRunnerAdapterImpl *-- EventHandler
    EventHandler ..> EventRunner : sends events to
    EventRunner *-- EventInnerRunner
    EventInnerRunner <|-- EventRunnerImpl
    EventInnerRunner <|-- PlatformEventRunner
    AceEventHandler <|-- CJEventHandler

    class RSMainThread {
        -shared_ptr~EventHandler~ handler_
        -shared_ptr~EventRunner~ runner_
        +RequestNextVSync()
        +Render()
    }
    RSMainThread --> EventHandler : uses

    class BackgroundTaskExecutor {
        +GetInstance()
        +PostTask(Task task)
    }
    TaskExecutorImpl ..> BackgroundTaskExecutor : uses (BACKGROUND)
```
