#!/bin/bash
set -e

cd ../
# release
./flutter/tools/gn --runtime-mode release --no-goma --no-prebuilt-dart-sdk --full-dart-sdk --disable-desktop-embeddings --no-build-embedder-examples --verbose
ninja -C out/host_release
cd flutter/
./run_unittests.sh --target-dir ../out/host_debug_unopt
rm -rf default.profraw
