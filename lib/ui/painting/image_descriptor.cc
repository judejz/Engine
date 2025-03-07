// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "flutter/lib/ui/painting/image_descriptor.h"

#include <algorithm>
#include <cstdint>
#include "flutter/fml/build_config.h"
#include "flutter/fml/logging.h"
#include "flutter/fml/trace_event.h"
#include "flutter/lib/ui/painting/multi_frame_codec.h"
#include "flutter/lib/ui/painting/single_frame_codec.h"
#include "flutter/lib/ui/ui_dart_state.h"
#include "third_party/tonic/dart_binding_macros.h"
#include "third_party/tonic/logging/dart_invoke.h"

namespace flutter {

IMPLEMENT_WRAPPERTYPEINFO(ui, ImageDescriptor);

const SkImageInfo ImageDescriptor::CreateImageInfo() const {
  FML_DCHECK(generator_);
  return generator_->GetInfo();
}

ImageDescriptor::ImageDescriptor(sk_sp<SkData> buffer,
                                 const SkImageInfo& image_info,
                                 std::optional<size_t> row_bytes)
    : buffer_(std::move(buffer)),
      generator_(nullptr),
      image_info_(image_info),
      row_bytes_(row_bytes) {}

ImageDescriptor::ImageDescriptor(sk_sp<SkData> buffer,
                                 std::shared_ptr<ImageGenerator> generator)
    : buffer_(std::move(buffer)),
      generator_(std::move(generator)),
      image_info_(CreateImageInfo()),
      row_bytes_(std::nullopt) {}

fml::RefPtr<ImageDescriptor> ImageDescriptor::initEncoded(
    ImmutableBuffer* immutable_buffer) {
  if (!immutable_buffer) {
    return nullptr;
  }

  // This has to be valid because this method is called from Dart.
  auto dart_state = UIDartState::Current();
  auto registry = dart_state->GetImageGeneratorRegistry();

  if (!registry) {
    return nullptr;
  }

  auto generator =
      registry->CreateCompatibleGenerator(immutable_buffer->data());

  if (!generator) {
    // No compatible image decoder was found.
    return nullptr;
  }

  auto descriptor = fml::MakeRefCounted<ImageDescriptor>(
      immutable_buffer->data(), std::move(generator));
  FML_DCHECK(descriptor);
  return descriptor;
}

fml::RefPtr<ImageDescriptor> ImageDescriptor::initRaw(
    const fml::RefPtr<ImmutableBuffer>& data,
    int width,
    int height,
    int row_bytes,
    int pixel_format) {
  SkColorType color_type = kUnknown_SkColorType;
  SkAlphaType alpha_type = kPremul_SkAlphaType;
  switch (static_cast<PixelFormat>(pixel_format)) {
    case PixelFormat::kRGBA8888:
      color_type = kRGBA_8888_SkColorType;
      break;
    case PixelFormat::kBGRA8888:
      color_type = kBGRA_8888_SkColorType;
      break;
    case PixelFormat::kRGBAFloat32:
      // `PixelFormat.rgbaFloat32` is documented to not use premultiplied alpha.
      color_type = kRGBA_F32_SkColorType;
      alpha_type = kUnpremul_SkAlphaType;
      break;
  }
  FML_DCHECK(color_type != kUnknown_SkColorType);
  auto image_info = SkImageInfo::Make(width, height, color_type, alpha_type);
  auto descriptor = fml::MakeRefCounted<ImageDescriptor>(
      data->data(), std::move(image_info),
      row_bytes == -1 ? std::nullopt : std::optional<size_t>(row_bytes));
  return descriptor;
}

fml::RefPtr<flutter::Codec> ImageDescriptor::instantiateCodec(
    std::optional<int64_t> target_width,
    std::optional<int64_t> target_height) {
  if (target_width.has_value() && target_width.value() <= 0) {
    target_width = std::nullopt;
  }
  if (target_height.has_value() && target_height.value() <= 0) {
    target_height = std::nullopt;
  }

  if (!target_width.has_value() && !target_height.has_value()) {
    target_width = width();
    target_height = height();
  } else if (!target_width.has_value() && target_height.has_value()) {
    target_width = static_cast<int>(std::round(
        target_height.value() * (static_cast<double>(width()) / height())));
  } else if (!target_height.has_value() && target_width.has_value()) {
    target_height =
        target_width.value() / (static_cast<double>(width()) / height());
  }

  assert(target_width.has_value());
  assert(target_height.has_value());

  fml::RefPtr<Codec> ui_codec;
  if (!generator_ || generator_->GetFrameCount() == 1) {
    ui_codec = fml::MakeRefCounted<SingleFrameCodec>(
        static_cast<fml::RefPtr<ImageDescriptor>>(this),
        static_cast<uint32_t>(target_width.value()),
        static_cast<uint32_t>(target_height.value()));
  } else {
    ui_codec = fml::MakeRefCounted<MultiFrameCodec>(generator_);
  }
  return ui_codec;
}

sk_sp<SkImage> ImageDescriptor::image() const {
  return generator_->GetImage();
}

bool ImageDescriptor::get_pixels(const SkPixmap& pixmap) const {
  FML_DCHECK(generator_);
  return generator_->GetPixels(pixmap.info(), pixmap.writable_addr(),
                               pixmap.rowBytes());
}

void ImageDescriptor::dispose() {
  buffer_.reset();
  generator_.reset();
}

}  // namespace flutter
