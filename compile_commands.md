### Host(Linux) Unittest

```bash
cd engine/src

# debug
./flutter/tools/gn --runtime-mode debug --no-stripped --unoptimized --no-goma --no-prebuilt-dart-sdk --full-dart-sdk --disable-desktop-embeddings --no-build-embedder-examples --verbose
ninja -C out/host_debug_unopt

# release
./flutter/tools/gn --runtime-mode release --no-goma --no-prebuilt-dart-sdk --full-dart-sdk --disable-desktop-embeddings --no-build-embedder-examples --verbose
ninja -C out/host_release
```

### OpenHarmony Engine

```bash
cd engine
./ohos  # 生成物位于 engine/src/out/ohos_xxx_arm64/libflutter.so
./ohos -t debug|release|profile  # 单独编译debug/release/profile模式

# 单独编译ohos_release_arm64, 不编译host
cd engine/src
./flutter/tools/gn --ohos --ohos-cpu arm64 --runtime-mode release --target-sysroot /home/wuyunpu/command-line-tools/sdk/default/openharmony/native/sysroot --target-toolchain /home/wuyunpu/command-line-tools/sdk/default/openharmony/native/llvm --target-triple arm64-linux-ohos --no-goma --no-prebuilt-dart-sdk --full-dart-sdk --embedder-for-target --disable-desktop-embeddings --no-build-embedder-examples --ohos-api-int 13 --verbose
ninja -C src/out/ohos_release_arm64 default
```

### Host(Linux) Debug

```bash
cd engine/src/flutter
./tools/gn --unoptimized --no-goma --no-enable-unittests --runtime-mode debug --target-os linux --linux --linux-cpu x64 --backtrace
ninja -C ../out/linux_debug_unopt_x64
```