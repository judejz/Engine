# appframework — 应用框架适配

> 返回 [L1 索引](README.md) · 上级 [L0 总览](../LogicalView0.md)

---

## 1. 内部逻辑视图

```mermaid
graph TD
    AR["ability_runtime<br/>(生命周期 · Want · CJ Runtime)"]
    WM["window_manager<br/>(DisplayManager · WindowManager)"]
    UI["uicontent<br/>(UIContent · 模块预加载)"]
    G2DA["graphic_2d_adapter<br/>(按 target_os 路由)"]
    ICU["icu_data<br/>(icudt72l 打包)"]
    RESA["resource_management_adapter<br/>(global_resmgr 桥接)"]
    AUT["utils<br/>(CFRef · constexpr 工具)"]

    AR --> WM
    AR --> UI
    UI --> WM
    G2DA --> UI
    RESA --> UI
    ICU --> UI
    AUT --> AR
    AUT --> WM
```

---

## 2. 核心数据结构

### 2.1 UIContent — ArkUI 实例入口

`UIContent`（命名空间 `Keels::Ace::Platform`）是应用框架到 ArkUI 引擎的**唯一创建入口**。每个窗口对应一个 UIContent 实例。

```mermaid
classDiagram
    class UIContent {
        <<abstract · ArkUI 实例入口>>
        +Create(context) UIContent$
        +Initialize(window, url, storage)
        +InitializeByName(window, name)
        +Foreground()
        +Background()
        +Focus()
        +UnFocus()
        +Destroy()
        +OnNewWant(want)
        +Finish()
    }
```

`UIContent` 的方法按职责分组：

| 方法组 | 关键方法 | 语义 |
|--------|---------|------|
| 生命周期 | `Initialize`, `Foreground`, `Background`, `Destroy` | 对应应用 Ability 的生命周期状态切换 |
| 焦点 | `Focus`, `UnFocus` | 窗口获得/失去焦点时通知 UI 引擎 |
| 事件处理 | `ProcessBackPressed`, `ProcessPointerEvent`, `ProcessKeyEvent`, `ProcessMouseEvent` | 将平台事件转发到 ArkUI 管线 |
| Surface 通知 | `NotifySurfaceCreated`, `NotifySurfaceDestroyed`, `UpdateViewportConfig` | 窗口 Surface 状态变化通知 |
| 配置 | `UpdateConfiguration`, `SetBackgroundColor`, `GetBackgroundColor` | 运行时配置更新 |
| 第三方嵌入 | `MountThirdPartyUIRoot`, `UnmountThirdPartyUIRoot` | 第三方 UI 框架嵌入支持 |

### 2.2 AbilityStage — 应用生命周期

`AbilityStage`（命名空间 `Keels::AbilityRuntime::Platform`）管理应用模块级的生命周期和 Ability 分发。

```mermaid
classDiagram
    class AbilityStage {
        <<模块生命周期管理>>
        +Create(runtime, hapModuleInfo) AbilityStage$
        +OnCreate()
        +OnDestroy()
        +OnConfigurationUpdate(config)
        +Init(context)
        +LaunchAbility(want)
        +DispatchOnNewWant(want)
        +DispatchOnForeground(ability)
        +DispatchOnBackground(ability)
        +DispatchOnDestroy(ability)
    }

    class CJAbilityStage {
        <<仓颉语言扩展>>
        +OnCreate()
    }

    class AbilityStageContext {
        <<模块上下文>>
        +GetBundleName() string
        +GetModuleName() string
        +GetHapModuleInfo()
        +GetConfiguration()
    }

    AbilityStage <|-- CJAbilityStage
    AbilityStage *-- AbilityStageContext
```

`AbilityStage` 内部维护 `abilities_` 映射（name → Ability），通过 `LaunchAbility()` 创建并分发 Ability 实例，通过 `DispatchOnXxx()` 系列方法传递生命周期事件。

### 2.3 窗口管理

