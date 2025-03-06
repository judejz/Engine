#!/bin/bash
set -e

cd ../
# debug
./flutter/tools/gn --runtime-mode debug --no-stripped --unoptimized --no-goma --no-prebuilt-dart-sdk --full-dart-sdk --disable-desktop-embeddings --no-build-embedder-examples --verbose
ninja -C out/host_debug_unopt
cd flutter/
./run_unittests.sh --target-dir ../out/host_debug_unopt
rm -rf default.profraw