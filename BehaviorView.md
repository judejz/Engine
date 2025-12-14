# Architectural Behavior View

## Thread model

### 1. Core Abstraction: Task-Based Execution
The engine employs a **Task-Based Concurrency Model** rather than raw thread management. The central coordinator is the `TaskExecutor`, which dispatches units of work (`Task`) to specific logical threads.

*   **TaskExecutor**: High-level API for posting tasks.
*   **EventRunner / EventHandler**: The low-level cross-platform abstraction that manages the event loop. It adapts to the native platform's message queue (e.g., Android `Looper`, iOS `CFRunLoop`).

### 2. Thread Roles & Responsibilities

The engine segregates work into distinct execution contexts to maintain UI responsiveness and parallelism:

| Thread Type | Responsibility | Implementation Note |
| :--- | :--- | :--- |
| **PLATFORM** | host OS main thread. Handles lifecycle, input events, and vsync signals. | Wraps Android Main Looper or iOS Main RunLoop. |
| **UI** | The "Main" engine thread. Handles the Component Tree, Layout, and Semantics. | Can be same as PLATFORM or separate. |
| **GPU** | Rasterization and GPU command submission. | Decoupled from UI to allow smooth animations even if layout is heavy. |
| **JS** | Executes the application logic (JavaScript/ArkTS runtime). | Isolated to prevent business logic from freezing the UI. |
| **IO** | Blocking I/O operations (Image decoding, resource loading). | Prevents disk/network waits on frame-critical threads. |
| **BACKGROUND** | Low-priority generic tasks. | A pool of worker threads managed by `BackgroundTaskExecutor`. |

### 3. Platform Integration Strategy

The threading model is designed to sit *on top* of the host system rather than fighting it:

*   **Android**: The `PlatformEventRunner` dynamically loads `libandroid.so` to hook into the native `ALooper`. It uses `timerfd` to wake the looper for delayed tasks, ensuring the engine behaves like a native Android citizen.
*   **iOS**: The `PlatformEventRunner` wraps the iOS `RunLoop`, allowing ArkUI to interleave its tasks with standard iOS UI events.

### 4. Concurrency Mechanisms

*   **Task Priorities**: Tasks are scheduled with priorities (`VIP`, `IMMEDIATE`, `HIGH`, `LOW`, `IDLE`) to ensure critical frame updates preempt background work.
*   **Container Scope**: `ContainerScope` uses Thread-Local Storage (TLS) to associate tasks on shared threads (like IO/GPU) with the specific Engine Instance that requested them.

    #### Example: Multi-Instance Task Isolation
    When multiple App Instances share the same GPU Thread, `ContainerScope` ensures the GPU thread knows *which* instance it is currently serving.

    ```cpp
    // Conceptual implementation from TaskExecutorImpl
    TaskExecutor::Task WrapTaskWithContainer(Task&& task, int32_t instanceId) {
        // 1. Capture the Instance ID when the task is CREATED
        return [task, instanceId]() {
            // 2. On the Target Thread (e.g. GPU), set the Thread-Local scope
            //    This effectively "switches" the thread's context to this Instance.
            ContainerScope scope(instanceId); 
            
            // 3. Execute the task. 
            //    Any call to Container::Current() inside here returns 'instanceId'
            task(); 
            
            // 4. Scope destructor restores the previous context automatically
        };
    }
    ```

*   **Safety**: The `TaskExecutorImpl` includes deadlock detection logic for synchronous task posting (`OnPreSyncTask`).

## Key Logical Flows (Sequence)

### Flow 1: Startup & Initialization

This flow establishes the connection between the OS Window and the Engine's Rendering Pipeline.

**Key Functions:**
*   **Event Loop**: `PlatformEventRunner` distributes events from the OS (e.g., Android Looper).
*   **Lifecycle**: `AppMain` -> `Application` -> `AbilityStage` -> `CJAbility::OnForeground`.
*   `Window::SetUIContent`: The orchestration layer that connects the OS window to the ArkUI engine.
*   `UIContentImpl::Initialize`: Initializes the engine instance and binds it to the window.
*   `AceContainerSG::AttachView`: Binds the OS Window to the Engine. (SG = Scene Graph)
*   `PipelineContext::SetupRootElement`: Creates the Root Node of the Component Tree.
*   `CJFrontend::RunPage`: Loads the application logic.

