I have identified several key "Graphic Directory" concepts that are missing or under-represented in the current `StructureView.md`. These relate to how the engine connects to the OS graphics subsystem (EGL/GL) and how it bridges the UI tree to the Render tree.

### **Missing Concepts:**

1.  **`RenderContext` (Dual Layer)**
    *   **RosenRenderContext (Engine Layer)**: The bridge between `FrameNode` and `RSNode`. It translates UI properties (opacity, transform) into RenderService commands.
    *   **Platform RenderContext (Platform Layer)**: The actual EGL/GL context manager located in `foundation/appframework/graphic_2d`. It manages the `EGLDisplay`, `EGLContext`, and `MakeCurrent` calls.

2.  **`RenderSurface`**
    *   The abstraction of the physical drawing surface.
    *   It wraps the OS native window (Android `NativeWindow` or iOS `CAEAGLLayer`) and manages buffer swapping.

3.  **`DisplaySync` (VSync Abstraction)**
    *   The mechanism that abstracts hardware VSync signals (via `CADisplayLink` on iOS or `Choreographer` on Android) and feeds them into the `Scheduler`.

### **Implementation Plan:**
I will update `StructureView.md` to add these concepts, specifically in **Section 3 (Key Logical Classes)** under a new subsection or integrated into existing ones, and potentially refining **Section 4 (The RSRender Tree)** to mention the context bridge.

1.  **Add `RenderContext` & `RenderSurface`** to **Section 3.B (The Engine Side)**.
2.  **Refine `Platform` Layer** description in **Section 1** or **3** to explicitly mention `RSVsyncClient` and `EGLContext` management.
3.  **Update Section 4** to clarify that `RosenRenderContext` is the synchronizer mentioned in "Synchronization".