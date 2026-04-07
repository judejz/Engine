#!/usr/bin/env python3
# Copyright (c) 2022 Huawei Device Co., Ltd.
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

import os
import subprocess

script_path = os.path.realpath(__file__)
script_dir = os.path.dirname(script_path)

nghttp2_repo_path = os.path.join(script_dir, '../../third_party/nghttp2')
nghttp2_patch_file = os.path.join(script_dir, 'nghttp2.patch')
skia_repo_path = os.path.join(script_dir, '../../third_party/skia')
skia_patch_file = os.path.join(script_dir, 'skia.patch')
curl_repo_path = os.path.join(script_dir, '../../third_party/curl')
curl_patch_file = os.path.join(script_dir, 'curl.patch')
openssl_repo_path = os.path.join(script_dir, '../../third_party/openssl')
openssl_patch_file = os.path.join(script_dir, 'openssl.patch')
ffmpeg_repo_path = os.path.join(script_dir, '../../third_party/ffmpeg')
ffmpeg_patch_file = os.path.join(script_dir, 'ffmpeg.patch')
msdp_repo_path = os.path.join(script_dir, '../../third_party/msdp_device_status')
msdp_patch_file = os.path.join(script_dir, 'msdp_device_status.patch')
grpc_repo_path = os.path.join(script_dir, '../../third_party/grpc')
grpc_patch_file = os.path.join(script_dir, 'grpc.patch')

def apply_patch(repo_path, patch_file):
    try:
        if not os.path.isdir(repo_path):
            raise FileNotFoundError(f"The repository directory does not exist: {repo_path}")

        if not os.path.isfile(patch_file):
            raise FileNotFoundError(f"The patch file does not exist: {patch_file}")

        os.chdir(repo_path)
        result = subprocess.run(
            ["git", "checkout", "."],
            check=True,
            capture_output=True,
            text=True
        )
        result = subprocess.run(
            ["git", "clean", "-fd"],
            check=True,
            capture_output=True,
            text=True
        )
        result = subprocess.run(
            ["git", "apply", patch_file],
            check=True,
            capture_output=True,
            text=True
        )

        print("✅ apply patch successful.")
        return True

    except subprocess.CalledProcessError as e:
        print(f"❌ apply patch failed: {e.returncode}")
        print(e.stderr)
        return False
    except Exception as e:
        print(f"❌ apply patch failed: {str(e)}")
        return False

if __name__ == "__main__":
    apply_patch(nghttp2_repo_path, nghttp2_patch_file)
    apply_patch(skia_repo_path, skia_patch_file)
    apply_patch(curl_repo_path, curl_patch_file)
    apply_patch(openssl_repo_path, openssl_patch_file)
    apply_patch(ffmpeg_repo_path, ffmpeg_patch_file)
    apply_patch(msdp_repo_path, msdp_patch_file)
    apply_patch(grpc_repo_path, grpc_patch_file)
