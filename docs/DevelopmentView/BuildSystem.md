# 构建系统详解 (Build System Reference)

> **总览**: [DevelopmentView.md](../DevelopmentView.md) §3 — 本文档是其详细展开。

---

## 1. 统一构建入口 (build.sh)

`build.sh` 是开发者唯一需要调用的构建命令，完成以下工作：

1. **环境检查**: 验证 Shell 环境 (bash)，检测主机 OS (`Linux`/`Darwin`) 和 CPU (`x86`/`arm64`)
2. **工具链准备**: 配置 `prebuilts/python/`、Node.js v14.21.1、`ohpm`，设置 `PATH`
3. **依赖检查**: 调用 `build/scripts/tools_checker.py` 检查系统级依赖包
4. **补丁应用**: 调用 `build/patch/apply_patch.py` 为第三方库应用侵入式修改
5. **构建派发**: 调用 `build/hb/main.py build $args` 启动构建流水线

> **多目标构建**: `build.sh` 支持在单次调用中同时构建 Android 和其他平台目标 (`build_android=true`)。构建 Android 时会自动复制 `libclang_rt.profile-aarch64-android.a`。

### 常用选项

```bash
Usage: bash build.sh [options]

必选:
  -p, --product-name     产品名称 (如: keels, ohos-sdk)

目标平台:
  --target-os            目标 OS (如: ohos_keels, android, ios)
  --target-cpu           目标 CPU 架构 (如: arm64, x86_64)

构建控制:
  --build-type           构建类型: release (默认) | debug | profile
  --build-target         指定构建目标 (如: arkui_targets)，可指定多个
  --fast-rebuild         快速重构建：跳过预处理和 GN 生成阶段，仅执行编译
  --keep-ninja-going     忽略错误继续编译（用于一次性发现多个错误）

参数透传:
  --gn-args              GN 参数透传 (如: --gn-args="is_debug=true")
  --ninja-args           Ninja 参数透传 (如: --ninja-args="-v")

其他:
  --ccache               启用 ccache 缓存 (true/false)，默认: true
  --log-level            日志级别: info (默认) | debug
  -h, --help             显示帮助信息
```

---

## 2. 构建编排引擎 (hb)

`build/hb/main.py` 实现了模块化的构建工具，支持以下子命令：

| 子命令 | 功能 |
|--------|------|
| `build` | 执行完整构建流水线 |
| `clean` | 清理构建产物 |
| `env` | 显示/设置构建环境 |
| `set` | 设置默认产品/目标 |
| `push` | 通过 `hdc` 推送产物到设备（读取 `bundle.json` 部署列表） |
| `tool` | GN 内省与调试（详见 §7） |
| `indep_build` / `install` / `package` / `publish` / `update` | 其他辅助功能 |

### 构建流水线 (Build Pipeline)

`build` 命令执行 6 个阶段:

```
Prebuild ──▶ Preload ──▶ Load ──▶ Target Generate ──▶ Target Compilation ──▶ Post Build
  (1)          (2)        (3)         (4) GN              (5) Ninja            (6)
```

**阶段 1 — Prebuild (预构建)**:
- 解析命令行参数
- 配置 Ccache/Xcache
- 设置输出目录 (`out/{product_name}/`)

**阶段 2 — Preload (预加载)**:
- 运行 `OHOSPreloader`
- 解析产品定义 (`productdefine/common/products/{product}.json`)
- 解析子系统配置 (`build/subsystem_config.json`，约 45 个子系统路径映射)
- 生成中间文件到 `out/preloader/{product_name}/`:
  - `parts.json`: 参与构建的部件列表
  - `subsystem_config.json`: 最终子系统路径映射
  - `build_config.json`: `target_os`, `target_cpu`, `runtime_mode` 等关键变量

**阶段 3 — Load (加载)**:
- 运行 `OHOSLoader`
- 加载 Preloader 生成的 JSON 配置到内存
- 进行 API 检查
- 准备 GN 参数 (`args.gn`)

**阶段 4 — Target Generate (GN 生成)**:
- 执行 `gn gen out/{product_name} --args="..."`
- 解析所有 `BUILD.gn` 和 `*.gni` 文件，生成 `.ninja` 构建文件
- 自定义 GN 参数通过 `--gn-args` 或命令行 `key=value` 形式注入
- hb 内置 Skia 默认参数: `skia_use_vulkan=false`, `skia_use_icu=true`, `skia_gl_standard=gles` 等

**阶段 5 — Target Compilation (Ninja 编译)**:
- 执行 `ninja -C out/{product_name} {targets}`
- 调用平台对应的 Clang 工具链进行编译链接
- **最耗时阶段**

**阶段 6 — Post Build (后处理)**:
- 统计构建耗时
- 处理产物（打包 Image、生成 Trace 等）

