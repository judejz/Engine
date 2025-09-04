#!/bin/bash

# find_build_objects() {
#   find out/keels/ohos_clang_arm64_debug/ -name "*.o" -o -name "*.a"
# }

# check_lto_usage() {
#   for file in $(find_build_objects); do
#     if file "$file" | grep -q "LLVM IR bitcode"; then
#       echo "[LTO] $file"
#     elif llvm-nm "$file" 2>/dev/null | grep -q '\.lto\.'; then
#       echo "[LTO] $file"
#     else
#       echo "[NO LTO] $file"
#     fi
#   done
# }

# check_lto_usage | sort > lto_report.txt

find_build_objects() {
  find out/keels/ohos_clang_arm64_debug/ -name "*.o" -o -name "*.a"
}

check_lto_usage() {
  for file in $(find_build_objects); do
    file_type=$(file -b "$file")
    
    # 检测 LLVM bitcode
    if [[ "$file_type" == *"LLVM IR bitcode"* ]]; then
      echo "[LTO] $file"
      continue
    fi
    
    # 检测 LTO 符号
    if llvm-nm "$file" 2>/dev/null | grep -q '\.lto\.'; then
      echo "[LTO] $file"
      continue
    fi
    
    # 检测汇编文件
    if [[ "$file" == *".S" ]] || [[ "$file" == *".s" ]] || [[ "$file" == *".asm" ]] || 
       [[ "$file" == *"arm"* ]] || [[ "$file" == *"aarch64"* ]]; then
      echo "[ASM] $file"
      continue
    fi
    
    # 其他情况视为非 LTO
    echo "[NO LTO] $file"
  done
}

check_lto_usage | sort > lto_report.txt