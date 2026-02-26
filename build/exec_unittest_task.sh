#!/usr/bin/env bash

set -e

############################################
# Check params num
############################################

if [ $# -lt 2 ]; then
    echo "Usage: ./build/$0 <target_os> <unittest_executable_name> <task_name> <build_mode> <arch_name> "
    exit 1
fi

TARGET_OS=$1    # android, ios, ohos_keels
TEST_NAME=$2    # example: framework_base_unittest
TASK_NAME=$3    # unittest, coverage
BUILD_MODE=$4   # release, debug, profile
ARCH_NAME=$5    # arm64, arm, x86_64

error_flag=0

case "$TARGET_OS" in
    android|ios|ohos_keels) ;;
    *)
        echo "Error: TARGET_OS must be android, ios, or ohos_keels. Current value: '$TARGET_OS'" >&2
        error_flag=1
        ;;
esac

if [ -z "$TEST_NAME" ]; then
    echo "Error: TEST_NAME cannot be empty." >&2
    error_flag=1
fi

case "$TASK_NAME" in
    unittest|coverage) ;;
    *)
        echo "Error: TASK_NAME must be unittest or coverage. Current value: '$TASK_NAME'" >&2
        error_flag=1
        ;;
esac

case "$BUILD_MODE" in
    release|debug|profile) ;;
    *)
        echo "Error: BUILD_MODE must be release, debug, or profile. Current value: '$BUILD_MODE'" >&2
        error_flag=1
        ;;
esac

case "$ARCH_NAME" in
    arm64|arm|x86_64) ;;
    *)
        echo "Error: ARCH_NAME must be arm64, arm, or x86_64. Current value: '$ARCH_NAME'" >&2
        error_flag=1
        ;;
esac

if [ $error_flag -ne 0 ]; then
    exit 1
fi

############################################
# Path config
############################################

SIMULATOR_ID=""
IOS_SIMULATOR_PATH=""
COVERAGE_DIR="coverage_output"

if [[ "$TARGET_OS" == "ios" ]]; then
    DEVICE_TMP="tmp/unittest/$TEST_NAME"
    SIMULATOR_ID=$(xcrun simctl list devices | \
    grep "(Booted)" | \
    head -n 1 | \
    sed -E 's/.*\(([-A-F0-9]+)\).*/\1/')
    IOS_SIMULATOR_PATH="$HOME/Library/Developer/CoreSimulator/Devices/${SIMULATOR_ID}"
elif [[ "$TARGET_OS" == "android" ]]; then
    DEVICE_TMP="/data/local/tmp/unittest/$TEST_NAME"
    SIMULATOR_ID=$(adb devices | grep emulator | awk '{print $1}' | head -n 1)
    if [ -z "$SIMULATOR_ID" ]; then
        echo "NO Android emulator found"
        exit 1
    fi
elif [[ "$TARGET_OS" == "ohos_keels" ]]; then
    DEVICE_TMP="/data/local/tmp/unittest/$TEST_NAME"
    SIMULATOR_ID=$(hdc list targets | head -n 1)
    if [ -z "$SIMULATOR_ID" ]; then
        echo "NO OHOS emulator found"
        exit 1
    fi
fi

echo "SIMULATOR_ID = ${SIMULATOR_ID}"

if [[ "$TASK_NAME" == "unittest" ]]; then
    if [[ "$TARGET_OS" == "android" ]]; then
        UNSTRIPPED_EXEC="out/keels/aosp_clang_${ARCH_NAME}_${BUILD_MODE}/build/build_framework/${TEST_NAME}"
    elif [[ "$TARGET_OS" == "ohos_keels" ]]; then
        UNSTRIPPED_EXEC="out/keels/ohos_keels_clang_${ARCH_NAME}_${BUILD_MODE}/build/build_framework/${TEST_NAME}"
    elif [[ "$TARGET_OS" == "ios" ]]; then
        UNSTRIPPED_EXEC="out/keels/keels/darwin/keels/engine/framework/arkui/ios-${ARCH_NAME}-simulator/${TEST_NAME}"
    fi