### 参数传递关键路径

```
命令行参数 → build_args_resolver → target_generator.regist_arg → Gn._execute_gn_gen_cmd
                                                                      │
                                                              gn gen --args="..."
```

- `Gn._execute_gn_gen_cmd` 执行前写入日志: `Excuting gn command: ... --args="..." ...`
- 自定义参数（形如 `foo=bar`）会在日志中输出 `Custom GN args added: [...]`
- 最终的完整 `gn gen` 命令记录在 `out/{product_name}/build.log` 中

---

## 3. GN 构建配置体系

### BUILDCONFIG.gn — 全局构建配置

`build/config/BUILDCONFIG.gn` 是 GN 解析的入口配置，决定默认工具链和全局变量。

**产品配置加载**: 读取 `${preloader_output_dir}/build_config.json` 和 `parts_config.json`，获取 `target_os`、`target_cpu`、`product_toolchain` 等变量。

**OS 布尔标识**: 自动设置 `is_ohos`, `is_android`, `is_ios`, `is_ohos_keels`, `is_mac`, `is_linux`, `is_mingw`, `is_win`。

**源码自动过滤**: 根据目标平台自动从 `sources` 中排除不匹配的平台文件（如非 Windows 目标排除 `*_win.cc`，非 macOS 目标排除 `*_mac.mm`）。

**关键全局参数**:
- `is_arkui_x = true` — 标识跨平台构建模式
- `runtime_mode = "release"` — 运行时模式（release / debug / profile）
- `build_test = false` — 是否构建测试目标

### 核心 .gni 配置文件

| 文件 | 职责 |
|------|------|
| `build/ohos.gni` | 模板聚合器：导入 sanitizer、NDK、工具链模板，条件导入 ACE/App 模板 |
| `build/ohos_var.gni` | 主变量定义: `sdk_version`, `api_version`, `use_new_skia`, `third_party_build` 等 |
| `build/version.gni` | 版本信息: `sdk_version = "5.0.0.71"`, `api_version = "12"`, `release_type = "Release"` |
| `build/components_config.gni` | 组件能力开关: 50+ 布尔变量控制 UI 组件的裁剪/使能 |
| `build/test.gni` | 测试构建模板: `ohos_unittest`, `ohos_moduletest` 等（详见 [TestModel.md](TestModel.md)） |

### 组件能力开关 (components_config)

`build/components_config.gni` 在 GN 解析期控制 ArkUI 组件的裁剪/使能：

- **输入**: 默认读取 `build/components_config.json`；当 `third_party_build=true` 时读取 `build/components_third_party_config.json`
- **输出**:
  - 一组布尔变量（如 `grid_components_support`、`tabs_components_support`）供各模块条件编译
  - 一组 C/C++ 宏定义（如 `GRID_SUPPORTED`、`TABS_SUPPORTED`）注入编译参数
- **用法**: 在 `BUILD.gn` 中通过 `if (grid_components_support) { ... }` 条件块控制 `sources` / `deps`

> **注意**: JSON key 必须与 `.gni` 中读取的字段名完全一致，拼写差异会导致对应开关失效（`defined(components_config.xxx)` 为 false）。

---

## 4. 多平台工具链

### 工具链路由矩阵

`BUILDCONFIG.gn` 根据 `target_os` 和 `target_cpu` 选择默认工具链：

| `target_os` | 工具链 GN 标签 | 配置路径 |
|-------------|---------------|----------|
| `ohos` | `//build/toolchain/ohos:ohos_clang_{cpu}` | `build/toolchain/ohos/BUILD.gn` |
| `ohos_keels` | `//build/build_plugins/toolchain/ohos_keels:ohos_keels_clang_{cpu}` | `build/build_plugins/toolchain/ohos_keels/BUILD.gn` |
| `android` | `//build/build_plugins/toolchain/aosp:aosp_clang_{cpu}` | `build/build_plugins/toolchain/aosp/BUILD.gn` |
| `ios` | `//build/build_plugins/toolchain/ios:ios_clang_{cpu}` | `build/build_plugins/toolchain/ios/BUILD.gn` |
| `linux` (host) | `//build/toolchain/linux:clang_{cpu}` | `build/toolchain/linux/BUILD.gn` |
| `mac` (host) | `//build/toolchain/mac:clang_{cpu}` | `build/toolchain/mac/BUILD.gn` |

> `runtime_mode` 是独立 GN 变量，不附加到工具链标签中。

### 平台特定配置

各平台的构建细节通过 `build/build_plugins/config/` 下的子目录管理：

