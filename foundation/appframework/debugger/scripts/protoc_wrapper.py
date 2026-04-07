#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# Copyright (c) 2026 Huawei Device Co., Ltd.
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
import os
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


def run_protoc():
    parser = argparse.ArgumentParser(description="Protoc wrapper")
    parser.add_argument(
        "--protoc-binary-path", type=str, default=None, help="The path of protoc binary"
    )
    parser.add_argument(
        "--output-dir", type=str, required=True, help="The path of output directory"
    )
    parser.add_argument(
        "--proto-file", type=str, required=True, help="The path of proto file"
    )
    parser.add_argument("--lite", action="store_true", help="Use proto lite")
    args = parser.parse_args()
    protoc_binary_path = args.protoc_binary_path if args.protoc_binary_path else None
    protoc = get_executable_path("protoc", protoc_binary_path)
    grpc_plugin = get_executable_path("grpc_cpp_plugin", protoc_binary_path)
    cmd = [
        protoc,
        f"--grpc_out={args.output_dir}",
        f"--cpp_out=lite:{args.output_dir}",
        f"--proto_path={os.path.dirname(args.proto_file)}",
        f"--plugin=protoc-gen-grpc={grpc_plugin}",
        args.proto_file,
    ]
    run_command(cmd)


if __name__ == "__main__":
    run_protoc()
