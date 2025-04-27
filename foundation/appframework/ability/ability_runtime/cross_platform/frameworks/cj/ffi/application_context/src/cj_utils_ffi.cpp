// /*
//  * Copyright (c) 2024 Huawei Device Co., Ltd.
//  * Licensed under the Apache License, Version 2.0 (the "License");
//  * you may not use this file except in compliance with the License.
//  * You may obtain a copy of the License at
//  *
//  *     http://www.apache.org/licenses/LICENSE-2.0
//  *
//  * Unless required by applicable law or agreed to in writing, software
//  * distributed under the License is distributed on an "AS IS" BASIS,
//  * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
//  * See the License for the specific language governing permissions and
//  * limitations under the License.
//  *
//  */

// #include "cj_utils_ffi.h"

// #include "securec.h"
// // #include "hilog_tag_wrapper.h"

// char* CreateCStringFromString(const std::string& source)
// {
//     if (source.size() == 0) {
//         return nullptr;
//     }
//     size_t length = source.size() + 1;
//     auto res = static_cast<char*>(malloc(length));
//     if (res == nullptr) {
//         // TAG_LOGE(AAFwkTag::DEFAULT, "null res");
//         return nullptr;
//     }
//     if (strcpy_s(res, length, source.c_str()) != 0) {
//         free(res);
//         // TAG_LOGE(AAFwkTag::DEFAULT, "Strcpy failed");
//         return nullptr;
//     }
//     return res;
// }

// char** VectorToCArrString(const std::vector<std::string>& vec)
// {
//     if (vec.size() == 0) {
//         return nullptr;
//     }
//     char** result = static_cast<char**>(malloc(sizeof(char*) * vec.size()));
//     if (result = nullptr) {
//         return nullptr;
//     }
//     for (size_t i = 0; i < vec.size(); i++) {
//         result[i] = CreateCStringFromString(vec[i]);
//     }
//     return result;
// }

// int32_t ConvertColorMode(std::string colormode)
// {
//     auto resolution = -1;
//     static const std::vector<std::pair<std::string, int32_t>> resolutions = {
//         { "dark", 0 },
//         { "light", 1 },
//     };
//     for (const auto& [tempColorMode, value] : resolutions) {
//         if (tempColorMode == colormode) {
//             resolution = value;
//             break;
//         }
//     }
//     return resolution;
// }
// // TODO
// int32_t ConvertDirection(std::string direction)
// {
//     auto resolution = -1;
//     static const std::vector<std::pair<std::string, int32_t>> resolutions = {
//         { "vertical", 0 },
//         { "horizontal", 1 },
//     };
//     for (const auto& [tempDirection, value] : resolutions) {
//         if (tempDirection == direction) {
//             resolution = value;
//             break;
//         }
//     }
//     return resolution;
// }

// int32_t ConvertDensity(std::string density)
// {
//     auto resolution = -1;
//     static const std::vector<std::pair<std::string, int32_t>> resolutions = {
//         { "sdpi", 120 },
//         { "mdpi", 160 },
//         { "ldpi", 240 },
//         { "xldpi", 320 },
//         { "xxldpi", 480 },
//         { "xxxldpi", 640 },
//     };
//     for (const auto& [tempDensity, value] : resolutions) {
//         if (tempDensity == density) {
//             resolution = value;
//             break;
//         }
//     }
//     return resolution;
// }

// // int32_t ConvertDisplayId(std::string displayId)
// // {
// //     if (displayId == OHOS::AbilityRuntime::ConfigurationInner::EMPTY_STRING) {
// //         return -1;
// //     }
// //     return std::stoi(displayId);
// // }

// namespace OHOS {
// namespace AbilityRuntime {

// CConfiguration CreateCConfiguration(const OHOS::AbilityRuntime::Platform::Configuration &configuration)
// {
//     CConfiguration cfg;
//     // cfg.language = CreateCStringFromString(configuration.GetItem(
//     //     OHOS::AbilityRuntime::Platform::ConfigurationInner::SYSTEM_LANGUAGE));
//     cfg.language = "zh-CN";
//     cfg.colorMode = ConvertColorMode(configuration.GetItem(OHOS::AbilityRuntime::Platform::ConfigurationInner::SYSTEM_COLORMODE));
//     std::string direction = configuration.GetItem(OHOS::AbilityRuntime::Platform::ConfigurationInner::APPLICATION_DIRECTION);
//     cfg.direction = ConvertDirection(direction);
//     std::string density = configuration.GetItem(OHOS::AbilityRuntime::Platform::ConfigurationInner::APPLICATION_DENSITYDPI);
//     cfg.screenDensity = ConvertDensity(density);
//     // cfg.displayId = ConvertDisplayId(configuration.GetItem(OHOS::AbilityRuntime::Platform::ConfigurationInner::APPLICATION_DISPLAYID));
//     cfg.displayId = 0;
//     cfg.hasPointerDevice = true;
//     cfg.fontSizeScale = 1.0;
//     cfg.fontWeightScale = 1.0;
//     cfg.mcc = nullptr;
//     cfg.mnc = nullptr;
//     return cfg;
// }
// }
// }