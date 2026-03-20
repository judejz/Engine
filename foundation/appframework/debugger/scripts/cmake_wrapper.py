#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# Copyright (c) 2025 Huawei Device Co., Ltd.
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

import argparse
import shutil
import subprocess
import sys


def get_executable_path(executable, path) -> str:
    path = shutil.which(executable, path=path)
    if not path:
        raise Exception("Can not find executable: " + executable)
    return path


def run_command(command: list, cwd=None):
    command = [str(item) for item in command]
    print("run command: " + " ".join(command))
    try:
        subprocess.run(command, check=True, cwd=cwd)
    except Exception as e:
        print(f"Execute command failed: {e}")
        sys.exit(1)


def run_cmake_build():
    parser = argparse.ArgumentParser(description="CMake warper")
    parser.add_argument(
        "--cmake-binary-path", type=str, default=None, help="The path of cmake binary"
    )
    args, unknown_args = parser.parse_known_args()
    cmake_config_cmd = [
        get_executable_path(
            "cmake", args.cmake_binary_path if args.cmake_binary_path else None
        )
    ]
    cmake_config_cmd.extend(unknown_args)
    run_command(cmake_config_cmd)


if __name__ == "__main__":
    run_cmake_build()
