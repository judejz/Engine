# OpenHarmony 构建系统分析

本文档详细分析了 OpenHarmony (OHOS) 的构建系统流程，从入口脚本 `build.sh` 开始，深入到 `hb` 工具的各个阶段及关键配置。

## 1. 概览 (Overview)

OHOS 构建系统基于 **GN (Generate Ninja)** 和 **Ninja** 构建。为了简化配置和跨平台支持，使用 Python 编写了 `hb` (OHOS Build) 工具作为统一的构建入口和管理器。

**核心组件：**
*   **build.sh**: Shell 脚本入口，负责环境准备。
*   **hb**: Python 构建框架，负责模块管理、参数解析、阶段调度。
*   **GN**: 元构建系统，生成 Ninja 构建文件 (`.ninja`)。
*   **Ninja**: 执行编译任务的小型构建系统。

---

## 2. 构建入口 (Entry Point)

**文件**: `build.sh`

该脚本主要完成以下工作：
1.  **Shell 环境检查**: 确保运行在 `bash` 环境下。
2.  **定位源码根目录**: 通过查找 `.gn` 文件确定 `SOURCE_ROOT_DIR`。
3.  **工具链准备**:
    *   设置 Python3 环境 (优先使用 `prebuilts/python`)。
    *   设置 Node.js 和 `ohpm` (OpenHarmony Package Manager)。
    *   下载必要的预构建工具 (如果缺失)。
4.  **检查构建依赖**: 调用 `build/scripts/tools_checker.py`，检查构建所需的系统依赖包是否已安装（仅支持 Ubuntu 18.04/20.04/22.04）。但返回值目前被忽略。
5.  **应用补丁**: 调用 `build/patch/apply_patch.py`，为构建侵入式修改后的系统依赖的三方库（nghttp2、flutter、curl、openssl、ffmpeg）
6.  **启动构建**: 调用 `build/hb/main.py` 并传递所有参数。

---

## 3. 核心调度 (Core Orchestration - hb)

**文件**: `build/hb/main.py`

`hb` 是一个模块化的构建工具。`Main` 类根据第一个参数（如 `build`）初始化相应的模块。

对于 `build` 命令，流程如下：
1.  **参数解析**: 使用 `Arg.parse_all_args` 解析命令行参数 (如 `--product-name`, `--target-os`, `--build-type`)。
2.  **模块初始化**: 初始化 `OHOSBuildModule`，并注入依赖的服务：
    *   `OHOSPreloader`
    *   `OHOSLoader`
    *   `Gn`
    *   `Ninja`
3.  **执行构建**: 调用 `OHOSBuildModule.run()`。

**`OHOSBuildModule` 生命周期**:
`Prebuild` -> `Preload` -> `Load` -> `Target Generate` (GN) -> `Target Compilation` (Ninja) -> `Post Build`

---

## 4. 关键构建阶段 (Build Stages)

### 4.1 预加载 (Preloader)

**目标**: 解析产品定义，生成构建所需的中间配置文件。
**输出目录**: `out/preloader/{product_name}/`

*   **解析产品配置**: 读取 `productdefine/common/products/{product}.json`。
*   **解析子系统**: 读取 `build/subsystem_config.json`，确定各子系统的源码路径。
*   **生成文件**:
    *   `parts.json`: 包含该产品所有参与构建的部件列表。
    *   `subsystem_config.json`: 最终使用的子系统路径映射。
    *   `build_config.json`: 构建时生成在 `out/preloader/{product_name}/`，包含 `target_os`, `target_cpu`, `runtime_mode` 等关键变量。

### 4.2 加载 (Loader)

**目标**: 将 Preloader 生成的配置加载到内存，并转换为 GN 参数。

*   读取 `out/preloader` 下的 JSON 文件。
*   准备传递给 GN 的 `args.gn` 内容。

### 4.3 GN 生成 (Target Generate)

**目标**: 生成 Ninja 构建文件。
**命令**: `gn gen out/{product_name} ...`

