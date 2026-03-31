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

#ifndef TNFRONTEND_PIPELINEAPIWRAPPER_ARKUIWRAPPER_NATIVENODENAPIWRAPPER_H
#define TNFRONTEND_PIPELINEAPIWRAPPER_ARKUIWRAPPER_NATIVENODENAPIWRAPPER_H

#include "native_node_wrapper.h"

#ifndef USE_SELF_RENDERING_PIPELINE
#include <arkui/native_node_napi.h>
#else
#include "pipeline/internal/cjmp_arkui/native_node_napi.h"
#endif

#ifndef USE_SELF_RENDERING_PIPELINE
#ifdef __cplusplus
extern "C" {
#endif

static inline int32_t Keels_ArkUI_GetNodeHandleFromNapiValue(
    napi_env env, napi_value value, Keels_ArkUI_NodeHandle* handle)
{
    return OH_ArkUI_GetNodeHandleFromNapiValue(env, value, handle);
}

#ifdef __cplusplus
};
#endif
#endif

#endif
