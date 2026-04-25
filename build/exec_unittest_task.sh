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

CUR_TIME=$(date '+%Y%m%d%H%M%S')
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
WORKSPACE_ROOT=$(pwd -P)
DEVICE_GCOV_DIR=""
RAW_COVERAGE_DIR=""
RAW_GCOV_DIR=""
BUILD_SCAN_ROOT=""
GCOV_PREFIX_STRIP=0
GCOV_TOOL="${GCOV_TOOL:-}"
GCOV_TOOL_HINT=""
GCOV_WRAPPER=""
LCOV_INFO_FILE=""
LCOV_FILTERED_INFO_FILE=""
HTML_REPORT_DIR=""

if [[ "$TARGET_OS" == "ios" ]]; then
    DEVICE_TMP="tmp/unittest/${TEST_NAME}_${CUR_TIME}"
    SIMULATOR_ID=$(xcrun simctl list devices | \
    grep "(Booted)" | \
    head -n 1 | \
    sed -E 's/.*\(([-A-F0-9]+)\).*/\1/')
    IOS_SIMULATOR_PATH="$HOME/Library/Developer/CoreSimulator/Devices/${SIMULATOR_ID}"
elif [[ "$TARGET_OS" == "android" ]]; then
    DEVICE_TMP="/data/local/tmp/unittest/${TEST_NAME}_${CUR_TIME}"
    SIMULATOR_ID=$(adb devices | grep emulator | awk '{print $1}' | head -n 1)
    if [ -z "$SIMULATOR_ID" ]; then
        echo "NO Android emulator found"
        exit 1
    fi
elif [[ "$TARGET_OS" == "ohos_keels" ]]; then
    DEVICE_TMP="/data/local/tmp/unittest/${TEST_NAME}_${CUR_TIME}"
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
        BUILD_SCAN_ROOT="${WORKSPACE_ROOT}/out/keels/aosp_clang_${ARCH_NAME}_${BUILD_MODE}"
    elif [[ "$TARGET_OS" == "ohos_keels" ]]; then
        UNSTRIPPED_EXEC="out/keels/ohos_keels_clang_${ARCH_NAME}_${BUILD_MODE}/build/build_framework/${TEST_NAME}"
        BUILD_SCAN_ROOT="${WORKSPACE_ROOT}/out/keels/ohos_keels_clang_${ARCH_NAME}_${BUILD_MODE}"
    elif [[ "$TARGET_OS" == "ios" ]]; then
        UNSTRIPPED_EXEC="out/keels/keels/darwin/keels/engine/framework/arkui/ios-${ARCH_NAME}-simulator/${TEST_NAME}"
        BUILD_SCAN_ROOT="${WORKSPACE_ROOT}/out/keels"
    fi
elif [[ "$TASK_NAME" == "coverage" ]]; then
    if [[ "$TARGET_OS" == "android" ]]; then
        UNSTRIPPED_EXEC="out/keels/aosp_clang_${ARCH_NAME}_${BUILD_MODE}/exe.unstripped/aosp_clang_${ARCH_NAME}_${BUILD_MODE}/build/build_framework/${TEST_NAME}"
        BUILD_SCAN_ROOT="${WORKSPACE_ROOT}/out/keels/aosp_clang_${ARCH_NAME}_${BUILD_MODE}"
    elif [[ "$TARGET_OS" == "ohos_keels" ]]; then
        UNSTRIPPED_EXEC="out/keels/ohos_keels_clang_${ARCH_NAME}_${BUILD_MODE}/exe.unstripped/ohos_keels_clang_${ARCH_NAME}_${BUILD_MODE}/build/build_framework/${TEST_NAME}"
        BUILD_SCAN_ROOT="${WORKSPACE_ROOT}/out/keels/ohos_keels_clang_${ARCH_NAME}_${BUILD_MODE}"
    elif [[ "$TARGET_OS" == "ios" ]]; then
        UNSTRIPPED_EXEC="out/keels/keels/darwin/keels/engine/framework/arkui/ios-${ARCH_NAME}-simulator/${TEST_NAME}"
        BUILD_SCAN_ROOT="${WORKSPACE_ROOT}/out/keels"
    fi
