#!/usr/bin/env python3

import os
import subprocess
import time
import multiprocessing
from multiprocessing import Pool, Manager
import argparse
import json
from pathlib import Path

current_dir = os.path.abspath(os.path.dirname(__file__))
engine_dir = os.path.dirname(current_dir)
root_dir = os.path.dirname(engine_dir)

manifest_data = {
    "remotes": [
        {
            "name": "openharmony",
            "fetch": "https://gitee.com/openharmony/",
            "review": "https://gitee.com/openharmony/"
        }
    ],
    "projects": [
        {
            "path": "third_party/bounds_checking_function",
            "name": "third_party_bounds_checking_function",
            "remote": "openharmony",
            "revision": "OpenHarmony-5.0.0-Release"
        },
        {
            "path": "third_party/cJSON",
            "name": "third_party_cJSON",
            "remote": "openharmony",
            "revision": "OpenHarmony-5.0.0-Release"
        },
        {
            "path": "third_party/curl",
            "name": "third_party_curl",
            "remote": "openharmony",
            "revision": "OpenHarmony-5.0.0-Release"
        },
        {
            "path": "third_party/flutter",
            "name": "third_party_flutter",
            "remote": "openharmony",
            "revision": "weekly_20240101"
        },
        {
            "path": "third_party/ffmpeg",
            "name": "third_party_ffmpeg",
            "remote": "openharmony",
            "revision": "OpenHarmony-5.0.0-Release"
        },
        {
            "path": "third_party/icu",
            "name": "third_party_icu",
            "remote": "openharmony",
            "revision": "OpenHarmony-5.0.0-Release"
        },
        {
            "path": "third_party/libuv",
            "name": "third_party_libuv",
            "remote": "openharmony",
            "revision": "OpenHarmony-5.0.0-Release"
        },
        {
            "path": "third_party/nghttp2",
            "name": "third_party_nghttp2",
            "remote": "openharmony",
            "revision": "OpenHarmony-5.0.0-Release"
        },
        {
            "path": "third_party/node",
            "name": "third_party_node",
            "remote": "openharmony",
            "revision": "OpenHarmony-5.0.0-Release"
        },
        {
            "path": "third_party/openssl",
            "name": "third_party_openssl",
            "remote": "openharmony",
            "revision": "OpenHarmony-5.0.0-Release"
        },
        {
            "path": "third_party/qrcodegen",
            "name": "third_party_qrcodegen",
            "remote": "openharmony",
            "revision": "OpenHarmony-5.0.0-Release"
        },
        {
            "path": "third_party/typescript",
            "name": "third_party_typescript",
            "remote": "openharmony",
            "revision": "OpenHarmony-5.0.0-Release"
        },
        {
            "path": "third_party/weex-loader",
            "name": "third_party_weex-loader",
            "remote": "openharmony",
            "revision": "OpenHarmony-5.0.0-Release"
        },
        {
            "path": "third_party/zlib",
            "name": "third_party_zlib",
            "remote": "openharmony",
            "revision": "OpenHarmony-5.0.0-Release"
        },
        {
            "path": "third_party/jsoncpp",
            "name": "third_party_jsoncpp",
            "remote": "openharmony",
            "revision": "OpenHarmony-4.0-Beta2"
        },
        {
            "path": "third_party/skia",
            "name": "third_party_skia",
            "remote": "openharmony",
            "revision": "OpenHarmony-5.0.0-Release"
        },
        {
            "path": "third_party/protobuf",
            "name": "third_party_protobuf",
            "remote": "openharmony",
            "revision": "OpenHarmony-5.0.0-Release"
        },
        {
            "path": "third_party/giflib",
            "name": "third_party_giflib",
            "remote": "openharmony",
            "revision": "OpenHarmony-4.0-Beta2"
        },
        {
            "path": "third_party/libexif",
            "name": "third_party_libexif",
            "remote": "openharmony",
            "revision": "OpenHarmony-5.0.0-Release"
        },
        {
            "path": "third_party/libpng",
            "name": "third_party_libpng",
            "remote": "openharmony",
            "revision": "OpenHarmony-5.0.0-Release"
        },
        {
            "path": "third_party/json",
            "name": "third_party_json",
            "remote": "openharmony",
            "revision": "OpenHarmony-5.0.0-Release"
        },
        {
            "path": "third_party/libxml2",
            "name": "third_party_libxml2",
            "remote": "openharmony",
            "revision": "OpenHarmony-5.0.0-Release"
        },
        {
            "path": "third_party/sqlite",
            "name": "third_party_sqlite",
            "remote": "openharmony",
            "revision": "OpenHarmony-5.0.0-Release"
        },
        {
            "path": "third_party/jinja2",
            "name": "third_party_jinja2",
            "remote": "openharmony",
            "revision": "OpenHarmony-5.0.0-Release"
        },
        {
            "path": "third_party/markupsafe",
            "name": "third_party_markupsafe",
            "remote": "openharmony",
            "revision": "OpenHarmony-5.0.0-Release"
        },
        {
            "path": "third_party/libphonenumber",
            "name": "third_party_libphonenumber",
            "remote": "openharmony",
            "revision": "OpenHarmony-5.0.0-Release"
        },
        {
            "path": "third_party/abseil-cpp",
            "name": "third_party_abseil-cpp",
            "remote": "openharmony",
            "revision": "OpenHarmony-5.0.0-Release"
        },
        {
            "path": "third_party/libwebsockets",
            "name": "third_party_libwebsockets",
            "remote": "openharmony",
            "revision": "OpenHarmony-5.0.0-Release"
        },
        {
            "path": "third_party/jsframework",
            "name": "third_party_jsframework",
            "remote": "openharmony",
            "revision": "OpenHarmony-5.0.0-Release"
        },
        {
            "path": "third_party/parse5",
            "name": "third_party_parse5",
            "remote": "openharmony",
            "revision": "OpenHarmony-5.0.0-Release"
        }
    ]
}

