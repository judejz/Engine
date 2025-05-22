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
#include "view_abstract.h"

#include <regex>

#include "cj_lambda.h"

#include "base/geometry/animatable_dimension.h"
#include "base/json/json_util.h"
#include "base/memory/referenced.h"
#include "bridge/common/utils/utils.h"
#include "bridge/declarative_frontend/view_stack_processor.h"
#include "core/common/ace_application_info.h"
#include "core/common/container.h"
#include "core/components/box/box_component_helper.h"
#include "core/components/common/layout/align_declaration.h"
#include "core/components/common/layout/position_param.h"
#include "core/components/common/properties/motion_path_option.h"
#include "core/components/display/display_component.h"
#include "core/components/option/option_component.h"
#include "core/components/split_container/column_split_component.h"
#include "core/components/split_container/row_split_component.h"
#include "core/components/split_container/split_container_component.h"
#include "core/components/text/text_component.h"
#include "core/components/theme/theme_manager.h"
#include "core/components_ng/base/view_abstract.h"
#include "core/components_ng/base/view_abstract_model.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_v2/extensions/events/on_area_change_extension.h"
#include "core/gestures/long_press_gesture.h"

namespace OHOS::Ace::Framework {
RefPtr<ThemeConstants> ViewAbstract::GetThemeConstants()
{
    auto currentObj = Container::Current();
    if (!currentObj) {
        LOGW("container is null");
        return nullptr;
    }
    auto pipelineContext = currentObj->GetPipelineContext();
    if (!pipelineContext) {
        LOGE("pipeline context is null!");
        return nullptr;
    }
    auto themeManager = pipelineContext->GetThemeManager();
    if (!themeManager) {
        LOGE("theme manager is null!");
        return nullptr;
    }
    return themeManager->GetThemeConstants();
}

void ViewAbstract::CjEnabled(bool enabled)
{
    ViewAbstractModel::GetInstance()->SetEnabled(enabled);
}

void ViewAbstract::ParseOnCreateMenu(CjOnCreateMenu& cjOnCreateMenu, NG::OnCreateMenuCallback& onCreateMenuCallback)
{
    WeakPtr<NG::FrameNode> frameNode = AceType::WeakClaim(NG::ViewStackProcessor::GetInstance()->GetMainFrameNode());
    auto cjCallback = [func = CJLambda::Create(cjOnCreateMenu), node = frameNode, instanceId = Container::CurrentId()](
                          const std::vector<NG::MenuItemParam>& systemMenuItems) -> std::vector<NG::MenuOptionsParam> {
        ContainerScope scope(instanceId);
        auto pipelineContext = PipelineContext::GetCurrentContext();
        std::vector<NG::MenuOptionsParam> menuParams;
        CHECK_NULL_RETURN(pipelineContext, menuParams);
        pipelineContext->UpdateCurrentActiveNode(node);
        auto cjMenuItems = new std::vector<FfiTextMenuItem>(systemMenuItems.size());
        for (size_t i = 0; i < systemMenuItems.size(); i++) {
            FfiTextMenuItem item;
            auto content = systemMenuItems[i].menuOptionsParam.content;
            auto icon = systemMenuItems[i].menuOptionsParam.icon;
            item.content = content.has_value() ? Utils::MallocCString(content.value()) : Utils::MallocCString("");
            item.icon = icon.has_value() ? Utils::MallocCString(icon.value()) : Utils::MallocCString("");
            item.id = Utils::MallocCString(systemMenuItems[i].menuOptionsParam.id);
            (*cjMenuItems)[i] = item;
        }
        auto vectorResult = func(cjMenuItems);
        auto menuItemsArray = reinterpret_cast<std::vector<FfiTextMenuItem>*>(vectorResult);
        for (size_t i = 0; i < menuItemsArray->size(); i++) {
            auto ffiMenuItem = (*menuItemsArray)[i];
            NG::MenuOptionsParam menuOptionsParam;
            menuOptionsParam.content =
                ffiMenuItem.content.value ? std::make_optional(ffiMenuItem.content.value) : std::nullopt;
            menuOptionsParam.icon = ffiMenuItem.icon.value ? std::make_optional(ffiMenuItem.icon.value) : std::nullopt;
            menuOptionsParam.id = ffiMenuItem.id.value;
            menuParams.emplace_back(menuOptionsParam);
        }
        delete menuItemsArray;
        return menuParams;
    };
    onCreateMenuCallback = cjCallback;
}

void ViewAbstract::ParseOnMenuItemClick(
    CjOnMenuItemClick& cjOnMenuItemClick, NG::OnMenuItemClickCallback& onMenuItemClick)
{
    WeakPtr<NG::FrameNode> frameNode = AceType::WeakClaim(NG::ViewStackProcessor::GetInstance()->GetMainFrameNode());
    auto cjCallback = [func = CJLambda::Create(cjOnMenuItemClick), node = frameNode,
                          instanceId = Container::CurrentId()](NG::MenuItemParam menuOptionsParam) -> bool {
        ContainerScope scope(instanceId);
        auto pipelineContext = PipelineContext::GetCurrentContext();
        CHECK_NULL_RETURN(pipelineContext, false);
        pipelineContext->UpdateCurrentActiveNode(node);
        auto content = menuOptionsParam.menuOptionsParam.content;
        auto icon = menuOptionsParam.menuOptionsParam.icon;
        FfiTextMenuItem ffiTextMenuItem;
        ffiTextMenuItem.content =
            content.has_value() ? Utils::MallocCString(content.value()) : Utils::MallocCString("");
        ffiTextMenuItem.icon = icon.has_value() ? Utils::MallocCString(icon.value()) : Utils::MallocCString("");
        ffiTextMenuItem.id = Utils::MallocCString(menuOptionsParam.menuOptionsParam.id);
        return func(ffiTextMenuItem, menuOptionsParam.start, menuOptionsParam.end);
    };
    onMenuItemClick = cjCallback;
}

bool ViewAbstract::ParseEditMenuOptions(CjOnCreateMenu& cjOnCreateMenu, CjOnMenuItemClick& cjOnMenuItemClick,
    NG::OnCreateMenuCallback& onCreateMenuCallback, NG::OnMenuItemClickCallback& onMenuItemClick)
{
    ParseOnCreateMenu(cjOnCreateMenu, onCreateMenuCallback);
    ParseOnMenuItemClick(cjOnMenuItemClick, onMenuItemClick);
    return true;
}

} // namespace OHOS::Ace::Framework