```mermaid
sequenceDiagram
    participant OS as OS Event Loop (Android Looper)
    participant Runner as PlatformEventRunner
    participant App as AppMain/Application
    participant Ability as CJAbility
    participant Window as Window (Rosen)
    participant UIContent as UIContentImpl
    participant Container as AceContainerSG
    participant Pipeline as PipelineContext (NG)
    participant Frontend as Frontend (CJ)

    OS->>Runner: pollInner() -> Run()
    Runner->>App: DistributeEvent() -> DispatchOnForeground()
    App->>Ability: OnForeground()
    Ability->>Window: SetUIContent(window)
    Window->>UIContent: UIContentImpl::Initialize(window, url)
    UIContent->>Container: AceContainerSG::CreateContainer()
    UIContent->>Container: AceContainerSG::SetView(window)
    Container->>Container: AceContainerSG::AttachView()
    Container->>Pipeline: new PipelineContext()
    Container->>Pipeline: PipelineContext::SetupRootElement()
    Pipeline->>Pipeline: Create RootNode & AttachToMainTree()
    Container->>Frontend: CJFrontend::AttachPipelineContext()
    UIContent->>Container: AceContainerSG::RunPage(url)
    Container->>Frontend: CJFrontend::RunPage(url)
    Frontend->>Pipeline: Build Component Tree
```

### Flow 2: The "Frame" Loop (Rendering)

Driven by VSync, this loop updates the state, calculates layout, and produces drawing commands.

**Key Functions:**
*   `PipelineContext::FlushVsync`: Main loop driver.
*   `PipelineContext::FlushBuild`: Re-builds dirty parts of the Component Tree.
*   `UITaskScheduler::FlushLayoutTask`: Executes `Measure` and `Layout` on dirty nodes.
*   `UITaskScheduler::FlushRenderTask`: Records drawing commands (`PaintWrapper`).
*   `PipelineContext::FlushMessages`: Submits commands to the Render Service.

```mermaid
sequenceDiagram
    participant VSync as VSync Signal
    participant Pipeline as PipelineContext
    participant Scheduler as UITaskScheduler
    participant Components as Component Tree
    participant Render as RenderService

    VSync->>Pipeline: PipelineContext::OnVsyncEvent()
    Pipeline->>Pipeline: PipelineContext::FlushVsync()
    Pipeline->>Pipeline: PipelineContext::FlushAnimation() & FlushTouchEvents()
    Pipeline->>Pipeline: PipelineContext::FlushBuild()
    Pipeline->>Components: Update Dirty Nodes (Re-build)
    Pipeline->>Scheduler: UITaskScheduler::FlushTask()
    Scheduler->>Components: FrameNode::Measure() & Layout()
    Scheduler->>Components: FrameNode::Render() (Record Draw Cmds)
    Pipeline->>Pipeline: PipelineContext::FlushMessages()
    Pipeline->>Render: Submit Commands
```

### Flow 3: Input Handling

Converts raw OS events into semantic actions within the UI.

**Key Functions:**
*   `AceView::HandleTouchEvent`: Platform adapter receives event.
*   `PipelineContext::OnTouchEvent`: Engine entry point.
*   `EventManager::TouchTest`: Performs **Hit Testing** to find target nodes.
*   `EventManager::DispatchTouchEvent`: Delivers events to targets.

```mermaid
sequenceDiagram
    participant Touch as Touch Event
    participant View as AceView
    participant Pipeline as PipelineContext
    participant EventMgr as EventManager
    participant Root as RootNode
    participant Target as Target Node

    Touch->>View: AceView::HandleTouchEvent()
    View->>Pipeline: PipelineContext::OnTouchEvent()
    
    alt Touch DOWN
        Pipeline->>EventMgr: EventManager::TouchTest()
        EventMgr->>Root: FrameNode::TouchTest() (Hit Test Traversal)
        Root->>Target: Collect TouchTargets
        Target-->>EventMgr: Add to TouchTestResults
    else Touch MOVE
        Pipeline->>Pipeline: Buffer Event (for VSync)
        Pipeline->>Pipeline: PipelineContext::RequestFrame()
    else Touch UP
        Pipeline->>EventMgr: EventManager::DispatchTouchEvent()
        EventMgr->>Target: Dispatch Event
        Target->>Target: Handle Event
        Target->>Pipeline: FrameNode::MarkDirty()
        Pipeline->>Pipeline: PipelineContext::RequestFrame()
    end
```
