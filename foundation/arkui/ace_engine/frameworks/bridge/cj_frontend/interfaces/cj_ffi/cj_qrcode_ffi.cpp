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

#include "bridge/cj_frontend/interfaces/cj_ffi/cj_qrcode_ffi.h"

#include "cj_lambda.h"
#include "core/components_ng/base/view_abstract.h"
#ifdef QRCODE_SUPPORTED
#include "core/components_ng/pattern/qrcode/qrcode_model_ng.h"
#endif
#include "core/event/key_event.h"
#include "core/event/touch_event.h"
#include "core/gestures/click_recognizer.h"

using namespace Keels::Ace::Framework;
using namespace Keels::Ace;

// clang-format off
IF_QRCODE_SUPPORTED(
    namespace {
    constexpr double OPACITY_MAX = 1.0;
    constexpr double OPACITY_MIN = 0.0;
    } // namespace
)
// clang-format on

extern "C" {
void FfiOHOSAceFrameworkQRCodeCreate(const char* value)
{
    // clang-format off
    IF_QRCODE_SUPPORTED(
        QRCodeModel::GetInstance()->Create(value);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkQRCodeSetQRCodeColor(uint32_t color)
{
    // clang-format off
    IF_QRCODE_SUPPORTED(
        QRCodeModel::GetInstance()->SetQRCodeColor(Color(color));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkQRCodeSetBackgroundColor(uint32_t color)
{
    // clang-format off
    IF_QRCODE_SUPPORTED(
        QRCodeModel::GetInstance()->SetQRBackgroundColor(Color(color));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkQRCodeSetContentOpacity(double value)
{
    // clang-format off
    IF_QRCODE_SUPPORTED(
        if (value < OPACITY_MIN || value > OPACITY_MAX) {
            value = OPACITY_MAX;
        }
        QRCodeModel::GetInstance()->SetContentOpacity(value);
    )
    // clang-format on
}
}
