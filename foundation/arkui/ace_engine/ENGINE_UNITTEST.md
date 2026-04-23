# Engine 单元测试及覆盖率
当前Engine仓为基础设施(foundation)提供了单元测试框架，用户可自行编写平台无关代码的单元测试。框架中包含覆盖率报告选项，用户可以选择生成各个单元测试模块的覆盖率报告。

已提供的单元测试示例的位置如下：
``` bash
Engine/
├── build                               # 引擎的构建脚本文件夹
│   └── exec_unittest_task.sh           # 执行单元测试/生成覆盖率报告脚本文件
├── foundation                          # 基础设施相关文件夹
│   └── arkui
│       └── ace_engine
│           └── test
│               └── unittest
│                   └── base
│                       ├── geometry    # geometry模块单元测试目录
│                       ├── i18n        # i18n模块单元测试目录
│                       └── BUILD.gn    # base目录单元测试gn
└── ...
```

## 1. 构建单元测试可执行文件

可直接执行以下命令对所有单元测试生成面向平台模拟器的可执行文件：

``` shell
# target_os为ios时，build_target_cpu选用"arm64-simulator"，否则选用"arm64"
# 若要生成覆盖率报告，请设置enable_coverage=true
./build.sh --product-name keels --target-os [android|ios|ohos_keels] --gn-args build_test=true build_target_cpu=["arm64"|"arm64-simulator"] [enable_coverage=true]
```

可执行文件的生成路径如下：
``` shell
# android
out/keels/aosp_clang_arm64_release/build/build_framework/framework_base_unittest
# ohos_keels
out/keels/ohos_keels_clang_arm64_release/build/build_framework/framework_base_unittest
# ios
out/keels/keels/darwin/keels/engine/framework/arkui/ios-arm64-simulator/framework_base_unittest

```

构建android侧产物过程中，若报错(以linux系统为例)：
```shell
[OHOS ERROR] ld.lld: error: cannot open /path/to/Engine/prebuilts/clang/ohos/linux-x86_64/llvm/lib/clang/18/lib/linux/libclang_rt.profile-aarch64-android.a: No such file or directory
```
需要将Android NDK中的同名文件复制到上述位置。同名文件位于 ```/path/to/ndk/toolchains/llvm/prebuilt/linux-x86_64/lib/clang/18/lib/linux/``` 目录。对于macOS系统，文件位于类似目录。

## 2. 推送并执行单元测试可执行文件
在运行命令前，请确保目标平台的模拟器已经打开。
运行以下命令，即可推送并执行可执行文件：

``` shell
# target_os: ios / android /ohos_keels
# unittest_executable_name: 单元测试BUILD.gn中ohos_executable的名称，如framework_base_unittest
# task_name: unittest / coverage
# build_mode: release / debug / profile
# arch_name: arm64 / x86_64 / arm
./build/exec_unittest_task.sh <target_os> <unittest_executable_name> unittest <build_mode> <arch_name>
```

结果将显示在命令行中。

## 3. 生成单元测试覆盖率报告
在运行命令前，请确保目标平台的模拟器已经打开。
生成覆盖率报告前，请确保完成构建，且构建时添加了 ```enable_coverage=true``` 参数。

运行以下命令：

``` shell
# target_os: ios|android|ohos_keels
# unittest_executable_name: 单元测试BUILD.gn中ohos_executable的名称，如framework_base_unittest
# task_name: unittest / coverage
# build_mode: release / debug / profile
# arch_name: arm64 / x86_64 / arm
./build/exec_unittest_task.sh <target_os> <unittest_executable_name> coverage <build_mode> <arch_name>
```

即可在 ```coverage_output/<target_os>/<unittest_executable_name>```目录下获取覆盖率报告的html。

`注：当前 Engine 覆盖率生成时忽略了部分 lcov/genhtml 元数据一致性错误，因此函数级覆盖率可能存在局部偏差，行覆盖率更适合作为主要参考。`

## 4. 贡献单元测试

请在 ```foundation/arkui/ace_engine/test/unittest```目录下编写单元测试，单元测试的目录结构尽量保持和生产代码一致。

### 4.1 添加BUILD.gn配置
BUILD.gn文件中包含两个主要模板：
- ohos_source_set模板：声明unittest文件及依赖。
- ohos_executable模板：unittest可执行文件配置。

ohos_source_set模板示例如下图所示：
```
# foundation/arkui/ace_engine/test/unittest/base/geometry/BUILD.gn
```
![](figures/unittest_build_gn.png)

用户可仿照上图编写BUILD.gn。编写gtest测试后，用户需将测试文件添加至ohos_source_set模板的src中。

ohos_executable模板示例如下图所示：
```
# foundation/arkui/ace_engine/test/unittest/base/BUILD.gn
```
![](figures/unittest_multiple.png)

用户需将编写好的ohos_source_set添加至ohos_executable模板中。

### 4.2 覆盖率参数ut_coverage_config
ohos_source_set和ohos_executable中添加了ut_coverage_config参数，这是生成覆盖率时需要的。在对应的生产代码的BUILD.gn中也需要添加ut_coverage_config参数，以获取生产代码.cpp文件及.h文件的覆盖率报告。如下图所示。
![](figures/unittest_coverage_config.png)


### 4.4 添加unittest gn配置至构建流程
仿照图中例子，将目标平台的三端配置添加至```/build/build_plugins/sdk/arkui_cross_sdk_description_std_test.json```，即可在构建流程中构建单元测试可执行文件。请注意，目标平台为ios时，只能使用mac系统构建。
![](figures/unittest_json.png)