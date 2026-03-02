# 开发视图 (Development View)

## 1. 概述

开发视图从开发者视角描述 CJMP 引擎的代码组织、构建系统架构、测试模型和开发环境。本文档是 4+1 架构视图中"开发视图"的架构级总览，详细操作手册见 [DevelopmentView/](DevelopmentView/) 子目录。

**详细文档**:

| 文档 | 内容 |
|------|------|
| [DevelopmentView/BuildSystem.md](DevelopmentView/BuildSystem.md) | 构建系统完整参考、GN 调试与内省、构建性能分析、增量构建诊断、头文件依赖管理 |
| [DevelopmentView/TestModel.md](DevelopmentView/TestModel.md) | 全部 9 个 GN 测试模板、ACE 专用模板、跨平台测试执行、覆盖率、Mock 框架 |
| [DevelopmentView/EnvironmentSetup.md](DevelopmentView/EnvironmentSetup.md) | 系统依赖安装、工具链配置、代码质量工具、版本管理 |

---

## 2. 代码模型 (Code Model)

### 2.1 仓库根目录结构

```
cjmp_engine/                    # 仓库根目录
├── build.sh                    # 统一构建入口脚本
├── .gn                         # GN 根配置（标识源码根目录）
├── build/                      # 构建系统核心（GN 模板、hb 工具、工具链、产品定义）
├── foundation/                 # 基础能力层（7 个子系统的源码）
├── third_party/                # 第三方依赖库（31 个，只读 + 补丁管理）
├── utils/                      # 基础设施工具（C++ 工具库、日志、资源管理、质量工具）
├── prebuilts/                  # 预编译工具链与二进制依赖
├── test/                       # 集成测试与示例项目（keels_demo）
└── docs/                       # 架构文档与开发规范
```

### 2.2 子系统组织

CJMP 引擎由 7 个规范子系统组成。完整列表、依赖方向规则和分层约束见 [LogicalView0.md §1.2](LogicalView0.md) 和 [ProjectRule.md §2](ProjectRule.md)。

### 2.3 第三方依赖管理

`third_party/` 托管 31 个第三方库。完整分类见 [LogicalViewAppendix/D-third-party-deps.md](LogicalViewAppendix/D-third-party-deps.md)。

集成规则：
- 每个库含 `BUILD.gn`，集成到 GN 构建系统
- **只读边界**: 源码不允许直接修改，变更通过 `build/patch/apply_patch.py` 补丁机制管理
- 新依赖引入需 **体积影响审查 + 架构审批**（见 [ProjectRule.md §2.4](ProjectRule.md)）

### 2.4 预编译依赖 (Prebuilts)

`prebuilts/` 存放构建所需的工具链和二进制依赖，通过 `build/prebuilts_download.sh` 下载。

| 目录 | 来源 | 用途 |
|------|------|------|
| `prebuilts/build-tools/` | HuaweiCloud | 构建工具链: `gn`, `ninja`, `nodejs`, `ohpm` |
| `prebuilts/clang/` | LLVM Releases (17.0.2, 14.0.6) | C/C++ 交叉编译: `clang`, `clang++`, `lld` |
| `prebuilts/jdk/` | HuaweiCloud | Java 编译 (JDK8/JDK11) |
| `prebuilts/python/` | HuaweiCloud | Python 3.11 脚本执行环境 |
| `prebuilts/ark_tools/` | HuaweiCloud | 方舟编译器前端: `es2abc`, `ts2abc` |
| `prebuilts/packing_tool/` | HuaweiCloud | HAP/APP 打包与签名 |
| `prebuilts/androidx/` | HuaweiCloud | Android Jetpack 支持库 |

---

## 3. 构建系统架构 (Build System Architecture)

> **详见**: [DevelopmentView/BuildSystem.md](DevelopmentView/BuildSystem.md) — 含 `build.sh` 选项、hb 6 阶段详解、GN 配置体系、GN 调试与内省、构建性能分析、增量构建诊断、头文件依赖管理。

CJMP 引擎基于 **GN + Ninja** 构建，使用 Python 编写的 **hb** 工具作为统一编排引擎。

