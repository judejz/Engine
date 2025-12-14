# Logical Architecture View

## 0. Project Context & Evolution
This project, now known as the **CJ Multiplatform UI Framework (CJMP)**, originated from **ArkUI-X** (the cross-platform UI engine for OpenHarmony).

*   **Origin**: It inherits the high-performance C++ core (`AceEngine`) and the cross-platform adapter layer from ArkUI-X.
*   **Evolution**: The project is pivoting from a JavaScript/ArkTS-centric runtime to **CangJie (CJ)** runtime and C++.
*   **Architectural Goal**:
    *   **Remove Legacy JS/ArkTS**: The existing JS runtimes, JS bridges, and NAPI layers are considered technical debt. Their removal is currently **in progress**, with legacy components temporarily coexisting during the transition.
    *   **Native Performance**: Focus on direct C++/CJ interop without the overhead of a JS VM context switch.
    *   **Lightweight**: Strip down the heavy JS-related machinery to produce a leaner engine for native applications.

## 1. Top-Level Package Decomposition
The system is logically divided into four major layers, each fulfilling a specific functional role:

| Layer | Package / Subsystem | Functional Responsibility |
| :--- | :--- | :--- |
| **Application** | `AbilityRuntime` | Manages the application lifecycle (Launch, Foreground, Background), configuration changes, and the "Context" in which the app runs. |
| **Hosting** | `AppFramework` / `Window` | Provides the "Canvas" or surface where the UI lives. It bridges the OS windowing system (Android Activity / iOS UIWindow) to the Engine. |
| **Core Engine** | `ArkUI (ACE)` | The central nervous system. Parses code, builds the component tree, calculates layout, and issues draw commands. |
| **Platform** | `Adapter` / `HAL` | Abstracts hardware and OS specifics (GPU context, VSync signals, Input events) so the Core Engine remains pure C++. |

## 2. Core Abstractions & Terminology

The following concepts are fundamental to understanding how the system structures a running application.

| Concept | Description | Cardinality |
| :--- | :--- | :--- |
| **Ability** | The "Logical App". It represents a single functional unit of an application (like an Android `Activity`). It handles business logic, lifecycle events (OnCreate, OnForeground), and owns the UI content. | 1 Ability : 1 Window |
| **Window** | The "Physical Surface". Represents a rectangular region on the screen provided by the OS window manager. It receives raw input events and presents the final rendered buffer. | 1 Window : 1 UIContent |
| **UIContent** | The "Bridge". It is the high-level container that hosts the ArkUI engine inside a Window. It exposes the engine's capabilities (LoadPage, UpdateConfiguration) to the Ability. | 1 UIContent : 1 AceContainer |
| **AceContainer** | The "Engine Instance". A platform-specific wrapper around the core engine. It owns the `PipelineContext` and `TaskExecutor`. It is identified by a unique `InstanceId`. | 1 AceContainer : 1 PipelineContext |
| **InstanceId** | An integer ID uniquely identifying an `AceContainer`. It is used by `ContainerScope` to route tasks on shared threads (like GPU/IO) back to the correct container context. | N/A |
| **PipelineContext** | The "Render Loop". It manages the frame generation cycle (Build -> Layout -> Paint) for a specific container. | 1 PipelineContext : 1 RootElement |

## 3. Key Logical Classes & Relationships (Class Diagram)

This section describes the "Object Model"—the primary classes that exist at runtime and how they relate.

### A. The "Application" Side (The Host)
*   **`Ability`**: The atomic unit of a logical application.
    *   *Role*: Entry point for business logic.
    *   *Relationship*: Owns the `AbilityWindow` and manages the lifecycle of the `UIContent`.
*   **`UIContent`**: The abstract container for a UI instance.
    *   *Role*: It is the boundary object between the OS-specific "Shell" and the Cross-Platform "Engine".
    *   *Relationship*: It holds the `AceContainer` (Adapter) and connects it to a `Rosen::Window`.
*   **`Window` (Rosen)**: Represents a physical screen region.
    *   *Role*: Provides the drawing surface and receives raw input events.

