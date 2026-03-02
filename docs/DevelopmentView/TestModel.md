# 测试模型详解 (Test Model Reference)

> **总览**: [DevelopmentView.md](../DevelopmentView.md) §4 — 本文档是其详细展开。

---

## 1. 测试策略

CJMP 引擎使用 **Google Test (GTest)** 作为统一 C++ 测试框架，通过 GN 构建模板实现测试金字塔：

```
                    ┌──────────┐
                    │  Fuzz    │  ← 安全边界测试
                   ┌┴──────────┴┐
                   │  System    │  ← 端到端测试
                  ┌┴────────────┴┐
                  │   Module     │  ← 模块集成测试
                 ┌┴──────────────┴┐
                 │    Unit        │  ← 单元测试（主体）
                 └────────────────┘
                 ┌────────────────┐
                 │  Benchmark     │  ← 性能基准测试
                 └────────────────┘
```

---

## 2. GN 测试模板

`build/test.gni` 提供以下 GN 模板。所有模板内部调用 `_ohos_test` 基础模板，负责生成模块列表文件、复制测试资源，并创建 `ohos_executable`（含 `testonly = true`）。

### 核心模板

| 模板 | 用途 | 自动依赖 | 输出路径 |
|------|------|----------|----------|
| `ohos_unittest` | 单元测试 | `external_deps += ["googletest:gtest_main"]` | `tests/unittest/` |
| `ohos_moduletest` | 模块集成测试 | `deps += ["//third_party/googletest:gtest_main"]` | `tests/moduletest/` |
| `ohos_systemtest` | 系统端到端测试 | 无自动依赖 | `tests/systemtest/` |
| `ohos_fuzztest` | 模糊测试 | `-fsanitize=fuzzer` + `libclang_rt.fuzzer.a` | `tests/fuzztest/` |
| `ohos_benchmarktest` | 性能基准测试 | `external_deps += ["benchmark:benchmark"]` | `tests/benchmark/` |

> **注意**: `ohos_fuzztest` 仅在 `use_musl=true`（musl libc）构建中生效，非 musl 构建会退化为空 `group()`。这意味着 fuzz 测试不适用于 Android/iOS/macOS 主机构建。

### 补充模板

| 模板 | 用途 | 自动依赖 |
|------|------|----------|
| `ohos_performancetest` | 性能测试 | `deps += ["//third_party/googletest:gtest_main"]` |
| `ohos_securitytest` | 安全测试 | 无 |
| `ohos_reliabilitytest` | 可靠性测试 | 无 |
| `ohos_distributedtest` | 分布式测试 | 无 |

此外，每个模板都有对应的 `_py` 变体用于 Python 测试运行器。

### 自动依赖差异说明

- `ohos_unittest` 通过 `external_deps` 引入 gtest（由部件系统解析路径）
- `ohos_moduletest` 通过 `deps` 硬编码路径 `//third_party/googletest:gtest_main`
- `ohos_systemtest` **不自动引入任何测试框架依赖**，需用户自行声明

---

## 3. ACE Engine 专用测试模板

`foundation/arkui/ace_engine/test/unittest/ace_unittest.gni` 封装了 `ohos_unittest`，提供三种预配置的测试类型，每种类型自动引入不同的依赖集：

| 类型 | 说明 | 自动依赖集 |
|------|------|-----------|
| `"components"` | 传统组件测试 | mock + render + layout + event + gestures + syntax + property + base + accessibility（约 12 个依赖目标） |
| `"new"` | NG 组件测试 | 在 `"components"` 基础上增加 `ace_components_pattern` + `ace_components_manager` |
| `"pipeline"` | 管线测试 | 与 `"new"` 类似，但移除 `ace_components_mock`，增加 pipeline 核心依赖 |

用法示例：
```gn
import("//foundation/arkui/ace_engine/test/unittest/ace_unittest.gni")

ace_unittest("my_button_test") {
  type = "new"
  sources = [ "button_test.cpp" ]
  deps = [ ":extra_dep" ]
}
```

