./flutter/tools/gn --runtime-mode debug --no-stripped --unoptimized --no-goma --no-prebuilt-dart-sdk --full-dart-sdk --disable-desktop-embeddings --no-build-embedder-examples --verbose
ninja -C out/host_debug_upopt
