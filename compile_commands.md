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
```