fi

echo "UNSTRIPPED_EXEC = ${UNSTRIPPED_EXEC}"
echo "BUILD_SCAN_ROOT = ${BUILD_SCAN_ROOT}"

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

count_path_components() {
    local path="$1"
    local trimmed_path="${path#/}"
    local path_parts=()

    if [[ -z "$trimmed_path" ]]; then
        echo 0
        return
    fi

    IFS='/' read -r -a path_parts <<< "$trimmed_path"
    echo "${#path_parts[@]}"
}

GCOV_PREFIX_STRIP=$(count_path_components "$WORKSPACE_ROOT")
DEVICE_GCOV_DIR="${DEVICE_TMP}/gcov"
RAW_COVERAGE_DIR="${COVERAGE_DIR}/raw/${TARGET_OS}/${TEST_NAME}"
RAW_GCOV_DIR="${RAW_COVERAGE_DIR}/gcov"
LCOV_INFO_FILE="${COVERAGE_DIR}/${TARGET_OS}_${TEST_NAME}.info"
LCOV_FILTERED_INFO_FILE="${COVERAGE_DIR}/${TARGET_OS}_${TEST_NAME}.filtered.info"
HTML_REPORT_DIR="${COVERAGE_DIR}/${TARGET_OS}/${TEST_NAME}"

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

cleanup_temp_files() {
    if [[ -n "$GCOV_WRAPPER" && -f "$GCOV_WRAPPER" ]]; then
        rm -f "$GCOV_WRAPPER"
    fi
}

trap cleanup_temp_files EXIT

prepare_gcov_tool() {
    local llvm_cov_bin="${LLVM_PATH}/llvm-cov"
    local android_sdk_root="${ANDROID_SDK_ROOT:-${ANDROID_HOME:-}}"
    local ndk_llvm_cov_bin=""
    local ndk_host_dir=""

    if [[ -n "$GCOV_TOOL" ]]; then
        if [[ -x "$GCOV_TOOL" ]]; then
            GCOV_TOOL_HINT="user-specified gcov tool"
            return
        fi

        local resolved_tool=""
        resolved_tool=$(command -v "$GCOV_TOOL" 2>/dev/null || true)
        if [[ -n "$resolved_tool" ]]; then
            GCOV_TOOL="$resolved_tool"
            GCOV_TOOL_HINT="user-specified gcov tool"
            return
        fi
    fi

    if [[ "$TARGET_OS" == "android" && -n "$android_sdk_root" ]]; then
        if [[ "$OS" == "Darwin" ]]; then
            ndk_host_dir="darwin-x86_64"
        elif [[ "$OS" == "Linux" ]]; then
            ndk_host_dir="linux-x86_64"
        fi

        ndk_llvm_cov_bin="${android_sdk_root}/ndk/27.2.12479018/toolchains/llvm/prebuilt/${ndk_host_dir}/bin/llvm-cov"
        if [[ -x "$ndk_llvm_cov_bin" ]]; then
            GCOV_WRAPPER=$(mktemp /tmp/llvm-cov-gcov-wrapper.XXXXXX)
            printf '#!/usr/bin/env bash\nexec "%s" gcov "$@"\n' "$ndk_llvm_cov_bin" > "$GCOV_WRAPPER"
            chmod +x "$GCOV_WRAPPER"
            GCOV_TOOL="$GCOV_WRAPPER"
            GCOV_TOOL_HINT="auto-generated wrapper around ${ndk_llvm_cov_bin} gcov"
            return
        fi
    fi

    if [[ -x "$llvm_cov_bin" ]]; then
        GCOV_WRAPPER=$(mktemp /tmp/llvm-cov-gcov-wrapper.XXXXXX)
        printf '#!/usr/bin/env bash\nexec "%s" gcov "$@"\n' "$llvm_cov_bin" > "$GCOV_WRAPPER"
        chmod +x "$GCOV_WRAPPER"
        GCOV_TOOL="$GCOV_WRAPPER"
        GCOV_TOOL_HINT="auto-generated wrapper around ${llvm_cov_bin} gcov"
        return
    fi

    GCOV_TOOL=$(command -v gcov || true)
    if [[ -n "$GCOV_TOOL" ]]; then
        GCOV_TOOL_HINT="system gcov"
    fi
}

