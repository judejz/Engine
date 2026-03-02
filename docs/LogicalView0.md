# CJMP 引擎逻辑视图 (Logical View)

## 1. 概述 (Overview)

逻辑视图描述了 CJMP 引擎（一个跨平台 UI 渲染引擎）的静态结构。它详细介绍了分层架构、核心组件关系、UI 组件系统以及渲染管线设计。本文档以仓库当前目录结构（`foundation/*`, `utils/*`, `third_party/*`）为基准，描述 L0 架构。

该引擎遵循“第一性原理”方法，重点关注：
*   **高性能 (High Performance)**：高效的渲染管线和优化策略。
*   **低内存 (Low Memory)**：优化的内存使用和资源管理。
*   **代码体积 (Code Size Footprint)**：模块化设计以保持二进制体积小巧。

### 1.1 命名规范 (Naming Convention)

本文档为每个子系统和子模块建立**规范名称 (Canonical Name)**，采用 `subsystem::module` 双冒号记法，与 GN 构建系统中 `subsystem / part` 命名一致。此名称将在所有后续文档中统一使用。

| 层级 | 格式 | 示例 |
|------|------|------|
| 子系统 | `subsystem` | `arkui`, `graphic`, `appframework` |
| 子模块 | `subsystem::module` | `arkui::ace_engine`, `graphic::graphic_2d` |
| 深层子模块 | `subsystem::module::sub` | `graphic::graphic_2d::render_service_base` |

### 1.2 规范子系统清单 (Canonical Subsystem List)

以下七个子系统构成 CJMP 引擎的完整模块集合。此清单是本文档所有章节中子系统划分的**唯一权威来源**。

| # | 子系统 | 一句话描述 | 顶层子模块 | 仓库根路径 |
|---|--------|-----------|-----------|-----------|
| 1 | `arkui` | 跨平台 UI 引擎 (管线/组件/布局/动画/事件/桥接/适配) | `ace_engine`, `interfaces` | `foundation/arkui/` |
| 2 | `graphic` | 2D 图形渲染 (Rosen) 与 Surface 缓冲区管理 | `graphic_2d`, `graphic_surface` | `foundation/graphic/` |
| 3 | `appframework` | 应用框架适配 (生命周期/窗口/资源/ICU) | `ability_runtime`, `window_manager`, `uicontent`, `graphic_2d_adapter`, `icu_data`, `resource_management_adapter`, `utils` | `foundation/appframework/` |
| 4 | `multimedia` | 图像编解码框架 | `image_framework` | `foundation/multimedia/` |
| 5 | `distributeddatamgr` | 统一数据管理 (拖拽/剪贴板) | `udmf` | `foundation/distributeddatamgr/` |
| 6 | `multimodalinput` | 多模态输入代理 (触摸/键盘/鼠标) | `input` | `foundation/multimodalinput/` |
| 7 | `utils` | 基础设施与工具 (C++ 工具库/日志/资源/系统资源) | `c_utils`, `hilog`, `resource_management`, `system_resources`, `tools` | `utils/` |

## 2. 分层架构 (Layered Architecture)

CJMP 引擎采用五层架构模型，确保关注点分离和平台独立性。

