#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import argparse
import multiprocessing
import subprocess
import sys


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
    parser.add_argument("--source-dir",
                        type=str,
                        required=True,
                        help="The path of source directory")
    parser.add_argument("--build-dir",
                        type=str,
                        required=True,
                        help="The path of build directory")
    parser.add_argument("--install-dir",
                        type=str,
                        required=True,
                        help="The path of install directory")
    parser.add_argument("--build-type",
                        type=str,
                        default="MinSizeRel",
                        help="Build type")
    parser.add_argument("--build-tools",
                        type=str,
                        default="Ninja",
                        help="Build tools")
    args, unknown_args = parser.parse_known_args()

    cmake_config_cmd = [
        "cmake", "-S", args.source_dir, "-B", args.build_dir,
        f"-DCMAKE_INSTALL_PREFIX={args.install_dir}",
        f"-DCMAKE_BUILD_TYPE={args.build_type}", "-G", args.build_tools,
        "-DCMAKE_EXPORT_COMPILE_COMMANDS=ON"
    ]
    cmake_config_cmd.extend(unknown_args)
    run_command(cmake_config_cmd)

    cmake_build_cmd = [
        "cmake", "--build", args.build_dir, "--config", args.build_type,
        "--parallel",
        multiprocessing.cpu_count(), "--target", "install"
    ]
    cmake_config_cmd.extend(unknown_args)
    run_command(cmake_build_cmd)


if __name__ == '__main__':
    run_cmake_build()
