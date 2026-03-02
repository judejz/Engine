# C4 Architecture Model - CJMP Engine

This document describes the architecture of the CJMP Engine using the C4 model (Context, Containers, Components), derived from the Logical and Development views.

## Level 1: System Context Diagram

The System Context diagram shows the CJMP Engine in the context of its users and external systems.

```mermaid
graph TD
    %% System Context Diagram for CJMP Engine
    
    User("Person: End User<br/>[A user of an application built with CJMP Engine]")
    style User fill:#08427b,stroke:#052e56,color:#fff
    
    Dev("Person: App Developer<br/>[A developer building cross-platform apps using CJMP Engine]")
    style Dev fill:#08427b,stroke:#052e56,color:#fff

    CJMP("System: CJMP Engine<br/>[Cross-platform UI Rendering Engine handling layout, rendering, and interaction]")
    style CJMP fill:#1168bd,stroke:#0b4884,color:#fff

    OS("System Ext: Operating System<br/>[HarmonyOS, Android, iOS providing system resources and window management]")
    style OS fill:#999,stroke:#666,color:#fff
    
    AppCode("System Ext: Application Code<br/>[Taro, React Native, or Cangjie application logic executing on the engine]")
    style AppCode fill:#999,stroke:#666,color:#fff
    
    HW("System Ext: Device Hardware<br/>[GPU for rendering, Touch/Input devices for interaction]")
    style HW fill:#999,stroke:#666,color:#fff
    
    DevTools("System Ext: Development Tools<br/>[VS Code, GN/Ninja, Compilers used to build the engine and apps]")
    style DevTools fill:#999,stroke:#666,color:#fff

    User -->|Interacts with| AppCode
    Dev -->|Uses to build apps| DevTools
    DevTools -->|Compiles and bundles| CJMP
    AppCode -->|Calls UI APIs via Bridge| CJMP
    CJMP -->|Uses System APIs - Window, Input| OS
    CJMP -->|Sends Draw Commands - GPU| HW
    OS -->|Manages drivers| HW
```

### Context Description
- **CJMP Engine**: The core system responsible for rendering UI across multiple platforms.
- **Users**: End users interact with the visual output; Developers interact with the API and tools.
- **External Systems**:
    - **Operating System**: Provides the underlying platform capabilities (Window Manager, Input Service).
    - **Application Code**: The business logic and UI definition written by developers (JS/TS/Cangjie).
    - **Device Hardware**: The physical hardware, specifically the GPU for hardware-accelerated rendering.

---

## Level 2: Container Diagram

The Container diagram zooms into the CJMP Engine to show the high-level deployable units and execution environments.

```mermaid
graph TD
    %% Container Diagram for CJMP Engine

    subgraph CJMP_Engine [CJMP Engine]
        style CJMP_Engine fill:#fff,stroke:#444,color:#444
        
        Bridge("Container: Bridge Layer<br/>[C++, NAPI/JSI]<br/>Handles communication between App Logic (JS/Cangjie) and Core Engine")
        style Bridge fill:#438dd5,stroke:#336699,color:#fff
        
        Core("Container: ArkUI Core Engine<br/>[C++]<br/>Main UI logic, managing the UI Tree, Layout, and Event dispatching. Runs on UI Thread")
        style Core fill:#438dd5,stroke:#336699,color:#fff
        
        Render("Container: Render Service (Rosen)<br/>[C++]<br/>Handles low-level drawing commands, GPU context, and composition. Runs on Render Thread/Process")
        style Render fill:#438dd5,stroke:#336699,color:#fff
        
        Adapter("Container: Platform Adapter (OSAL)<br/>[C++]<br/>Abstracts OS-specific implementations for Window, Input, and Resources")
        style Adapter fill:#438dd5,stroke:#336699,color:#fff
        
        Resource("Container: Resource Manager<br/>[C++]<br/>Manages assets, internationalization, and theming")
        style Resource fill:#438dd5,stroke:#336699,color:#fff
    end

    AppCode("System Ext: Application Code<br/>[JS/TS/Cangjie]")
    style AppCode fill:#999,stroke:#666,color:#fff
    
    OS("System Ext: Operating System<br/>[HarmonyOS/Android/iOS]")
    style OS fill:#999,stroke:#666,color:#fff

    AppCode -->|Invokes UI methods - JSI/NAPI/CJNative| Bridge
    Bridge -->|Updates UI Tree - Function Calls| Core
    Core -->|Submits Render Commands - IPC/Shared Memory| Render
    Core -->|Requests System Info - Virtual Calls| Adapter
    Core -->|Loads Assets - Function Calls| Resource
    Render -->|Requests GPU Context - Virtual Calls| Adapter
    Adapter -->|Calls System APIs - Platform SDK| OS
```

### Container Description
- **Bridge Layer**: Acts as the intermediary, translating high-level language calls (JS/ArkTS/Cangjie) into C++ engine commands.
- **ArkUI Core Engine**: The heart of the system. It maintains the Virtual DOM (Element Tree) and Render Tree (FrameNodes), calculates layouts, and processes events.
- **Render Service (Rosen)**: The graphics subsystem. It takes the render tree updates and converts them into drawing commands for Skia/OpenGL/Vulkan.
- **Platform Adapter**: Provides a unified interface for OS-specific features, ensuring the core engine remains platform-agnostic.
- **Resource Manager**: Centralized handling of images, strings, and styles across different configurations.

