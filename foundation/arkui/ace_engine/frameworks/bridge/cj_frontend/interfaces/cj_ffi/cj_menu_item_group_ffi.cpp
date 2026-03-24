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

#include "cj_menu_item_group_ffi.h"
#include "cj_lambda.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/menu/menu_item_group/menu_item_group_view.h"
#include "core/common/container.h"

using namespace Keels::Ace;
using namespace Keels::Ace::Framework;

extern "C" {
void FfiOHOSAceFrameworkMenuItemGroupCreateByString(const char* header, const char* footer)
{
    NG::MenuItemGroupView::Create();
    std::string headerStr = header ? header : "";
    std::string footerStr = footer ? footer : "";
    if (!headerStr.empty()) {
        NG::MenuItemGroupView::SetHeader(headerStr);
    }
    if (!footerStr.empty()) {
        NG::MenuItemGroupView::SetFooter(footerStr);
    }
}

void FfiOHOSAceFrameworkMenuItemGroupCreateByBuilder(void (*header)(), void (*footer)())
{
    NG::MenuItemGroupView::Create();
    if (header) {
        RefPtr<NG::UINode> headerNode;
        auto headerBuilderFunc = CJLambda::Create(header);
        if (headerBuilderFunc) {
            NG::ScopedViewStackProcessor builderViewStackProcessor;
            headerBuilderFunc();
            headerNode = NG::ViewStackProcessor::GetInstance()->Finish();
        }
        if (headerNode) {
            NG::MenuItemGroupView::SetHeader(headerNode);
        }
    }

    if (footer) {
        RefPtr<NG::UINode> footerNode;
        auto footerBuilderFunc = CJLambda::Create(footer);
        if (footerBuilderFunc) {
            NG::ScopedViewStackProcessor builderViewStackProcessor;
            footerBuilderFunc();
            footerNode = NG::ViewStackProcessor::GetInstance()->Finish();
        }
        if (footerNode) {
            NG::MenuItemGroupView::SetFooter(footerNode);
        }
    }
}
}