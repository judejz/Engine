#!/usr/bin/env bash

set -e

############################################
# Check params
############################################

if [ $# -ne 2 ]; then
    echo "Usage: ./build/$0 <target_os> <unittest_executable_name>"
    exit 1
fi

TARGET_OS=$1    # android, ios, ohos_keels
TEST_NAME=$2

BOOTED_UDID=""  # only for ios-simulator
IOS_SIMULATOR_PATH=""

############################################
# Path config
############################################

LLVM_PATH="$PWD/prebuilts/clang/ohos/darwin-arm64/llvm/bin"
if [[ "$TARGET_OS" == "ios" ]]; then
    DEVICE_TMP="tmp/unittest"
    BOOTED_UDID=$(xcrun simctl list devices | \
    grep "(Booted)" | \
    head -n 1 | \
    sed -E 's/.*\(([-A-F0-9]+)\).*/\1/')
    IOS_SIMULATOR_PATH="$HOME/Library/Developer/CoreSimulator/Devices/${BOOTED_UDID}"
else
    DEVICE_TMP="/data/local/tmp"
fi
COVERAGE_DIR="coverage_output"

if [[ "$TARGET_OS" == "android" ]]; then
    UNSTRIPPED_EXEC="out/keels/aosp_clang_arm64_release/exe.unstripped/aosp_clang_arm64_release/build/build_framework/${TEST_NAME}"
elif [[ "$TARGET_OS" == "ohos_keels" ]]; then
    UNSTRIPPED_EXEC="out/keels/ohos_keels_clang_arm64_release/exe.unstripped/ohos_keels_clang_arm64_release/build/build_framework/${TEST_NAME}"
elif [[ "$TARGET_OS" == "ios" ]]; then
    UNSTRIPPED_EXEC="out/keels/keels/darwin/keels/engine/framework/arkui/ios-arm64-simulator/${TEST_NAME}"
else
    echo "Error: invalid target_os!"
    exit 1
fi

############################################
# Environment
############################################

export LLVM_PATH
export PATH=$LLVM_PATH:$PATH

############################################
# Check executable exists
############################################

if [ ! -f "$UNSTRIPPED_EXEC" ]; then
    echo "ERROR: unittest binary not found:"
    echo "$UNSTRIPPED_EXEC"
    exit 1
fi

############################################
# Create coverage output dir
############################################

mkdir -p "$COVERAGE_DIR"

############################################
# platform functions
############################################

push_executable() {
    if [[ "$TARGET_OS" == "android" ]]; then
        adb shell <<EOF
mkdir -p $DEVICE_TMP
cd $DEVICE_TMP
rm -f *
EOF
        adb push "$UNSTRIPPED_EXEC" "$DEVICE_TMP/$TEST_NAME"
    elif [[ "$TARGET_OS" == "ohos_keels" ]]; then
        hdc shell "mkdir -p $DEVICE_TMP && \
            cd $DEVICE_TMP && \
            rm -f *"
        hdc file send "$UNSTRIPPED_EXEC" "$DEVICE_TMP/$TEST_NAME"
    elif [[ "$TARGET_OS" == "ios" ]]; then
        xcrun simctl spawn booted /bin/rm -rf "$DEVICE_TMP"
        xcrun simctl spawn booted /bin/mkdir -p "$DEVICE_TMP"        
        cp $UNSTRIPPED_EXEC $IOS_SIMULATOR_PATH/data/$DEVICE_TMP
    fi
}

run_executable() {
    if [[ "$TARGET_OS" == "android" ]]; then
        adb shell <<EOF
cd $DEVICE_TMP
export LLVM_PROFILE_FILE=$DEVICE_TMP/${TEST_NAME}_%p.profraw
chmod +x ./$TEST_NAME
./$TEST_NAME
EOF
    elif [[ "$TARGET_OS" == "ohos_keels" ]]; then
        hdc shell "cd $DEVICE_TMP && \
            export LLVM_PROFILE_FILE=$DEVICE_TMP/${TEST_NAME}_%p.profraw && \
            chmod +x ./$TEST_NAME && \
            ./$TEST_NAME"
    elif [[ "$TARGET_OS" == "ios" ]]; then
        xcrun simctl spawn booted /bin/chmod +x "$DEVICE_TMP/$TEST_NAME"
        SIM_ROOT=$(xcrun simctl getenv booted DYLD_ROOT_PATH)
        xcrun simctl spawn booted \
        /usr/bin/env DYLD_ROOT_PATH="$SIM_ROOT" \
        LLVM_PROFILE_FILE=$DEVICE_TMP/${TEST_NAME}_%p.profraw \
        $DEVICE_TMP/$TEST_NAME
    fi
}

pull_files() {
    if [[ "$TARGET_OS" == "android" ]]; then
        adb pull "$DEVICE_TMP"/. "$COVERAGE_DIR" || true
    elif [[ "$TARGET_OS" == "ohos_keels" ]]; then
        hdc file recv "$DEVICE_TMP"/. "$COVERAGE_DIR" || true
    elif [[ "$TARGET_OS" == "ios" ]]; then
        cp $IOS_SIMULATOR_PATH/data/$DEVICE_TMP/* $COVERAGE_DIR/
    fi
}

############################################
# Push to simulator
############################################

echo ">>> Push unittest binary"
push_executable

############################################
# Run unittest & generate profraw
############################################
echo ">>> Run unittest on device"
run_executable

############################################
# Pull files
############################################
echo ">>> Pull files from simulator"
pull_files

############################################
# Merge profdata
############################################

echo ">>> Merge profdata"

llvm-profdata merge -sparse \
    "$COVERAGE_DIR"/*.profraw \
    -o "$COVERAGE_DIR/${TEST_NAME}.profdata"

############################################
# Generate HTML report
############################################

echo ">>> Generate HTML coverage report"

llvm-cov show \
    "$COVERAGE_DIR/${TEST_NAME}" \
    -instr-profile="$COVERAGE_DIR/${TEST_NAME}.profdata" \
    -format=html \
    -output-dir="$COVERAGE_DIR/${TARGET_OS}/${TEST_NAME}" \
    -ignore-filename-regex="(third_party|unittest)"

echo ""
echo "✅ Coverage generated:"
echo "$COVERAGE_DIR/${TARGET_OS}/${TEST_NAME}/index.html"