| 类型 | 职责 |
|------|------|
| `WindowManager` | 窗口创建与管理入口 |
| `Window` | 窗口实例，关联 Surface 和 UIContent |
| `DisplayManager` | 获取显示屏信息（尺寸、密度、方向） |
| `Display` | 物理显示屏抽象 |

---

## 3. 关键工作流：应用启动到 UI 建立

```mermaid
sequenceDiagram
    participant RT as Ability Runtime
    participant STG as AbilityStage
    participant CTX as AbilityStageContext
    participant DM as DisplayManager
    participant WM as WindowManager
    participant WIN as Window
    participant UI as UIContent
    participant ACE as ArkUI ace_engine

    RT->>STG: Create(runtime, hapModuleInfo)
    STG->>CTX: Init Context
    Note over CTX: bundle/module 信息初始化
    STG->>STG: OnCreate()

    RT->>DM: GetDefaultDisplay()
    DM-->>RT: Display (size, density)

    RT->>WM: CreateWindow(option)
    WM->>WIN: new Window(surface)

    RT->>UI: UIContent::Create(context)
    UI->>UI: Initialize(window, url)
    UI->>ACE: 创建 PipelineContext
    UI->>ACE: 加载声明式前端模块
    UI->>WIN: SetUIContent(uiContent)
    WIN-->>UI: Surface Ready

    UI->>ACE: NotifySurfaceCreated
    Note over ACE: 管线开始 VSync 注册<br/>进入帧渲染循环
```

---

## 4. 内部子模块关系

```mermaid
graph TD
    subgraph ability_runtime["ability_runtime"]
        LS["Lifecycle Management"]
        WANT["Want Router"]
        CJRT["CJ Runtime Bridge"]
        CFG["Configuration Management"]
    end

    subgraph window_manager["window_manager"]
        DM["DisplayManager"]
        WMGr["WindowManager"]
        WIN["Window"]
    end

    subgraph uicontent["uicontent"]
        UIC["UIContent"]
        PRELOAD["Declarative Module Preload"]
    end

    subgraph adapters["适配层"]
        G2DA["graphic_2d_adapter"]
        RESA["resource_management_adapter"]
        ICUD["icu_data"]
    end

    UTILS["utils (CFRef, constexpr)"]

    LS --> WMGr
    LS --> UIC
    WANT --> LS
    CJRT --> LS
    CFG --> UIC

    UIC --> WIN
    UIC --> PRELOAD
    DM --> WMGr
    WMGr --> WIN

    G2DA --> UIC
    RESA --> UIC
    ICUD --> UIC

    UTILS --> LS
    UTILS --> WMGr
```

---

## 5. 外部接口

### 5.1 对外暴露的接口

| 接口类别 | 关键类型 | 头文件/目录位置 |
|----------|---------|---------------|
| UI 入口 | `UIContent` | `foundation/appframework/arkui/uicontent/ui_content.h` |
| 组件信息 | `ComponentInfo` | `foundation/appframework/arkui/uicontent/component_info.h` |
| 模块预加载 | `DeclarativeModulePreloader` | `foundation/appframework/arkui/uicontent/declarative_module_preloader.h` |
| 应用生命周期 | `AbilityStage`, `CJAbilityStage` | `foundation/appframework/ability/ability_runtime/cross_platform/interfaces/kits/native/appkit/` |
| 上下文 | `AbilityStageContext` | 同上 |
| 窗口管理 | `Window`, `WindowManager`, `DisplayManager` | `foundation/appframework/window_manager/interfaces/` |

### 5.2 主要外部依赖

| 外部模块 | 使用位置 |
|----------|---------|
| `arkui::ace_engine` | UIContent 创建 PipelineContext 和管线 |
| `graphic::graphic_surface` | Window 获取 Surface |
| `utils::c_utils` | RefBase, 基础工具 |
| `utils::resource_management` | 资源加载 |

---

## 6. 命名空间

- `Keels::Ace::Platform` — UIContent 及平台适配
- `Keels::AbilityRuntime::Platform` — AbilityStage / AbilityStageContext
