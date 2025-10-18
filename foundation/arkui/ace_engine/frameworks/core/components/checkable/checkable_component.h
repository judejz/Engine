/*
 * Copyright (c) 2021-2022 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_CHECKABLE_CHECKABLE_COMPONENT_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_CHECKABLE_CHECKABLE_COMPONENT_H

namespace Keels::Ace {

enum class CheckableType {
    RADIO,
    CHECKBOX,
    SWITCH,
    UNKNOWN,
};

enum class CheckableStatus {
    ALL,
    PART,
    NONE,
};

template<class T>
class CheckableValue {
public:
    CheckableValue() = default;
    explicit CheckableValue(T value) : value_(value) {}
    virtual ~CheckableValue() = default;

    T GetValue() const
    {
        return value_;
    }

    void SetValue(T value)
    {
        value_ = value;
        hasValue_ = true;
    }

    bool HasValue() const
    {
        return hasValue_;
    }

private:
    T value_;
    bool hasValue_ = false;
};

class ACE_EXPORT CheckboxGroupResult : public BaseEventInfo {
    DECLARE_RELATIONSHIP_OF_CLASSES(CheckboxGroupResult, BaseEventInfo);

public:
    CheckboxGroupResult(const std::vector<std::string>& vec, int32_t status)
        : BaseEventInfo("CheckboxGroupResult"), status_(status)
    {
        for (int i = 0; i < static_cast<int32_t>(vec.size()); ++i) {
            nameVector_.push_back(vec[i]);
        }
    }

    ~CheckboxGroupResult() = default;

    const std::vector<std::string>& GetNameList() const
    {
        return nameVector_;
    }

    int32_t GetStatus() const
    {
        return status_;
    }

private:
    std::vector<std::string> nameVector_;
    int32_t status_ = 0;
};

} // namespace Keels::Ace

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_CHECKABLE_CHECKABLE_COMPONENT_H
