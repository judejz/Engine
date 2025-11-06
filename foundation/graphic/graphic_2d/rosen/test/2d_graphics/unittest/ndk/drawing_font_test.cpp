/*
 * Copyright (c) 2022-2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, Hardware
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "gtest/gtest.h"
#include "drawing_brush.h"
#include "drawing_error_code.h"
#include "drawing_font.h"

using namespace testing;
using namespace testing::ext;

namespace Keels {
namespace Rosen {
namespace Drawing {
class NativeFontTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void NativeFontTest::SetUpTestCase() {}
void NativeFontTest::TearDownTestCase() {}
void NativeFontTest::SetUp() {}
void NativeFontTest::TearDown() {}

/*
 * @tc.name: NativeFontTest_GetMetrics001
 * @tc.desc: test for GetMetrics.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeFontTest, NativeFontTest_GetMetrics001, TestSize.Level1)
{
    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    EXPECT_NE(font, nullptr);
    Keels_Drawing_Font_Metrics cFontMetrics;
    EXPECT_TRUE(Keels_Drawing_FontGetMetrics(font, &cFontMetrics) >= 0);
    EXPECT_TRUE(Keels_Drawing_FontGetMetrics(font, nullptr) < 0);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_TRUE(Keels_Drawing_FontGetMetrics(nullptr, nullptr) < 0);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_FontDestroy(font);
}

/*
 * @tc.name: NativeFontTest_IsAndSetBaselineSnap002
 * @tc.desc: test for SetBaselineSnap and IsBaselineSnap.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeFontTest, NativeFontTest_IsAndSetBaselineSnap002, TestSize.Level1)
{
    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    EXPECT_NE(font, nullptr);
    Keels_Drawing_FontSetBaselineSnap(nullptr, true);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_EQ(Keels_Drawing_FontIsBaselineSnap(nullptr), false);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_FontSetBaselineSnap(nullptr, false);
    EXPECT_EQ(Keels_Drawing_FontIsBaselineSnap(nullptr), false);
    Keels_Drawing_FontSetBaselineSnap(font, true);
    EXPECT_EQ(Keels_Drawing_FontIsBaselineSnap(font), true);
    Keels_Drawing_FontSetBaselineSnap(font, false);
    EXPECT_EQ(Keels_Drawing_FontIsBaselineSnap(font), false);
    Keels_Drawing_FontDestroy(font);
}

/*
 * @tc.name: NativeFontTest_IsAndSetSubpixel003
 * @tc.desc: test for SetSubpixel and IsSubpixel.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeFontTest, NativeFontTest_IsAndSetSubpixel003, TestSize.Level1)
{
    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    EXPECT_NE(font, nullptr);
    Keels_Drawing_FontSetSubpixel(nullptr, false);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_EQ(Keels_Drawing_FontIsSubpixel(nullptr), false);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_FontSetSubpixel(nullptr, true);
    EXPECT_EQ(Keels_Drawing_FontIsSubpixel(nullptr), false);
    Keels_Drawing_FontSetSubpixel(font, true);
    EXPECT_EQ(Keels_Drawing_FontIsSubpixel(font), true);
    Keels_Drawing_FontSetSubpixel(font, false);
    EXPECT_EQ(Keels_Drawing_FontIsSubpixel(font), false);
    Keels_Drawing_FontDestroy(font);
}

/*
 * @tc.name: NativeFontTest_TextToGlyphs004
 * @tc.desc: test for TextToGlyphs.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeFontTest, NativeFontTest_TextToGlyphs004, TestSize.Level1)
{
    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    Keels_Drawing_FontSetTextSize(font, 100); // 100 means font text size
    EXPECT_NE(font, nullptr);
    const char* str = "hello world";
    Keels_Drawing_FontCountText(nullptr, str, strlen(str), Keels_Drawing_TextEncoding::KEELS_TEXT_ENCODING_UTF8);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_FontCountText(font, nullptr, strlen(str), Keels_Drawing_TextEncoding::KEELS_TEXT_ENCODING_UTF8);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    uint32_t count = 0;
    count = Keels_Drawing_FontCountText(font, str, strlen(str), Keels_Drawing_TextEncoding::KEELS_TEXT_ENCODING_UTF8);
    EXPECT_EQ(11, count); // 11 means str length

    uint16_t glyphs[50] = { 0 }; // 50 means glyphs array number
    Keels_Drawing_FontTextToGlyphs(nullptr, str, 0, Keels_Drawing_TextEncoding::KEELS_TEXT_ENCODING_UTF8, glyphs, 0);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_FontTextToGlyphs(font, nullptr, 0, Keels_Drawing_TextEncoding::KEELS_TEXT_ENCODING_UTF8, glyphs, 0);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_FontTextToGlyphs(font, str, strlen(str), Keels_Drawing_TextEncoding::KEELS_TEXT_ENCODING_UTF8, nullptr, 0);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_FontTextToGlyphs(font, str, strlen(str), Keels_Drawing_TextEncoding::KEELS_TEXT_ENCODING_UTF8, glyphs, 0);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    int glyphsCount = 0;
    glyphsCount = Keels_Drawing_FontTextToGlyphs(font, str, 0, Keels_Drawing_TextEncoding::KEELS_TEXT_ENCODING_UTF8, glyphs, 0);
    EXPECT_EQ(0, glyphsCount);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);

    glyphsCount =
        Keels_Drawing_FontTextToGlyphs(font, str, strlen(str), Keels_Drawing_TextEncoding::KEELS_TEXT_ENCODING_UTF8, glyphs, count);
    EXPECT_EQ(11, glyphsCount); // 11 means glyphsCount

    float widths[50] = { 0.f }; // 50 means widths array number
    Keels_Drawing_FontGetWidths(nullptr, glyphs, glyphsCount, widths);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_FontGetWidths(font, nullptr, glyphsCount, widths);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_FontGetWidths(font, glyphs, 0, widths);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_FontGetWidths(font, glyphs, glyphsCount, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_FontGetWidths(font, glyphs, glyphsCount, widths);
    EXPECT_EQ(58.0, widths[0]); // 58.0 means glyphs[0] width
    Keels_Drawing_FontDestroy(font);
}

/*
 * @tc.name: NativeFontTest_SetAndGetScaleX005
 * @tc.desc: test for SetAndGetScaleX.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeFontTest, NativeFontTest_SetAndGetScaleX005, TestSize.Level1)
{
    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    EXPECT_NE(font, nullptr);
    Keels_Drawing_FontSetScaleX(nullptr, 2);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_TRUE(Keels_Drawing_FontGetScaleX(nullptr) == -1);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_TRUE(Keels_Drawing_FontGetScaleX(font) == 1);
    Keels_Drawing_FontSetScaleX(font, 2);
    EXPECT_TRUE(Keels_Drawing_FontGetScaleX(font) == 2);
    Keels_Drawing_FontDestroy(font);
}

/*
 * @tc.name: NativeFontTest_GetAndSetEdging006
 * @tc.desc: test for GetAndSetEdging.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeFontTest, NativeFontTest_GetAndSetEdging006, TestSize.Level1)
{
    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    EXPECT_NE(font, nullptr);
    EXPECT_EQ(Keels_Drawing_FontGetEdging(font), Keels_Drawing_FontEdging::KEELS_FONT_EDGING_ANTI_ALIAS);
    EXPECT_EQ(Keels_Drawing_FontGetEdging(nullptr), Keels_Drawing_FontEdging::KEELS_FONT_EDGING_ALIAS);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_FontSetEdging(nullptr, Keels_Drawing_FontEdging::KEELS_FONT_EDGING_ALIAS);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_EQ(Keels_Drawing_FontGetEdging(font), Keels_Drawing_FontEdging::KEELS_FONT_EDGING_ANTI_ALIAS);
    Keels_Drawing_FontSetEdging(font, Keels_Drawing_FontEdging::KEELS_FONT_EDGING_ALIAS);
    EXPECT_EQ(Keels_Drawing_FontGetEdging(font), Keels_Drawing_FontEdging::KEELS_FONT_EDGING_ALIAS);
    Keels_Drawing_FontSetEdging(font, Keels_Drawing_FontEdging::KEELS_FONT_EDGING_ANTI_ALIAS);
    EXPECT_EQ(Keels_Drawing_FontGetEdging(font), Keels_Drawing_FontEdging::KEELS_FONT_EDGING_ANTI_ALIAS);
    Keels_Drawing_FontSetEdging(font, Keels_Drawing_FontEdging::KEELS_FONT_EDGING_SUBPIXEL_ANTI_ALIAS);
    EXPECT_EQ(Keels_Drawing_FontGetEdging(font), Keels_Drawing_FontEdging::KEELS_FONT_EDGING_SUBPIXEL_ANTI_ALIAS);
    Keels_Drawing_FontDestroy(font);
}

/*
 * @tc.name: NativeFontTest_GetAndSetForceAutoHinting007
 * @tc.desc: test for GetAndSetForceAutoHinting.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeFontTest, NativeFontTest_GetAndSetForceAutoHinting007, TestSize.Level1)
{
    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    EXPECT_NE(font, nullptr);
    EXPECT_EQ(Keels_Drawing_FontIsForceAutoHinting(nullptr), false);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_FontSetForceAutoHinting(nullptr, true);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_EQ(Keels_Drawing_FontIsForceAutoHinting(font), false);
    Keels_Drawing_FontSetForceAutoHinting(font, true);
    EXPECT_EQ(Keels_Drawing_FontIsForceAutoHinting(font), true);
    Keels_Drawing_FontSetForceAutoHinting(font, false);
    EXPECT_EQ(Keels_Drawing_FontIsForceAutoHinting(font), false);
    Keels_Drawing_FontDestroy(font);
}

/*
 * @tc.name: NativeFontTest_GetAndSetHinting008
 * @tc.desc: test for GetHinting and SetHinting.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeFontTest, NativeFontTest_GetAndSetHinting008, TestSize.Level1)
{
    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    EXPECT_NE(font, nullptr);
    EXPECT_TRUE(Keels_Drawing_FontGetHinting(nullptr) == Keels_Drawing_FontHinting::KEELS_FONT_HINTING_NONE);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_FontSetHinting(nullptr, Keels_Drawing_FontHinting::KEELS_FONT_HINTING_NONE);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_FontSetHinting(font, Keels_Drawing_FontHinting::KEELS_FONT_HINTING_NONE);
    EXPECT_TRUE(Keels_Drawing_FontGetHinting(font) == Keels_Drawing_FontHinting::KEELS_FONT_HINTING_NONE);
    Keels_Drawing_FontSetHinting(font, Keels_Drawing_FontHinting::KEELS_FONT_HINTING_SLIGHT);
    EXPECT_TRUE(Keels_Drawing_FontGetHinting(font) == Keels_Drawing_FontHinting::KEELS_FONT_HINTING_SLIGHT);
    Keels_Drawing_FontSetHinting(font, Keels_Drawing_FontHinting::KEELS_FONT_HINTING_SLIGHT);
    EXPECT_TRUE(Keels_Drawing_FontGetHinting(font) == Keels_Drawing_FontHinting::KEELS_FONT_HINTING_SLIGHT);
    Keels_Drawing_FontDestroy(font);
}

/*
 * @tc.name: NativeFontTest_GetAndSetEmbeddedBitmaps009
 * @tc.desc: test for GetEmbeddedBitmaps and SetEmbeddedBitmaps.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeFontTest, NativeFontTest_GetAndSetEmbeddedBitmaps009, TestSize.Level1)
{
    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    EXPECT_NE(font, nullptr);
    EXPECT_TRUE(Keels_Drawing_FontIsEmbeddedBitmaps(nullptr) == false);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_FontSetEmbeddedBitmaps(nullptr, true);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_FontSetEmbeddedBitmaps(font, true);
    EXPECT_TRUE(Keels_Drawing_FontIsEmbeddedBitmaps(font) == true);
    Keels_Drawing_FontSetEmbeddedBitmaps(font, false);
    EXPECT_TRUE(Keels_Drawing_FontIsEmbeddedBitmaps(font) == false);
    Keels_Drawing_FontDestroy(font);
}

/*
 * @tc.name: NativeFontTest_GetTextSize010
 * @tc.desc: test for GetTextSize.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeFontTest, NativeFontTest_GetTextSize010, TestSize.Level1)
{
    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    EXPECT_NE(font, nullptr);
    Keels_Drawing_FontSetTextSize(nullptr, 100);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_FontGetTextSize(nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_FontSetTextSize(font, 100);
    float size = Keels_Drawing_FontGetTextSize(font);
    EXPECT_EQ(size, 100);
    Keels_Drawing_FontDestroy(font);
}

/*
 * @tc.name: NativeFontTest_GetTextSkewX011
 * @tc.desc: test for GetTextSkewX.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeFontTest, NativeFontTest_GetTextSkewX011, TestSize.Level1)
{
    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    EXPECT_NE(font, nullptr);
    Keels_Drawing_FontSetTextSkewX(nullptr, 10);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_FontGetTextSkewX(nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_FontSetTextSkewX(font, 10);
    float size = Keels_Drawing_FontGetTextSkewX(font);
    EXPECT_EQ(size, 10);
    Keels_Drawing_FontDestroy(font);
}

/*
 * @tc.name: NativeFontTest_IsLinearText012
 * @tc.desc: test for IsLinearText.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeFontTest, NativeFontTest_IsLinearText012, TestSize.Level1)
{
    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    EXPECT_NE(font, nullptr);
    Keels_Drawing_FontSetLinearText(nullptr, true);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_FontIsLinearText(nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    bool ret = Keels_Drawing_FontIsLinearText(font);
    EXPECT_EQ(ret, false);
    Keels_Drawing_FontSetLinearText(font, true);
    ret = Keels_Drawing_FontIsLinearText(font);
    EXPECT_EQ(ret, true);
    Keels_Drawing_FontDestroy(font);
}

/*
 * @tc.name: NativeFontTest_SetFakeBoldText013
 * @tc.desc: test for SetFakeBoldText.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeFontTest, NativeFontTest_SetFakeBoldText013, TestSize.Level1)
{
    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    EXPECT_NE(font, nullptr);
    Keels_Drawing_FontSetFakeBoldText(nullptr, true);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_FontIsFakeBoldText(nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    bool ret = Keels_Drawing_FontIsFakeBoldText(font);
    EXPECT_EQ(ret, false);
    Keels_Drawing_FontSetFakeBoldText(font, true);
    ret = Keels_Drawing_FontIsFakeBoldText(font);
    EXPECT_EQ(ret, true);
    Keels_Drawing_FontDestroy(font);
}

/*
 * @tc.name: NativeFontTest_FontMeasureText014
 * @tc.desc: test for FontMeasureText.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeFontTest, NativeFontTest_FontMeasureText014, TestSize.Level1)
{
    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    EXPECT_NE(font, nullptr);
    Keels_Drawing_FontSetTextSize(font, 50);
    const char* str = "hello world";
    float textWidth = 0.f;
    Keels_Drawing_ErrorCode drawingErrorCode = KEELS_DRAWING_SUCCESS;
    drawingErrorCode = Keels_Drawing_FontMeasureText(
        nullptr, str, strlen(str), Keels_Drawing_TextEncoding::KEELS_TEXT_ENCODING_UTF8, nullptr, &textWidth);
    EXPECT_EQ(drawingErrorCode, KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_EQ(textWidth, 0.f);
    drawingErrorCode =
        Keels_Drawing_FontMeasureText(font, str, 0, Keels_Drawing_TextEncoding::KEELS_TEXT_ENCODING_UTF8, nullptr, &textWidth);
    EXPECT_EQ(drawingErrorCode, KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_EQ(textWidth, 0.f);
    drawingErrorCode = Keels_Drawing_FontMeasureText(
        font, str, strlen(str), Keels_Drawing_TextEncoding::KEELS_TEXT_ENCODING_UTF8, nullptr, &textWidth);
    EXPECT_EQ(drawingErrorCode, KEELS_DRAWING_SUCCESS);
    EXPECT_EQ(textWidth, 254.0); // 254.0 is textWidth

    Keels_Drawing_FontDestroy(font);
}

/*
 * @tc.name: NativeFontTest_FontMeasureSingleCharacter015
 * @tc.desc: test for Keels_Drawing_FontMeasureSingleCharacter.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeFontTest, NativeFontTest_FontMeasureSingleCharacter015, TestSize.Level1)
{
    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    EXPECT_NE(font, nullptr);
    Keels_Drawing_FontSetTextSize(font, 50); // 50 means font text size
    const char* strOne = "a";
    const char* strTwo = "你好";
    float textWidth = 0.f;
    Keels_Drawing_ErrorCode drawingErrorCode = KEELS_DRAWING_SUCCESS;
    drawingErrorCode = Keels_Drawing_FontMeasureSingleCharacter(nullptr, strOne, &textWidth);
    EXPECT_EQ(drawingErrorCode, KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_EQ(textWidth, 0.f);
    drawingErrorCode = Keels_Drawing_FontMeasureSingleCharacter(font, nullptr, &textWidth);
    EXPECT_EQ(drawingErrorCode, KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_EQ(textWidth, 0.f);
    drawingErrorCode = Keels_Drawing_FontMeasureSingleCharacter(font, strOne, nullptr);
    EXPECT_EQ(drawingErrorCode, KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_EQ(textWidth, 0.f);
    const char* strThree = "";
    drawingErrorCode = Keels_Drawing_FontMeasureSingleCharacter(font, strThree, &textWidth);
    EXPECT_EQ(drawingErrorCode, KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_EQ(textWidth, 0.f);
    drawingErrorCode = Keels_Drawing_FontMeasureSingleCharacter(font, strOne, &textWidth);
    EXPECT_EQ(drawingErrorCode, KEELS_DRAWING_SUCCESS);
    EXPECT_TRUE(textWidth > 0);
    drawingErrorCode = Keels_Drawing_FontMeasureSingleCharacter(font, strTwo, &textWidth);
    EXPECT_EQ(drawingErrorCode, KEELS_DRAWING_SUCCESS);
    EXPECT_TRUE(textWidth > 0);
    Keels_Drawing_FontDestroy(font);
}
} // namespace Drawing
} // namespace Rosen
} // namespace Keels