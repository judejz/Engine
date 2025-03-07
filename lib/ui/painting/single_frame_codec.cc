// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "flutter/lib/ui/painting/single_frame_codec.h"

#include "flutter/lib/ui/ui_dart_state.h"
#include "third_party/tonic/logging/dart_invoke.h"

namespace flutter {

SingleFrameCodec::SingleFrameCodec(
    const fml::RefPtr<ImageDescriptor>& descriptor,
    uint32_t target_width,
    uint32_t target_height)
    : descriptor_(descriptor),
      target_width_(target_width),
      target_height_(target_height) {}

SingleFrameCodec::~SingleFrameCodec() = default;

int SingleFrameCodec::frameCount() const {
  return 1;
}

int SingleFrameCodec::repetitionCount() const {
  return 0;
}

void SingleFrameCodec::getNextFrame(
    std::function<void(fml::RefPtr<CanvasImage>, int, const std::string&)>
        callback) {
  if (status_ == Status::kComplete) {
    if (!cached_image_->image()) {
      return;
    }
    callback(cached_image_, 0, "");
    return;
  }

  // This has to be valid because this method is called from Dart.
  // auto dart_state = UIDartState::Current();
  auto context = ::keels::PlatformDispatcher::instance().context();
  pending_callbacks_.emplace_back(callback);

  if (status_ == Status::kInProgress) {
    // Another call to getNextFrame is in progress and will invoke the
    // pending callbacks when decoding completes.
    return;
  }

  auto decoder = context->image_decoder;

  // The SingleFrameCodec must be deleted on the UI thread.  Allocate a RefPtr
  // on the heap to ensure that the SingleFrameCodec remains alive until the
  // decoder callback is invoked on the UI thread.  The callback can then
  // drop the reference.
  fml::RefPtr<SingleFrameCodec>* raw_codec_ref =
      new fml::RefPtr<SingleFrameCodec>(this);

  decoder->Decode(
      descriptor_, target_width_, target_height_,
      [raw_codec_ref](auto image, auto decode_error) {
        std::unique_ptr<fml::RefPtr<SingleFrameCodec>> codec_ref(raw_codec_ref);
        fml::RefPtr<SingleFrameCodec> codec(std::move(*codec_ref));

        if (image) {
          auto canvas_image = fml::MakeRefCounted<CanvasImage>();
          canvas_image->set_image(std::move(image));
          codec->cached_image_ = std::move(canvas_image);
        }

        // The cached frame is now available and should be returned to any
        // future callers.
        codec->status_ = Status::kComplete;

        // Invoke any callbacks that were provided before the frame was decoded.
        for (auto& callback : codec->pending_callbacks_) {
          callback(codec->cached_image_, 0, decode_error);
        }
        codec->pending_callbacks_.clear();
      });

  descriptor_ = nullptr;
  status_ = Status::kInProgress;
  return;
}

}  // namespace flutter