- **OHOS**: `build/config/ohos/config.gni` — ABI 目标映射 (`aarch64-linux-ohos` 等)、Clang 运行时库路径、musl sysroot
- **Android**: `build/build_plugins/config/aosp/config.gni` — Android SDK/NDK 路径、`ANDROID_SDK_HOME` / `ANDROID_NDK_HOME` 环境变量、Java 编译配置
- **iOS**: `build/build_plugins/config/ios/ios_sdk.gni` — `ios_deployment_target = "12.0"`、模拟器/真机 SDK 路径切换

---

## 5. 产品形态定义 (Product Definition)

`build/productdefine/` 目录管理产品配置，是 hb 查找产品定义的核心路径。

```
build/productdefine/
└── common/
    ├── base/              # 基础配置
    └── products/
        └── keels.json     # keels 产品定义
```

产品配置 JSON 定义了产品名称、设备厂商、目标架构、板级配置和系统类型。其中最关键的是 `subsystems` 列表，决定了该产品包含的子系统和部件。构建系统通过 `--product-name` 参数自动加载对应配置。

示例（`keels.json`）:
```json
{
  "product_name": "keels",
  "device_company": "ohos",
  "target_cpu": "arm64",
  "board": "keels",
  "type": "standard",
  "support_jsapi": true,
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

---

## 6. 构建日志

| 文件路径 | 内容 |
|----------|------|
| `out/{product_name}/build.log` | 完整构建日志（含 `gn gen` 命令、所有标准输出） |
| `out/{product_name}/error.log` | 错误信息摘要（脚本自动分析生成） |
| `out/{product_name}/build.trace.gz` | Ninja 构建性能追踪文件（默认生成，详见 §8） |
| `out/{product_name}/gn_trace.log` | GN Trace（仅 `--log-level debug` 时生成） |

---

## 7. GN 内省与调试 (GN Introspection & Debugging)

hb 的 `tool` 子命令封装了 GN 内省功能（实现在 `build/hb/services/gn.py`），用于查询构建图中的目标、依赖和配置。

### 可用命令

```bash
# 列出所有匹配的构建目标
hb tool --ls <out_dir> [<label_pattern>]

# 查看目标的详细信息（sources/deps/defines/cflags 等）
hb tool --desc <out_dir> <target_label> [<what_to_show>]
# 默认附加 --tree --blame 以显示依赖树和来源归因

# 查找两个目标之间的依赖路径
hb tool --path <out_dir> <target1> <target2>
# 默认附加 --all 以显示所有路径

# 查找反向依赖（谁依赖了指定目标/文件）
hb tool --refs <out_dir> <target_or_file>

# 格式化 .gn 文件
hb tool --format /absolute/path/to/BUILD.gn

# 清理输出目录（保留 args.gn）
hb tool --clean <out_dir>
```

### 常见调试场景

| 场景 | 命令 |
|------|------|
| 查看某目标的编译源文件 | `hb tool --desc out/keels //foundation/arkui/ace_engine:ace_engine sources` |
| 查看某目标的完整依赖树 | `hb tool --desc out/keels //foundation/arkui/ace_engine:ace_engine deps` |
| 查看某目标的 cflags/defines | `hb tool --desc out/keels //foundation/arkui/ace_engine:ace_engine cflags defines` |
| 查找目标 A 如何依赖目标 B | `hb tool --path out/keels //A //B` |
| 查找谁依赖了某个头文件 | `hb tool --refs out/keels /path/to/header.h` |
| 列出所有测试目标 | `hb tool --ls out/keels "//*test*"` |
| 查看所有声明的 GN 参数及当前值 | `gn args out/keels --list` （直接调用 GN） |

### 查看最终 GN 参数

```bash
# 方法 1: 从构建日志中提取（推荐）
grep "Excuting gn command:" out/{product_name}/build.log
grep "Custom GN args added:" out/{product_name}/build.log

# 方法 2: 查看 args.gn 文件
cat out/{product_name}/args.gn

# 方法 3: 列出所有 GN 参数及其当前值
gn args out/{product_name} --list
# 可按名称过滤:
gn args out/{product_name} --list=is_debug
```

### build.sh 调试选项快速参考

| 场景 | 命令 |
|------|------|
| 查看完整编译命令 | `./build.sh ... --log-level debug` |
| 查看 Ninja 详细执行 | `./build.sh ... --ninja-args="-v"` |
| 仅重新编译代码（跳过 GN） | `./build.sh ... --fast-rebuild` |
| 忽略错误继续编译 | `./build.sh ... --keep-ninja-going` |

---

## 8. 构建性能分析 (Build Performance Analysis)

### Ninja 构建追踪

hb 默认启用 Ninja 追踪生成（`--generate-ninja-trace=true`）。构建完成后由 `build/scripts/ninja2trace.py` 将 Ninja 日志转换为 Chrome Trace 格式。

**产物**: `out/{product_name}/build.trace.gz`

