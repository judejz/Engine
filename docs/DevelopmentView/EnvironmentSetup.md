# 开发环境搭建 (Environment Setup)

> **总览**: [DevelopmentView.md](../DevelopmentView.md) §5 — 本文档是其详细展开。

---

## 1. 支持平台

| 维度 | 支持范围 |
|------|----------|
| **开发主机** | macOS (x86_64 / arm64), Linux (Ubuntu 20.04+) |
| **目标平台** | HarmonyOS (ohos_keels), Android, iOS |
| **主要编辑器** | VS Code |

---

## 2. 系统依赖安装

### Linux (Ubuntu)

```bash
sudo apt-get install binutils git-core gnupg flex bison gperf build-essential \
  zip curl zlib1g-dev gcc-multilib g++-multilib libc6-dev-i386 lib32ncurses5-dev \
  x11proto-core-dev libx11-dev lib32z-dev ccache libgl1-mesa-dev libxml2-utils \
  xsltproc unzip m4 git git-lfs ninja-build
```

### macOS

```bash
brew install wget coreutils git git-lfs ninja
# Apple Silicon (M1/M2/M3) 用户需安装 Rosetta
```

---

## 3. 核心工具链

| 工具 | 要求 |
|------|------|
| **GN** | 手动下载并配置 `PATH`（推荐 [mac-amd64](https://chrome-infra-packages.appspot.com/dl/gn/gn/mac-amd64/+/latest)） |
| **Ninja** | 包管理器安装 (`apt install ninja-build` / `brew install ninja`) |
| **Java** | JDK 17 或 JDK 11，必须配置 `JAVA_HOME` |
| **Android SDK** | NDK `26.3.11579264`，Build-tools `35.0.0`，Platform `android-31`；配置 `ANDROID_SDK_ROOT`, `ANDROID_NDK` |
| **OpenHarmony SDK** | Command Line Tools 5.1.0 Release+；配置 `DEVECO_SDK_HOME` |

---

## 4. 代码质量工具

| 工具 | 配置位置 | 用途 |
|------|----------|------|
| **clang-format** | 6 个 `.clang-format`（ace_engine/, graphic_2d/, ability_runtime/ 等） | C/C++ 代码格式化 |
| **rustfmt** | `utils/c_utils/rustfmt.toml` | Rust 代码格式化 |
| **ASAN** | `build/config/sanitizers/sanitizers.gni`, `build/common/asan/` | 地址消毒器（内存错误检测） |
| **UBSAN** | `build/config/sanitizers/sanitizers.gni`, `build/common/ubsan/` | 未定义行为消毒器 |
| **deps_guard** | `utils/tools/deps_guard/` | 模块级依赖关系验证 |
| **startup_guard** | `utils/tools/startup_guard/` | 启动依赖检查 |
| **fotff** | `utils/tools/fotff/` | "Find On The Fly Faults" — 自动化故障检测 |
| **tools_checker** | `build/scripts/tools_checker.py` | 每次构建前自动检查系统依赖 |

---

## 5. IDE 集成

### compile_commands.json

项目根目录包含 `compile_commands.json`（由 GN 生成），可用于：
- **VS Code C/C++ 扩展**: 自动代码补全和跳转
- **clangd**: 精确的跨编译单元代码分析
- **include-what-you-use**: 头文件依赖分析（详见 [BuildSystem.md §10](BuildSystem.md#10-头文件依赖管理-header-dependency-management)）

---

## 6. 版本管理

- **代码版本控制**: Git + Git LFS（大文件支持）
- **引擎版本**: 定义在 `build/version.gni`
  - `sdk_version = "5.0.0.71"`
  - `api_version = "12"`
  - `release_type = "Release"`
  - `meta_version = "3.0.0"`
- **依赖管理**:
  - 主模块: `bundle.json` (OpenHarmony 模块系统)
  - 预编译依赖: `build.sh --prebuild` (CJMP 特有机制)
  - ArkTS/JS: NPM / OHPM (OpenHarmony 包管理器)
  - 仓颉: CJPM (仓颉包管理器)