```
  开发者
    │
    ▼
┌──────────┐    参数解析/环境准备     ┌──────────────┐
│ build.sh │ ──────────────────────▶ │     hb       │
│ (Shell)  │                         │  (Python)    │
└──────────┘                         └──────┬───────┘
                                            │ 6 阶段调度
                            ┌───────────────┼───────────────┐
                            ▼               ▼               ▼
                     ┌─────────────┐ ┌─────────────┐ ┌─────────────┐
                     │ Preloader   │ │     GN      │ │   Ninja     │
                     │ + Loader    │ │ (元构建)     │ │ (编译执行)   │
                     └─────────────┘ └─────────────┘ └─────────────┘
```

### 核心组件

- **build.sh**: Shell 入口 — 环境检查、工具链准备、补丁应用、调度 hb
- **hb** (`build/hb/main.py`): Python 构建框架 — 模块管理、参数解析、6 阶段调度
- **GN**: 元构建系统 — 解析 `BUILD.gn` / `*.gni`，生成 `.ninja` 文件
- **Ninja**: 执行编译链接

### 构建流水线

```
Prebuild ──▶ Preload ──▶ Load ──▶ Target Generate ──▶ Target Compilation ──▶ Post Build
  (1)          (2)        (3)         (4) GN              (5) Ninja            (6)
```

### 多平台工具链路由

| `target_os` | 工具链 | 配置路径 |
|-------------|--------|----------|
| `ohos_keels` | `ohos_keels_clang_{cpu}` | `build/build_plugins/toolchain/ohos_keels/` |
| `android` | `aosp_clang_{cpu}` | `build/build_plugins/toolchain/aosp/` |
| `ios` | `ios_clang_{cpu}` | `build/build_plugins/toolchain/ios/` |
| `linux`/`mac` (host) | `clang_{cpu}` | `build/toolchain/{linux,mac}/` |

---

## 4. 测试模型 (Test Model)

> **详见**: [DevelopmentView/TestModel.md](DevelopmentView/TestModel.md) — 含全部 9 个模板详解、ACE 专用模板、覆盖率流程、Mock 框架。

基于 **Google Test** 的测试金字塔，通过 `build/test.gni` 提供 GN 模板：

| 模板 | 用途 | 备注 |
|------|------|------|
| `ohos_unittest` | 单元测试 | 自动链接 `gtest_main`（via `external_deps`） |
| `ohos_moduletest` | 模块集成测试 | 自动链接 `gtest_main`（via `deps`） |
| `ohos_systemtest` | 系统端到端测试 | 无自动依赖 |
| `ohos_fuzztest` | 模糊测试 | 仅 `use_musl=true` 生效 |
| `ohos_benchmarktest` | 性能基准 | 自动链接 `benchmark` |

另有 4 个补充模板（`ohos_performancetest`, `ohos_securitytest`, `ohos_reliabilitytest`, `ohos_distributedtest`）及 ACE Engine 专用 `ace_unittest` 模板。

跨平台测试通过 `build/exec_unittest_task.sh` 推送到 Android / ohos_keels / iOS (模拟器) 执行。

---

## 5. 开发环境 (Development Environment)

> **详见**: [DevelopmentView/EnvironmentSetup.md](DevelopmentView/EnvironmentSetup.md) — 含系统依赖安装步骤、工具链版本要求、IDE 集成。

| 维度 | 支持范围 |
|------|----------|
| **开发主机** | macOS (x86_64 / arm64), Linux (Ubuntu 20.04+) |
| **目标平台** | HarmonyOS (ohos_keels), Android, iOS |
| **编辑器** | VS Code |
| **代码质量** | clang-format, ASAN, UBSAN, deps_guard, tools_checker |

---

## 6. 开发规范与工作流

规范文档集中管理在 [docs/rules/](rules/) 目录，不在此重复：

| 主题 | 文档 |
|------|------|
| 编码规范 | [CodingConventionsRule.md](rules/CodingConventionsRule.md) |
| 开发工作流 | [DevelopmentWorkflowRule.md](rules/DevelopmentWorkflowRule.md) |
| 文档规范 | [DocumentationRule.md](rules/DocumentationRule.md) |
| 安全合规 | [SecurityComplianceRule.md](rules/SecurityComplianceRule.md) |
| 发布版本 | [ReleaseVersioningRule.md](rules/ReleaseVersioningRule.md) |