def link_out_third_party():
    """创建链接到engine/third_party目录"""
    src_link_path = Path(os.path.abspath(os.path.join(root_dir, "third_party")))
    target_link_path = Path(os.path.abspath(os.path.join(engine_dir, "third_party")))
    if src_link_path.exists() and not target_link_path.exists():
        target_link_path.symlink_to(src_link_path)
        print(f"🔗 已创建链接: {target_link_path}")
        return True
    return False


def get_remote_url(remote_name):
    """根据远程名称获取完整的URL"""
    for remote in manifest_data["remotes"]:
        if remote["name"] == remote_name:
            # 确保URL以斜杠结尾
            base_url = remote["fetch"].rstrip('/') + '/'
            return base_url
    raise ValueError(f"Remote '{remote_name}' not found")

def clone_repository(project, base_dir, lock):
    """克隆单个仓库"""
    # 获取远程URL
    remote_url = get_remote_url(project["remote"])
    repo_url = f"{remote_url}{project['name']}.git"
    
    # 创建本地路径
    repo_path = os.path.join(base_dir, project["path"])
    os.makedirs(os.path.dirname(repo_path), exist_ok=True)
    
    # 检查是否已经克隆过
    if os.path.exists(os.path.join(repo_path, ".git")):
        with lock:
            print(f"✅ [{project['path']}] 已存在，跳过")
        return True, project["path"], "已存在，跳过"
    
    # 构建克隆命令
    clone_cmd = [
        'git', 'clone',
        '--branch', project["revision"],
        '--depth', '1',  # 只克隆最新提交，节省时间和空间
        repo_url,
        repo_path
    ]
    
    start_time = time.time()
    
    try:
        # 执行克隆命令
        with lock:
            print(f"⏬ [{project['path']}] 开始下载 ({project['revision']})...")
        
        result = subprocess.run(
            clone_cmd,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True,
            timeout=600  # 10分钟超时
        )
        
        duration = time.time() - start_time
        
        if result.returncode == 0:
            with lock:
                print(f"✅ [{project['path']}] 下载成功 ({duration:.1f}s)")
            return True, project["path"], f"下载成功 ({duration:.1f}s)"
        
        # 克隆失败处理
        error_msg = result.stderr.strip() or result.stdout.strip()
        with lock:
            print(f"❌ [{project['path']}] 下载失败: {error_msg}")
        return False, project["path"], error_msg
    
    except subprocess.TimeoutExpired:
        with lock:
            print(f"⏰ [{project['path']}] 下载超时 (10分钟)")
        return False, project["path"], "下载超时"
    except Exception as e:
        with lock:
            print(f"❌ [{project['path']}] 错误: {str(e)}")
        return False, project["path"], str(e)