---

## 4. 跨平台测试执行

### 测试运行器

`build/exec_unittest_task.sh` 支持在三个目标平台上推送并执行测试:

```bash
Usage: ./build/exec_unittest_task.sh <target_os> <test_name> <task_name> <build_mode> <arch_name>
```

| 目标平台 | 推送/执行工具 | 说明 |
|----------|--------------|------|
| `android` | `adb push` / `adb shell` | 推送到 Android 真机/模拟器执行 |
| `ohos_keels` | `hdc file send` / `hdc shell` | 推送到 OpenHarmony 设备执行 |
| `ios` | `xcrun simctl spawn` | 在 iOS 模拟器中执行（仅模拟器，不支持真机） |

### 执行模式

脚本支持两种模式：
- **unittest**: 仅推送并执行测试二进制
- **coverage**: 执行测试后拉取覆盖率数据（详见 §5）

---

## 5. 代码覆盖率

`exec_unittest_task.sh` 内置 LLVM 覆盖率工具链:

1. 以 `profile` 模式构建，启用编译器插桩
2. 推送并执行测试，设备端生成 `.profraw` 文件
3. 拉取 `.profraw` 到主机
4. `llvm-profdata merge` 合并覆盖率原始数据
5. `llvm-cov show --format=html` 生成 HTML 覆盖率报告

**覆盖率排除**: 自动排除匹配 `third_party` 和 `unittest` 的路径，聚焦业务代码。

---

## 6. Mock 框架

`foundation/arkui/ace_engine/test/mock/` 提供 100+ Mock 类，按模块组织:

| 目录 | 内容 |
|------|------|
| `mock/adapter/` | 平台适配层 Mock（~12 文件） |
| `mock/base/` | 基础工具 Mock（~35 文件） |
| `mock/core/` | 核心引擎 Mock，含 12 个子目录: accessibility, animation, common, event, image_provider, manager, package, pattern, pipeline, render, rosen, svg |
| `mock/interfaces/` | 接口层 Mock（~7 文件） |

Mock 类通过 `ace_unittest.gni` 中的测试类型自动引入对应依赖集。

---

## 7. 测试目录组织

### ArkUI 引擎（集中式）

```
foundation/arkui/ace_engine/test/
├── unittest/
│   ├── ace_unittest.gni          # ACE 专用测试模板
│   ├── BUILD.gn                  # 测试构建定义
│   └── core/                     # 按功能域划分
│       ├── accessibility/
│       ├── animation/
│       ├── base/
│       ├── common/
│       ├── event/
│       ├── gestures/
│       ├── image_file_cache/
│       ├── image_provider/
│       ├── layout/
│       ├── manager/
│       ├── pattern/
│       ├── pipeline/
│       ├── property/
│       ├── render/
│       ├── rosen/
│       ├── svg/
│       └── syntax/
├── mock/                         # Mock 实现
├── resource/                     # 测试资源文件
└── tools/                        # 测试辅助工具
```

### 其他子系统

| 路径 | 测试类型 |
|------|----------|
| `utils/c_utils/base/test/unittest/` | C++ 工具库单元测试 |
| `utils/c_utils/base/test/benchmarktest/` | 性能基准测试 |
| `utils/c_utils/base/test/fuzztest/` | Ashmem/Refbase/Parcel 等 7 个 fuzzer |
| `utils/hiviewdfx/hilog/test/unittest/` | 日志框架测试 |
| `utils/hiviewdfx/hilog/test/fuzztest/` | 日志框架 fuzzer |
| `utils/global/resource_management/test/fuzztest/` | 资源管理 fuzzer |
| `foundation/distributeddatamgr/udmf/.../test/fuzztest/` | UDMF fuzzer |
| `foundation/multimedia/image_framework/.../test/fuzztest/` | 图像编解码 6 个 fuzzer |
| `foundation/graphic/graphic_2d/.../test/fuzztest/` | 色彩管理 fuzzer |
