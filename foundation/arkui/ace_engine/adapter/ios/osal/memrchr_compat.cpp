/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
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

#include <cstddef>
#include <cstdint>

// Provide memrchr only in non-release builds. Release builds define NDEBUG
// via the GN `release` config, so guard the implementation to avoid
// generating an extra symbol in release objects.
#if !defined(NDEBUG)
extern "C" void* memrchr(const void* buffer, int character, size_t count)
{
    const auto* bytes = static_cast<const uint8_t*>(buffer);
    const auto value = static_cast<uint8_t>(character);
    for (size_t i = count; i > 0; --i) {
        if (bytes[i - 1] == value) {
            return const_cast<uint8_t*>(bytes + i - 1);
        }
    }
    return nullptr;
}
#endif // !NDEBUG