def download_progress(progress, total):
    """显示下载进度"""
    completed = progress["success"] + progress["failed"]
    percent = (completed / total) * 100 if total > 0 else 0
    print(f"\r🚀 进度: {completed}/{total} ({percent:.1f}%) | "
          f"成功: {progress['success']} | 失败: {progress['failed']}", 
          end='', flush=True)

def main():
    parser = argparse.ArgumentParser(description='多进程代码仓库下载工具')
    parser.add_argument('-d', '--dir', default=f"{engine_dir}", 
                        help=f"下载目标目录 (默认: {engine_dir})")
    parser.add_argument('-j', '--jobs', type=int, 
                        default=multiprocessing.cpu_count() * 2,
                        help='并行任务数 (默认: CPU核心数×2)')
    parser.add_argument('-l', '--list', action='store_true',
                        help='列出所有仓库但不下载')
    args = parser.parse_args()

    # 列出所有仓库
    if args.list:
        print("📋 仓库列表:")
        for i, project in enumerate(manifest_data["projects"], 1):
            print(f"{i:2d}. {project['path']} ({project['revision']})")
        print(f"\n总计: {len(manifest_data['projects'])} 个仓库")
        return

    base_dir = os.path.abspath(args.dir)
    if link_out_third_party():
        return

    # 准备下载
    os.makedirs(base_dir, exist_ok=True)
    
    print(f"📁 下载目录: {base_dir}")
    print(f"⚙️  并行任务: {args.jobs}")
    print(f"📦 总共 {len(manifest_data['projects'])} 个仓库需要下载\n")
    
    # 创建共享状态
    manager = Manager()
    lock = manager.Lock()
    progress = manager.dict({
        "success": 0,
        "failed": 0,
        "skipped": 0
    })
    
    # 准备任务参数
    tasks = [(p, base_dir, lock) for p in manifest_data["projects"]]
    
    # 开始多进程下载
    start_time = time.time()
    print("🚀 开始下载...\n")
    
    with Pool(processes=args.jobs) as pool:
        results = []
        for task in tasks:
            results.append(pool.apply_async(clone_repository, task))
        
        # 等待所有任务完成
        for i, result in enumerate(results):
            success, path, message = result.get()
            if "已存在" in message:
                progress["skipped"] += 1
            elif success:
                progress["success"] += 1
            else:
                progress["failed"] += 1
            
            # 每完成5个任务更新一次进度
            if (i + 1) % 5 == 0 or (i + 1) == len(tasks):
                download_progress(progress, len(tasks))
    
    # 计算总耗时
    total_time = time.time() - start_time
    
    # 打印最终结果
    print("\n\n" + "=" * 50)
    print(f"🏁 下载完成!")
    print(f"⏱️  总耗时: {total_time:.1f}秒")
    print(f"✅ 成功: {progress['success']}")
    print(f"⏭️ 跳过: {progress['skipped']}")
    print(f"❌ 失败: {progress['failed']}")
    
    # 保存下载报告
    report = {
        "timestamp": time.strftime("%Y-%m-%d %H:%M:%S"),
        "base_dir": base_dir,
        "total": len(manifest_data["projects"]),
        "success": progress["success"],
        "skipped": progress["skipped"],
        "failed": progress["failed"],
        "duration": total_time
    }
    
    report_path = os.path.join(base_dir, "download_report.json")
    with open(report_path, 'w') as f:
        json.dump(report, f, indent=2)
    
    print(f"\n📊 报告已保存至: {report_path}")

if __name__ == "__main__":
    # 注意：在Windows上运行多进程需要保护主模块
    multiprocessing.freeze_support()
    main()