/*
 * Copyright (C) 2021 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef IMAGE_PLUGIN_TYPE_H
#define IMAGE_PLUGIN_TYPE_H

#include <cstdint>
#include "image_type.h"

namespace Keels {
namespace ImagePlugin {

struct PlImageInfo {
    Keels::Media::Size size;
    Keels::Media::PixelFormat pixelFormat = Keels::Media::PixelFormat::UNKNOWN;
    Keels::Media::ColorSpace colorSpace = Keels::Media::ColorSpace::UNKNOWN;
    Keels::Media::AlphaType alphaType = Keels::Media::AlphaType::IMAGE_ALPHA_TYPE_UNKNOWN;
    Keels::Media::YUVDataInfo yuvDataInfo;
};

struct PlImageBuffer {
    void* buffer = nullptr;
    uint32_t bufferSize = 0;
    uint32_t dataSize = 0;
    void* context = nullptr;
};
} // namespace ImagePlugin
} // namespace Keels

#endif // IMAGE_PLUGIN_TYPE_H