**关键配置: `build/config/BUILDCONFIG.gn`**
这是 GN 的入口配置文件，决定了默认的工具链 (Toolchain)。
*   **工具链选择逻辑**: 根据 `target_os` 和 `runtime_mode` 选择工具链。
    *   例如：如果 `target_os="ohos_keels"` 且 `runtime_mode="debug"`，则选择 `ohos_keels_clang_arm64_debug`。
    *   *注：此前修复了 `runtime_mode` 在 debug 构建下未正确传递的问题。*
*   **参数传递关键路径**: `build_args_resolver` 调用 `target_generator.regist_arg` → `Gn` 收集参数并通过 `--args="..."` 传给 `gn gen`。
*   **如何查看最终执行的 `gn gen` 命令参数（日志）**:
    *   `Gn._execute_gn_gen_cmd` 在执行前会写入一行：`Excuting gn command: ... --args="..." ...`，其中包含最终拼装出的 `--args` 内容以及所有追加的 flags。
    *   日志写入路径为 `${out_path}/build.log`，即通常的 `out/{product_name}/build.log`（`log_path = out_path/build.log`）。
    *   如果使用了形如 `foo=bar`（非 `--`/`-` 开头）的自定义 GN 参数注入，也会在日志/终端中额外出现：`Custom GN args added: [...]`，并最终合并进 `--args="..."` 中。

### 4.4 编译 (Target Compilation)

**目标**: 执行编译。
**命令**: `ninja -C out/{product_name} {targets}`

---

## 5. 关键配置文件解析

### `productdefine/common/products/*.json`
定义产品的基本信息和包含的子系统/部件。
```json
{
  "product_name": "keels",
  "subsystems": [
    {
      "subsystem": "hiviewdfx",
      "components": [
        { "component": "hilog", "features": [] }
      ]
    }
  ]
}
```

### `build/subsystem_config.json`
定义子系统及其在源码树中的路径。构建系统通过此文件找到部件的 `BUILD.gn`。
```json
{
  "hilog": {
    "path": "utils/hiviewdfx/hilog",
    "name": "hilog"
  }
}
```

### `build/components_config.gni` / `build/components_config*.json`
用于在 **GN 解析期** 控制 ArkUI/Ace Engine 的“组件能力开关”（裁剪/使能部分 UI 组件），并把开关映射为可被 `BUILD.gn` 使用的变量与编译宏。

*   **输入来源（JSON）**:
    *   默认读取 `build/components_config.json`
    *   当 GN args `third_party_build=true` 时读取 `build/components_third_party_config.json`（`third_party_build` 在 `build/ohos_var.gni` 中声明为 `declare_args`）
*   **输出形态（GN 变量）**:
    *   一组 `*_components_support` / `*_support` 的布尔变量（例如 `grid_components_support`、`tabs_components_support`），供各模块条件编译时控制 `sources`/`deps` 的增删。
    *   一个 `defines` 数组：把启用的组件转换为 C/C++ 宏（例如 `GRID_SUPPORTED`、`TABS_SUPPORTED`、`DIALOG_COMPONENTS_SUPPORTED`），通常会被平台配置汇总进最终编译参数。
*   **典型用法**:
    *   在需要按组件裁剪的 `BUILD.gn` 中 `import("//build/components_config.gni")`，然后使用 `if (grid_components_support) { ... }` 等条件块控制 `sources`/`deps`。
    *   在平台 `config.gni` 中同样 `import` 后可继续向 `defines` 追加平台宏；`components_config.gni` 生成的组件宏会随 `defines` 一并进入编译。
*   **自定义/排查**:
    *   可以通过 `hb` 命令行注入自定义 GN 参数（例如 `third_party_build=true`），其最终会合并进 `gn gen --args="..."`，并记录在 `out/{product_name}/build.log` 中。
    *   JSON key 必须与 `components_config.gni` 中读取的字段名一致，否则对应开关不会生效（例如 key 拼写差异会导致 `defined(components_config.xxx)` 为 false）。

### `build/build_plugins/sdk/parse_sdk_description.py`
SDK 构建时用于解析 SDK 描述文件。
*   **关键点**: 在 Debug 模式下，需要确保架构名称（如 `arm64-debug`）不被错误过滤，否则会导致找不到对应的 SDK 目标。
