/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "bridge/cj_frontend/interfaces/cj_ffi/cj_loading_progress_ffi.h"

#include "core/components_ng/base/view_abstract_model_ng.h"
#include "core/components_ng/pattern/loading_progress/loading_progress_model.h"

using namespace Keels::Ace;

extern "C" {
void FfiOHOSAceFrameworkLoadingProgressCreate()
{
#ifdef LOADING_PROGRESS_SUPPORTED
    LoadingProgressModel::GetInstance()->Create();
#endif
}

void FfiOHOSAceFrameworkLoadingProgressSetColor(uint32_t progressColor)
{
#ifdef LOADING_PROGRESS_SUPPORTED
    LoadingProgressModel::GetInstance()->SetColor(Color(progressColor));
#endif
}

void FfiOHOSAceFrameworkLoadingProgressSetEnableLoading(bool enable)
{
#ifdef LOADING_PROGRESS_SUPPORTED
    LoadingProgressModel::GetInstance()->SetEnableLoading(enable);
#endif
}

void FfiOHOSAceFrameworkLoadingProgressForegroundColor(uint32_t color)
{
#ifdef LOADING_PROGRESS_SUPPORTED
    LoadingProgressModel::GetInstance()->SetColor(Color(color));
#endif
}

void FfiOHOSAceFrameworkLoadingProgressForegroundColorStrategy(char* strategy)
{
#ifdef LOADING_PROGRESS_SUPPORTED
    if (strcmp(strategy, "invert") == 0) {
        ForegroundColorStrategy cStrategy = ForegroundColorStrategy::INVERT;
        ViewAbstractModel::GetInstance()->SetForegroundColorStrategy(cStrategy);
    }
#endif
}
}
