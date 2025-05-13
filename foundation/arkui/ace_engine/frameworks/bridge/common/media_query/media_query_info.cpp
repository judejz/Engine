/*
 * Copyright (c) 2021 Huawei Device Co., Ltd.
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

#include "frameworks/bridge/common/media_query/media_query_info.h"

#include "base/log/log.h"
#include "core/common/container.h"
#include "core/common/thread_checker.h"
#include "core/components/container_modal/container_modal_constants.h"

namespace OHOS::Ace::Framework {

std::string MediaQueryInfo::GetDeviceType()
{
    if (SystemProperties::GetParamDeviceType() == "tablet") {
        return "tablet";
    }
    if (SystemProperties::GetParamDeviceType() == "2in1") {
        return "2in1";
    }
    switch (SystemProperties::GetDeviceType()) {
        case DeviceType::TV:
            return "tv";
        case DeviceType::CAR:
            return "car";
        case DeviceType::WATCH:
            return "wearable";
        case DeviceType::TABLET:
            return "tablet";
        case DeviceType::TWO_IN_ONE:
            return "2in1";
        default:
            return "phone";
    }
}

std::string MediaQueryInfo::GetOrientation()
{
    switch (SystemProperties::GetDeviceOrientation()) {
        case DeviceOrientation::PORTRAIT:
            return "portrait";
        case DeviceOrientation::LANDSCAPE:
            return "landscape";
        default:
            break;
    }
    return "";
}


} // namespace OHOS::Ace::Framework
