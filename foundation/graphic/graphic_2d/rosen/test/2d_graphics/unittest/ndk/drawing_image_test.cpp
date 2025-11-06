/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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
#include "drawing_bitmap.h"
#include "drawing_error_code.h"
#include "drawing_image.h"

using namespace testing;
using namespace testing::ext;

namespace Keels {
namespace Rosen {
namespace Drawing {
class NativeImageTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void NativeImageTest::SetUpTestCase() {}
void NativeImageTest::TearDownTestCase() {}
void NativeImageTest::SetUp() {}
void NativeImageTest::TearDown() {}

/*
 * @tc.name: NativeImageTest_BuildFromBitmap001
 * @tc.desc: test BuildFromBitmap
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeImageTest, NativeImageTest_BuildFromBitmap001, TestSize.Level1)
{
    Keels_Drawing_Image* image = Keels_Drawing_ImageCreate();
    EXPECT_NE(image, nullptr);
    Keels_Drawing_Bitmap* bitmap = Keels_Drawing_BitmapCreate();
    EXPECT_NE(bitmap, nullptr);
    Keels_Drawing_BitmapFormat cFormat { KEELS_COLOR_FORMAT_RGBA_8888, KEELS_ALPHA_FORMAT_OPAQUE };
    constexpr uint32_t width = 200;
    constexpr uint32_t height = 200;
    Keels_Drawing_BitmapBuild(bitmap, width, height, &cFormat);
    EXPECT_TRUE(Keels_Drawing_ImageBuildFromBitmap(image, bitmap));
    EXPECT_TRUE(!Keels_Drawing_ImageBuildFromBitmap(image, nullptr));
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_TRUE(!Keels_Drawing_ImageBuildFromBitmap(nullptr, nullptr));
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_BitmapDestroy(bitmap);
    Keels_Drawing_ImageDestroy(image);
}

/*
 * @tc.name: NativeImageTest_GetWidth001
 * @tc.desc: test GetWidth
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeImageTest, NativeImageTest_GetWidth001, TestSize.Level1)
{
    Keels_Drawing_Image* image = Keels_Drawing_ImageCreate();
    EXPECT_NE(image, nullptr);
    Keels_Drawing_Bitmap* bitmap = Keels_Drawing_BitmapCreate();
    EXPECT_NE(bitmap, nullptr);
    Keels_Drawing_BitmapFormat cFormat { KEELS_COLOR_FORMAT_RGBA_8888, KEELS_ALPHA_FORMAT_OPAQUE };
    constexpr uint32_t width = 200;
    constexpr uint32_t height = 200;
    Keels_Drawing_BitmapBuild(bitmap, width, height, &cFormat);
    Keels_Drawing_ImageBuildFromBitmap(image, bitmap);
    EXPECT_EQ(Keels_Drawing_ImageGetWidth(image), width);
    EXPECT_EQ(Keels_Drawing_ImageGetWidth(nullptr), -1);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_BitmapDestroy(bitmap);
    Keels_Drawing_ImageDestroy(image);
}

/*
 * @tc.name: NativeImageTest_GetHeight001
 * @tc.desc: test GetHeight
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeImageTest, NativeImageTest_GetHeight001, TestSize.Level1)
{
    Keels_Drawing_Image* image = Keels_Drawing_ImageCreate();
    EXPECT_NE(image, nullptr);
    Keels_Drawing_Bitmap* bitmap = Keels_Drawing_BitmapCreate();
    EXPECT_NE(bitmap, nullptr);
    Keels_Drawing_BitmapFormat cFormat { KEELS_COLOR_FORMAT_RGBA_8888, KEELS_ALPHA_FORMAT_OPAQUE };
    constexpr uint32_t width = 200;
    constexpr uint32_t height = 200;
    Keels_Drawing_BitmapBuild(bitmap, width, height, &cFormat);
    Keels_Drawing_ImageBuildFromBitmap(image, bitmap);
    EXPECT_EQ(Keels_Drawing_ImageGetHeight(image), height);
    EXPECT_EQ(Keels_Drawing_ImageGetHeight(nullptr), -1);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_BitmapDestroy(bitmap);
    Keels_Drawing_ImageDestroy(image);
}

/*
 * @tc.name: NativeImageTest_GetImageInfo001
 * @tc.desc: test GetImageInfo
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeImageTest, NativeImageTest_GetImageInfo001, TestSize.Level1)
{
    Keels_Drawing_ImageGetImageInfo(nullptr, nullptr);
    Keels_Drawing_Image* image = Keels_Drawing_ImageCreate();
    EXPECT_NE(image, nullptr);
    Keels_Drawing_Bitmap* bitmap = Keels_Drawing_BitmapCreate();
    EXPECT_NE(bitmap, nullptr);
    Keels_Drawing_BitmapFormat cFormat { KEELS_COLOR_FORMAT_RGBA_8888, KEELS_ALPHA_FORMAT_OPAQUE };
    constexpr uint32_t width = 200;
    constexpr uint32_t height = 200;
    Keels_Drawing_BitmapBuild(bitmap, width, height, &cFormat);
    Keels_Drawing_ImageBuildFromBitmap(image, bitmap);
    Keels_Drawing_ImageGetImageInfo(image, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_ImageGetImageInfo(nullptr, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_Image_Info imageInfo;
    Keels_Drawing_ImageGetImageInfo(image, &imageInfo);
    EXPECT_EQ(imageInfo.width, width);
    Keels_Drawing_BitmapDestroy(bitmap);
    Keels_Drawing_ImageDestroy(image);
}
} // namespace Drawing
} // namespace Rosen
} // namespace Keels