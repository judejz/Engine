#!/bin/bash

# Configuration parameters
TARGET_DIR="."  # Default current directory
EXIT_CODE=0
TESTS=("painting_unittests" "rendering_unittests" "gestures_unittests" "foundation_unittests" "ui_test" "animation_unittests")
TOTAL_PASS=0
TOTAL_TESTS=0

# Custom exit codes
EX_USAGE=64
EX_SEGFAULT=4

# Parse command-line arguments
while [[ "$#" -gt 0 ]]; do
    case $1 in
        --target-dir)
            TARGET_DIR="$2"
            if [ ! -d "$TARGET_DIR" ]; then
                echo "❌ Directory not found: $TARGET_DIR"
                exit $EX_USAGE
            fi
            shift ;;
        *) 
            echo "⚠️ Ignoring unknown parameter: $1"
            shift ;;
    esac
done

echo "🔍 Locating Flutter engine test suites in $TARGET_DIR..."
echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━"

# Find executable files with max depth 1
mapfile -t TEST_BINS < <(find "$TARGET_DIR" -maxdepth 1 -type f \( \
    -name "${TESTS[0]}" -o \
    -name "${TESTS[1]}" -o \
    -name "${TESTS[2]}" -o \
    -name "${TESTS[3]}" -o \
    -name "${TESTS[4]}" -o \
    -name "${TESTS[5]}" \) -perm -u=x 2>/dev/null | sort)

# Execute tests with enhanced error detection
for test_bin in "${TEST_BINS[@]}"; do
    ((TOTAL_TESTS++))
    SHORT_NAME=$(basename "$test_bin")
    echo "🚀 Launching engine test: $SHORT_NAME"
    echo "▔▔▔▔▔▔▔▔▔▔▔▔▔▔▔▔▔▔▔▔▔▔▔▔▔▔▔▔"
    
    timeout 120s "$test_bin"
    case $? in
        0) 
            echo "✅ PASSED"
            ((TOTAL_PASS++))
            ;;
        124) 
            echo "⌛ TIMEOUT"
            EXIT_CODE=2
            ;;
        139)  # 128 + SIGSEGV(11)
            echo "💥 SEGFAULT"
            EXIT_CODE=$EX_SEGFAULT
            ;;
        *) 
            echo "❌ FAILED"
            [[ $EXIT_CODE -eq 0 ]] && EXIT_CODE=1
            ;;
    esac
    echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━"
done

# Result summary
if [ $TOTAL_TESTS -eq 0 ]; then
    echo "⚠️ No test files found"
    EXIT_CODE=3
elif [ $EXIT_CODE -eq 0 ]; then
    echo -e "\n🎉 All tests passed ($TOTAL_PASS/$TOTAL_TESTS)"
fi

exit $EXIT_CODE