```mermaid
graph TD
    subgraph App["Application"]
        A1["京东 Taro Native 应用"]
        A2["CJMP 应用"]
        A3["卡片应用"]
        A4["其他 RN 应用 (TODO)"]
    end

    subgraph Frontend["Frontend Framework  — arkui::ace_engine::bridge"]
        F1["ArkTS / JS (传统)"]
        F3["仓颉 UI (声明式)"]
        F5["arkui::ace_engine::bridge::cj<br/>(CJ FFI)"]
        F6["arkui::ace_engine::bridge::declarative<br/>(NAPI)"]
        F7["arkui::ace_engine::bridge::plugin"]
    end

    subgraph Core["Framework Core — arkui::ace_engine::core"]
        C1["Pipeline NG<br/>渲染管线"]
        C2["Components NG<br/>100+ 组件"]
        C3["Layout Engine<br/>Flex/Grid/Relative"]
        C4["Animation System<br/>Spring/Curve/Group"]
        C5["Event & Gesture<br/>Manager"]
        C6["Accessibility"]
        C7["Image Provider<br/>SVG / Syntax"]
    end

    subgraph Base["Framework Base — arkui::ace_engine::base"]
        B1["Memory / RefCount"]
        B2["Geometry / Utils"]
        B3["i18n / Resource"]
        B4["Thread / TaskScheduler"]
        B5["PerfMonitor / Log"]
    end

    subgraph Render["Render Service — graphic::graphic_2d"]
        R1["render_service_client<br/>UI Nodes / Transactions"]
        R2["render_service_base<br/>Pipeline / DirtyRegion"]
        R3["2d_graphics<br/>Drawing / Skia Binding"]
        R4["2d_engine (rosen_text)<br/>Text Layout"]
        R5["texgine<br/>Typography / OpenType"]
        R6["graphics_effect<br/>Blur / Shader FX"]
        R7["composer (VSync)"]
        R8["hyper_graphic_manager<br/>高刷新率"]
        R9["platform<br/>EventHandler / IPC"]
    end

    subgraph Surface["Surface — graphic::graphic_surface"]
        S1["Surface Buffer"]
        S2["Sync Fence"]
        S3["Native Window"]
    end

    subgraph Platform["Platform Adaptation (OSAL)"]
        P1["adapter::ohos_keels"]
        P2["adapter::android"]
        P3["adapter::ios"]
        P4["adapter::preview"]
    end

    subgraph AppFwk["appframework"]
        D1["appframework::window_manager<br/>DM + WM"]
        D2["appframework::ability_runtime<br/>Lifecycle / Want"]
        D3["appframework::uicontent<br/>UIContent Startup"]
        D4["appframework::icu_data<br/>ICU Data"]
        D5["appframework::resource_management_adapter"]
        D6["appframework::graphic_2d_adapter"]
    end

    subgraph MultimodalInput["multimodalinput"]
        E1["multimodalinput::input<br/>Touch / Key / Mouse"]
    end

    subgraph Multimedia["multimedia"]
        E2["multimedia::image_framework<br/>Image Codec"]
    end

    subgraph DistData["distributeddatamgr"]
        E3["distributeddatamgr::udmf<br/>Unified Data"]
    end

    subgraph Utils["Infrastructure — utils"]
        U1["utils::c_utils<br/>Parcel / RefBase / Thread"]
        U2["utils::hilog<br/>Logging Service"]
        U3["utils::resource_management<br/>Locale / HAP Resource"]
        U4["utils::system_resources<br/>Fonts / System Res"]
    end

    subgraph ThirdParty["3rd-Party Libraries"]
        T1["Skia (2D Graphics)"]
        T2["ICU (i18n)"]
        T3["Node / V8"]
        T4["Flutter Engine"]
        T5["libuv / curl / OpenSSL"]
        T6["libpng / ffmpeg / zlib"]
        T7["cJSON / jsoncpp / libxml2"]
    end

    %% Application → Frontend
    A2 --> F3
    A1 --> F1
    A3 --> F1

    %% Frontend → Bridge
    F3 --> F5
    F1 --> F6

    %% Bridge → Core
    F5 --> C1
    F6 --> C1
    F7 --> C1

    %% Core internal
    C1 --> C2
    C1 --> C3
    C1 --> C4
    C1 --> C5
    C1 --> C6
    C2 --> C3
    C2 --> C7

    %% Core → Base
    C1 --> B4
    C2 --> B2
    C4 --> B1
    C5 --> B2

    %% Core → Render
    C1 --> R1
    R1 --> R2
    R2 --> R3
    R3 --> T1
    R2 --> R4
    R4 --> R5
    R5 --> T1
    R2 --> R6
    R2 --> R7

    %% Render → Surface
    R2 --> S1
    R7 --> S2
    S1 --> S3

    %% Surface → Platform
    S3 --> P1
    S3 --> P2
    S3 --> P3
    S3 --> P4

    %% AppFramework dependencies
    D1 --> S1
    D1 --> P1
    D1 --> P2
    D1 --> P3
    D2 --> C1
    D3 --> C1
    D5 --> U3

    %% System Services → Core
    E1 --> C5
    E2 --> R3
    E2 --> C1
    E3 --> C1

    %% Utils used everywhere
    U1 -.-> C1
    U1 -.-> R2
    U1 -.-> D1
    U2 -.-> C1
    U2 -.-> R2
    U3 -.-> B3

    %% Third-party
    T2 -.-> R5
    T2 -.-> U3
    T3 -.-> F6
    T5 -.-> C1
```

