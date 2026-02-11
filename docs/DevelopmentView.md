# 开发视图 (Development View)

## 概述

开发视图从开发者的角度描述CJMP引擎的软件开发环境、构建系统、模块组织结构以及开发流程。该视图关注代码组织、依赖管理、构建配置、开发工具链和协作开发模式，为开发者提供完整的开发指导。

## 1. 开发环境架构

### 1.1 支持平台
- **开发主机**: macOS (x86_64/arm64), Linux (Ubuntu 20.04+)
- **目标平台**: HarmonyOS, Android, iOS
- **容器化支持**: Docker开发环境(尚无)

### 1.2 开发环境准备

根据官方文档 `start-overview.md`，开发环境需满足以下要求：

#### 1.2.1 基础依赖安装

**Linux (Ubuntu)**:
```bash
sudo apt-get install binutils git-core gnupg flex bison gperf build-essential zip curl zlib1g-dev gcc-multilib g++-multilib libc6-dev-i386 lib32ncurses5-dev x11proto-core-dev libx11-dev lib32z-dev ccache libgl1-mesa-dev libxml2-utils xsltproc unzip m4 git git-lfs ninja-build
```

**macOS**:
```bash
brew install wget coreutils git git-lfs ninja
# Apple Silicon (M1/M2) 用户需安装 Rosetta
```

#### 1.2.2 核心工具链

