/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#ifndef TNFRONTEND_PIPELINEAPIWRAPPER_MULTIMEDIAWRAPPER_IMAGEFRAMEWORKWRAPPER_IMAGEWRAPPER_IMAGECOMMONWRAPPER_H
#define TNFRONTEND_PIPELINEAPIWRAPPER_MULTIMEDIAWRAPPER_IMAGEFRAMEWORKWRAPPER_IMAGEWRAPPER_IMAGECOMMONWRAPPER_H

#ifndef USE_SELF_RENDERING_PIPELINE
#include <multimedia/image_framework/image/image_common.h>
#else
// [TODO]
// #include "pipeline/internal/cjmp_multimedia/image_framework/image/image_common.h"
#endif

#ifndef USE_SELF_RENDERING_PIPELINE
#ifdef __cplusplus
extern "C" {
#endif

typedef Image_ErrorCode Keels_Image_ErrorCode;

#ifdef __cplusplus
};
#endif
#endif

#endif // TNFRONTEND_PIPELINEAPIWRAPPER_MULTIMEDIAWRAPPER_IMAGEFRAMEWORKWRAPPER_IMAGEWRAPPER_IMAGECOMMONWRAPPER_H
