# 附录 B：预构建工具链 (Prebuilt Toolchains)

> 本文件从 [LogicalViewAppendix.md](../LogicalViewAppendix.md) 拆分而来。

`prebuilts/` 目录包含预编译的工具链和 SDK，不参与源码编译但为构建系统所需：

| 目录 | 内容 |
|------|------|
| `prebuilts/clang/ohos/` | OHOS Clang 交叉编译工具链 |
| `prebuilts/python/darwin-arm64/` | Python 运行时 (macOS ARM64) |
| `prebuilts/jdk/darwin-x86_64/` | Java Development Kit |
| `prebuilts/ark_tools/` | ARK JS 预编译工具 (darwin/linux) |
| `prebuilts/build-tools/` | 通用构建工具 |
| `prebuilts/packing_tool/` | HAP/APK 打包 JAR (fastjson, commons-compress) |
| `prebuilts/androidx/` | AndroidX 库 (activity, core, fragment, lifecycle) |

---

*返回 [附录索引](README.md)*
