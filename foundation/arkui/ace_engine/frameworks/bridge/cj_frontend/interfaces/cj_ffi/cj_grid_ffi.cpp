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

#include "bridge/cj_frontend/interfaces/cj_ffi/cj_grid_ffi.h"

#include "bridge/cj_frontend/interfaces/cj_ffi/cj_scroll_ffi.h"
#include "cj_lambda.h"
#ifdef GRID_SUPPORTED
#include "core/components_ng/pattern/grid/grid_model_ng.h"
#endif

using namespace OHOS::Ace;
using namespace OHOS::FFI;
using namespace OHOS::Ace::Framework;

extern "C" {
void FfiOHOSAceFrameworkGridCreate()
{
#ifdef GRID_SUPPORTED
    RefPtr<ScrollControllerBase> positionController;
    RefPtr<ScrollProxy> scrollBarProxy;
    GridModel::GetInstance()->Create(positionController, scrollBarProxy);
#endif
}

void FfiOHOSAceFrameworkGridCreateScroller(int64_t scrollerID)
{
#ifdef GRID_SUPPORTED
    auto scroller = FFIData::GetData<NativeNGScroller>(scrollerID);
    if (scroller == nullptr) {
        LOGE("invalid scrollerID");
        return;
    }
    RefPtr<ScrollProxy> scrollBarProxy;
    // Init scroll bar proxy.
    scrollBarProxy = scroller->GetScrollBarProxy();
    if (!scrollBarProxy) {
        scrollBarProxy = GridModel::GetInstance()->CreateScrollBarProxy();
        scroller->SetScrollBarProxy(scrollBarProxy);
    }
    RefPtr<ScrollControllerBase> positionController;
    positionController = GridModel::GetInstance()->CreatePositionController();
    scroller->SetController(positionController);
    GridModel::GetInstance()->Create(positionController, scrollBarProxy);
#endif
}

void FfiOHOSAceFrameworkGridSetCachedCount(int32_t cachedCount)
{
#ifdef GRID_SUPPORTED
    GridModel::GetInstance()->SetCachedCount(cachedCount);
#endif
}

void FfiOHOSAceFrameworkGridColumnsTemplate(const char* value)
{
#ifdef GRID_SUPPORTED
    GridModel::GetInstance()->SetColumnsTemplate(value);
#endif
}

void FfiOHOSAceFrameworkGridRowsTemplate(const char* value)
{
#ifdef GRID_SUPPORTED
    GridModel::GetInstance()->SetRowsTemplate(value);
#endif
}

void FfiOHOSAceFrameworkGridColumnsGapWithString(const char* value)
{
#ifdef GRID_SUPPORTED
    Dimension valueFFI;
    // use default 'DimensionUnit::VP', 'vp' -> the value varies with pixel density of device.
    valueFFI = StringUtils::StringToDimensionWithUnit(value, DimensionUnit::VP);
    GridModel::GetInstance()->SetColumnsGap(valueFFI);
#endif
}

void FfiOHOSAceFrameworkGridColumnsGapWithNum(int32_t value)
{
#ifdef GRID_SUPPORTED
    Dimension valueFFI = Dimension(value, DimensionUnit::VP);
    GridModel::GetInstance()->SetColumnsGap(valueFFI);
#endif
}

void FfiOHOSAceFrameworkGridRowsGapWithString(const char* value)
{
#ifdef GRID_SUPPORTED
    Dimension valueFFI;
    // use default 'VP', 'vp' -> the value varies with pixel density of device.
    valueFFI = StringUtils::StringToDimensionWithUnit(value, DimensionUnit::VP);
    GridModel::GetInstance()->SetRowsGap(valueFFI);
#endif
}

void FfiOHOSAceFrameworkGridRowsGapWithNum(int32_t value)
{
#ifdef GRID_SUPPORTED
    Dimension valueFFI = Dimension(value, DimensionUnit::VP);
    GridModel::GetInstance()->SetRowsGap(valueFFI);
#endif
}

void FfiOHOSAceFrameworkGridOnScrollIndex(void (*callback)(uint32_t))
{
#ifdef GRID_SUPPORTED
    auto eventIndex = CJLambda::Create(callback);
    auto onScrollIndex = [eventIndex](const BaseEventInfo* event) {
        const auto* eventInfo = TypeInfoHelper::DynamicCast<V2::GridEventInfo>(event);
        if (!eventInfo) {
            return;
        }
        eventIndex(eventInfo->GetScrollIndex());
    };
    GridModel::GetInstance()->SetOnScrollToIndex(onScrollIndex);
#endif
}
}
