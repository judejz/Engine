/*
 * Copyright (c) 2022-2023 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERNS_SEARCH_SEARCH_MODEL_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERNS_SEARCH_SEARCH_MODEL_H

#include <mutex>

#include "core/components_ng/pattern/search/search_event_hub.h"
#include "core/components_ng/pattern/search/search_node.h"
#include "core/components_ng/pattern/text_field/text_field_controller.h"

namespace Keels::Ace {

class ACE_FORCE_EXPORT SearchModel {
public:
    static SearchModel* GetInstance();
    virtual ~SearchModel() = default;

    virtual RefPtr<TextFieldControllerBase> Create(const std::optional<std::string>& value,
        const std::optional<std::string>& placeholder, const std::optional<std::string>& icon) = 0;
    virtual void RequestKeyboardOnFocus(bool needToRequest) = 0;
    virtual void SetSearchButton(const std::string& text) = 0;
    virtual void SetCaretWidth(const Dimension& value) = 0;
    virtual void SetCaretColor(const Color& color) = 0;
    virtual void SetSearchIconSize(const Dimension& value) = 0;
    virtual void SetSearchIconColor(const Color& color) = 0;
    virtual void SetSearchSrcPath(const std::string& src, const std::string& bundleName, const std::string& moduleName) = 0;
    virtual void SetSearchSymbolIcon(std::function<void(WeakPtr<NG::FrameNode>)> iconSymbol) = 0;
    virtual void SetSearchDefaultIcon() = 0;
    virtual void SetSearchImageIcon(NG::IconOptions& iconOptions) = 0;
    virtual void SetCancelSymbolIcon(std::function<void(WeakPtr<NG::FrameNode>)> iconSymbol) = 0;
    virtual void SetCancelDefaultIcon() = 0;
    virtual void SetCancelImageIcon(NG::IconOptions& iconOptions) = 0;
    virtual void SetRightIconSrcPath(const std::string& src) = 0;
    virtual void SetCancelButtonStyle(CancelButtonStyle cancelButtonStyle) = 0;
    virtual void SetCancelIconSize(const Dimension& value) = 0;
    virtual void SetCancelIconColor(const Color& color) = 0;
    virtual void SetSearchButtonFontSize(const Dimension& value) = 0;
    virtual void SetSearchButtonFontColor(const Color& color) = 0;
    virtual void SetPlaceholderColor(const Color& color) = 0;
    virtual void SetPlaceholderFont(const Font& font) = 0;
    virtual void SetTextFont(const Font& font) = 0;
    virtual void SetTextColor(const Color& color) = 0;
    virtual void SetTextAlign(const TextAlign& textAlign) = 0;
    virtual void SetCopyOption(const CopyOptions& copyOptions) = 0;
    virtual void SetHeight(const Dimension& height) = 0;
    virtual void SetBackBorder() {}
    virtual void SetOnSubmit(std::function<void(const std::string&)>&& onSubmit) = 0;
    virtual void SetOnChange(std::function<void(const std::string&, PreviewText&)>&& onChange) = 0;
    virtual void SetOnTextSelectionChange(std::function<void(int32_t, int32_t)>&& func) = 0;
    virtual void SetOnScroll(std::function<void(float, float)>&& func) = 0;
    virtual void SetOnCopy(std::function<void(const std::string&)>&& func) = 0;
    virtual void SetOnCut(std::function<void(const std::string&)>&& func) = 0;
    virtual void SetOnPaste(std::function<void(const std::string&)>&& func) = 0;
    virtual void SetOnPasteWithEvent(std::function<void(const std::string&, NG::TextCommonEvent&)>&& func) = 0;
    virtual void SetOnWillInsertValueEvent(std::function<bool(const InsertValueInfo&)>&& func) = 0;
    virtual void SetOnDidInsertValueEvent(std::function<void(const InsertValueInfo&)>&& func) = 0;
    virtual void SetOnWillDeleteEvent(std::function<bool(const DeleteValueInfo&)>&& func) = 0;
    virtual void SetOnDidDeleteEvent(std::function<void(const DeleteValueInfo&)>&& func) = 0;
    virtual void SetOnChangeEvent(std::function<void(const std::string&)>&& onChangeEvent) = 0;
    virtual void SetSelectionMenuHidden(bool selectionMenuHidden) = 0;
    virtual void SetLetterSpacing(const Dimension& value) = 0;
    virtual void SetLineHeight(const Dimension& value) = 0;
    virtual void SetAdaptMinFontSize(const Dimension& value) = 0;
    virtual void SetAdaptMaxFontSize(const Dimension& value) = 0;
    virtual void SetTextDecoration(Ace::TextDecoration value) = 0;
    virtual void SetTextDecorationColor(const Color& value) = 0;
    virtual void SetTextDecorationStyle(Ace::TextDecorationStyle value) = 0;
    virtual void SetCustomKeyboard(const std::function<void()>&& buildFunc, bool supportAvoidance = false) = 0;
    virtual void SetSearchEnterKeyType(TextInputAction value) = 0;
    virtual void SetMaxLength(uint32_t value) = 0;
    virtual void ResetMaxLength() = 0;
    virtual void SetFontFeature(const std::list<std::pair<std::string, int32_t>>& value) = 0;
    virtual void SetType(TextInputType value) = 0;
    virtual void SetDragPreviewOptions(const NG::DragPreviewOption option) = 0;
    virtual void SetSelectedBackgroundColor(const Color& value) = 0;

    virtual void SetInputFilter(const std::string& value, const std::function<void(const std::string&)>& onError) = 0;
    virtual void SetOnEditChanged(std::function<void(bool)>&& func) = 0;
    virtual void SetTextIndent(const Dimension& value) = 0;
    virtual void SetSelectionMenuOptions(
        const NG::OnCreateMenuCallback&& onCreateMenuCallback, const NG::OnMenuItemClickCallback&& onMenuItemClick) = 0;
    virtual void SetEnablePreviewText(bool enablePreviewText) = 0;

private:
    static std::unique_ptr<SearchModel> instance_;
    static std::mutex mutex_;
};

} // namespace Keels::Ace

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERNS_SEARCH_SEARCH_MODEL_H
