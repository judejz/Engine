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

#ifndef TNFRONTEND_PIPELINEAPIWRAPPER_NATIVEDRAWINGWRAPPER_DRAWINGTEXTDECLARATIONWRAPPER_H
#define TNFRONTEND_PIPELINEAPIWRAPPER_NATIVEDRAWINGWRAPPER_DRAWINGTEXTDECLARATIONWRAPPER_H

#ifndef USE_SELF_RENDERING_PIPELINE
#include <native_drawing/drawing_text_declaration.h>
#else
#include "pipeline/internal/cjmp_graphic_2d/drawing_text_declaration.h"
#endif

#ifndef USE_SELF_RENDERING_PIPELINE
#ifdef __cplusplus
extern "C" {
#endif

typedef OH_Drawing_FontCollection Keels_Drawing_FontCollection;
typedef OH_Drawing_TypographyStyle Keels_Drawing_TypographyStyle;
typedef OH_Drawing_Typography Keels_Drawing_Typography;
typedef OH_Drawing_TextStyle Keels_Drawing_TextStyle;

#ifdef __cplusplus
};
#endif
#endif

#endif // TNFRONTEND_PIPELINEAPIWRAPPER_NATIVEDRAWINGWRAPPER_DRAWINGTEXTDECLARATIONWRAPPER_H
