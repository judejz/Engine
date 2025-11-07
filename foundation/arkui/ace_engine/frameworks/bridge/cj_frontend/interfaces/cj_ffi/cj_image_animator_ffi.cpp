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

#include "bridge/cj_frontend/interfaces/cj_ffi/cj_image_animator_ffi.h"

#include "cj_lambda.h"
// #include "bridge/cj_frontend/interfaces/cj_ffi/utils.h"
// #include "core/common/container.h"
#ifdef IMAGE_ANIMATOR_SUPPORTED
#include "core/components_ng/pattern/image_animator/image_animator_model.h"
#endif

using namespace Keels::Ace;
using namespace Keels::Ace::Framework;

// clang-format off
IF_IMAGE_ANIMATOR_SUPPORTED(
    namespace {

    const std::vector<Animator::Status> ANIMATOR_STATUS = { Animator::Status::IDLE, Animator::Status::RUNNING,
        Animator::Status::PAUSED, Animator::Status::STOPPED };
    const std::vector<FillMode> FILL_MODES = { FillMode::NONE, FillMode::FORWARDS, FillMode::BACKWARDS, FillMode::BOTH };

    void ParseImages(const FfiImage& ffiImages, ImageProperties& imageProperties)
    {
        imageProperties.src = ffiImages.src;
        imageProperties.duration = ffiImages.duration;

        Dimension widthDime(ffiImages.width, static_cast<DimensionUnit>(ffiImages.widthUnit));
        Dimension heightDime(ffiImages.height, static_cast<DimensionUnit>(ffiImages.heightUnit));
        Dimension topDime(ffiImages.top, static_cast<DimensionUnit>(ffiImages.topUnit));
        Dimension leftDime(ffiImages.left, static_cast<DimensionUnit>(ffiImages.leftUnit));

        imageProperties.width = widthDime;
        imageProperties.height = heightDime;
        imageProperties.top = topDime;
        imageProperties.left = leftDime;
    }

    } // namespace
)
// clang-format on

extern "C" {
void FfiOHOSAceFrameworkImageAnimatorCreate()
{
    // clang-format off
    IF_IMAGE_ANIMATOR_SUPPORTED(
        ImageAnimatorModel::GetInstance()->Create();
    )
    // clang-format on
}

void FfiOHOSAceFrameworkImageAnimatorSetImages(VectorFfiImageHandle vecContent)
{
    // clang-format off
    IF_IMAGE_ANIMATOR_SUPPORTED(
        auto imagesVec = *reinterpret_cast<std::vector<FfiImage>*>(vecContent);
        std::vector<ImageProperties> images;
        for (size_t i = 0; i < imagesVec.size(); ++i) {
            ImageProperties imageProperties;
            ParseImages(imagesVec[i], imageProperties);
            images.push_back(imageProperties);
        }
        ImageAnimatorModel::GetInstance()->SetImages(std::move(images));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkImageAnimatorSetState(int32_t state)
{
    // clang-format off
    IF_IMAGE_ANIMATOR_SUPPORTED(
        if (!Utils::CheckParamsValid(state, ANIMATOR_STATUS.size())) {
            LOGE("invalid value for animator state");
            return;
        }
        ImageAnimatorModel::GetInstance()->SetState(static_cast<int32_t>(ANIMATOR_STATUS[state]));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkImageAnimatorSetDuration(int32_t duration)
{
    // clang-format off
    IF_IMAGE_ANIMATOR_SUPPORTED(
        ImageAnimatorModel::GetInstance()->SetDuration(duration);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkImageAnimatorSetReverse(bool isReverse)
{
    // clang-format off
    IF_IMAGE_ANIMATOR_SUPPORTED(
        ImageAnimatorModel::GetInstance()->SetIsReverse(isReverse);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkImageAnimatorSetFixedSize(bool fixedSize)
{
    // clang-format off
    IF_IMAGE_ANIMATOR_SUPPORTED(
        ImageAnimatorModel::GetInstance()->SetFixedSize(fixedSize);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkImageAnimatorSetPreDecode(int32_t preDecode)
{
    // clang-format off
    IF_IMAGE_ANIMATOR_SUPPORTED(
        ImageAnimatorModel::GetInstance()->SetPreDecode(preDecode);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkImageAnimatorSetFillMode(int32_t mode)
{
    // clang-format off
    IF_IMAGE_ANIMATOR_SUPPORTED(
        if (!Utils::CheckParamsValid(mode, FILL_MODES.size())) {
            LOGE("invalid value for animator fillMode");
            return;
        }
        ImageAnimatorModel::GetInstance()->SetFillMode(static_cast<int32_t>(FILL_MODES[mode]));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkImageAnimatorSetIterations(int32_t iteration)
{
    // clang-format off
    IF_IMAGE_ANIMATOR_SUPPORTED(
        ImageAnimatorModel::GetInstance()->SetIteration(iteration);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkImageAnimatorOnStart(void (*callback)())
{
    // clang-format off
    IF_IMAGE_ANIMATOR_SUPPORTED(
        ImageAnimatorModel::GetInstance()->SetOnStart(CJLambda::Create(callback));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkImageAnimatorOnPause(void (*callback)())
{
    // clang-format off
    IF_IMAGE_ANIMATOR_SUPPORTED(
        ImageAnimatorModel::GetInstance()->SetOnPause(CJLambda::Create(callback));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkImageAnimatorOnRepeat(void (*callback)())
{
    // clang-format off
    IF_IMAGE_ANIMATOR_SUPPORTED(
        ImageAnimatorModel::GetInstance()->SetOnRepeat(CJLambda::Create(callback));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkImageAnimatorOnCancel(void (*callback)())
{
    // clang-format off
    IF_IMAGE_ANIMATOR_SUPPORTED(
        ImageAnimatorModel::GetInstance()->SetOnCancel(CJLambda::Create(callback));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkImageAnimatorOnFinish(void (*callback)())
{
    // clang-format off
    IF_IMAGE_ANIMATOR_SUPPORTED(
        ImageAnimatorModel::GetInstance()->SetOnFinish(CJLambda::Create(callback));
    )
    // clang-format on
}

VectorFfiImageHandle FfiCJCreateVectorFfiImage(int64_t size)
{
    // clang-format off
    IF_IMAGE_ANIMATOR_SUPPORTED(
        LOGE("Create FfiImage Vector");
        return new std::vector<FfiImage>(size);
    )
    // clang-format on
}

void FfiCJVectorFfiImageSetElement(VectorFfiImageHandle vec, int64_t index, FfiImage image)
{
    // clang-format off
    IF_IMAGE_ANIMATOR_SUPPORTED(
        LOGI("FfiImage Vector Set Element");
        auto actualVec = reinterpret_cast<std::vector<FfiImage>*>(vec);
        (*actualVec)[index] = image;
        LOGI("FfiImage Vector Set Element Success");
    )
    // clang-format on
}

void FfiCJVectorFfiImageDelete(VectorFfiImageHandle vec)
{
    // clang-format off
    IF_IMAGE_ANIMATOR_SUPPORTED(
        auto actualVec = reinterpret_cast<std::vector<FfiImage>*>(vec);
        delete actualVec;
    )
    // clang-format on
}
}