### 关键特性 (Key Characteristics)
- **分层解耦**：每层职责单一，便于维护和扩展。
- **跨平台抽象**：通过平台适配层 (OSAL) 提供统一接口，当前支持 Android、iOS、OHOS Keels、Preview 四个平台。
- **多前端支持**：仓颉 UI 主要经 `arkui::ace_engine::bridge::cj`（CJ FFI）进入 NG 管线；ArkTS/JS 通过 `arkui::ace_engine::bridge::declarative`（NAPI）路径接入；插件通过 `arkui::ace_engine::bridge::plugin` 接入。
- **高性能渲染**：基于 Skia 的自渲染引擎，Pipeline NG 六阶段流水线。
- **模块化设计**：GN 构建系统支持组件按需裁剪与集成。
- **插件机制 (Plugin Mechanism)**：通过插件服务器动态扩展引擎能力，支持平台能力按需注入。

### 关键渲染路径 (Critical Rendering Path)

以下流程图展示了一帧从前端 DSL 到屏幕显示的完整路径：

```mermaid
flowchart LR
    FE["Frontend<br/>(CJ UI / ArkTS)"] --> BR["Bridge<br/>(CJ FFI / NAPI)"]
    BR --> PL["Pipeline NG<br/>FlushVsync"]
    PL --> BUILD["Build Phase<br/>FlushBuild"]
    BUILD --> LAYOUT["Layout Phase<br/>Measure + Layout"]
    LAYOUT --> PAINT["Paint Phase<br/>绘制命令生成"]
    PAINT --> RSC2["Render Service<br/>Client"]
    RSC2 --> RSB2["Render Service<br/>Base"]
    RSB2 --> D2G2["2D Graphics<br/>Drawing API"]
    D2G2 --> SK["Skia<br/>GPU Backend"]
    SK --> SURF["Surface Buffer"]
    SURF --> PLAT["Platform<br/>Display"]
```

---


## 3. 子系统总览 (Subsystem Summary)

下表为全部七个子系统的 **L0 快照**——足够定位和路由，不含子模块细节。子模块内部结构、关键类、数据流时序请跳转对应 L1 文档；规范名称↔路径速查见 [Appendix A](LogicalViewAppendix/A-module-reference.md)。

