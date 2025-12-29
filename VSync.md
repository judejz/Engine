# VSync Control Flows (Android)

This document describes the VSync control flow starting at two `CreateVSyncReceiver(...)` callsites:

- Render thread path: `foundation/graphic/graphic_2d/rosen/modules/render_service_client/core/pipeline/rs_render_thread.cpp:333`
- Window/ArkUI path: `foundation/arkui/ace_engine/adapter/android/entrance/java/jni/virtual_rs_window.cpp:788`

Both paths end up using the same `VSyncReceiver` interface but with different consumer threads (RenderThread vs Window handler thread).

## Common VSync Stack (Android)

Regardless of the callsite, the Android stack is:

- `VSyncReceiver` (public API used by callers)
- `VSyncReceiverAndroid` (adapter; created by `RSRenderServiceClient::CreateVSyncReceiver`)
  - Source: `foundation/appframework/graphic_2d/android/rs_render_service_client.cpp:37`
  - Key behavior: converts a vsync signal into a task posted onto the caller-provided `AppExecFwk::EventHandler` (`PostTask`) (`rs_render_service_client.cpp:61-70`)
- `RSVsyncClientAndroid` (low-level vsync client; owns a dedicated VSync thread)
  - Source: `foundation/appframework/graphic_2d/android/rs_vsync_client_android.cpp:32-105`
  - Key behavior:
    - Starts its own thread in the constructor (`rs_vsync_client_android.cpp:32-37`)
    - Creates an `ALooper` and obtains `AChoreographer` on that thread (`rs_vsync_client_android.cpp:89-90`)
    - Requests the next frame via `AChoreographer_postFrameCallback(...)` (`rs_vsync_client_android.cpp:67-70`)
    - Receives the vsync on that thread via `OnVsync(...)` and runs `vsyncCallback_` (`rs_vsync_client_android.cpp:50-58`)

Implication: on Android, each `VSyncReceiverAndroid::Init()` creates an `RSVsyncClientAndroid`, and each `RSVsyncClientAndroid` starts its own dedicated `VsyncThreadMain()` thread (`rs_vsync_client_android.cpp:32-37`, `84-97`).

## Flow A: RenderThread (`RSRenderThread`) Control Flow

This path is used by the render-service client render thread.

### A1. Create the receiver (on RenderThread startup)

1. `RSRenderThread::RenderLoop()` creates an `EventRunner` and an `EventHandler` owned by the RenderThread:
   - `runner_ = AppExecFwk::EventRunner::Create(false);` (`rs_render_thread.cpp:330`)
   - `handler_ = std::make_shared<AppExecFwk::EventHandler>(runner_);` (`rs_render_thread.cpp:331`)
2. It creates a `VSyncReceiver` bound to that handler:
   - `receiver_ = rsClient->CreateVSyncReceiver(name, handler_);` (`rs_render_thread.cpp:333`)
3. It initializes the receiver:
   - `receiver_->Init();` (`rs_render_thread.cpp:338`)
4. It runs the event loop on the RenderThread:
   - `runner_->Run();` (`rs_render_thread.cpp:370-372`)

Where `CreateVSyncReceiver` goes:

- `rsClient` is `RSRenderServiceClient` (`rs_render_thread.cpp:332`)
- On Android, `RSRenderServiceClient::CreateVSyncReceiver(...)` returns `VSyncReceiverAndroid` (`foundation/appframework/graphic_2d/android/rs_render_service_client.cpp:94-98`)
- `VSyncReceiverAndroid::Init()` constructs `RSVsyncClientAndroid` (`rs_render_service_client.cpp:45-53`), which spawns the dedicated VSync thread (`rs_vsync_client_android.cpp:32-37`)

### A2. Request the next vsync (from RenderThread logic)

RenderThread requests vsyncs in multiple places; a direct example:

- `RSRenderThread::RecvTransactionData(...)` enqueues commands and then calls `RequestNextVSync()` (`rs_render_thread.cpp:231-244`)

`RSRenderThread::RequestNextVSync()` does:

1. Builds a `VSyncReceiver::FrameCallback` with `callbackWithId_` that calls back into `RSRenderThread::OnVsync(...)`:
   - Lambda binding: `this->OnVsync(timestamp, frameCount)` (`rs_render_thread.cpp:251-255`)
2. Calls `receiver_->RequestNextVSync(fcb)` (`rs_render_thread.cpp:256-257`)

