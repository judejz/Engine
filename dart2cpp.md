# dart2cpp流程指导

1. 构建基础环境：可参照[官网](https://github.com/flutter/flutter/wiki/Setting-up-the-Engine-development-environment)；

   a) 需要安装的工具： `git`, `curl` and `unzip`

   b) 克隆 `gclient` 与 `gn` 构建工具的代码仓库

   ```
   git clone https://chromium.googlesource.com/chromium/tools/depot_tools.git
   ```

   添加 `depot_tools` 到 `PATH` 环境变量中

   ```
   export PATH=/home/<user>/depot_tools:$PATH
   ```

   c) 需要安装的基础库：

   ```
    sudo apt install python3
    sudo apt install pkg-config
    sudo apt install ninja-build
   ```

   Windows构建环境：
   可参考[官网](https://github.com/flutter/flutter/wiki/Compiling-the-engine#compiling-for-windows) 
   "Compiling for Windows" 章节搭建Windows构建环境


2. 配置文件：

   a) 创建名为 `engine` 的空目录

   b) 在 `engine` 目录内新建 `.gclient` 文件
   
   c) 编辑 `.gclient` 文件：
   ```
    solutions = [
      {
        "managed": False,
        "name": "src/flutter",
        "url": "git@gitcode.com:Keels/Engine.git@main",
        "custom_deps": {},
        "deps_file": "DEPS",
        "safesync_url": "",
      },
    ]
   ```

3. 同步代码：在 `engine` 目录中执行 `gclient sync` 命令；这里会同步engine源码、官方packages仓，还有执行ohos_setup任务；

4. 编译/执行测试代码：

    - 进入`engine/src/flutter`，切换到`dart2cpp`分支

    - release模式：

        a) 进入`engine/src`目录中执行：

        ```
        ./flutter/tools/gn --runtime-mode release --no-goma --no-prebuilt-dart-sdk --full-dart-sdk --disable-desktop-embeddings --no-build-embedder-examples --verbose
        ```
        b) 进入`engine/src/out/host_release`目录中执行`ninja`

        c) b步骤执行完之后会在`engine/src/out/host_release`目录生成测试代码可执行文件，选择对应的文件执行即可，比如`./rendering_unittests`

    - debug模式：

        a) 进入`engine/src`目录中执行：

        ```
        ./flutter/tools/gn --runtime-mode debug --no-stripped --no-goma --no-prebuilt-dart-sdk --full-dart-sdk --disable-desktop-embeddings --no-build-embedder-examples --verbose
        ```
        b) 进入`engine/src/out/host_debug`目录中执行`ninja`

        c) b步骤执行完之后会在`engine/src/out/host_debug`目录生成测试代码可执行文件，选择对应的文件执行即可，比如`./rendering_unittests`

4. dart改写cpp基本步骤：
    - 进入`engine/src/flutter`，基于dart2cpp创建自己本地分支
    - 找到需要修改的dart文件，比如`packages/flutter/lib/src/rendering/object.dart`，然后在engine仓对应的目录下创建.h和.cc文件，比如`engine/src/flutter/lib/rendering/object.cc`
    - 基于deepseek等AI工具将dart代码改写成C++，改写后将新增的文件添加到同层目录中的BUILD.gn中参与编译，具体可参考`engine/src/flutter/lib/rendering/BUILD.gn`如何添加.h和.cc文件
    - 编译通过后即可添加相关UT，主要先参考flutter的测试代码。比如object.dart文件有一个对应的测试文件`packages/flutter/test/rendering/object_test.dart`，需要用gtest改写这个测试文件，具体内容可以参考`engine/src/flutter/lib/rendering/object_unittests.cc`
    - 编译ut代码：将object_unittests.cc添加到BUILD.gn中，具体可参考`engine/src/flutter/lib/rendering/BUILD.gn`如何添加object_unittests.cc
    - 进入`engine/src/out/host_debug`或者`engine/src/out/host_release`目录，执行对应的ut，比如`./rendering_unittests`

5. 合入代码
    - 将本地代码提交后，创建合入到`dart2cpp`分支的MR

    - commit模板可参考：

        **commit titile**： [feature][rendering] #50 支持rendering/object.dart文件中的RenderObject类相关接口

        **详细描述**：本MR部分实现了rendering/object.dart文件中的RenderObject类相关接口

        **用户可见变更**：不涉及

        **自验方案**：添加用例通过，同时保证门禁通过

    - MR描述尽量和commit信息保持一致
    - 在评论里回复retest，即可触发门禁