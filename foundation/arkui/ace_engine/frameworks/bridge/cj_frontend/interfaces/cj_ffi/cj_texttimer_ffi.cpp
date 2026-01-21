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

#include "bridge/cj_frontend/interfaces/cj_ffi/cj_texttimer_ffi.h"

#include "cj_lambda.h"
#include "bridge/cj_frontend/interfaces/cj_ffi/cj_view_abstract_ffi.h"
#include "bridge/cj_frontend/interfaces/cj_ffi/utils.h"
#include "bridge/common/utils/utils.h"
#include "core/components/text/text_theme.h"

using namespace Keels::Ace;
using namespace Keels::FFI;
using namespace Keels::Ace::Framework;

namespace Keels::Ace::Framework {

NativeTextTimerController::NativeTextTimerController() : FFIData()
{
#ifdef TEXTTIMER_SUPPORTED
    LOGI("Native TextAreaController constructed: %{public}" PRId64, GetID());
#endif
}

void NativeTextTimerController::Start()
{
#ifdef TEXTTIMER_SUPPORTED
    if (controller_) {
        controller_->Start();
    }
#endif
}

void NativeTextTimerController::Pause()
{
#ifdef TEXTTIMER_SUPPORTED
    if (controller_) {
        controller_->Pause();
    }
#endif
}

void NativeTextTimerController::Reset()
{
#ifdef TEXTTIMER_SUPPORTED
    if (controller_) {
        controller_->Reset();
    }
#endif
}

#ifdef TEXTTIMER_SUPPORTED
namespace {
const std::vector<FontStyle> FONT_STYLES = { FontStyle::NORMAL, FontStyle::ITALIC };
constexpr double MAX_COUNT_DOWN = 86400000.0;
} // namespace
#endif
} // namespace Keels::Ace::Framework