- **GN**: 需手动下载并配置环境变量 (推荐版本: [mac-amd64](https://chrome-infra-packages.appspot.com/dl/gn/gn/mac-amd64/+/latest))
- **Ninja**: 推荐使用包管理器安装 (如 `apt install ninja-build` 或 `brew install ninja`)
- **Java环境**: 
  - 推荐: JDK 17 或 JDK 11 (Linux也可使用JDK 8配合旧版Android编译)
  - 必须配置 `JAVA_HOME` 环境变量

#### 1.2.3 平台SDK配置

- **Android SDK**:
  - NDK版本: `26.3.11579264` (必须)
  - Build-tools: `35.0.0`
  - Platform: `android-31`
  - 需配置 `ANDROID_SDK_ROOT` 和 `ANDROID_NDK` 环境变量

- **OpenHarmony SDK**:
  - 推荐使用 Command Line Tools 5.1.0 Release 及以上
  - 需配置 `DEVECO_SDK_HOME` 环境变量

### 1.3 开发工具链架构

> **注意**: 基于项目实际配置文件分析，CJMP Engine项目主要使用 **VS Code** 作为开发编辑器。项目中未发现DevEco Studio或CLion/IntelliJ的项目配置文件，因此文档反映实际使用情况而非理论支持。

```
开发工具链架构:
┌─────────────────────────────────────────────────────────────┐
│                    集成开发环境 (IDE)                        │
├─────────────────────────────────────────────────────────────┤
│                    VS Code (主要编辑器)                     │
│                   (通用代码编辑器)                         │
└─────────────────────────────────────────────────────────────┘
                              │
┌─────────────────────────────────────────────────────────────┐
│                    构建系统工具链                            │
├─────────────────────────────────────────────────────────────┤
│                    GN + Ninja (核心构建)                    │
│              (OpenHarmony标准构建系统)                     │
└─────────────────────────────────────────────────────────────┘
                              │
┌─────────────────────────────────────────────────────────────┐
│                    语言编译器                              │
├─────────────────┬─────────────────┬──────────────────────┤
│   Cangjie SDK   │   Clang/LLVM    │   ArkCompiler legacy │
│   (仓颉语言)     │  (C/C++编译)     │   (ArkTS/JS编译)      │
└─────────────────┴─────────────────┴──────────────────────┘
```

> **构建系统说明**: 项目使用 **GN + Ninja** 作为核心构建系统，这是OpenHarmony项目的标准构建方案。虽然项目中存在CMakeLists.txt文件，但主要用于第三方依赖，主项目不使用CMake构建。Android打包使用原生构建系统，而非Gradle/AGP。

### 1.4 版本管理
- **代码版本**: Git + Git LFS (大文件支持)
- **依赖管理**: 
  - 主模块: Bundle.json (OpenHarmony模块系统)
  - 预编译依赖: 通过 `build.sh --prebuild` 下载 (CJMP 特有机制)
  - ArkTS/JS: NPM/OHPM (OpenHarmony包管理器)
  - Cangjie: CJPM (仓颉包管理器)

> **依赖管理说明**: 除了标准的OpenHarmony模块管理外，CJMP引入了 `--prebuild` 机制来处理大型或特定的预编译依赖，这在首次构建时是必须的。

### 1.5 代码规范
- **C++**: Google C++ Style Guide
- **Cangjie**: 仓颉语言编码规范

## 2. 构建系统设计

### 2.1 统一构建入口 (build.sh)

CJMP 采用根目录下的 `build.sh` 作为统一构建入口，它封装了底层的 GN/Ninja 调用。

#### 2.1.1 常用选项 (Options)

```bash
Usage: bash build.sh [options]
Options:
  -p, --product-name   必选，指定产品名称 (如: keels, ohos-sdk)
  --target-os          指定目标操作系统 (如: ohos_keels, android, ios)
  --target-cpu         指定目标CPU架构 (如: arm64, x86_64)
  --build-type         构建类型 (release, debug, profile)，默认: release
  --log-level          日志级别 (info, debug)，默认: info
  --fast-rebuild       快速重构建，跳过预处理和GN生成阶段，仅执行编译
  --build-target       指定构建目标 (如: arkui_targets)，可指定多个
  --gn-args            透传参数给GN (如: --gn-args="is_debug=true")
  --ninja-args         透传参数给Ninja (如: --ninja-args="-v")
  --ccache             是否启用ccache缓存 (true/false)，默认: true
  -h, --help           显示帮助信息
```

#### 2.1.2 构建流程 (Build Flow)

构建过程分为以下几个阶段 (Phase)：
1.  **Prebuild (预构建)**: 解析参数，配置 Ccache/Xcache，设置输出目录。
2.  **Preload (预加载)**: 运行 `OHOSPreloader`，生成 `parts.json`，扫描子系统配置。
3.  **Load (加载)**: 运行 `OHOSLoader`，加载所有组件配置，进行 API 检查。
4.  **Target Generate (生成构建文件)**: 运行 `Gn` (Generate Ninja)，生成 Ninja 构建文件 (`.ninja`)。
    - 此时会根据 `--gn-args` 传入自定义参数。
5.  **Target Compilation (编译)**: 运行 `Ninja`，执行具体的编译链接任务。
    - 这是最耗时的阶段。
6.  **Post Build (后处理)**: 统计构建耗时，处理产物 (打包 Image，生成 Trace 等)。

#### 2.1.3 日志与调试 (Logs & Debugging)

- **日志文件**:
  - `out/{product_name}/build.log`: 完整构建日志 (包含所有标准输出)
  - `out/{product_name}/error.log`: 错误信息摘要 (由脚本自动分析生成)
  - `out/{product_name}/build.trace`: Ninja 构建性能分析
  - `out/{product_name}/gn_trace.log`: GN Trace (仅 `--log-level debug` 时生成)

- **调试技巧**:
  - **查看完整编译命令**: `./build.sh ... --log-level debug`
  - **查看 Ninja 详细执行**: `./build.sh ... --ninja-args="-v"`
  - **仅重新编译代码**: `./build.sh ... --fast-rebuild` (跳过 GN 生成阶段)
  - **忽略错误继续编译**: `./build.sh ... --keep-ninja-going` (用于一次性发现多个错误)

### 2.2 GN构建系统架构

```gn
cjmp_engine/                    # 根构建配置
├── .gn                        # 根GN配置文件（非BUILD.gn）
├── build/
│   ├── ohos.gni               # OpenHarmony构建配置
│   ├── config/
│   │   ├── BUILDCONFIG.gn      # 全局构建配置
│   │   ├── config.gni          # 通用配置
│   │   ├── features.gni        # 功能特性配置
│   │   ├── compiler/           # 编译器配置
│   │   ├── clang/              # Clang编译配置
│   │   └── ohos/               # OpenHarmony平台配置
│   ├── build_plugins/          # 构建插件与脚本
│   │   ├── config/             # 插件配置 (aosp, ios, ohos_keels)
│   │   └── build_scripts/      # 构建辅助脚本
│   ├── common/                 # 通用构建配置 (musl, asan, ubsan)
│   ├── hb/                     # OpenHarmony Build 工具
│   ├── toolchain/              # 平台工具链配置
│   └── ohos/                   # OHOS特定构建脚本
├── third_party/               # 第三方库构建入口
│   ├── skia/BUILD.gn          # Skia构建适配
│   └── ...
└── foundation/                # 基础模块构建配置
    ├── arkui/ace_engine/      # ArkUI引擎构建
    │   └── BUILD.gn
    └── graphic/graphic_2d/    # 2D图形库构建
        └── BUILD.gn
```

### 2.2 构建目标定义

```gn
# 真实的组件构建模板示例
# 文件位置: foundation/arkui/ace_engine/frameworks/core/components/components.gni
import("//foundation/arkui/ace_engine/frameworks/core/components/components.gni")

# 真实的组件构建模板
build_component("text_field") {
  sources = [
    "text_field_controller.cpp",
    "text_field_model.cpp",
  ]
  standard_input_deps = [
    "hilog:libhilog",
  ]
}

# 真实的NG组件构建模板
# 文件位置: foundation/arkui/ace_engine/frameworks/core/components_ng/components.gni
import("//foundation/arkui/ace_engine/frameworks/core/components_ng/components.gni")

build_component_ng("text") {
  sources = [
    "text_pattern.cpp",
    "text_model.cpp",
  ]
  deps = [
    "//foundation/arkui/ace_engine/frameworks/core/pipeline:ng_pipeline_base",
  ]
}
```

### 2.3 第三方依赖集成

项目采用 `third_party/` 目录管理第三方库，并通过 GN 的 `BUILD.gn` 文件将其集成到构建系统中。

```gn
# Skia 构建适配示例 (third_party/skia/BUILD.gn)
import("//build/ohos.gni")

config("skia_config") {
  include_dirs = [ "include/core" ]
  cflags = [ "-Wno-unused-parameter" ]
}

ohos_source_set("skia") {
  sources = [ "src/core/SkCanvas.cpp", ... ]
  public_configs = [ ":skia_config" ]
  deps = [ "//third_party/zlib:libz" ]
}
```

### 2.4 多平台构建配置

```gn
# HarmonyOS (OHOS) 平台配置
# 文件位置: build/config/ohos/config.gni
if (target_os == "ohos") {
  # OHOS特定配置
  defines = [
    "OHOS_PLATFORM",
  ]
  
  # ABI目标映射
  if (current_cpu == "arm64") {
    abi_target = "aarch64-linux-ohos"
  } else if (current_cpu == "arm") {
    abi_target = "arm-linux-ohos"
  } else if (current_cpu == "x86_64") {
    abi_target = "x86_64-linux-ohos"
  }
  
  # Clang运行时库
  libclang_rt_file = "${clang_base_path}/lib/clang/${clang_version}/lib/${abi_target}/libclang_rt.builtins.a"
  libcxxabi_file = "${clang_base_path}/lib/${abi_target}/libc++abi.a"
}

# Android (AOSP) 平台配置
# 文位置: build/build_plugins/config/aosp/config.gni
if (target_os == "android") {
  defines = [ "ANDROID_PLATFORM" ]
  
  # Android SDK和NDK配置
  android_sdk_path = getenv("ANDROID_SDK_HOME")
  android_ndk_path = getenv("ANDROID_NDK_HOME")
  
  # 工具链配置
  aosp_tool_prefix = "$aosp_toolchain_root/bin/llvm-"
  aosp_readelf = "${aosp_tool_prefix}readelf"
  aosp_objcopy = "${aosp_tool_prefix}objcopy"
  
  # Java编译配置
  use_errorprone_java_compiler = true
  enable_incremental_javac = false
}

# iOS 平台配置
# 文件位置: build/build_plugins/config/ios/ios_sdk.gni
if (target_os == "ios") {
  defines = [ "IOS_PLATFORM" ]
  
  # iOS SDK配置
  ios_deployment_target = "12.0"
  ios_testing_deployment_target = "13.0"
  
  # 模拟器配置
  if (use_ios_simulator) {
    ios_sdk_path = "$ios_simulator_sdk_path"
  } else {
    ios_sdk_path = "$ios_device_sdk_path"
  }
}
```

### 2.5 产品形态定义 (Product Definition)

项目使用 `build/productdefine/` 目录来管理不同产品形态（如开发板、模拟器、具体设备）的构建配置。这是 OpenHarmony 构建系统 (`hb`) 查找产品定义的核心路径。

- **common/products/**: 存放具体产品的配置文件（如 `keels.json`）。
- **产品配置 JSON**: 定义了该产品包含的子系统 (subsystem) 和部件 (component)，以及内核类型、板级配置等。

虽然日常开发常使用简化命令（如 `build.sh -p engine`），但底层构建系统仍依赖 `productdefine`（或构建插件中的等效配置）来组装最终的构建目标。

开发者可以通过 `--product-name` 参数指定目标产品，构建系统会自动加载对应的部件配置。

### 2.6 预编译依赖 (Prebuilts)

`prebuilts` 目录存放了构建系统所需的工具链、编译器和二进制依赖库。这些依赖主要来源于 OpenHarmony/HarmonyOS 的官方构建服务器或镜像站点，通过 `build/prebuilts_download.sh` 脚本进行下载和版本管理。

以下是各核心目录的详细说明：

| 目录路径 | 来源 (Source) | 用途与依赖方 |
| :--- | :--- | :--- |
| **`prebuilts/build-tools/`** | **HuaweiCloud Repo**<br>`https://repo.huaweicloud.com`<br>- `/openharmony/compiler/gn/`<br>- `/openharmony/compiler/ninja/`<br>- `/nodejs/`<br>- `/harmonyos/ohpm/` | **核心构建工具链**。<br>包含 `gn`, `ninja`, `nodejs`, `ohpm` 以及 `oh-command-line-tools`。<br>**依赖方**: `build.sh`, `build/hb/`, `build/ohos/app/`。 |
| **`prebuilts/clang/`** | **LLVM GitHub Releases**<br>`https://github.com/llvm/llvm-project/releases`<br>- `llvmorg-17.0.2`<br>- `llvmorg-14.0.6` | **C/C++ 交叉编译工具链**。<br>包含 `clang`, `clang++`, `lld`, `llvm-objcopy` 等。<br>**依赖方**: `build/config/clang/clang.gni`。 |
| **`prebuilts/jdk/`** | **HuaweiCloud Repo**<br>`https://repo.huaweicloud.com`<br>- `/openharmony/compiler/open-jdk/` (JDK8)<br>- `/openjdk/` (JDK11) | **Java 编译与运行环境**。<br>用于 Android 适配层编译及 HAP 打包工具运行。<br>**依赖方**: `build/build_plugins/config/aosp/config.gni`。 |
| **`prebuilts/python/`** | **HuaweiCloud Repo**<br>`https://repo.huaweicloud.com`<br>- `/openharmony/compiler/python/3.11.4/` | **隔离的脚本执行环境**。<br>包含 Python 3.11 及 `rich`, `pyyaml` 等三方库。<br>**依赖方**: 所有 `build/` 下的 Python 脚本。 |
| **`prebuilts/ark_tools/`** | **HuaweiCloud Repo**<br>`https://repo.huaweicloud.com`<br>- `/openharmony/compiler/llvm_prebuilt_libs/ark_js_prebuilts` | **方舟编译器前端工具链**。<br>包含 `es2abc`, `ts2abc`, `ark_asm` 等。<br>**依赖方**: `foundation/arkui/ace_engine/frameworks/bridge/cj_frontend/BUILD.gn`。 |
| **`prebuilts/packing_tool/`** | **HuaweiCloud Repo**<br>`https://repo.huaweicloud.com`<br>- `/harmonyos/compiler/packing_tool/` | **HAP/APP 打包与签名工具**。<br>包含 Java 打包工具及 `hapsigner`。<br>**依赖方**: `build/scripts/hapbuilder.py`, `build/ohos/app/app.gni`。 |
| **`prebuilts/ohos-sdk/`** | **OpenHarmony CI DailyBuild**<br>`http://ci.openharmony.cn`<br>通过 API 动态查询 `ohos-sdk` 组件构建产物 | **OpenHarmony Native SDK (NDK)**。<br>包含系统 API 头文件和存根库。<br>**依赖方**: `build/ohos/app/app.gni`。 |
| **`prebuilts/androidx/`** | **HuaweiCloud Repo**<br>`https://repo.huaweicloud.com`<br>- `/arkui-crossplatform/compiler/androidx/` | **Android Jetpack 支持库**。<br>包含 `lifecycle`, `appcompat` 等 JAR 包。<br>**依赖方**: `foundation/arkui/ace_engine/adapter/android/...`。 |

## 3. 模块组织结构

### 3.1 代码仓库结构

```
CJMP Engine Monorepo:
├── foundation/                   # 基础能力层
│   ├── arkui/                    # ArkUI引擎核心
│   │   ├── ace_engine/           # ACE引擎实现
│   │   │   ├── frameworks/       # 框架层
│   │   │   ├── interfaces/       # 接口层
│   │   │   ├── test/             # 测试代码（分散式）
│   │   │   └── ...
│   │   ├── interfaces/           # ArkUI接口
│   │   └── ...
│   ├── graphic/                  # 图形系统
│   │   └── graphic_2d/           # 2D图形系统
│   │       ├── rosen/            # Rosen渲染引擎
│   │       ├── interfaces/       # 图形接口
│   │       └── ...
│   ├── appframework/             # 跨平台应用框架适配层
│   ├── multimedia/               # 多媒体框架 (图片处理)
│   ├── multimodalinput/          # 多模态输入 (事件定义)
│   └── distributeddatamgr/       # 分布式数据管理 (UDMF)
├── third_party/                  # 第三方依赖库 (关键组件)
│   ├── skia/                     # 2D图形库
│   ├── ffmpeg/                   # 音视频处理
│   ├── node/                     # Node.js运行时
│   ├── icu/                      # 国际化支持
│   ├── cJSON/                    # JSON解析
│   ├── libuv/                    # 异步I/O
│   ├── protobuf/                 # 序列化库
│   └── ...
├── utils/                        # 工具库
│   ├── c_utils/                  # C++基础工具库
│   ├── tools/                    # 开发辅助工具 (如deps_guard)
│   └── ...
├── build/                        # 构建系统核心
│   ├── common/                   # 通用构建配置 (musl, asan等)
│   ├── build_plugins/            # 构建插件与脚本
│   ├── hb/                       # OpenHarmony Build 工具
│   ├── config/                   # 编译器与平台配置
│   ├── ohos/                     # OHOS 构建适配
│   ├── productdefine/            # 产品形态定义 (keels.json等)
│   └── ...
├── test/                         # 测试与示例 (keels_demo等)
├── build.sh                      # 顶层构建脚本
├── bundle.json                   # 模块描述文件
└── docs/                         # 架构与开发文档
```

### 3.2 模块依赖关系

```mermaid
graph TD
    A[Application Layer] --> B[Framework Layer]
    B --> C[Bridge Layer]
    C --> D[Core Engine]
    D --> E[Platform Adaptation]
    
    B --> F[JD Taro Native]
    B --> G[Cangjie UI Framework]
    
    C --> H[ArkTS Bridge]
    C --> I[JS Bridge]
    C --> J[Cangjie Bridge]
    
    D --> K[ArkUI Engine]
    D --> L[Graphics 2D]
    D --> M[Render Service]
    
    E --> N[HarmonyOS Adapter]
    E --> O[Android Adapter]
    E --> P[iOS Adapter]
    E --> Q[Desktop Adapter]
    
    K --> L
    L --> M
    M --> E
```

### 3.3 核心模块详细设计

> **文档定位说明**: 本章节从开发视图角度介绍核心模块，重点提供开发者需要了解的高层职责、相关接口和开发注意事项。具体的技术实现细节请参考架构文档和实现文档。

#### 3.3.1 ArkUI引擎模块

**模块路径**: [`foundation/arkui/ace_engine/`](foundation/arkui/ace_engine/)

**模块职责**: 
ArkUI引擎模块负责UI组件的生命周期管理、渲染调度和性能监控，为上层应用提供统一的UI运行时环境。

**开发相关接口**:
- **容器管理** (`AceEngine`): 应用实例的创建和管理，支持多实例并发
- **性能监控** (`WatchDog`): 运行时性能数据收集和分析，监控UI线程健康状态
- **调试支持** (`JsHeap`): 开发阶段的JS堆转储和性能分析功能

**开发注意事项**:
- 多实例并发使用时的线程安全问题
- 内存管理和垃圾回收的调优参数
- 性能监控数据的获取和分析方法

**相关测试**:
- **单元测试**: [`foundation/arkui/ace_engine/test/unittest/`](foundation/arkui/ace_engine/test/unittest/) - 包含13,273+测试用例
- **Mock框架**: [`foundation/arkui/ace_engine/test/mock/`](foundation/arkui/ace_engine/test/mock/) - 100+ Mock类支持
- **测试覆盖**: 涵盖所有主要组件和功能模块，支持代码覆盖率统计

#### 3.3.2 渲染服务核心架构

**模块路径**: [`foundation/graphic/graphic_2d/rosen/`](foundation/graphic/graphic_2d/rosen/)

**模块职责**: 
渲染服务核心架构负责图形渲染管线的管理、渲染指令的处理和显示输出的控制，为UI组件提供高性能的图形渲染能力。

**开发相关接口**:
- **渲染上下文** (`RSContext`): 多进程渲染上下文管理，支持独立渲染环境
- **渲染指令** (`RSCommand`): 渲染命令队列处理，支持批量渲染操作
- **性能监控** (`RSPerfMonitor`): 实时渲染性能数据收集和分析

**开发注意事项**:
- 多进程渲染环境的隔离和资源管理
- 渲染指令的批量处理和性能优化
- 不同刷新率和渲染模式的适配配置

**相关测试**:
- **动画系统测试**: [`test/render_service/render_service_base/unittest/animation/`](foundation/graphic/graphic_2d/rosen/test/render_service/render_service_base/unittest/animation/) - 关键帧、粒子系统测试
- **渲染管线测试**: [`test/render_service/render_service_base/unittest/pipeline/`](foundation/graphic/graphic_2d/rosen/test/render_service/render_service_base/unittest/pipeline/) - 节点管理、上下文测试- **渲染核心测试**: [`modules/render_service_base/test/unittest/render/`](foundation/graphic/graphic_2d/rosen/modules/render_service_base/test/unittest/render/) - 图像缓存、着色器测试

#### 3.3.3 平台适配层

**模块路径**: [`foundation/arkui/ace_engine/adapter/`](foundation/arkui/ace_engine/adapter/)

**模块职责**: 
平台适配层负责屏蔽不同操作系统（Android, iOS, HarmonyOS）的底层差异，为 ArkUI 引擎提供统一的运行环境、渲染窗口和系统能力接口。

**核心架构**:
- **OSAL (操作系统抽象层)**: 提供统一的日志、文件、资源、图片解码等基础能力接口。
- **Platform Entrance**: 对接原生平台的生命周期（如 Android Activity, iOS ViewController），管理引擎实例的创建与销毁。
- **Capability Bridge**: 实现剪贴板、输入法、震动等系统服务的平台特定实现。

**开发相关接口**:
- **生命周期适配**: `StageActivity` (Android) / `StageViewController` (iOS) -> `UIContent`
- **资源适配**: `ResourceAdapter` - 统一资源查找和加载
- **视图适配**: `AceSurfaceView` (Android) / `AceView` (iOS) - 渲染画布对接

**开发注意事项**:
- **线程模型差异**: 需注意不同平台的主线程/UI线程定义差异，确保 JNI/ObjC++ 调用在正确线程执行。
- **内存管理**: Android 侧需注意 JNI 引用管理，iOS 侧需注意 ARC 与 C++ 对象的生命周期绑定。

#### 3.3.4 应用框架适配层 (AppFramework)

**模块路径**: [`foundation/appframework/`](foundation/appframework/)

**模块职责**: 
该模块是 OpenHarmony Ability Framework 的跨平台移植与适配实现，旨在让基于 Ability 模型（特别是仓颉语言编写的 Ability）能够运行在 Android、iOS 等非 OpenHarmony 平台上。它提供了应用运行所需的生命周期管理、上下文环境以及与原生系统的互操作能力。

**核心组件**:
- **Ability Runtime Cross-Platform**: 
  - **CJ Environment**: 仓颉语言运行时环境初始化与加载 (`cj_environment`)。
  - **FFI Layer**: 仓颉与 C++ 之间的互操作接口 (`cj_ability_ffi`, `cj_context`)。
  - **App Model**: 实现了 `Ability`, `AbilityStage`, `Context` 等核心模型在跨平台环境下的逻辑。
- **Event Handler**: 移植了 OpenHarmony 的事件处理机制 (`EventRunner`, `EventHandler`)，提供统一的消息循环。
- **Bundle Manager**: 提供了包信息解析 (`BundleParser`) 和管理能力，模拟 OpenHarmony 的包管理行为。

**关键差异**:
- 与 `foundation/arkui/ace_engine/adapter/` 的区别：
  - `ace_engine/adapter` 主要关注 **UI 层面** 的适配（渲染窗口、输入事件、图形接口）。
  - `appframework` 主要关注 **应用模型层面** 的适配（生命周期、上下文、语言运行时环境）。
- 两者协同工作：`appframework` 负责启动应用并创建上下文，然后调用 `ace_engine` 来加载 UI 内容 (`UIContent`)。

**开发相关接口**:
- **Ability生命周期**: `OnCreate`, `OnDestroy`, `OnForeground`, `OnBackground`
- **上下文接口**: `GetContext()`, `StartAbility()`
- **仓颉互操作**: `FFI` 定义与实现

#### 3.3.5 多媒体图片框架 (Multimedia)

**模块路径**: [`foundation/multimedia/image_framework/`](foundation/multimedia/image_framework/)

**模块职责**:
提供跨平台的图片处理能力，包括图片解码、编码、元数据处理和像素图管理。

**核心组件**:
- **ImageSource**: 图片解码入口，支持 JPEG, PNG, WEBP, HEIF 等多种格式。
- **ImagePacker**: 图片编码器，将像素数据压缩为特定格式文件。
- **PixelMap**: 内存中的位图对象，是渲染引擎 (`rosen`) 和解码器之间的数据载体。

#### 3.3.6 多模态输入框架 (MultimodalInput)

**模块路径**: [`foundation/multimodalinput/input/`](foundation/multimodalinput/input/)

**模块职责**:
定义和管理系统输入事件的标准数据结构，是 ArkUI 接收输入事件的上游依赖。

**核心组件**:
- **InputEvent**: 输入事件基类。
- **PointerEvent**: 触摸、鼠标、触控笔等指针类事件。
- **KeyEvent**: 键盘按键事件。

#### 3.3.7 统一数据管理框架 (DistributedDataMgr)

**模块路径**: [`foundation/distributeddatamgr/udmf/`](foundation/distributeddatamgr/udmf/)

**模块职责**:
提供统一数据管理框架 (UDMF, Unified Data Management Framework)，主要用于跨应用、跨进程的数据标准化交互，如剪贴板和拖拽操作的数据封装。

**核心组件**:
- **UnifiedData**: 统一数据对象，包含多条记录。
- **UnifiedRecord**: 数据记录，支持文本、文件、HTML 等多种标准类型。
- **UDMF Client**: 客户端接口，用于创建和操作统一数据。

## 4. 开发工作流Docker开发环境
待完善