**查看方法**:
1. 解压: `gunzip build.trace.gz`
2. 打开 Chrome 浏览器，访问 `chrome://tracing`
3. 点击 "Load" 加载 `build.trace` 文件
4. 或使用 [Perfetto UI](https://ui.perfetto.dev/) 打开

追踪文件直观展示每个编译任务的起止时间和并行度，便于识别：
- **耗时最长的编译目标**（长条形 = 编译瓶颈）
- **并行度不足的阶段**（稀疏区域 = CPU 利用率低）
- **串行化瓶颈**（链接阶段通常是单线程的）

### Ninja 编译耗时排序

`ninja2trace.py` 同时生成按耗时排序的 duration 文件，可直接查看最慢的编译单元:

```bash
# 查看最耗时的 20 个编译目标
head -20 out/{product_name}/sorted_action_duration.txt
```

### GN 解析性能追踪

```bash
# 启用 GN 追踪日志
./build.sh -p keels --log-level debug
# 产物: out/keels/gn_trace.log
# 用于分析 GN 解析阶段哪些 .gni 文件 import 链路最长
```

---

## 9. 增量构建诊断 (Incremental Build Diagnosis)

### Ninja 增量构建原理

Ninja 通过以下信息判断是否需要重新构建：
1. **输入文件时间戳** — 源文件或头文件被修改
2. **命令行哈希** — 编译命令（含 cflags、defines）发生变化
3. **输出文件缺失** — 产物被删除

### 诊断不必要的重构建

```bash
# 使用 -n (dry-run) + -d explain 查看 Ninja 为什么要重新构建
ninja -C out/{product_name} -n -d explain {target} 2>&1 | head -50
```

输出示例:
```
ninja explain: output out/.../foo.o older than input foundation/.../foo.h
ninja explain: //foundation/arkui/ace_engine:ace_engine is dirty
```

### 常见不必要重构建原因及解决方案

| 原因 | 现象 | 解决方案 |
|------|------|----------|
| **GN 参数变更** | 修改 `--gn-args` 后全量重编译 | 仅修改真正需要的参数；使用 `--fast-rebuild` 跳过 GN 重新生成 |
| **头文件包含过宽** | 修改一个头文件触发大量 `.o` 重编译 | 使用前置声明减少头文件依赖；头文件中 `#include` 尽量少，实现放在 `.cpp` |
| **生成文件时间戳变化** | 代码生成脚本每次运行都更新输出文件 | 脚本应先比较内容再写入（copy-if-different 模式） |
| **工具链路径变化** | 切换 Clang 版本后全量重编译 | 预期行为，无需修复 |

### 审计依赖扇出

使用 GN 内省工具发现依赖过多的目标：

```bash
# 查看某目标的直接依赖数
hb tool --desc out/keels //some:target deps | wc -l

# 查看某目标的完整传递依赖树
hb tool --desc out/keels //some:target deps --tree

# 查看哪些目标依赖了某个被频繁修改的库
hb tool --refs out/keels //foundation/graphic/graphic_2d:bindbindbindbindinggen
```

---

## 10. 头文件依赖管理 (Header Dependency Management)

### 问题背景

不必要的 `#include` 会导致：
- **构建放大**: 一个头文件修改 → 所有直接/间接包含者重新编译
- **编译变慢**: 预处理器展开大量无用代码
- **二进制膨胀**: 引入不必要的模板实例化

### IWYU Pragma 支持

项目的 `.clang-format` 配置中包含 `CommentPragmas: '^ IWYU pragma:'`，意味着 `clang-format` 会保留 IWYU (Include What You Use) 的 pragma 注释：

```cpp
#include "foo.h"  // IWYU pragma: keep
// IWYU pragma: no_include "internal_detail.h"
```

### 使用 include-what-you-use 进行分析

项目根目录有 `compile_commands.json`（由 GN 生成），可直接配合 IWYU 工具：

```bash
# 安装 IWYU (需与项目 Clang 版本匹配)
# macOS: brew install include-what-you-use
# Ubuntu: apt install iwyu

# 分析单个文件
iwyu_tool.py -p compile_commands.json foundation/arkui/ace_engine/frameworks/core/some_file.cpp

# 批量分析某目录下所有文件
iwyu_tool.py -p compile_commands.json foundation/arkui/ace_engine/frameworks/core/
```

### 头文件优化最佳实践

| 原则 | 说明 |
|------|------|
| **头文件中用前置声明** | 如果只需要指针/引用，用 `class Foo;` 替代 `#include "foo.h"` |
| **实现放在 .cpp** | `#include` 尽量出现在 `.cpp` 文件中而非 `.h` |
| **避免传递包含** | 头文件不应依赖 include 其他头文件来获取符号 |
| **使用 IWYU pragma** | 对必须保留但 IWYU 会误删的 include 标记 `// IWYU pragma: keep` |
