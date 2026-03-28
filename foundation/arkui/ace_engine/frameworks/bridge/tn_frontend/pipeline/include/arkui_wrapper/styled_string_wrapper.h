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

#ifndef TNFRONTEND_PIPELINEAPIWRAPPER_ARKUIWRAPPER_STYLEDSTRINGWRAPPER_H
#define TNFRONTEND_PIPELINEAPIWRAPPER_ARKUIWRAPPER_STYLEDSTRINGWRAPPER_H

#include "graphic_2d_wrapper/drawing_text_declaration_wrapper.h"
#include "graphic_2d_wrapper/drawing_text_typography_wrapper.h"
#include "native_type_wrapper.h"

#ifndef USE_SELF_RENDERING_PIPELINE
#include <arkui/styled_string.h>
#else
#include "pipeline/internal/cjmp_arkui/native_styled_string.h"
#endif

#ifndef USE_SELF_RENDERING_PIPELINE
#ifdef __cplusplus
extern "C" {
#endif

typedef ArkUI_StyledString Keels_ArkUI_StyledString;

static inline Keels_ArkUI_StyledString* Keels_ArkUI_StyledString_Create(
    Keels_Drawing_TypographyStyle* style, Keels_Drawing_FontCollection* collection)
{
    return OH_ArkUI_StyledString_Create(style, collection);
}

static inline void Keels_ArkUI_StyledString_Destroy(Keels_ArkUI_StyledString* handle)
{
    OH_ArkUI_StyledString_Destroy(handle);
}

static inline void Keels_ArkUI_StyledString_PushTextStyle(
    Keels_ArkUI_StyledString* handle, Keels_Drawing_TextStyle* style)
{
    OH_ArkUI_StyledString_PushTextStyle(handle, style);
}

static inline void Keels_ArkUI_StyledString_AddText(Keels_ArkUI_StyledString* handle, const char* content)
{
    OH_ArkUI_StyledString_AddText(handle, content);
}

static inline void Keels_ArkUI_StyledString_PopTextStyle(Keels_ArkUI_StyledString* handle)
{
    OH_ArkUI_StyledString_PopTextStyle(handle);
}

static inline Keels_Drawing_Typography* Keels_ArkUI_StyledString_CreateTypography(Keels_ArkUI_StyledString* handle)
{
    return OH_ArkUI_StyledString_CreateTypography(handle);
}

static inline void Keels_ArkUI_StyledString_AddPlaceholder(
    Keels_ArkUI_StyledString* handle, Keels_Drawing_PlaceholderSpan* placeholder)
{
    OH_ArkUI_StyledString_AddPlaceholder(handle, placeholder);
}

#ifdef __cplusplus
};
#endif
#endif

#endif // TNFRONTEND_PIPELINEAPIWRAPPER_ARKUIWRAPPER_STYLEDSTRINGWRAPPER_H
