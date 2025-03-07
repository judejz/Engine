// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "flutter/lib/ui/painting/image_shader.h"
#include "flutter/lib/ui/painting/image_filter.h"

#include "flutter/lib/ui/painting/display_list_image_gpu.h"
#include "flutter/lib/ui/ui_dart_state.h"
#include "third_party/tonic/converter/dart_converter.h"
#include "third_party/tonic/dart_args.h"
#include "third_party/tonic/dart_binding_macros.h"
#include "third_party/tonic/dart_library_natives.h"

using tonic::ToDart;

namespace flutter {

IMPLEMENT_WRAPPERTYPEINFO(ui, ImageShader);

fml::RefPtr<ImageShader> ImageShader::Create() {
  return fml::MakeRefCounted<ImageShader>();
}

std::string ImageShader::initWithImage(CanvasImage* image,
                                        int tmx,
                                        int tmy,
                                        int filter_quality_index,
                                        const std::vector<double>& matrix4) {
  if (!image || !image->image()->isUIThreadSafe()) {
    return "ImageShader constructor called with non-genuine Image.";
  }

  image_ = image->image();
  SkMatrix local_matrix = ToSkMatrix(matrix4);
  sampling_is_locked_ = filter_quality_index >= 0;
  DlImageSampling sampling =
      sampling_is_locked_ ? ImageFilter::SamplingFromIndex(filter_quality_index)
                          : DlImageSampling::kLinear;
  cached_shader_ = std::make_shared<DlImageColorSource>(
      image_, static_cast<DlTileMode>(tmx), static_cast<DlTileMode>(tmy),
      sampling, &local_matrix);
  FML_DCHECK(cached_shader_->isUIThreadSafe());
  return "";
}

std::shared_ptr<DlColorSource> ImageShader::shader(DlImageSampling sampling) {
  if (sampling_is_locked_ || sampling == cached_shader_->sampling()) {
    return cached_shader_;
  }
  return cached_shader_->with_sampling(sampling);
}

int ImageShader::width() {
  return image_->width();
}

int ImageShader::height() {
  return image_->height();
}

void ImageShader::dispose() {
  cached_shader_.reset();
  image_.reset();
}

ImageShader::ImageShader() = default;

ImageShader::~ImageShader() = default;

}  // namespace flutter