---

## Level 3: Component Diagram

The Component diagram decomposes the key containers (**ArkUI Core Engine** and **Render Service**) to show their internal structure.

### 3.1 ArkUI Core Engine Components

```mermaid
graph TD
    %% Component Diagram - ArkUI Core Engine

    subgraph Core_Engine [ArkUI Core Engine]
        style Core_Engine fill:#fff,stroke:#444,color:#444
        
        Pipeline("Component: PipelineContext<br/>[C++]<br/>Orchestrates the rendering pipeline (Build, Layout, Paint phases)")
        style Pipeline fill:#85bbf0,stroke:#5d82a8,color:#000
        
        DOM("Component: Element/FrameNode Tree<br/>[C++]<br/>Represents the UI structure and state")
        style DOM fill:#85bbf0,stroke:#5d82a8,color:#000
        
        Layout("Component: Layout Manager<br/>[C++]<br/>Calculates size and position of nodes (Flex, Grid algorithms)")
        style Layout fill:#85bbf0,stroke:#5d82a8,color:#000
        
        Event("Component: Event Manager<br/>[C++]<br/>Handles hit-testing and dispatches touch/key events")
        style Event fill:#85bbf0,stroke:#5d82a8,color:#000
        
        Anim("Component: Animation Engine<br/>[C++]<br/>Manages property animations and physics-based transitions")
        style Anim fill:#85bbf0,stroke:#5d82a8,color:#000
        
        Scheduler("Component: Task Scheduler<br/>[C++]<br/>Prioritizes and schedules UI tasks")
        style Scheduler fill:#85bbf0,stroke:#5d82a8,color:#000
    end

    Bridge("Container: Bridge Layer<br/>[C++]")
    style Bridge fill:#438dd5,stroke:#336699,color:#fff
    
    Render("Container: Render Service<br/>[C++]")
    style Render fill:#438dd5,stroke:#336699,color:#fff

    Bridge -->|Updates Nodes| DOM
    Pipeline -->|Traverses| DOM
    Pipeline -->|Triggers Layout| Layout
    Pipeline -->|Flushes Commands| Render
    Event -->|Hit Tests| DOM
    Anim -->|Updates Properties| DOM
    Pipeline -->|Schedules Tasks| Scheduler
```

### 3.2 Render Service (Rosen) Components

```mermaid
graph TD
    %% Component Diagram - Render Service (Rosen)

    subgraph Render_Service [Render Service]
        style Render_Service fill:#fff,stroke:#444,color:#444
        
        RSContext("Component: RSContext<br/>[C++]<br/>Manages render nodes and transaction states")
        style RSContext fill:#85bbf0,stroke:#5d82a8,color:#000
        
        CmdProc("Component: Command Processor<br/>[C++]<br/>Processes render commands from Core Engine")
        style CmdProc fill:#85bbf0,stroke:#5d82a8,color:#000
        
        Skia("Component: Drawing Engine (Skia)<br/>[C++]<br/>Executes 2D graphics operations")
        style Skia fill:#85bbf0,stroke:#5d82a8,color:#000
        
        GPU("Component: GPU Resource Mgr<br/>[C++]<br/>Manages textures, shaders, and GPU memory")
        style GPU fill:#85bbf0,stroke:#5d82a8,color:#000
        
        Vsync("Component: Vsync Generator<br/>[C++]<br/>Synchronizes rendering with display refresh rate")
        style Vsync fill:#85bbf0,stroke:#5d82a8,color:#000
        
        Effect("Component: Effect Module<br/>[C++]<br/>Applies shaders and filters")
        style Effect fill:#85bbf0,stroke:#5d82a8,color:#000
    end

    Core("Container: ArkUI Core Engine<br/>[C++]")
    style Core fill:#438dd5,stroke:#336699,color:#fff
    
    Driver("System Ext: GPU Driver<br/>[OpenGL/Vulkan]")
    style Driver fill:#999,stroke:#666,color:#fff

    Core -->|Sends Commands| CmdProc
    CmdProc -->|Updates Context| RSContext
    RSContext -->|Draws to Canvas| Skia
    Skia -->|Allocates Resources| GPU
    GPU -->|Executes GL/VK Calls| Driver
    Vsync -->|Triggers Frame| Core
    Skia -->|Applies Effects| Effect
```

### Component Description

#### ArkUI Core
- **PipelineContext**: The central controller that drives the frame lifecycle (Build -> Layout -> Paint).
- **Element/FrameNode Tree**: The structural representation of the UI. `FrameNode` contains layout and render properties.
- **Layout Manager**: Implements layout algorithms like Flexbox and Grid to determine node geometry.
- **Event Manager**: Processes raw input from the OS, performs hit-testing on the FrameNode tree, and dispatches events.
- **Animation Engine**: Handles property interpolation and physics simulations for smooth UI transitions.

#### Render Service (Rosen)
- **RSContext**: Maintains the render tree on the render thread/process, mirroring necessary state from the UI thread.
- **Command Processor**: Decodes and executes the command stream sent from the UI thread.
- **Drawing Engine (Skia)**: The backend graphics library used for actual pixel drawing.
- **GPU Resource Mgr**: Manages video memory, textures, and shader programs to optimize performance.
- **Vsync Generator**: Provides the heartbeat for the rendering loop, ensuring synchronization with the display hardware.