check_coverage_tools() {
    local missing_tools=()
    local install_hint="sudo apt update && sudo apt install lcov gcovr"
    local universe_hint="sudo add-apt-repository universe && sudo apt update && sudo apt install lcov gcovr"
    local macos_hint="brew install lcov"

    if ! command -v lcov >/dev/null 2>&1; then
        missing_tools+=("lcov")
    fi
    if ! command -v genhtml >/dev/null 2>&1; then
        missing_tools+=("genhtml")
    fi
    if [[ -z "$GCOV_TOOL" ]]; then
        missing_tools+=("gcov/llvm-cov")
    fi

    if [[ ${#missing_tools[@]} -ne 0 ]]; then
        echo "ERROR: missing coverage tools: ${missing_tools[*]}"
        echo "This script generates gcno/gcda coverage reports with lcov/genhtml."
        if [[ "$OS" == "Darwin" ]]; then
            echo "On macOS, install the required tools with:"
            echo "  $macos_hint"
            echo "For gcov/llvm-cov, ensure one of the following is available:"
            echo "  xcode-select --install"
            echo "  ./build/prebuilts_download.sh"
            echo "The repo prebuilts should provide llvm-cov at:"
            echo "  $LLVM_PATH/llvm-cov"
        else
            echo "On Ubuntu/Debian, install the required tools with:"
            echo "  $install_hint"
            echo "If apt cannot find lcov, enable the universe repository first:"
            echo "  $universe_hint"
        fi
        echo "Then verify the installation with:"
        echo "  command -v lcov"
        echo "  command -v genhtml"
        echo "  command -v gcov"
        echo "  command -v llvm-cov"
        exit 1
    fi
}

push_executable() {
    if [[ "$TARGET_OS" == "android" ]]; then
        adb -s "$SIMULATOR_ID" shell "mkdir -p $DEVICE_TMP"
        adb -s "$SIMULATOR_ID" push "$UNSTRIPPED_EXEC" "$DEVICE_TMP/$TEST_NAME"
    elif [[ "$TARGET_OS" == "ohos_keels" ]]; then
        hdc -t "$SIMULATOR_ID" shell "mkdir -p $DEVICE_TMP"
        hdc -t "$SIMULATOR_ID" file send "$UNSTRIPPED_EXEC" "$DEVICE_TMP/$TEST_NAME"
    elif [[ "$TARGET_OS" == "ios" ]]; then
        xcrun simctl spawn booted /bin/mkdir -p "$DEVICE_TMP"        
        cp "$UNSTRIPPED_EXEC" "$IOS_SIMULATOR_PATH/data/$DEVICE_TMP"
    fi
}

run_executable() {
    if [[ "$TARGET_OS" == "android" ]]; then
        adb -s "$SIMULATOR_ID" shell "cd $DEVICE_TMP && \
            mkdir -p $DEVICE_GCOV_DIR && \
            export GCOV_PREFIX=$DEVICE_GCOV_DIR && \
            export GCOV_PREFIX_STRIP=$GCOV_PREFIX_STRIP && \
            chmod +x ./$TEST_NAME && \
            ./$TEST_NAME"
    elif [[ "$TARGET_OS" == "ohos_keels" ]]; then
        hdc -t "$SIMULATOR_ID" shell "cd $DEVICE_TMP && \
            mkdir -p $DEVICE_GCOV_DIR && \
            export GCOV_PREFIX=$DEVICE_GCOV_DIR && \
            export GCOV_PREFIX_STRIP=$GCOV_PREFIX_STRIP && \
            chmod +x ./$TEST_NAME && \
            ./$TEST_NAME"
    elif [[ "$TARGET_OS" == "ios" ]]; then
        xcrun simctl spawn booted /bin/chmod +x "$DEVICE_TMP/$TEST_NAME"
        SIM_ROOT=$(xcrun simctl getenv booted DYLD_ROOT_PATH)
        xcrun simctl spawn booted /bin/mkdir -p "$DEVICE_GCOV_DIR"
        xcrun simctl spawn booted \
            /usr/bin/env DYLD_ROOT_PATH="$SIM_ROOT" \
            GCOV_PREFIX="$DEVICE_GCOV_DIR" \
            GCOV_PREFIX_STRIP="$GCOV_PREFIX_STRIP" \
            "$DEVICE_TMP/$TEST_NAME"
    fi
}

clean_host_gcda() {
    if [[ -d "$BUILD_SCAN_ROOT" ]]; then
        find "$BUILD_SCAN_ROOT" -name '*.gcda' -delete
    fi
}

pull_files() {
    mkdir -p "$RAW_GCOV_DIR"

    if [[ "$TARGET_OS" == "android" ]]; then
        adb -s "$SIMULATOR_ID" pull "$DEVICE_GCOV_DIR"/. "$RAW_GCOV_DIR" || true
    elif [[ "$TARGET_OS" == "ohos_keels" ]]; then
        hdc -t "$SIMULATOR_ID" file recv "$DEVICE_GCOV_DIR"/. "$RAW_GCOV_DIR" || true
    elif [[ "$TARGET_OS" == "ios" ]]; then
        cp -R "$IOS_SIMULATOR_PATH/data/$DEVICE_GCOV_DIR/." "$RAW_GCOV_DIR/" || true
    fi
}

sync_gcda_to_workspace() {
    local first_gcda=""

    if [[ ! -d "$RAW_GCOV_DIR" ]]; then
        echo "ERROR: gcov data directory not found: $RAW_GCOV_DIR"
        exit 1
    fi

    first_gcda=$(find "$RAW_GCOV_DIR" -name '*.gcda' -print -quit)
    if [[ -z "$first_gcda" ]]; then
        echo "ERROR: no .gcda files were generated under $RAW_GCOV_DIR"
        exit 1
    fi

    cp -R "$RAW_GCOV_DIR"/. "$WORKSPACE_ROOT"/
}

############################################
# Push to simulator
############################################

if [[ "$TASK_NAME" == "coverage" ]]; then
    prepare_gcov_tool
    check_coverage_tools
    clean_host_gcda
    echo "GCOV_PREFIX_STRIP = ${GCOV_PREFIX_STRIP}"
    echo "GCOV_TOOL = ${GCOV_TOOL}"
    echo "GCOV_TOOL_HINT = ${GCOV_TOOL_HINT}"
fi

echo ">>> Push unittest binary"
push_executable

############################################
# Run unittest & generate gcda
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

############################################
# Pull files
############################################
echo ">>> Pull gcda files from simulator"
pull_files

############################################
# Sync gcda to workspace
############################################

echo ">>> Sync gcda files to workspace"
sync_gcda_to_workspace

############################################
# Generate lcov/genhtml report
############################################

echo ">>> Capture lcov coverage data"

lcov --capture \
    --ignore-errors inconsistent \
    --ignore-errors format \
    --directory "$BUILD_SCAN_ROOT" \
    --gcov-tool "$GCOV_TOOL" \
    --output-file "$LCOV_INFO_FILE"

echo ">>> Filter coverage data"

lcov --remove "$LCOV_INFO_FILE" \
    --ignore-errors inconsistent \
    --ignore-errors format \
    --ignore-errors unused \
    "*/third_party/*" \
    "*/test/unittest/*" \
    "*/Android/Sdk/*" \
    "*/ndk/*" \
    "*/Applications/Xcode.app/*" \
    "*v1/*" \
    --output-file "$LCOV_FILTERED_INFO_FILE"

echo ">>> Generate HTML coverage report"

genhtml "$LCOV_FILTERED_INFO_FILE" \
    --ignore-errors inconsistent \
    --ignore-errors corrupt \
    --ignore-errors category \
    --output-directory "$HTML_REPORT_DIR"

echo ""
echo "✅ Coverage generated:"
echo "$HTML_REPORT_DIR/index.html"
