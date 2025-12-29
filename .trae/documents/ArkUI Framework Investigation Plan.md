I have researched the codebase and identified the key components for the UI framework's startup, engine, pipeline, and graphics. Here is a comprehensive investigation plan to cover every detail.

# UI Framework & Engine Deep Dive Plan

## 1. Platform Startup & Entry Points
**Goal:** Trace the initialization flow from the OS entry point to the creation of the Ace Engine instance for each platform.

### Sub-tasks:
*   **Android Startup:**
    *   Investigate `foundation/arkui/ace_engine/adapter/android/entrance/java/src/ohos/ace/adapter/AceEnv.java` and `AcePlatformPlugin.java` for the Java-side initialization.
    *   Analyze `foundation/arkui/ace_engine/adapter/android/entrance/java/jni/` to understand the JNI bridge.
    *   Trace `UIContentImpl::InitializeInner` in `adapter/android/stage/uicontent/ui_content_impl.cpp` to see `AceContainerSG` creation.
*   **iOS Startup:**
    *   Investigate `foundation/arkui/ace_engine/adapter/ios/entrance/AcePlatformPlugin.mm` and `WindowView.mm`.
    *   Trace the `AceContainerSG` creation in `adapter/ios/stage/uicontent/ui_content_impl.cpp`.
*   **OpenHarmony (ohos) Startup:**
    *   Investigate `foundation/arkui/ace_engine/adapter/ohos_keels/entrance/` files like `pipeline_initializer.cpp`.
    *   Confirm the startup flow in `adapter/ohos_keels/stage/uicontent/ui_content_impl.cpp`.

## 2. Engine Core & Lifecycle
**Goal:** Understand how the `AceEngine` manages instances (`Container`) and how the frontend is attached.

### Sub-tasks:
*   **AceEngine:** Analyze `frameworks/core/common/ace_engine.cpp` to understand `AddContainer`, `GetContainer`, and global state management.
*   **Container:** Study `frameworks/core/common/container.h` and its platform-specific implementations (e.g., `AceContainerSG`) to understand the lifecycle (OnCreate, OnShow, OnHide, OnDestroy).
*   **Frontend Attachment:** Investigate how the `Frontend` (JS/ArkTS runtime) is initialized and attached to the Container.

## 3. Pipeline & Rendering Loop
**Goal:** Map the complete frame generation process from event to pixel output.

### Sub-tasks:
*   **PipelineContext:** Deep dive into `frameworks/core/pipeline_ng/pipeline_context.cpp`.
    *   Analyze `FlushVsync`, `FlushPipelineImmediately`, and `FlushUITasks`.
    *   Understand the stages: **Touch Handling** -> **Build** -> **Layout** -> **Render** -> **Flush**.
*   **Task Scheduling:** Investigate `frameworks/core/common/thread/task_executor.h` to understand how tasks are distributed across threads (UI, JS, GPU).
*   **VSync Mechanism:** Trace how VSync signals are received and how `RequestFrame` triggers the next update.

## 4. Graphics Subsystem (Rosen)
**Goal:** Understand the interface between ArkUI and the low-level graphics engine (Rosen).

### Sub-tasks:
*   **Render Service Client:** Investigate `foundation/graphic/graphic_2d/rosen/modules/render_service_client` to see how render trees are committed to the render service.
*   **Drawing (Skia/2D):** Explore `foundation/graphic/graphic_2d/rosen/modules/2d_graphics` to understand the drawing primitives (Canvas, Paint, Path).
*   **Surface Management:** Analyze `AceSurfaceHolder` and how the native window surface is managed.

## 5. Documentation
*   Create a `Startup_And_Architecture.md` file summarizing the findings, including flowcharts (text-based) of the startup sequences and the rendering pipeline.