extern "C" {
VectorNativeTextTimerShadow FfiTextTimerCreateVectorNativeTextShadow(int64_t size)
{
    LOGI("Create NativeTextShadow Vector");
    return new std::vector<NativeTextTimerShadow>(size);
}

void FfiTextTimerVectorNativeTextShadowSetElement(
    VectorNativeTextTimerShadow vec, int64_t index, NativeTextTimerShadow textShadow)
{
    LOGI("NativeTextShadow Vector Set Element");
    auto actualVec = reinterpret_cast<std::vector<NativeTextTimerShadow>*>(vec);
    (*actualVec)[index] = textShadow;
    LOGI("NativeTextShadow Vector Set Element Success");
}

void FfiTextTimerVectorNativeTextShadowDelete(VectorNativeTextTimerShadow vec)
{
    auto actualVec = reinterpret_cast<std::vector<NativeTextTimerShadow>*>(vec);
    delete actualVec;
}

void FfiOHOSAceFrameworkTextTimerCreate(bool isCountDown, int64_t count, int64_t controllerId)
{
#ifdef TEXTTIMER_SUPPORTED
    auto textTimer = TextTimerModel::GetInstance()->Create();

    TextTimerModel::GetInstance()->SetIsCountDown(isCountDown);
    if (isCountDown) {
        if (count > 0 && count < MAX_COUNT_DOWN) {
            TextTimerModel::GetInstance()->SetInputCount(count);
        } else {
            LOGE("Parameter out of range, use default value.");
        }
    }

    auto controller = FFIData::GetData<NativeTextTimerController>(controllerId);
    if (controller != nullptr) {
        controller->SetController(textTimer);
    } else {
        LOGE("textTimerControllerId is invalid ");
    }
#endif
}

void FfiOHOSAceFrameworkTextTimerSetFormat(const char* value)
{
#ifdef TEXTTIMER_SUPPORTED
    std::string valueString = static_cast<std::string>(value);
    std::regex pattern(
        R"(^([Yy]*[_|\W\s]*[M]*[_|\W\s]*[d]*[_|\W\s]*[D]*[_|\W\s]*[Hh]*[_|\W\s]*[m]*[_|\W\s]*[s]*[_|\W\s]*[S]*)$)");
    if (!std::regex_match(value, pattern)) {
        LOGE("The arg is wrong, because of format matching error.");
        return;
    }
    TextTimerModel::GetInstance()->SetFormat(valueString);
#endif
}

void FfiOHOSAceFrameworkTextTimerSetFontSize(double fontSize, int32_t unit)
{
#ifdef TEXTTIMER_SUPPORTED
    Dimension value(fontSize, static_cast<DimensionUnit>(unit));
    TextTimerModel::GetInstance()->SetFontSize(value);
#endif
}

void FfiOHOSAceFrameworkTextTimerSetFontWeight(const char* fontWeight)
{
#ifdef TEXTTIMER_SUPPORTED
    TextTimerModel::GetInstance()->SetFontWeight(ConvertStrToFontWeight(fontWeight));
#endif
}

void FfiOHOSAceFrameworkTextTimerSetFontColor(uint32_t textColor)
{
#ifdef TEXTTIMER_SUPPORTED
    TextTimerModel::GetInstance()->SetTextColor(Color(textColor));
#endif
}

// added from CJUI6.0
void FfiOHOSAceFrameworkTextTimerResetFontColor()
{
#ifdef TEXTTIMER_SUPPORTED
    auto pipelineContext = Keels::Ace::NG::PipelineContext::GetCurrentContext();
    CHECK_NULL_VOID(pipelineContext);
    // [TODO 6.0] themeScopeId_ needs check in ui_node.cpp
    auto theme = pipelineContext->GetTheme<TextTheme>();
    CHECK_NULL_VOID(theme);
    Color textColor = theme->GetTextStyle().GetTextColor();
    TextTimerModel::GetInstance()->SetTextColor(textColor);
#endif
}

void FfiOHOSAceFrameworkTextTimerSetFontStyle(int32_t fontStyle)
{
#ifdef TEXTTIMER_SUPPORTED
    if (!Utils::CheckParamsValid(fontStyle, FONT_STYLES.size())) {
        LOGE("invalid value for font style");
        return;
    }
    TextTimerModel::GetInstance()->SetItalicFontStyle(FONT_STYLES[fontStyle]);
#endif
}

void FfiOHOSAceFrameworkTextTimerSetFontFamily(const char* fontFamily)
{
#ifdef TEXTTIMER_SUPPORTED
    std::vector<std::string> fontFamilies;
    fontFamilies = ConvertStrToFontFamilies(fontFamily);
    TextTimerModel::GetInstance()->SetFontFamily(fontFamilies);
#endif
}

void FfiOHOSAceFrameworkTextTimerSetTextShadow(VectorStringPtr vecContent)
{
#ifdef TEXTTIMER_SUPPORTED
    auto nativeTextShadowVec = *reinterpret_cast<std::vector<NativeTextTimerShadow>*>(vecContent);

    std::vector<Shadow> shadows(nativeTextShadowVec.size());
    for (size_t i = 0; i < nativeTextShadowVec.size(); i++) {
        Dimension dOffsetX(nativeTextShadowVec[i].offsetX, DimensionUnit::VP);
        Dimension dOffsetY(nativeTextShadowVec[i].offsetY, DimensionUnit::VP);

        shadows[i].SetBlurRadius(nativeTextShadowVec[i].radius);
        shadows[i].SetOffsetX(dOffsetX.Value());
        shadows[i].SetOffsetY(dOffsetY.Value());
        shadows[i].SetColor(Color(nativeTextShadowVec[i].color));
        shadows[i].SetIsFilled(nativeTextShadowVec[i].isFilled);
        shadows[i].SetShadowType(nativeTextShadowVec[i].type == 0 ? ShadowType::COLOR : ShadowType::BLUR);
    }

    TextTimerModel::GetInstance()->SetTextShadow(shadows);
#endif
}

void FfiOHOSAceFrameworkTextTimerSetOnTimer(void (*callback)(int64_t utc, int64_t elapsedTime))
{
#ifdef TEXTTIMER_SUPPORTED
    auto lambda = [lambda = CJLambda::Create(callback)](
                      const long utc, const long elapsedTime) -> void { lambda(utc, elapsedTime); };
    TextTimerModel::GetInstance()->SetOnTimer(lambda);
#endif
}

int64_t FfiOHOSAceFrameworkTextTimerControllerCtor()
{
#ifdef TEXTTIMER_SUPPORTED
    auto controller = FFIData::Create<NativeTextTimerController>();
    if (controller == nullptr) {
        return FFI_ERROR_CODE;
    }
    return controller->GetID();
#endif
}

void FfiOHOSAceFrameworkTextTimerControllerStart(int64_t selfID)
{
#ifdef TEXTTIMER_SUPPORTED
    auto self = FFIData::GetData<NativeTextTimerController>(selfID);
    if (self != nullptr) {
        self->Start();
    } else {
        LOGE("FfiTextArea: invalid textTimerController");
    }
#endif
}

void FfiOHOSAceFrameworkTextTimerControllerPause(int64_t selfID)
{
#ifdef TEXTTIMER_SUPPORTED
    auto self = FFIData::GetData<NativeTextTimerController>(selfID);
    if (self != nullptr) {
        self->Pause();
    } else {
        LOGE("FfiTextArea: invalid textTimerController");
    }
#endif
}

void FfiOHOSAceFrameworkTextTimerControllerReset(int64_t selfID)
{
#ifdef TEXTTIMER_SUPPORTED
    auto self = FFIData::GetData<NativeTextTimerController>(selfID);
    if (self != nullptr) {
        self->Reset();
    } else {
        LOGE("FfiTextArea: invalid textTimerController");
    }
#endif
}
}