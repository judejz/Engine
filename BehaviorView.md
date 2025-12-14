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
1.  **OS** launches App -> `Ability::OnCreate`.
2.  `Ability` creates `Window`.
3.  `Ability` creates `UIContent` and binds it to `Window`.
4.  `UIContent` initializes `AceContainer`.
5.  `AceContainer` spins up `TaskExecutor` threads and creates `PipelineContext`.
6.  `PipelineContext` loads the `Frontend` (e.g., loads the JS Bundle).

### Flow 2: The "Frame" Loop (Rendering)
1.  **VSync** signal arrives from OS -> `Window`.
2.  `Window` notifies `PipelineContext`.
3.  `PipelineContext` triggers **Flush**:
    *   **FlushBuild**: Run JS/Native code to update the Element Tree.
    *   **FlushLayout**: Recalculate positions for dirty nodes in the Render Tree.
    *   **FlushRender**: Record drawing commands.
4.  Commands are sent to the `GPU Thread` for rasterization.

### Flow 3: Input Handling
1.  **Touch** event -> `Window` -> `AceContainer`.
2.  `AceContainer` converts OS event to `ACE` standard event.
3.  `PipelineContext` performs **Hit Test** on the Render Tree.
4.  Event dispatched to the target node (bubbling/capturing).
5.  Node updates state -> marks itself "Dirty" -> triggers **Flow 2**.