### A3. Deliver the vsync and run the render loop

The vsync delivery crosses three threads:

1. RenderThread (caller)
   - Calls `receiver_->RequestNextVSync(...)` (`rs_render_thread.cpp:256-257`)
2. VSyncThread (owned by `RSVsyncClientAndroid`)
   - `RSVsyncClientAndroid::RequestNextVsync()` posts an `AChoreographer` callback (`rs_vsync_client_android.cpp:61-72`)
   - `AChoreographer` triggers `RSVsyncClientAndroid::OnVsync(...)` on the VSyncThread (`rs_vsync_client_android.cpp:50-58`)
3. RenderThread (consumer)
   - `VSyncReceiverAndroid` posts the user callback onto the RenderThread’s `handler_` (`rs_render_service_client.cpp:61-70`)
   - The posted task runs on the RenderThread event loop (`runner_->Run()`), eventually calling `RSRenderThread::OnVsync(...)` (`rs_render_thread.cpp:375-392`)
   - `RSRenderThread::OnVsync(...)` assigns `timestamp_` and then executes `mainFunc_()` when there are active windows (`rs_render_thread.cpp:384-387`)

### A4. Shutdown behavior

`RSRenderThread::Stop()` tears down the consumer side:

- Removes queued events and clears `handler_` (`rs_render_thread.cpp:214-217`)
- Drops `receiver_` (`rs_render_thread.cpp:218`)
- Stops the `EventRunner` and joins the RenderThread (`rs_render_thread.cpp:219-225`)

When `VSyncReceiverAndroid` and its internal `RSVsyncClientAndroid` are destroyed, `RSVsyncClientAndroid` stops its VSyncThread by setting `running_ = false`, waking the looper, and joining (`rs_vsync_client_android.cpp:39-48`).

## Flow B: Window/ArkUI (`Window`) Control Flow

This path is used by the ArkUI window adapter on Android.

### B1. Create the receiver (Window setup)

In `Window::CreateVSyncReceiver(...)`:

1. Fetches the singleton interface wrapper:
   - `auto& rsClient = Rosen::RSInterfaces::GetInstance();` (`virtual_rs_window.cpp:787`)
2. Creates a vsync receiver bound to the provided `handler`:
   - `receiver_ = rsClient.CreateVSyncReceiver("Window_Andorid", handler);` (`virtual_rs_window.cpp:788`)
3. Initializes it:
   - `VsyncError ret = receiver_->Init();` (`virtual_rs_window.cpp:789`)

Where `CreateVSyncReceiver` goes:

- `RSInterfaces::CreateVSyncReceiver(name, looper)` delegates to its internal `RSRenderServiceClient` (`foundation/graphic/graphic_2d/rosen/modules/render_service_client/core/transaction/rs_interfaces.cpp:216-220`)
- On Android, `RSRenderServiceClient::CreateVSyncReceiver(...)` returns `VSyncReceiverAndroid` (`foundation/appframework/graphic_2d/android/rs_render_service_client.cpp:94-98`)
- `VSyncReceiverAndroid::Init()` creates an `RSVsyncClientAndroid` (and its VSyncThread) (`rs_render_service_client.cpp:45-53`, `rs_vsync_client_android.cpp:32-37`)

### B2. Request the next vsync (Window-side)

Two request entrypoints exist; both end up calling `receiver_->RequestNextVSync(...)` with `callback_` (not `callbackWithId_`):

- `Window::RequestVsync(...)` builds a callback that calls `vsyncCallback->onCallback(timestamp, 0)` and requests vsync (`virtual_rs_window.cpp:767-779`)
- `Window::RequestNextVsync(...)` accepts a `std::function<void(int64_t, void*)>` and requests vsync (`virtual_rs_window.cpp:797-807`)

### B3. Deliver the vsync to the Window handler thread

This mirrors Flow A’s “three-thread hop”, but the consumer thread is whatever thread owns the `handler` passed into `CreateVSyncReceiver(...)`:

1. Window thread (caller)
   - Calls `receiver_->RequestNextVSync(fcb)` (`virtual_rs_window.cpp:777-778` or `806-807`)
2. VSyncThread (owned by `RSVsyncClientAndroid`)
   - Receives `AChoreographer` callbacks and executes the internal `vsyncCallback_` (`rs_vsync_client_android.cpp:50-58`)
