# 物理视图 (Physical View)

## 目录

1. [子系统物理映射 (Subsystem Physical Mapping)](#1-子系统物理映射-subsystem-physical-mapping)
2. [平台适配矩阵 (Platform Adaptation Matrix)](#2-平台适配矩阵-platform-adaptation-matrix)
3. [构建产物拓扑 (Build Artifact Topology)](#3-构建产物拓扑-build-artifact-topology)
4. [第三方依赖与补丁管理 (Third-Party Dependencies & Patch Management)](#4-第三方依赖与补丁管理-third-party-dependencies--patch-management)
5. [部署拓扑 (Deployment Topology)](#5-部署拓扑-deployment-topology)
6. [交叉编译配置矩阵 (Cross-Compilation Configuration Matrix)](#6-交叉编译配置矩阵-cross-compilation-configuration-matrix)
7. [二进制体积与性能预算 (Binary Size & Performance Budgets)](#7-二进制体积与性能预算-binary-size--performance-budgets)

---

## 1. 子系统物理映射 (Subsystem Physical Mapping)

引擎由 7 个规范子系统组成。各子系统的内部设计详见 [LogicalView1/](LogicalView1/) 对应文档。

| 子系统 | 根路径 | 主要模块 | 详细设计 |
|--------|--------|---------|---------|
| `arkui` | `foundation/arkui/` | `ace_engine` (UI 引擎), `interfaces` (跨模块接口) | [LogicalView1/arkui.md](LogicalView1/arkui.md) |
| `graphic` | `foundation/graphic/` | `graphic_2d` (Rosen 渲染), `graphic_surface` (Surface 管理) | [LogicalView1/graphic.md](LogicalView1/graphic.md) |
| `appframework` | `foundation/appframework/` | Ability 运行时, UIContent, Window Manager, ICU 数据 | [LogicalView1/appframework.md](LogicalView1/appframework.md) |
| `multimedia` | `foundation/multimedia/` | `image_framework` (图像编解码) | [LogicalView1/multimedia.md](LogicalView1/multimedia.md) |
| `distributeddatamgr` | `foundation/distributeddatamgr/` | `udmf` (统一数据管理) | [LogicalView1/distributeddatamgr.md](LogicalView1/distributeddatamgr.md) |
| `multimodalinput` | `foundation/multimodalinput/` | `input` (输入代理) | [LogicalView1/multimodalinput.md](LogicalView1/multimodalinput.md) |
| `utils` | `utils/` | `c_utils`, `hiviewdfx/hilog`, `global`, `tools` | [LogicalView1/utils.md](LogicalView1/utils.md) |

**组件体积声明** (来源: 各子系统 `bundle.json`):

| 组件 | SystemCapability | ROM 预算 | RAM 预算 | inner_kits 数量 |
|------|-----------------|---------|---------|----------------|
| `ace_engine` | `ArkUI.ArkUI.Full`, `ArkUI.ArkUI.Lite` | 25,600 KB | 102,400 KB | 9 |
| `graphic_2d` | 14 项 (`Graphic2D.NativeDrawing`, `NativeVsync` 等) | 10,000 KB | 10,000 KB | 18 |
| `graphic_surface` | — | 10,000 KB | 10,000 KB | 5 |

---

## 2. 平台适配矩阵 (Platform Adaptation Matrix)

### 2.1 平台 × 子系统适配关系

```mermaid
graph LR
    subgraph Platforms["目标平台"]
        A[Android]
        I[iOS]
        O[ohos_keels]
        P[Preview<br/>Desktop]
    end

    subgraph Adapters["适配层代码"]
        AA["ace_engine/<br/>adapter/android/"]
        AI["ace_engine/<br/>adapter/ios/"]
        AO["ace_engine/<br/>adapter/ohos_keels/"]
        AP["ace_engine/<br/>adapter/preview/"]
        GA["graphic_2d/<br/>adapter/android/"]
        GI["graphic_2d/<br/>adapter/ios/"]
        GO["graphic_2d/<br/>adapter/ohos_keels/"]
        GP["graphic_2d/<br/>adapter/preview/"]
        FA["appframework/<br/>graphic_2d/android/"]
        FI["appframework/<br/>graphic_2d/ios/"]
        FO["appframework/<br/>graphic_2d/ohos_keels/"]
    end

    A --- AA & GA & FA
    I --- AI & GI & FI
    O --- AO & GO & FO
    P --- AP & GP
```

### 2.2 适配层目录结构模式

每个 `ace_engine` 平台适配器遵循统一子目录结构：

| 子目录 | 作用 | Android | iOS | ohos_keels | Preview |
|--------|------|---------|-----|-----------|---------|
| `build/` | BUILD.gn + config.gni + 链接器映射 | ✓ | ✓ | ✓ | ✓ |
| `capability/` | 平台特有能力 (含 Java) | ✓ | ✓ | ✓ | — |
| `entrance/` | 平台入口点 (含 Java / ObjC) | ✓ | ✓ | ✓ | ✓ |
| `osal/` | OS 抽象层实现 (~60 文件/平台) | ✓ | ✓ | ✓ | ✓ |
| `stage/` | Stage 模型实现 | ✓ | ✓ | ✓ | — |
| `external/` | 外部接口 | — | — | — | ✓ |
| `inspector/` | 调试检查器 | — | — | — | ✓ |
| `sdk/` | SDK 封装 | — | — | — | ✓ |

`graphic_2d` 适配器仅包含 `build/` 目录（BUILD.gn + config.gni + 链接器映射）——
其平台代码通过 `graphic_config.gni` 中的 `copy_arkui_adapters.py` 脚本从 `ace_engine`
适配器目录自动复制。

### 2.3 工具链路由

| target_os | 工具链 GN 标签 | 配置位置 |
|-----------|---------------|---------|
| `android` | `//build/build_plugins/toolchain/aosp:aosp_clang_{cpu}` | `build/build_plugins/toolchain/aosp/` |
| `ios` | `//build/build_plugins/toolchain/ios:ios_clang_{cpu}` | `build/build_plugins/toolchain/ios/` |
| `ohos_keels` | `//build/build_plugins/toolchain/ohos_keels:ohos_keels_clang_{cpu}` | `build/build_plugins/toolchain/ohos_keels/` |
| `ohos` | `//build/toolchain/ohos:ohos_clang_{cpu}` | `build/toolchain/ohos/` |
| `linux` (host) | `//build/toolchain/linux:clang_{cpu}` | `build/toolchain/linux/` |
| `mac` (host) | `//build/toolchain/mac:clang_{cpu}` | `build/toolchain/mac/` |

平台路由在 `build/config/config.gni` 中实现：

```gn
if (target_os == "android") {
  import("//build/build_plugins/toolchain/aosp/config.gni")
} else if (target_os == "ios") {
  import("//build/build_plugins/toolchain/ios/rules.gni")
} else if (target_os == "ohos_keels") {
  import("//build/build_plugins/toolchain/ohos_keels/config.gni")
}
```

---

## 3. 构建产物拓扑 (Build Artifact Topology)

### 3.1 构建流水线

```mermaid
flowchart LR
    A["build.sh"] --> B["环境准备<br/>(Python / Node.js / ohpm)"]
    B --> C["apply_patch.py<br/>(6 个第三方补丁)"]
    C --> D["hb build<br/>(build/hb/main.py)"]
    D --> E["GN Generate<br/>(产生 .ninja 文件)"]
    E --> F["Ninja Compile<br/>(并行编译)"]
    F --> G["out/{product}/"]

    style A fill:#e1f5fe
    style D fill:#fff3e0
    style G fill:#e8f5e9
```

构建流水线详细的六步分解见 [DevelopmentView/BuildSystem.md](DevelopmentView/BuildSystem.md)。

### 3.2 输出目录结构

```
out/{product_name}/                           # 例: out/keels/
├── build.log                                 # 构建日志
├── error.log                                 # 错误日志
├── build.trace                               # 构建追踪
│
├── aosp_clang_arm64_release/                 # Android ARM64 Release
│   └── build/build_framework/
│       ├── libkeels_android.so               #   主引擎库
│       ├── keels_android_adapter.jar         #   Java 适配层
│       └── {test_name}                       #   测试二进制
│
├── ohos_keels_clang_arm64_release/           # ohos_keels ARM64 Release
│   └── build/build_framework/
│       ├── libkeels_ohos.so                  #   主引擎库
│       └── {test_name}                       #   测试二进制
│
└── keels/darwin/keels/engine/framework/      # iOS
    └── arkui/ios-{arch}-simulator/
        ├── libkeels_ios.framework/           #   iOS Framework
        └── {test_name}                       #   测试二进制
```

### 3.3 产物清单

| 平台 | 主产物 | 辅助产物 | 符号控制文件 | 导出命名空间 |
|------|--------|---------|-------------|-------------|
| **Android** | `libkeels_android.so` | `keels_android_adapter.jar`, `ark_debugger.so`, `libark_ecma_debugger.so` | `libkeels_android.map` | `Keels::Ace::*`, `Keels::Rosen::Drawing::*`, `FFI*` |
| **iOS** | `libkeels_ios.framework` | ObjC 头文件 (`StageViewController.h`, `BridgePlugin.h` 等) | `libkeels_ios.txt` (Mach-O exported_symbols_list) | `StageApplication`, `StageViewController`, C/FFI 符号 |
| **ohos_keels** | `libkeels_ohos.so` | — | `libkeels_ohos.map` | `Keels::Ace::*`, `Keels::Rosen::Drawing::*`, `FFI*` |
| **Preview** | `libace.so` | — | `libace.map` (396 行，更宽泛的导出面) | 完整开发 API |

### 3.4 符号可见性策略

所有链接器映射文件使用 **默认隐藏** 策略：

```
# ELF 平台 (.map 文件):
{
  global:
    extern "C++" {
      Keels::Ace::*;
      Keels::Ace::NG::*;
      Keels::Rosen::Drawing::*;
      FFI*;
      Ffi*;
    };
  local:
    *;        # ← 默认隐藏一切
};
```

```
# Mach-O 平台 (.txt 文件 — exported_symbols_list):
_OBJC_CLASS_$_StageApplication
_OBJC_CLASS_$_StageViewController
_FFI*
_RegisterCJAbilityStageFuncs
```

### 3.5 第三方构建模式 (`third_party_build`)

当 `third_party_build = true` 时，切换到最小导出面：

| 正常模式映射 | third_party_build 映射 |
|-------------|----------------------|
| `libkeels_android.map` | `libthird_party_build_android.map` |
| `libkeels_ohos.map` | `libthird_party_build_ohos.map` |
| `libkeels_ios.txt` | `libthird_party_build_ios.txt` |

**最小导出面仅包含**:
- `Keels_ArkUI_*` — C-ABI UI 接口
- `Keels_Drawing_*` — C-ABI 绘图接口
- `Keels::Ace::Platform::KeelsPipelineInitializer::*` — 管线初始化
- `Keels::Ace::Platform::WindowView::*` — 窗口视图

### 3.6 组件特性裁剪

`build/components_config.json` 包含 50+ 布尔开关，每个控制一个 UI 组件或能力是否
编入引擎。`build/components_config.gni` 将 JSON 开关映射为 GN 变量和 C 预处理宏：

```gn
# build/components_config.gni 片段 (示意):
declare_args() {
  form_components_support = components_config.form_components_support
  video_components_support = components_config.video_components_support
  web_components_support = components_config.web_components_support
  # ... 50+ 组件开关
}

if (form_components_support) {
  ace_common_defines += [ "FORM_SUPPORTED" ]
}
```

`build/components_third_party_config.json` 是更精简的配置（几乎全部 false），
仅保留 `rich_components_support` 和 `xcomponent_components_support`，
用于 `third_party_build` 模式下的最小构建。

---

## 4. 第三方依赖与补丁管理 (Third-Party Dependencies & Patch Management)

`third_party/` 目录包含 **31 个**第三方库，全部为**只读**管理。完整分类清单见
[LogicalViewAppendix/D-third-party-deps.md](LogicalViewAppendix/D-third-party-deps.md)。
工具链与预构建基础设施见
[LogicalViewAppendix/B-prebuilt-toolchains.md](LogicalViewAppendix/B-prebuilt-toolchains.md)。

### 4.1 补丁管理

修改第三方库通过 `build/patch/` 中的补丁文件应用：

| 补丁文件 | 目标库 |
|----------|--------|
| `build/patch/curl.patch` | `third_party/curl/` |
| `build/patch/ffmpeg.patch` | `third_party/ffmpeg/` |
| `build/patch/flutter.patch` | `third_party/flutter/` |
| `build/patch/nghttp2.patch` | `third_party/nghttp2/` |
| `build/patch/openssl.patch` | `third_party/openssl/` |
| `build/patch/skia.patch` | `third_party/skia/` |

补丁在每次构建时由 `build/patch/apply_patch.py` 自动应用（幂等操作）。

---

## 5. 部署拓扑 (Deployment Topology)

### 5.1 总体部署视图

```mermaid
graph TD
    subgraph DevHost["开发宿主机 (macOS / Linux)"]
        SRC["源码仓库<br/>cjmp_engine/"]
        BUILD["构建系统<br/>build.sh → hb → GN → Ninja"]
        OUT["产物目录<br/>out/{product}/"]
    end

    SRC --> BUILD --> OUT

    subgraph AndroidTarget["Android 设备 / 模拟器"]
        APK["应用"]
        LIBA["libkeels_android.so<br/>+ keels_android_adapter.jar"]
    end

    subgraph iOSTarget["iOS 模拟器 / 真机"]
        APP["应用"]
        LIBI["libkeels_ios.framework"]
    end

    subgraph OhosTarget["ohos_keels 设备"]
        HAP["HAP 包"]
        LIBO["libkeels_ohos.so"]
    end

    subgraph PreviewTarget["本地桌面 (Preview)"]
        PWIN["预览窗口"]
        LIBP["libace.so"]
    end

    OUT -->|"adb push"| AndroidTarget
    OUT -->|"cp / Xcode archive"| iOSTarget
    OUT -->|"hdc file send"| OhosTarget
    OUT -->|"直接加载"| PreviewTarget
```

### 5.2 设备部署路径

| 平台 | 设备访问工具 | 推送方式 | 设备临时目录 | 覆盖率支持 |
|------|-------------|---------|-------------|-----------|
| **Android** | `adb -s {emulator_id}` | `adb push` | `/data/local/tmp` | ✓ LLVM coverage |
| **ohos_keels** | `hdc -t {device_id}` | `hdc file send` | `/data/local/tmp` | ✓ LLVM coverage |
| **iOS 模拟器** | `xcrun simctl` (booted) | `cp` 到模拟器文件系统 | `tmp/unittest` | ✓ LLVM coverage |
| **Preview** | 本地进程 | 直接 `dlopen` | 宿主机文件系统 | — |

### 5.3 测试部署流程

来源: `build/exec_unittest_task.sh` (255 行)

支持两种模式:
1. **unittest** — 推送测试二进制到设备 → 执行 → 收集结果
2. **coverage** — 推送 `exe.unstripped/` 下的未裁剪二进制 → 执行并设置
   `LLVM_PROFILE_FILE` → 拉取 `.profraw` → `llvm-profdata merge` →
   `llvm-cov show` 生成 HTML 覆盖率报告（排除 `third_party/` 和 `unittest/` 路径）

**测试二进制路径**:

| 平台 | 路径模式 |
|------|---------|
| Android | `out/keels/aosp_clang_{arch}_{mode}/build/build_framework/{test_name}` |
| ohos_keels | `out/keels/ohos_keels_clang_{arch}_{mode}/build/build_framework/{test_name}` |
| iOS | `out/keels/keels/darwin/keels/engine/framework/arkui/ios-{arch}-simulator/{test_name}` |

---

## 6. 交叉编译配置矩阵 (Cross-Compilation Configuration Matrix)

### 6.1 平台编译配置对比

来源: 各平台 `adapter/{platform}/build/config.gni` + `ace_config.gni` + `graphic_config.gni`

| 配置项 | Android | iOS | ohos_keels | Preview |
|--------|---------|-----|-----------|---------|
| **平台预处理宏** | `ANDROID_PLATFORM` | `IOS_PLATFORM` | `OHOS_KEELS_PLATFORM` | (无; 宿主默认) |
| **Skia 构建宏** | `SK_BUILD_FOR_ANDROID` | `SK_BUILD_FOR_IOS` | `SK_BUILD_FOR_OHOS` | (宿主默认) |
| **C++ 标准** | C++17 | C++17 | C++17 | C++17 |
| **RTTI** | 禁用 | **启用** (`-frtti`, 边界需要) | 禁用 | 禁用 |
| **异常处理** | 禁用 | 禁用 | 禁用 | 禁用 |
| **Rosen 后端** | ✓ `ENABLE_ROSEN_BACKEND` | ✓ | ✓ | ✓ |
| **虚拟 RS 窗口** | ✓ `VIRTUAL_RS_WINDOW` | ✓ | ✓ | — |
| **GPU / OpenGL** | GL (`ACE_ENABLE_GL`) | GL + Metal (可选) | GL | GL |
| **Vulkan** | 默认关 (设备类型触发) | — | 默认关 | — |
| **NG 构建** | ✓ `NG_BUILD` | ✓ | ✓ | — |
| **ICU 模式** | 静态 `"static"` | 静态 | 静态 | 静态 |
| **PixelMap 支持** | ✓ | ✓ | ✓ | — |
| **Web 支持** | — | ✓ `WEB_SUPPORTED` | — | — |
| **XComponent 支持** | — | ✓ `XCOMPONENT_SUPPORTED` | — | — |
| **平台字体** | ✓ `USE_PLATFORM_FONT` | ✓ | ✓ | — |
| **libace GN 目标** | `libkeels_android` | `keels_ios` | `libkeels_ohos` | `libace` |

### 6.2 动态平台发现机制

`ace_config.gni` (第 272–295 行) 通过 `exec_script` 实现自动平台发现：

```gn
# 扫描所有 adapter/*/build/platform.gni，
# 仅纳入声明 cross_platform_support = true 的平台
ace_platforms = exec_script(
    "$ace_root/build/search.py",
    [ rebase_path("$ace_root/adapter", root_build_dir) ],
    "scope",
    []
)
```

这意味着**添加新平台只需在 `adapter/{new_platform}/build/` 下创建
`platform.gni` 并设置 `cross_platform_support = true`**，无需修改
`ace_config.gni` 本身。

### 6.3 图形特性开关

来源: `graphic_config.gni` (378 行)

| 开关 | 默认值 | 影响 |
|------|-------|------|
| `graphic_2d_feature_ace_enable_gpu` | `true` | 主 GPU 开关 |
| `graphic_2d_feature_enable_vulkan` | `false` (device_type 触发) | Vulkan 后端 |
| `graphic_2d_feature_enable_opengl` | `true` | OpenGL ES 后端 |
| `graphic_2d_feature_rs_enable_eglimage` | `false` (android/ohos_keels 自动) | EGL Image 支持 |
| `graphic_2d_feature_parallel_render_enable` | `true` | 并行 RS 渲染 |
| `graphic_2d_feature_rs_enable_uni_render` | `false` | 统一渲染 |
| `graphic_2d_feature_enable_recording_dcl` | `true` | 录制显示命令列表 |
| `graphic_2d_feature_enable_rspipeline` | `true` | RS 管线 |
| `is_cross_platform` | `true` | 跨平台标志 |
| `enable_text_gine` | `true` | 文本引擎 |
| `use_skia_txt` | `true` | Skia 文本 |
| `player_framework_enable` | `true` | 媒体播放器 |

---

## 7. 二进制体积与性能预算 (Binary Size & Performance Budgets)

### 7.1 组件体积预算

| 组件 | ROM 预算 | RAM 预算 | 来源 |
|------|---------|---------|------|
| `arkui::ace_engine` | 25,600 KB (~25 MB) | 102,400 KB (~100 MB) | `ace_engine/bundle.json` |
| `graphic::graphic_2d` | 10,000 KB (~10 MB) | 10,000 KB (~10 MB) | `graphic_2d/bundle.json` |
| `graphic::graphic_surface` | 10,000 KB (~10 MB) | 10,000 KB (~10 MB) | `graphic_surface/bundle.json` |

### 7.2 NG 组件体积目标

> 单个 NG 组件 stripped 后目标: **< 50 KB / 平台**
> — 来源: [ProjectRule.md](ProjectRule.md) §3

### 7.3 基准测试要求路径

以下路径的修改**必须附带基准测试证据** (来源: [ProjectRule.md](ProjectRule.md)):

| 路径 | 关注指标 |
|------|---------|
| `frameworks/core/pipeline_ng/` | 帧耗时、VSync 调度延迟 |
| `frameworks/core/components_ng/layout/` | 布局计算耗时 |
| `rosen/modules/render_service_client/` | 渲染提交延迟 |
| `rosen/modules/2d_graphics/` | 绘图原语性能 |

### 7.4 过度绘制预算

> 过度绘制 (Overdraw) 回归预算: **≤ 2%**
> — 来源: [ProjectRule.md](ProjectRule.md)

### 7.5 编译器优化配置

来源: `ace_engine/BUILD.gn`

| 构建模式 | 优化级别 | 其他标志 |
|----------|---------|---------|
| Release | `-Os` (体积优化) | `-fvisibility=hidden`, `-fdata-sections`, `-ffunction-sections` |
| Debug | `-Og -g` | 保留调试符号 |
| PGO | Profile-Guided Optimization | 通过 `ace_engine_feature_enable_pgo` 启用 |