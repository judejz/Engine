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

#include "bridge/cj_frontend/interfaces/cj_ffi/cj_platformview_ffi.h"

#include "bridge/common/utils/utils.h"
#include "core/components/common/layout/constants.h"
#include "core/components/common/properties/edge.h"
#ifdef PLATFORM_VIEW_SUPPORTED
#include "core/components_ng/pattern/platformview/platformview_model_ng.h"
#endif

using namespace Keels::Ace;

extern "C" {
void FfiOHOSAceFrameworkPlatformViewCreate(const char* id)
{
#ifdef PLATFORM_VIEW_SUPPORTED
    NG::PlatformViewModelNG::GetInstance()->Create(id);
#endif
}
}
