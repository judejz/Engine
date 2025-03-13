// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "flutter/lib/ui/painting/immutable_buffer.h"

#include <cstring>

#include "flutter/fml/file.h"
#include "flutter/fml/make_copyable.h"
#include "flutter/lib/ui/platform_dispatcher.h"
#include "flutter/lib/ui/ui_dart_state.h"
#include "flutter/lib/ui/window/platform_configuration.h"
#include "flutter/lib/ui/capsule_future.h"
#include "third_party/tonic/converter/dart_converter.h"
#include "third_party/tonic/dart_args.h"
#include "third_party/tonic/dart_binding_macros.h"
#include "third_party/tonic/dart_persistent_value.h"

#if FML_OS_ANDROID
#include <sys/mman.h>
#endif

namespace flutter {

ImmutableBuffer::~ImmutableBuffer() {}

fml::RefPtr<ImmutableBuffer> ImmutableBuffer::Create(int length) {
  return fml::MakeRefCounted<ImmutableBuffer>(length);
}

std::string ImmutableBuffer::init(const std::vector<uint8_t>& data,
                                  std::function<void(void)> callback) {
  auto sk_data = MakeSkDataWithCopy((void*)(data.data()), data.size());
  auto buffer = fml::MakeRefCounted<ImmutableBuffer>(sk_data);
  // callback();
  ::keels::CapsuleFuture::PostTask(callback);
  return "";
}

std::string ImmutableBuffer::initFromAsset(std::string asset_name,
                                           std::function<void(int)> callback) {
  auto context = ::keels::PlatformDispatcher::instance().context();
  auto ui_task_runner = context->task_runners.GetUITaskRunner();
  auto asset_manager = ::keels::PlatformDispatcher::instance()
                           .platformConfiguration()
                           ->client()
                           ->GetAssetManager();

  auto ui_task = fml::MakeCopyable(
      [callback](const sk_sp<SkData>& sk_data, size_t buffer_size) mutable {
        if (!sk_data) {
          // -1 is used as a sentinel that the file could not be opened.
          callback(-1);
          return;
        }
        auto buffer = fml::MakeRefCounted<ImmutableBuffer>(sk_data);
        callback(buffer_size);
        return;
      });

  context->concurrent_task_runner->PostTask(
      [asset_name = std::move(asset_name),
       asset_manager = std::move(asset_manager),
       ui_task_runner = std::move(ui_task_runner), ui_task] {
        std::unique_ptr<fml::Mapping> mapping =
            asset_manager->GetAsMapping(asset_name);

        sk_sp<SkData> sk_data;
        size_t buffer_size = 0;
        if (mapping != nullptr) {
          buffer_size = mapping->GetSize();
          const void* bytes = static_cast<const void*>(mapping->GetMapping());
          sk_data = MakeSkDataWithCopy(bytes, buffer_size);
        }
        ui_task_runner->PostTask(
            [sk_data = std::move(sk_data), ui_task = ui_task, buffer_size]() {
              ui_task(sk_data, buffer_size);
            });
      });
  return "";
}

std::string ImmutableBuffer::initFromFile(std::string file_path,
                                          std::function<void(int)> callback) {
  auto context = ::keels::PlatformDispatcher::instance().context();
  auto ui_task_runner = context->task_runners.GetUITaskRunner();
  auto asset_manager = ::keels::PlatformDispatcher::instance()
                           .platformConfiguration()
                           ->client()
                           ->GetAssetManager();

  auto ui_task = fml::MakeCopyable(
      [&callback](const sk_sp<SkData>& sk_data, size_t buffer_size) mutable {
        if (!sk_data) {
          // -1 is used as a sentinel that the file could not be opened.
          callback(-1);
          return "";
        }
        auto buffer = fml::MakeRefCounted<ImmutableBuffer>(sk_data);
        callback(buffer_size);
        return "";
      });

  context->concurrent_task_runner->PostTask(
      [file_path = std::move(file_path),
       ui_task_runner = std::move(ui_task_runner), ui_task] {
        auto mapping = std::make_unique<fml::FileMapping>(fml::OpenFile(
            file_path.c_str(), false, fml::FilePermission::kRead));

        sk_sp<SkData> sk_data;
        size_t buffer_size = 0;
        if (mapping->IsValid()) {
          buffer_size = mapping->GetSize();
          const void* bytes = static_cast<const void*>(mapping->GetMapping());
          sk_data = MakeSkDataWithCopy(bytes, buffer_size);
        }
        ui_task_runner->PostTask(
            [sk_data = std::move(sk_data), ui_task = ui_task, buffer_size]() {
              ui_task(sk_data, buffer_size);
            });
      });
  return "";
}

void ImmutableBuffer::dispose() {
  data_.reset();
}

#if FML_OS_ANDROID

// Compressed image buffers are allocated on the UI thread but are deleted on a
// decoder worker thread.  Android's implementation of malloc appears to
// continue growing the native heap size when the allocating thread is
// different from the freeing thread.  To work around this, create an SkData
// backed by an anonymous mapping.
sk_sp<SkData> ImmutableBuffer::MakeSkDataWithCopy(const void* data,
                                                  size_t length) {
  if (length == 0) {
    return SkData::MakeEmpty();
  }

  size_t mapping_length = length + sizeof(size_t);
  void* mapping = ::mmap(nullptr, mapping_length, PROT_READ | PROT_WRITE,
                         MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);

  if (mapping == MAP_FAILED) {
    return SkData::MakeEmpty();
  }

  *reinterpret_cast<size_t*>(mapping) = mapping_length;
  void* mapping_data = reinterpret_cast<char*>(mapping) + sizeof(size_t);
  ::memcpy(mapping_data, data, length);

  SkData::ReleaseProc proc = [](const void* ptr, void* context) {
    size_t* size_ptr = reinterpret_cast<size_t*>(context);
    FML_DCHECK(ptr == size_ptr + 1);
    if (::munmap(const_cast<void*>(context), *size_ptr) == -1) {
      FML_LOG(ERROR) << "munmap of codec SkData failed";
    }
  };

  return SkData::MakeWithProc(mapping_data, length, proc, mapping);
}

#else

sk_sp<SkData> ImmutableBuffer::MakeSkDataWithCopy(const void* data,
                                                  size_t length) {
  return SkData::MakeWithCopy(data, length);
}

#endif  // FML_OS_ANDROID

}  // namespace flutter
