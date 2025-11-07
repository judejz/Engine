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

#include "cj_side_bar_container_ffi.h"

#include "base/geometry/dimension.h"
#include "cj_lambda.h"
#include "bridge/cj_frontend/interfaces/cj_ffi/utils.h"
#include "core/components_ng/base/view_abstract.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/components_support.h"
#ifdef SIDEBAR_SUPPORTED
#include "core/components_ng/pattern/side_bar/side_bar_container_model.h"
#endif

using namespace Keels::Ace;
using namespace Keels::Ace::Framework;

// clang-format off
IF_SIDEBAR_SUPPORTED(
    namespace {
    constexpr Dimension DEFAULT_CONTROL_BUTTON_WIDTH = 32.0_vp;
    constexpr Dimension DEFAULT_CONTROL_BUTTON_HEIGHT = 32.0_vp;
    constexpr Dimension DEFAULT_SIDE_BAR_WIDTH = 200.0_vp;
    constexpr Dimension DEFAULT_MIN_SIDE_BAR_WIDTH = 200.0_vp;
    constexpr Dimension DEFAULT_MAX_SIDE_BAR_WIDTH = 280.0_vp;

    enum class CJWidthType : uint32_t {
        SIDEBAR_WIDTH = 0,
        MIN_SIDEBAR_WIDTH,
        MAX_SIDEBAR_WIDTH,
    };

    const std::vector<SideBarContainerType> SIDE_BAR_TYPE = { SideBarContainerType::EMBED, SideBarContainerType::OVERLAY };
    const std::vector<SideBarPosition> SIDE_BAR_POSITION = { SideBarPosition::START, SideBarPosition::END };

    void ParseAndSetWidth(Dimension dimension, CJWidthType widthType)
    {
        switch (widthType) {
            case CJWidthType::SIDEBAR_WIDTH:
                SideBarContainerModel::GetInstance()->SetSideBarWidth(
                    dimension.IsNonNegative() ? dimension : DEFAULT_SIDE_BAR_WIDTH);
                break;
            case CJWidthType::MIN_SIDEBAR_WIDTH:
                SideBarContainerModel::GetInstance()->SetMinSideBarWidth(
                    dimension.IsNonNegative() ? dimension : DEFAULT_MIN_SIDE_BAR_WIDTH);
                break;
            case CJWidthType::MAX_SIDEBAR_WIDTH:
                SideBarContainerModel::GetInstance()->SetMaxSideBarWidth(
                    dimension.IsNonNegative() ? dimension : DEFAULT_MAX_SIDE_BAR_WIDTH);
                break;
            default:
                break;
        }
    }
    } // namespace
)
// clang-format on