3. Window handler thread (consumer)
   - Runs the user callback because `VSyncReceiverAndroid` posts it via `handler->PostTask(...)` (`rs_render_service_client.cpp:61-70`)

### B4. Shutdown behavior

When the `Window` instance is destroyed (e.g., activity finish):

- The `Window` destructor releases its `receiver_` shared pointer (`virtual_rs_window.cpp:199`, implicitly via member destruction).
- `VSyncReceiverAndroid` destructor runs, releasing `client_` (`rs_render_service_client.cpp:40-44`).
- `RSVsyncClientAndroid` destructor runs, stops the VSync thread, wakes the looper, and joins (`rs_vsync_client_android.cpp:39-48`).

## Key Differences Between the Two Flows

- Consumer thread
  - RenderThread flow posts onto `RSRenderThread`’s private `EventRunner` (`rs_render_thread.cpp:330-372`)
  - Window flow posts onto the `handler` supplied by the ArkUI layer (`virtual_rs_window.cpp:782-795`)
- Callback shape
  - RenderThread uses `FrameCallback.callbackWithId_` to receive `(timestamp, frameCount)` (`rs_render_thread.cpp:251-255`)
  - Window typically uses `FrameCallback.callback_` to receive `(timestamp, userData)` (`virtual_rs_window.cpp:772-776`, `802-805`)
- Thread-hop policy
  - Both flows avoid doing “real work” on the Android `AChoreographer` callback thread by hopping onto the consumer’s `EventHandler` (`rs_render_service_client.cpp:61-70`)

## Thread Creation Analysis

The project employs several thread creation patterns, ranging from modern C++ standard threads to platform-specific abstractions.

### 1. Dedicated `std::thread` with EventLoop (e.g., `RSRenderThread`)

The RenderThread is a singleton that manages its own dedicated thread. It combines `std::thread` for lifecycle with `AppExecFwk::EventRunner` for event processing.

-   **Creation**: `RSRenderThread::Start()` explicitly spawns a `std::thread`.
    -   Source: `foundation/graphic/graphic_2d/rosen/modules/render_service_client/core/pipeline/rs_render_thread.cpp:198`
    -   Code: `thread_ = std::make_unique<std::thread>([this] { this->RSRenderThread::RenderLoop(); });`
-   **Loop Initialization**: Inside `RenderLoop()`, it attaches an `EventRunner` to the *current* thread (the one just spawned).
    -   Source: `rs_render_thread.cpp:330`
    -   Code: `runner_ = AppExecFwk::EventRunner::Create(false);` (false = do not spawn new thread, use current)
-   **Execution**: It then runs the loop via `runner_->Run()`.

### 2. Dedicated `std::thread` with Platform Looper (e.g., `RSVsyncClientAndroid`)

The Android VSync client also manages its own thread but uses Android's `ALooper` instead of the project's `EventRunner`.

-   **Creation**: `RSVsyncClientAndroid` constructor spawns a `std::thread`.
    -   Source: `foundation/appframework/graphic_2d/android/rs_vsync_client_android.cpp:36`
    -   Code: `vsyncThread_ = std::make_unique<std::thread>(func);`
-   **Loop Initialization**: The thread entry point `VsyncThreadMain` prepares an Android Looper.
    -   Source: `rs_vsync_client_android.cpp:89`
    -   Code: `looper_ = ALooper_prepare(0);`
-   **Execution**: It polls the looper via `ALooper_pollOnce`.

### 3. EventRunner-managed Thread

The `EventRunner` class provides a high-level abstraction to spawn a thread and immediately start an event loop on it.

-   **Creation**: `EventRunner::Create("ThreadName")` uses `std::thread` internally.
    -   Source: `foundation/appframework/ability/ability_runtime/cross_platform/frameworks/native/base/event_handler/src/event_runner.cpp:142`
    -   Code: `std::make_unique<std::thread>(EventRunnerImpl::ThreadMain, ...)`
-   **Usage**: Used by various background workers that need a standard event loop without custom thread management.

### 4. POSIX Threads (Low-level Wrapper)

For cases requiring specific thread attributes (stack size, priority, detachment) not exposed by `std::thread`, the project uses a wrapper around `pthread_create`.

-   **Wrapper**: `CreatePThread` in `thread_ex.cpp`.
    -   Source: `utils/c_utils/base/src/thread_ex.cpp:58`
    -   Key Features: Sets `pthread_attr_setdetachstate`, `pthread_attr_setstacksize`, and handles thread naming via `prctl`.