### B. The "Engine" Side (The Brain)
*   **`AceContainer`**: The platform-specific instance of the engine.
    *   *Role*: Initialization glue. It creates the `PipelineContext` and `TaskExecutor`.
*   **`PipelineContext` (NG / Next Generation)**:
    *   *Role*: The **Main Controller** of the rendering pipeline. It orchestrates the "Build -> Layout -> Paint" cycle.
    *   *Implementation*: Built on the **NG** (Next Generation) architecture (`pipeline_ng`), replacing the legacy pipeline to support the modern "FrameNode" tree.
    *   *Responsibilities*:
        *   Receives VSync signals.
        *   Dispatches Input Events to the Element Tree.
        *   Manages the dirty checking and re-rendering loop.
    *   *Relationship*: Owns the `RootElement` (UI Tree root) and holds a reference to the `TaskExecutor`.
*   **`RenderContext` (Graphics Bridge)**:
    *   *Role*: The bridge between the UI Engine and the Graphics Subsystem.
    *   *Layers*:
        *   **`RosenRenderContext` (Engine Side)**: Converts UI properties (Alpha, Transform) into `RSNode` commands. It syncs the `FrameNode` tree with the `RSRenderNode` tree.
        *   **`RenderContext` (Platform Side)**: Manages the low-level EGL/GL context and the native window surface (e.g., Android `NativeWindow`, iOS `CAEAGLLayer`).
*   **`RenderSurface`**:
    *   *Role*: Abstracts the physical drawing surface. It manages the swap chain and buffer exchange with the OS window manager.
*   **`Scheduler`**:
    *   *Role*: The **Heartbeat**.
    *   *Logic*: Binds to the VSync signal source (via `DisplaySync` / `RSVsyncClient`) and drives the animation loop. It tells the `PipelineContext` when to generate a new frame based on time and active animations.
*   **`TaskExecutor`**:
    *   *Role*: The **Concurrency Manager**. It abstracts the threading model.
    *   *Logic*: Instead of raw threads, the engine posts tasks to logical threads: `UI`, `GPU`, `IO`, `BACKGROUND`.
*   **`Frontend` (CJ)**:
    *   *Role*: The **Language Binding**.
    *   *Implementation*: **`CJFrontend`** serves as the bridge between the CJ runtime and the C++ engine.
    *   *Components*:
        *   **`CJPageRouter`**: Manages the page stack and navigation.
        *   **`CJEventHandler`**: Handles events between CJ and C++.
    *   *Logic*: Tells the engine *what* to create (e.g., "Create a Text Node").

## 4. Logical Structure of the UI Tree (The Data Model)

The engine uses a "Triple-Tree" strategy to manage UI state, separating Logic, Geometry, and Rendering.

1.  **The Element Tree (Logical Tree)**
    *   **Class**: Component classes defined in CJ, implements the state mangement. They forms a logical(Virtual) tree.
    *   *Purpose*: Stores States, and implements the unidirectional data flow model.
    *   *Note*: Based on the CJ components, the corresponding FrameNodes are built/modified when initial rendering and partial rendering triggered by state change.

2.  **The FrameNode Tree (Geometry Tree)**
    *   **Class**: `FrameNode` (Inherits `UINode`)
    *   **Purpose**: The "Heavy Weight" node. It represents the actual geometry (Layout) and acts as the anchor for Property Modifiers (`LayoutProperty`, `PaintProperty`, `EventHub`).
    *   **Composition**:
        *   **`Pattern`**: The **Behavior Logic**. Every `FrameNode` owns a `Pattern` object (e.g., `ButtonPattern`, `ListPattern`) that defines the specific behavior, interaction logic, and layout algorithms for that component.
    *   **Lifecycle**: Persistent. Mutated rather than destroyed.
    *   **Logic**:
        *   `Layout()`: Calculates `(x, y, width, height)`.
        *   `Paint()`: Generates drawing commands.