| # | 子系统 | 角色 (一句话) | 关键模块 | 主要内部依赖 | L1 详细 |
|---|--------|-------------|---------|------------|--------|
| 1 | `arkui` | 跨平台 UI 引擎：Pipeline NG 六阶段渲染管线 → 100+ NG 组件 → 布局/动画/事件/无障碍；CJ FFI & NAPI 双前端桥接；四平台 OSAL 适配 | `ace_engine` (core / bridge / base / adapter), `interfaces` | `graphic`, `appframework`, `multimedia`, `multimodalinput`, `distributeddatamgr`, `utils` | [arkui.md](LogicalView1/arkui.md) |
| 2 | `graphic` | Rosen 2D 渲染框架：render_service (client/base) → 2d_graphics (Skia 绑定) → texgine 排版 → VSync 合成；Surface 缓冲区与 Sync Fence | `graphic_2d` (12 子模块), `graphic_surface` | `appframework::window_manager`, `multimedia`, `utils` | [graphic.md](LogicalView1/graphic.md) |
| 3 | `appframework` | 应用框架跨平台适配层：Ability 生命周期、Window/Display 管理、UIContent 启动入口、ICU 数据、资源管理桥接 | `ability_runtime`, `window_manager`, `uicontent`, `graphic_2d_adapter`, `icu_data`, `resource_management_adapter`, `utils` | `arkui`, `graphic::graphic_surface`, `utils` | [appframework.md](LogicalView1/appframework.md) |
| 4 | `multimedia` | 图像编解码：JPEG / PNG / GIF / WebP / ASTC → PixelMap / ImageSource / ImagePacker | `image_framework` | `graphic`, `utils` | [multimedia.md](LogicalView1/multimedia.md) |
| 5 | `distributeddatamgr` | 统一数据管理 (UDMF)：拖拽 & 剪贴板数据抽象，16 种数据类型 | `udmf` | `multimedia`, `utils` | [distributeddatamgr.md](LogicalView1/distributeddatamgr.md) |
| 6 | `multimodalinput` | 多模态输入代理：触摸 / 键盘 / 鼠标事件的跨平台抽象 | `input` | `utils` | [multimodalinput.md](LogicalView1/multimodalinput.md) |
| 7 | `utils` | 基础设施：C++ 工具库 (Parcel/RefBase/ThreadPool)、HiLog 日志、资源管理 (Resmgr/Locale)、系统字体资源、CI 工具 | `c_utils`, `hilog`, `resource_management`, `system_resources`, `tools` | — (被所有上层依赖) | [utils.md](LogicalView1/utils.md) |

### 子系统间依赖关系 (Inter-Subsystem Dependencies)

```mermaid
graph LR
    arkui --> graphic
    arkui --> appframework
    arkui --> multimedia
    arkui --> multimodalinput
    arkui --> distributeddatamgr
    arkui --> utils
    graphic --> utils
    appframework --> arkui
    appframework --> graphic
    appframework --> utils
    multimedia --> graphic
    multimedia --> utils
    distributeddatamgr --> multimedia
    distributeddatamgr --> utils
    multimodalinput --> utils
```

---

## 4. 第三方依赖总览 (Third-Party Dependencies Summary)

仓库 `third_party/` 包含 31 个第三方库，按类别汇总如下。每行列出同类库名；完整的 per-library 路径与消费方映射见 [Appendix D](LogicalViewAppendix/D-third-party-deps.md)。

| 类别 | 库 | 主要消费子系统 |
|------|-----|-------------|
| **图形渲染** | skia, flutter | `graphic`, `multimedia` |
| **文本 & i18n** | icu, libphonenumber | `graphic::texgine`, `utils::resource_management`, `arkui` |
| **网络 & 安全** | curl, openssl, nghttp2, libwebsockets | `arkui` |
| **图像编解码** | libpng, ffmpeg, giflib, libexif | `multimedia`, `graphic` |
| **数据格式** | cJSON, json (nlohmann), jsoncpp, libxml2, protobuf, sqlite | 广泛 |
| **运行时 & 脚本** | node, libuv, typescript, jsframework, parse5, weex-loader | `arkui::bridge`, `graphic::platform` |
| **压缩 & 安全函数** | zlib, bounds_checking_function | 几乎所有模块 |
| **开发 & 其他** | googletest, qrcodegen, abseil-cpp, jinja2, markupsafe | 构建/测试 |

---

## 5. 外部 SDK 依赖说明 (External SDK Dependencies)