elif [[ "$TASK_NAME" == "coverage" ]]; then
    if [[ "$TARGET_OS" == "android" ]]; then
        UNSTRIPPED_EXEC="out/keels/aosp_clang_${ARCH_NAME}_${BUILD_MODE}/exe.unstripped/aosp_clang_${ARCH_NAME}_${BUILD_MODE}/build/build_framework/${TEST_NAME}"
    elif [[ "$TARGET_OS" == "ohos_keels" ]]; then
        UNSTRIPPED_EXEC="out/keels/ohos_keels_clang_${ARCH_NAME}_${BUILD_MODE}/exe.unstripped/ohos_keels_clang_${ARCH_NAME}_${BUILD_MODE}/build/build_framework/${TEST_NAME}"
    elif [[ "$TARGET_OS" == "ios" ]]; then
        UNSTRIPPED_EXEC="out/keels/keels/darwin/keels/engine/framework/arkui/ios-${ARCH_NAME}-simulator/${TEST_NAME}"
    fi
fi

echo "UNSTRIPPED_EXEC = ${UNSTRIPPED_EXEC}"

############################################
# Environment
############################################

OS=$(uname -s)
ARCH=$(uname -m)
OS_ARCH=""
if [[ "$OS" == "Linux" ]]; then
    OS_ARCH="linux-${ARCH}"
elif [[ "$OS" == "Darwin" ]]; then
    OS_ARCH="darwin-${ARCH}"
else
    echo "Invalid OS-ARCH: ${OS}-${ARCH}"
    exit 1
fi

echo "OS_ARCH = ${OS_ARCH}"

export LLVM_PATH="$PWD/prebuilts/clang/ohos/${OS_ARCH}/llvm/bin"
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
# platform functions
############################################

push_executable() {
    if [[ "$TARGET_OS" == "android" ]]; then
        adb -s "$SIMULATOR_ID" shell "mkdir -p $DEVICE_TMP && \
            cd $DEVICE_TMP && \
            rm -rf *"
        adb -s "$SIMULATOR_ID" push "$UNSTRIPPED_EXEC" "$DEVICE_TMP/$TEST_NAME"
    elif [[ "$TARGET_OS" == "ohos_keels" ]]; then
        hdc -t "$SIMULATOR_ID" shell "mkdir -p $DEVICE_TMP && \
            cd $DEVICE_TMP && \
            rm -rf *"
        hdc -t "$SIMULATOR_ID" file send "$UNSTRIPPED_EXEC" "$DEVICE_TMP/$TEST_NAME"
    elif [[ "$TARGET_OS" == "ios" ]]; then
        xcrun simctl spawn booted /bin/rm -rf "$DEVICE_TMP"
        xcrun simctl spawn booted /bin/mkdir -p "$DEVICE_TMP"        
        cp $UNSTRIPPED_EXEC $IOS_SIMULATOR_PATH/data/$DEVICE_TMP
    fi
}

run_executable() {
    if [[ "$TARGET_OS" == "android" ]]; then
        adb -s "$SIMULATOR_ID" shell "cd $DEVICE_TMP && \
            export LLVM_PROFILE_FILE=$DEVICE_TMP/${TEST_NAME}_%p.profraw && \
            chmod +x ./$TEST_NAME && \
            ./$TEST_NAME"
    elif [[ "$TARGET_OS" == "ohos_keels" ]]; then
        hdc -t "$SIMULATOR_ID" shell "cd $DEVICE_TMP && \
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

# unittest task will stop here.
if [[ "$TASK_NAME" == "unittest" ]]; then
    exit 0
fi

############################################
# Create coverage output dir
############################################

mkdir -p "$COVERAGE_DIR"

pull_files() {
    if [[ "$TARGET_OS" == "android" ]]; then
        adb -s "$SIMULATOR_ID" pull "$DEVICE_TMP"/. "$COVERAGE_DIR" || true
    elif [[ "$TARGET_OS" == "ohos_keels" ]]; then
        hdc -t "$SIMULATOR_ID" file recv "$DEVICE_TMP"/. "$COVERAGE_DIR" || true
    elif [[ "$TARGET_OS" == "ios" ]]; then
        cp $IOS_SIMULATOR_PATH/data/$DEVICE_TMP/* $COVERAGE_DIR/
    fi
}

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