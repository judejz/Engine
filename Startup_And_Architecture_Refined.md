# UI Framework & Engine Architecture Deep Dive (Refined)

## 1. Executive Summary

The CJMP engine (CJ Multiplatform) is a high-performance, multi-threaded UI engine evolved from ArkUI-X. It uses **C++** for the core render engine and **CangJie (CJ)** for the application logic. The architecture is **pipeline-driven**, where a `PipelineContext` orchestrates the frame generation loop, synchronized by system VSync signals.

## 2. Platform Startup & Initialization (The "Boot" Sequence)

The startup is a relay race passing control from the OS -> Platform Bridge -> Native Engine -> Application Code.

### 2.1 Platform Entry (OS Specific)

This phase bridges the OS application lifecycle to the C++ engine.

#### 2.1.1 Android Entry (`AceEnv` & JNI)
*   **Java Layer**:
    *   `AceEnv.java`: The static entry point loading `libace.z.so`.
    *   `AcePlatformPlugin.java`: Manages integration with Android `Activity` and `View`.
*   **JNI Layer (`adapter/android/.../jni/`)**:
    *   `JniRegistry.cpp`: The central hub that registers native methods for Java classes.
    *   `WindowViewJni`: Bridges touch events and surface creation from `AcePlatformPlugin` to the engine.
    *   `AceResourceRegister`: Bridges resource requests (textures, assets) from C++ back to Java.
*   **Interaction**: Java calls JNI methods which then route to `UIContentImpl` or `AceContainerSG`.

#### 2.1.2 iOS Entry (`AcePlatformPlugin` & ObjC++)
*   **ObjC Layer**:
    *   `AcePlatformPlugin.mm`: The main entry point initialized by the app delegate or view controller.
    *   `WindowView.mm`: A `UIView` subclass backed by `CAEAGLLayer` for rendering.
*   **Bridge Layer**:
    *   `AceResourceRegisterOC`: The Objective-C counterpart for resource management.
    *   `AceSurfacePlugin`: Manages the CoreAnimation layer interactions.
*   **Interaction**: The `AcePlatformPlugin` (C++ wrapper) is created and acts as the delegate, forwarding lifecycle and events to the `UIContentImpl`.

#### 2.1.3 OpenHarmony (Keels) Entry
*   **Native Layer**:
    *   `VirtualRSWindow.cpp` (or similar Window adapter): The window manager callback.
    *   `Window::SetUIContent`: The specific method where the engine is attached.
*   **Interaction**: Directly instantiates `UIContentImpl::Create(context)` and calls `Initialize`.

### 2.2 Native Bridge: `UIContentImpl`

The `UIContentImpl` is the **Unified Interface** (Facade) that all platforms use to drive the engine. It hides the complexity of the Container and Pipeline from the platform layer.

*   **Location**: `adapter/{platform}/stage/uicontent/ui_content_impl.cpp`
*   **Key Interfaces exposed to Platform**:
    1.  **Lifecycle**: `Initialize()`, `Foreground()`, `Background()`, `Destroy()`.
    2.  **Input**: `ProcessPointerEvent()`, `ProcessKeyEvent()`.
    3.  **Surface**: `NotifySurfaceCreated()`, `NotifySurfaceDestroyed()`, `UpdateViewportConfig()`.
*   **Role**:
    *   Holds the `instanceId`.
    *   Manages the lifecycle of `AceContainerSG`.
    *   Forwards events to the `PipelineContext`.

### 2.3 Platform Interaction Patterns

The interaction between the platform and the engine core (`UIContentImpl`) follows three main patterns:

1.  **Direct C++ Call (OHOS & Internal)**:
    *   The platform code (e.g., `Window` class or `Ability` runtime) directly instantiates `UIContentImpl` and calls its methods.
    *   Example: `window->SetUIContent(...)` calls `UIContent::Create(context)` and then `uiContent->Initialize(...)`.

2.  **JNI Proxy (Android)**:
    *   **Java to C++**: `AcePlatformPlugin.java` and `WindowView.java` call native methods defined in `adapter/android/.../jni/`.
    *   **JNI Layer**: `WindowViewJni.cpp` receives these calls (e.g., `SurfaceCreated`, `DispatchTouchEvent`).
    *   **Registry**: `JniRegistry.cpp` registers these native methods on startup.
    *   **Flow**: Java -> JNI (`WindowViewJni`) -> `UIContentImpl` (via `AceContainerSG` or direct instance lookups).

3.  **Objective-C Delegate (iOS)**:
    *   **ObjC to C++**: `AcePlatformPlugin.mm` acts as a hybrid object. It initializes the C++ `UIContentImpl` directly or via a wrapper.
    *   **Events**: `AcePlatformPlugin` receives system events (touches, lifecycle) and calls the corresponding methods on `UIContentImpl` (e.g., `ProcessPointerEvent`).
    *   **Resource callbacks**: `AceResourceRegisterOC` bridges resource requests from C++ back to Objective-C.