以下模块在 BUILD.gn 中通过 `external_deps` 引用，但**不存在于本仓库中**，由 OHOS SDK 或系统镜像提供：

| 外部模块 | 引用来源 | 说明 |
|----------|----------|------|
| `hitrace` | `ace_engine`, `graphic_2d`, `image_framework`, `udmf` | 分布式追踪 |
| `hisysevent` | `ace_engine`, `graphic_2d`, `image_framework` | 系统事件上报 |
| `hicollie` | `graphic_2d` | 线程卡死检测 |
| `ipc` | `graphic_surface`, `graphic_2d`, `image_framework`, `udmf` | 进程间通信 |
| `samgr` | `ace_engine`, `graphic_2d`, `udmf` | 系统能力管理 |
| `eventhandler` | `graphic_2d::platform`, `graphic_surface` | 事件处理器 |
| `napi` | `ace_engine`, `graphic_2d`, `image_framework`, `hilog` | N-API 绑定 |
| `access_token` | `ace_engine`, `graphic_2d`, `udmf` | 访问令牌管理 |
| `ffrt` | `image_framework`, `hilog`, `resource_management` | 快速函数运行时 |
| `kv_store` | `udmf` | KV 存储 |
| `bundle_framework` | `ace_engine`, `resource_management`, `udmf` | 包管理 |
| `init` | `graphic_2d`, `graphic_surface`, `hilog` | 系统初始化 |
| `soc_perf` | `graphic_2d`, `ace_engine` | SoC 性能调优 |

---

## 6. 文档导航索引 (Document Navigation Index)

本节帮助快速路由到正确文档。L0 (本文档) 是架构入口；深入细节按下表跳转。

| 需求 | 目标文档 |
|------|---------|
| 子系统内部结构、关键类、数据流时序 | [LogicalView1/ 目录](LogicalView1/README.md) — [arkui](LogicalView1/arkui.md) · [graphic](LogicalView1/graphic.md) · [appframework](LogicalView1/appframework.md) · [multimedia](LogicalView1/multimedia.md) · [distributeddatamgr](LogicalView1/distributeddatamgr.md) · [multimodalinput](LogicalView1/multimodalinput.md) · [utils](LogicalView1/utils.md) |
| 关键算法深入 (布局/渲染优化/动画/手势) | [LogicalView2/ 目录](LogicalView2/README.md) — [布局算法](LogicalView2/layout-algorithms.md) · [渲染优化](LogicalView2/rendering-optimization.md) · [动画插值](LogicalView2/animation-interpolation.md) · [手势仲裁](LogicalView2/gesture-arbitration.md) |
| 规范名称 ↔ 仓库路径快速查找 | [Appendix A](LogicalViewAppendix/A-module-reference.md) |
| 预构建工具链清单 | [Appendix B](LogicalViewAppendix/B-prebuilt-toolchains.md) |
| NG 组件 Pattern 完整清单 (100+) | [Appendix C](LogicalViewAppendix/C-ng-pattern-inventory.md) |
| 第三方库详细表 (路径/功能/消费方) | [Appendix D](LogicalViewAppendix/D-third-party-deps.md) |
| 开发视图 (仓库结构/构建系统/测试模型/开发规范) | [DevelopmentView.md](DevelopmentView.md) |
| 架构硬规则 (不可违反) | [ProjectRule.md](ProjectRule.md) |
| C4 架构模型 | [C4_Architecture.md](C4_Architecture.md) |

---

*L0 → L1 → L2 → Appendix 四层对应关系：本文档 (L0) 描述分层架构与子系统边界；[LogicalView1/ 目录](LogicalView1/README.md) (L1) 展开每个子系统的内部类图与数据流；[LogicalView2/ 目录](LogicalView2/README.md) (L2) 深入关键算法的计算逻辑；[LogicalViewAppendix/ 目录](LogicalViewAppendix/README.md) 提供速查表、组件清单与第三方依赖详表。*
