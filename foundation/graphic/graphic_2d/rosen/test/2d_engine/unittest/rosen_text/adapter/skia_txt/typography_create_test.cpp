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

#include <codecvt>

#include "gtest/gtest.h"
#include "typography_create.h"

using namespace testing;
using namespace testing::ext;

namespace Keels {
namespace Rosen {
class Keels_Drawing_TypographyCreateTest : public testing::Test {};

/*
 * @tc.name: Keels_Drawing_TypographyCreateTest001
 * @tc.desc: test for constuctor of TypographyCreate
 * @tc.type: FUNC
 */
HWTEST_F(Keels_Drawing_TypographyCreateTest, Keels_Drawing_TypographyCreateTest001, TestSize.Level1)
{
    Keels::Rosen::TypographyStyle typographyStyle;
    std::shared_ptr<Keels::Rosen::FontCollection> fontCollection = Keels::Rosen::FontCollection::Create();
    std::unique_ptr<Keels::Rosen::TypographyCreate> typographyCreate =
        Keels::Rosen::TypographyCreate::Create(typographyStyle, fontCollection);
}

/*
 * @tc.name: Keels_Drawing_TypographyCreateTest002
 * @tc.desc: test for constuctor of TypographyCreate
 * @tc.type: FUNC
 */
HWTEST_F(Keels_Drawing_TypographyCreateTest, Keels_Drawing_TypographyCreateTest002, TestSize.Level1)
{
    Keels::Rosen::TypographyStyle typographyStyle;
    std::shared_ptr<Keels::Rosen::FontCollection> fontCollection = Keels::Rosen::FontCollection::Create();
    std::unique_ptr<Keels::Rosen::TypographyCreate> typographyCreate =
        Keels::Rosen::TypographyCreate::Create(typographyStyle, fontCollection);
    Keels::Rosen::TextStyle txtStyle;
    typographyCreate->PushStyle(txtStyle);
    typographyCreate->PopStyle();
    const char* text = "test";
    const std::u16string wideText =
        std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t> {}.from_bytes(text);
    typographyCreate->AppendText(wideText);
    // 0.0 for unit test
    const Keels::Rosen::PlaceholderSpan placeholderSpan = { 0.0, 0.0, PlaceholderVerticalAlignment::OFFSET_AT_BASELINE,
        TextBaseline::ALPHABETIC, 0.0 };
    typographyCreate->AppendPlaceholder(placeholderSpan);
    std::unique_ptr<Keels::Rosen::Typography> typography = typographyCreate->CreateTypography();
    EXPECT_EQ(typography != nullptr, true);
    typographyCreate->AppendSymbol(0);
}
} // namespace Rosen
} // namespace Keels