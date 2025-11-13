#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import argparse
import os
import subprocess
import sys


def run_command(command: list[str], cwd=None):
    print("run command: " + " ".join(command))
    try:
        subprocess.run(command, check=True, cwd=cwd)

    except Exception as e:
        print("run command failed: " + " ".join(command))
        print(e)
        sys.exit(1)


def find_grpc_cpp_plugin():
    path_dirs = os.environ.get("PATH", "").split(os.pathsep)
    if sys.platform.startswith("win32"):
        executable_name = "grpc_cpp_plugin.exe"
    else:
        executable_name = "grpc_cpp_plugin"
    for dir_path in path_dirs:
        if not dir_path:
            continue
        full_path = os.path.join(dir_path, executable_name)
        if os.path.isfile(full_path) and os.access(full_path, os.X_OK):
            return full_path
    return None


def run_protoc():
    parser = argparse.ArgumentParser(description="Protoc wrapper")
    parser.add_argument("--output-dir",
                        type=str,
                        required=True,
                        help="The path of output directory")
    parser.add_argument("--proto-file",
                        type=str,
                        required=True,
                        help="The path of proto file")

    parser.add_argument("--lite", action="store_true", help="Use proto lite")

    args = parser.parse_args()

    grpc_plugin = find_grpc_cpp_plugin()
    if not grpc_plugin:
        print("Can not find grpc_cpp_plugin")
        sys.exit(1)
    cmd = [
        "protoc", f"--grpc_out={args.output_dir}",
        f"--cpp_out=lite:{args.output_dir}",
        f"--proto_path={os.path.dirname(args.proto_file)}",
        f"--plugin=protoc-gen-grpc={grpc_plugin}", args.proto_file
    ]
    run_command(cmd)


if __name__ == "__main__":
    run_protoc()