3.  **The RSRender Tree (Painting Tree)**
    *   **Class**: `RSRenderNode` (Rosen Backend)
        *   **`RSCanvasRenderNode`**: This specific subclass is the key to Skia command recording. It uses an **`ExtendRecordingCanvas`** (which inherits from `SkCanvas` or equivalent) to capture drawing operations into a **`DrawCmdList`**. This list is later replayed during the render pass.
    *   *Purpose*: The low-level scene graph sent to the Render Service (RS) or GPU Thread. It holds the "Display List" and is traversed by the compositor.
    *   *Lifecycle*: Owned by the Render Service. Synced from `FrameNode`.
    *   **Variants**:
        *   `RSSurfaceRenderNode`: Represents a surface (window) that can be composited.
        *   `RSCanvasRenderNode`: A node that contains recording draw commands (the most common node for UI elements).
        *   `RSRootRenderNode`: The root of the tree.
        *   `RSEffectRenderNode`: Applies visual effects (filter, mask) to its subtree.
        *   `RSProxyRenderNode`: A proxy to a node in another tree (IPC/Cross-process).
    *   *Logic*:
        *   **`RSRenderParams`**: Holds the snapshot of render properties (Alpha, Matrix, ClipRect) for the current frame.
        *   **`RSRenderNodeDrawable`**: The actual "Draw Command" executor. It records the skia drawing operations.
        *   **`RSNode` (Client Wrapper)**: Acts as a convenience layer that provides an Object-Oriented API and maintains client-side state (e.g., children list) for querying.
            *   **Variants**:
                    *   `RSCanvasNode`: Basic node for drawing content.
                    *   `RSSurfaceNode`: Represents a standalone window/surface.
                    *   `RSRootNode`: The root of a tree, often attached to a Surface.
                    *   `RSProxyNode`: A proxy to a remote node (IPC).
                    *   `RSDisplayNode`: Represents a physical screen.
            *   *Note*: In the cross-platform framework, `RSRenderThread` runs in the same process (not a separate Render Service process). Therefore, `RSNode` is **not strictly necessary** for IPC transport. It exists primarily for:
                *   **API Convenience**: Provides methods like `SetBounds()`, `AddChild()` instead of manually constructing `RSCommand` objects.
                *   **State Management**: Maintains a local `children_` vector for querying without accessing the render thread.
                *   **Transaction Batching**: Groups multiple property changes into a single transaction.
            *   *Architectural Debt*: This design is inherited from HarmonyOS where Render Service runs in a separate process requiring IPC. For cross-platform use, a simpler direct API to `RSRenderNode` could be considered.
        *   **`RSCommand` (Transport)**: The serialized instruction (e.g., `RSCanvasNodeCreate`). In the cross-platform case, it's used for thread-safe message passing to `RSRenderThread` rather than true IPC.
        *   **Synchronization**: `RosenRenderContext` (in `FrameNode`) creates the `RSNode`. Updates to `FrameNode` call `RSNode` methods, which generate `RSCommand`s. `PipelineContext` commits the transaction to flush these commands to `RSRenderThread`.

## 5. Architectural Rationale: Multi-Container Design

Why does the system support multiple `AceContainer` instances per process?

1.  **Lifecycle Isolation**: Different components (e.g., the Main App vs. a Desktop Widget/Card) have different lifecycles. A widget might be destroyed while the app runs.
2.  **Rendering Independence**: Each container owns its own `PipelineContext`.
    *   *Benefit*: A static "Card" can render at 1 FPS while the "Game" renders at 120 FPS.
    *   *Benefit*: Dirty-checking one tree doesn't block the other.
3.  **Context Sandboxing**:
    *   **Configuration**: Different containers can have different themes, densities (DPI), or color modes (Light/Dark) simultaneously (e.g., on a foldable device or multi-screen setup).
    *   **Runtime**: Enables separating the JS Context of a "Service Widget" from the main "UI Ability" for security and stability.
4.  **Sub-Window Support**: Heavy-weight components (like `XComponent` for Maps/Video) or System Dialogs often run in a dedicated `SubWindow` container to overlay correctly without complexity in the main tree.