extern "C" {
void FfiOHOSAceFrameworkSideBarCreate(int32_t type)
{
    // clang-format off
    IF_SIDEBAR_SUPPORTED(
        if (!Utils::CheckParamsValid(type, SIDE_BAR_TYPE.size())) {
            LOGE("invalid value for sidebar type");
            return;
        }
        SideBarContainerModel::GetInstance()->Create();
        SideBarContainerType style = static_cast<SideBarContainerType>(type);
        SideBarContainerModel::GetInstance()->SetSideBarContainerType(style);
    )
    // clang-format on
}
void FfiOHOSAceFrameworkSideBarShowSideBar(bool isShow)
{
    // clang-format off
    IF_SIDEBAR_SUPPORTED(
        SideBarContainerModel::GetInstance()->SetShowSideBar(isShow);
    )
    // clang-format on
}
void FfiOHOSAceFrameworkSideBarControlButton(CJSideBarButtonStyle style)
{
    // clang-format off
    IF_SIDEBAR_SUPPORTED(
        auto controlButtonWidth = Dimension(style.width, DimensionUnit::VP);
        if (LessNotEqual(controlButtonWidth.Value(), 0.0)) {
            controlButtonWidth = DEFAULT_CONTROL_BUTTON_WIDTH;
        }
        SideBarContainerModel::GetInstance()->SetControlButtonWidth(controlButtonWidth);

        auto controlButtonHeight = Dimension(style.height, DimensionUnit::VP);
        if (LessNotEqual(controlButtonHeight.Value(), 0.0)) {
            controlButtonHeight = DEFAULT_CONTROL_BUTTON_HEIGHT;
        }
        SideBarContainerModel::GetInstance()->SetControlButtonHeight(controlButtonHeight);
        SideBarContainerModel::GetInstance()->SetControlButtonLeft(Dimension(style.left, DimensionUnit::VP));
        SideBarContainerModel::GetInstance()->SetControlButtonTop(Dimension(style.top, DimensionUnit::VP));

        auto iconsInfo = style.icons;
        if (iconsInfo.shown) {
            SideBarContainerModel::GetInstance()->SetControlButtonShowIconInfo(iconsInfo.shown, false, nullptr);
        }
        if (iconsInfo.hidden) {
            SideBarContainerModel::GetInstance()->SetControlButtonHiddenIconInfo(iconsInfo.hidden, false, nullptr);
        }
        if (iconsInfo.switching) {
            SideBarContainerModel::GetInstance()->SetControlButtonSwitchingIconInfo(iconsInfo.switching, false, nullptr);
        }
    )
    // clang-format on
}
void FfiOHOSAceFrameworkSideBarShowControlButton(bool isShow)
{
    // clang-format off
    IF_SIDEBAR_SUPPORTED(
        SideBarContainerModel::GetInstance()->SetShowControlButton(isShow);
    )
    // clang-format on
}
void FfiOHOSAceFrameworkSideBarOnChange(void (*callback)(bool isShow))
{
    // clang-format off
    IF_SIDEBAR_SUPPORTED(
        auto onChange = [ffiCallback = CJLambda::Create(callback)](bool isShow) { ffiCallback(isShow); };
        SideBarContainerModel::GetInstance()->SetOnChange(std::move(onChange));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkSideBarSideBarWidth(double width, int32_t unit)
{
    // clang-format off
    IF_SIDEBAR_SUPPORTED(
        ParseAndSetWidth(Dimension(width, static_cast<DimensionUnit>(unit)), CJWidthType::SIDEBAR_WIDTH);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkSideBarMinSideBarWidth(double width, int32_t unit)
{
    // clang-format off
    IF_SIDEBAR_SUPPORTED(
        ParseAndSetWidth(Dimension(width, static_cast<DimensionUnit>(unit)), CJWidthType::MIN_SIDEBAR_WIDTH);
    )
    // clang-format on
}
void FfiOHOSAceFrameworkSideBarMaxSideBarWidth(double width, int32_t unit)
{
    // clang-format off
    IF_SIDEBAR_SUPPORTED(
        ParseAndSetWidth(Dimension(width, static_cast<DimensionUnit>(unit)), CJWidthType::MAX_SIDEBAR_WIDTH);
    )
    // clang-format on
}
void FfiOHOSAceFrameworkSideBarAutoHide(bool autoHide)
{
    // clang-format off
    IF_SIDEBAR_SUPPORTED(
        SideBarContainerModel::GetInstance()->SetAutoHide(autoHide);
    )
    // clang-format on
}
void FfiOHOSAceFrameworkSideBarSideBarPosition(int32_t position)
{
    // clang-format off
    IF_SIDEBAR_SUPPORTED(
        if (!Utils::CheckParamsValid(position, SIDE_BAR_POSITION.size())) {
            LOGE("invalid value for sidebar position");
            return;
        }
        SideBarPosition sideBarPosition = static_cast<SideBarPosition>(position);
        SideBarContainerModel::GetInstance()->SetSideBarPosition(sideBarPosition);
    )
    // clang-format on
}
void FfiOHOSAceFrameworkSideBarPop()
{
    // clang-format off
    IF_SIDEBAR_SUPPORTED(
        NG::ViewStackProcessor::GetInstance()->PopContainer();
    )
    // clang-format on
}
}
