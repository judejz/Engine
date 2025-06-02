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

#include "core/animation/animation_util.h"

#include "bridge/common/dom/dom_node.h"
#include "bridge/common/utils/utils.h"

namespace OHOS::Ace {
namespace {
constexpr int PARAMS_NUM = 4;
constexpr int INITIAL_VELOCITY = 0;
constexpr int DAMPING = 1;
constexpr int STIFFNESS = 2;
constexpr int MASS = 3;
template<class T>
T ParseFunctionValue(const std::string& line, const std::string& key, std::function<T(const std::string&)> parser)
{
    std::vector<std::string> strs;
    StringUtils::SplitStr(line, " ", strs, true);
    for (const auto& str : strs) {
        if (str.empty()) {
            continue;
        }
        auto leftIndex = str.find('(');
        auto rightIndex = str.find(')');
        if (leftIndex == std::string::npos || rightIndex == std::string::npos) {
            continue;
        }
        if (leftIndex + 1 >= rightIndex) {
            continue;
        }
        if (str.substr(0, leftIndex) != key) {
            continue;
        }

        auto valueStr = str.substr(leftIndex + 1, rightIndex - leftIndex - 1);
        return parser(valueStr);
    }
    return T {};
}

std::string GetTransformTypeValue(const std::unique_ptr<JsonValue>& transformJson)
{
    if (transformJson->IsNull()) {
        LOGE("transformJson is null");
        return "";
    }
    std::string jsonValue = transformJson->GetString();
    if (jsonValue.empty()) {
        double jsonDouble = transformJson->GetDouble();
        return std::to_string(jsonDouble);
    }
    return jsonValue;
}

std::string GetTransformType(const std::unique_ptr<JsonValue>& transformJson)
{
    if (transformJson->IsNull()) {
        LOGE("transformJson is null");
        return "";
    }
    return transformJson->GetKey();
}

} // namespace

AnimationOption AnimationUtil::CreateKeyboardAnimationOption(
    const KeyboardAnimationConfig& config, float keyboardHeight)
{
    static const LinearMapNode<RefPtr<Curve>> curveMap[] = {
        { "ease", Curves::EASE },
        { "easeIn", Curves::EASE_IN },
        { "easeInOut", Curves::EASE_IN_OUT },
        { "easeOut", Curves::EASE_OUT },
        { "default", Curves::EASE_IN_OUT },
        { "linear", Curves::LINEAR },
        { "spring", AceType::MakeRefPtr<ResponsiveSpringMotion>(ResponsiveSpringMotion::DEFAULT_SPRING_MOTION_RESPONSE,
                        ResponsiveSpringMotion::DEFAULT_SPRING_MOTION_DAMPING_RATIO,
                        ResponsiveSpringMotion::DEFAULT_SPRING_MOTION_BLEND_DURATION) },
        { "interactiveSpring", AceType::MakeRefPtr<ResponsiveSpringMotion>(
                                   ResponsiveSpringMotion::DEFAULT_RESPONSIVE_SPRING_MOTION_RESPONSE,
                                   ResponsiveSpringMotion::DEFAULT_RESPONSIVE_SPRING_MOTION_DAMPING_RATIO,
                                   ResponsiveSpringMotion::DEFAULT_RESPONSIVE_SPRING_MOTION_BLEND_DURATION) },
    };

    AnimationOption option;
    auto curveConfig = NearZero(keyboardHeight) ? config.curveOut_ : config.curveIn_;
    option.SetDuration(curveConfig.duration_);
    RefPtr<Curve> curve;
    if (curveConfig.curveType_ == "cubic" && curveConfig.curveParams_.size() == PARAMS_NUM) {
        // cubic curve needs 4 params
        curve = AceType::MakeRefPtr<CubicCurve>(
            curveConfig.curveParams_[INITIAL_VELOCITY], curveConfig.curveParams_[DAMPING],
            curveConfig.curveParams_[STIFFNESS], curveConfig.curveParams_[MASS]);
    } else if (curveConfig.curveType_ == "interpolatingSpring" && curveConfig.curveParams_.size() == PARAMS_NUM) {
        // interpolatingSpring needs 4 params
        curve = AceType::MakeRefPtr<InterpolatingSpring>(
            curveConfig.curveParams_[INITIAL_VELOCITY], curveConfig.curveParams_[DAMPING],
            curveConfig.curveParams_[STIFFNESS], curveConfig.curveParams_[MASS]);
    } else {
        auto index = BinarySearchFindIndex(curveMap, ArraySize(curveMap), curveConfig.curveType_.c_str());
        curve = index < 0 ? nullptr : curveMap[index].value;
    }
    option.SetCurve(curve);
    return option;
}

template<class T>
void AnimationUtil::AddAnimatable(const T& value, double time, AnimatableType type)
{
    auto animatable = AceType::MakeRefPtr<AnimatableData<T>>(value);
    animatable->SetTimePoint(time);
    auto it = propAnimationMap_.find(type);
    if (it == propAnimationMap_.end()) {
        auto animation = AceType::MakeRefPtr<PropertyAnimation>(type);
        animation->AddAnimatable(animatable);
        propAnimationMap_.emplace(type, animation);
        return;
    }
    it->second->AddAnimatable(animatable);
}

RefPtr<ThemeConstants> AnimationUtil::GetThemeConstants() const
{
    return themeConstants_;
}

Color AnimationUtil::ParseColor(const std::string& value, uint32_t maskAlpha) const
{
    auto&& noRefFunc = [&value, maskAlpha = maskAlpha]() { return Color::FromString(value, maskAlpha); };
    auto&& idRefFunc = [constants = themeConstants_](uint32_t refId) { return constants->GetColor(refId); };
    if (!themeConstants_) {
        noRefFunc();
    }
    return ParseThemeReference<Color>(value, noRefFunc, idRefFunc, Color::TRANSPARENT);
}

double AnimationUtil::ParseDouble(const std::string& value) const
{
    auto&& noRefFunc = [&value]() { return StringUtils::StringToDouble(value); };
    auto&& idRefFunc = [constants = themeConstants_](uint32_t refId) { return constants->GetDouble(refId); };
    if (!themeConstants_) {
        noRefFunc();
    }
    return ParseThemeReference<double>(value, noRefFunc, idRefFunc, 0.0);
}

Dimension AnimationUtil::ParseDimension(const std::string& value) const
{
    auto&& noRefFunc = [&value]() { return StringUtils::StringToDimension(value); };
    auto&& idRefFunc = [constants = themeConstants_](uint32_t refId) { return constants->GetDimension(refId); };
    if (!themeConstants_) {
        noRefFunc();
    }
    return ParseThemeReference<Dimension>(value, noRefFunc, idRefFunc, Dimension());
}

} // namespace OHOS::Ace
