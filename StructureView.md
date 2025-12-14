# Logical Architecture View

## 0. Project Context & Evolution
This project, now known as the **CJ Multiplatform UI Framework (CJMP)**, originated from **ArkUI-X** (the cross-platform UI engine for OpenHarmony).

*   **Origin**: It inherits the high-performance C++ core (`AceEngine`) and the cross-platform adapter layer from ArkUI-X.
*   **Evolution**: The project is pivoting from a JavaScript/ArkTS-centric runtime to **CangJie (CJ)** runtime and C++.
*   **Architectural Goal**:
    *   **Remove Legacy JS/ArkTS**: The existing JS runtimes, JS bridges, and NAPI layers are considered technical debt and will be deprecated or removed.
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
*   **`PipelineContext` (The God Object)**:
    *   *Role*: The **Main Controller** of the rendering pipeline. It orchestrates the "Build -> Layout -> Paint" cycle.
    *   *Responsibilities*:
        *   Receives VSync signals.
        *   Dispatches Input Events to the Element Tree.
        *   Manages the dirty checking and re-rendering loop.
    *   *Relationship*: Owns the `RootElement` (UI Tree root) and holds a reference to the `TaskExecutor`.
*   **`TaskExecutor`**:
    *   *Role*: The **Concurrency Manager**. It abstracts the threading model.
    *   *Logic*: Instead of raw threads, the engine posts tasks to logical threads: `UI`, `GPU`, `IO`, `BACKGROUND`.
*   **`Frontend`**:
    *   *Role*: The **Language Binding**.
    *   *Logic*: Bridges the developer's code (JS/ETS/CJ) to the C++ Engine. It tells the engine *what* to create (e.g., "Create a Text Node").

## 4. Logical Structure of the UI Tree (The Data Model)

The engine uses a dual-tree (or triple-tree) strategy to manage UI state, similar to Flutter or React.

1.  **The Element Tree (Logical Tree)**
    *   **Class**: `Element` / `Component`
    *   *Purpose*: Represents the structure defined by the code. It holds the configuration (colors, strings).
    *   *Lifecycle*: Volatile. Rebuilt frequently when state changes.

2.  **The Render Tree (Physical Tree)**
    *   **Class**: `RenderNode` (Legacy) / `FrameNode` (NG Architecture)
    *   *Purpose*: Represents the actual geometry and layout results. It holds the `RenderContext`.
    *   *Lifecycle*: Persistent. Mutated rather than destroyed to save performance.
    *   *Logic*:
        *   `Layout()`: Calculates `(x, y, width, height)`.
        *   `Paint()`: Generates drawing commands.

## Appendix

### Architectural Rationale: Multi-Container Design

Why does the system support multiple `AceContainer` instances per process?

1.  **Lifecycle Isolation**: Different components (e.g., the Main App vs. a Desktop Widget/Card) have different lifecycles. A widget might be destroyed while the app runs.
2.  **Rendering Independence**: Each container owns its own `PipelineContext`.
    *   *Benefit*: A static "Card" can render at 1 FPS while the "Game" renders at 120 FPS.
    *   *Benefit*: Dirty-checking one tree doesn't block the other.
3.  **Context Sandboxing**:
    *   **Configuration**: Different containers can have different themes, densities (DPI), or color modes (Light/Dark) simultaneously (e.g., on a foldable device or multi-screen setup).
    *   **Runtime**: Enables separating the JS Context of a "Service Widget" from the main "UI Ability" for security and stability.
4.  **Sub-Window Support**: Heavy-weight components (like `XComponent` for Maps/Video) or System Dialogs often run in a dedicated `SubWindow` container to overlay correctly without complexity in the main tree.