### 2.4 Container Initialization: `AceContainerSG`

The `AceContainerSG` represents a **running instance** of the engine.

1.  **Construction**:

    -   Creates `TaskExecutorImpl` (The Thread Manager).
    -   Initializes `PLATFORM` and `JS` (CJ) threads.

2.  **AttachView()**: This is the heavy lifter.

    -   **Thread Setup**: Initializes remaining threads (`UI`, `IO`, `GPU`, `BACKGROUND`).
    -   **Frontend**: Loads `CJFrontend` via `CJUtils::LoadCjFrontend`.
    -   **Window**: Creates `NG::RosenWindow` (Abstracts the drawing surface and VSync).
    -   **Pipeline**: Creates `NG::PipelineContext` and binds it to the Window and Frontend.

## 3. Core Components Deep Dive

### 3.1 TaskExecutor (`TaskExecutorImpl`)

The engine's central nervous system. It creates and manages the thread pool.

-   **Threads**:
    -   `PLATFORM`: Main OS thread (Activity/View thread).
    -   `UI`: **The Engine Main Thread**. Layout, Measure, Render command generation.
    -   `JS`: CangJie Runtime thread. Application logic.
    -   `GPU`: Submits draw commands (Skia/Rosen) to the GPU.
    -   `IO`: Image decoding, resource loading.
-   **Mechanism**: Uses `TaskRunnerAdapter` (wrapping Android Looper or Apple GCD) to post tasks to specific threads.

### 3.2 Pipeline Context (`NG::PipelineContext`)

The "Conductor" of the rendering orchestra.

-   **Responsibility**: Manages the `FrameNode` tree (the UI element tree).
-   **Managers**: Holds references to `OverlayManager`, `SafeAreaManager`, `FocusManager`, etc.
-   **The Loop**: It owns the `FlushVsync` method, which triggers the rendering pipeline stages (Event -> Animation -> Build -> Layout -> Paint).

### 3.3 The Window Abstraction (`RosenWindow`)

-   **Role**: Abstracts the underlying OS window (SurfaceView on Android, CAEAGLLayer on iOS).
-   **VSync**: It acts as the **source of truth** for the frame loop. It registers a listener with the platform's VSync mechanism (`Choreographer` on Android, `CADisplayLink` on iOS) and forwards the signal to the `PipelineContext`.

### 3.4 CangJie Frontend (`CJFrontend` & `CJPageRouterNG`)

-   **CJFrontend**: The interface between C++ engine and CJ runtime.
-   **CJPageRouterNG**: Manages the page stack for the NG architecture.
    -   **Loading**: When `LoadPage` is called, it creates a root `FrameNode` (Page Node) *before* executing the CJ code.
    -   **Execution**: Calls `CJRuntimeDelegate::LoadAppEntry` to run the CJ bytecode, which then populates the `FrameNode`.

## 4. The Critical Path: Rendering Loop (VSync)

Performance depends on this loop executing within 16.6ms (60fps).

1.  **Signal**: OS VSync fires -> Platform `VSyncReceiver` -> `RosenWindow::RequestNextVsync` callback.
2.  **Dispatch**: `RosenWindow` posts a task to the **UI Thread**.
3.  **Pipeline Flush** (`PipelineContext::FlushVsync`):

    -   **FlushEvents**: Process accumulated touch/input events.
    -   **FlushAnimation**: Update interpolation values (curves).
    -   **FlushBuild**: If state changed, re-execute UI creation logic (CJ side).
    -   **FlushLayout**: Measure and arrange `FrameNode`s (`DirtyLayoutNodes`).
    -   **FlushRender**: Generate render instructions (`RSTransaction`).

4.  **Commit**: `RosenWindow` commits the transaction to the Render Service (RS).
5.  **Composite**: The Render Service (separate process/thread) composites layers and swaps buffers.

## 5. Architecture Diagram

```mermaid
graph TD
    subgraph Platform [Platform Layer]
        OS[OS Window / VSync]
        Bridge[UIContentImpl]
    end

    subgraph Core [Engine Core]
        Container[AceContainerSG]
        TE[TaskExecutor]
        PC[PipelineContext NG]
        RW[RosenWindow]
    end

    subgraph Runtime [CJ Runtime]
        CJF[CJFrontend]
        Router[CJPageRouterNG]
        App[Application Code]
    end

    OS -->|1. Init| Bridge
    Bridge -->|2. Create| Container
    Container -->|3. Init| TE
    Container -->|4. Create| RW
    Container -->|5. Create| PC
    Container -->|6. Load| CJF

    RW -->|VSync Signal| PC
    PC -->|FlushVsync| PC
    PC -->|Layout/Paint| RW
    RW -->|Commit| OS

    CJF -->|RunPage| Router
    Router -->|LoadAppEntry| App
    App -->|Build UI| PC
```

