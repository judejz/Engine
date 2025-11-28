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
import multiprocessing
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
        print("run command failed: " + " ".join(command))
        print(e)
        sys.exit(1)


def run_cmake_build():
    parser = argparse.ArgumentParser(description="CMake warper")
    parser.add_argument("--cmake-path", type=str, default=None, help="The path of cmake")
    parser.add_argument(
        "--source-dir", type=str, required=True, help="The path of source directory"
    )
    parser.add_argument(
        "--build-dir", type=str, required=True, help="The path of build directory"
    )
    parser.add_argument(
        "--install-dir", type=str, required=True, help="The path of install directory"
    )
    parser.add_argument(
        "--build-type", type=str, default="MinSizeRel", help="Build type"
    )
    parser.add_argument("--build-tools", type=str, default="Ninja", help="Build tools")
    args, unknown_args = parser.parse_known_args()

    cmake = get_executable_path("cmake", args.cmake_path if args.cmake_path else None)
    cmake_config_cmd = [
        cmake,
        "-S",
        args.source_dir,
        "-B",
        args.build_dir,
        f"-DCMAKE_INSTALL_PREFIX={args.install_dir}",
        f"-DCMAKE_BUILD_TYPE={args.build_type}",
        "-G",
        args.build_tools,
        "-DCMAKE_EXPORT_COMPILE_COMMANDS=ON",
    ]
    cmake_config_cmd.extend(unknown_args)
    run_command(cmake_config_cmd)

    cmake_build_cmd = [
        cmake,
        "--build",
        args.build_dir,
        "--config",
        args.build_type,
        "--parallel",
        multiprocessing.cpu_count(),
        "--target",
        "install",
    ]
    cmake_config_cmd.extend(unknown_args)
    run_command(cmake_build_cmd)


if __name__ == "__main__":
    run_cmake_build()
