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

#include "gtest/gtest.h"

#include "bridge/cj_frontend/interfaces/cj_ffi/cj_progressmask_ffi.h"
#include "cj_fn_invoker.h"

using namespace testing;
using namespace testing::ext;

namespace {
bool MockReleaseFfiData(int64_t id)
{
    return id >= 0;
}

bool MockReleaseRemoteData(int64_t id)
{
    return id >= 0;
}
} // namespace

namespace Keels::Ace::Framework {
class ProgressMaskTest : public testing::Test {
public:
    static void SetUpTestSuite()
    {
        FFIAtCPackage ffiPackage {};
        ffiPackage.atCOHOSFFIReleaseFFIData = MockReleaseFfiData;
        ffiPackage.atCOHOSFFIReleaseRemoteData = MockReleaseRemoteData;
        CJFFIFnInvoker::GetInstance()->RegisterCJFuncs(ffiPackage);
    }

    static void TearDownProgressMask(int64_t id)
    {
        if (id != FFI_ERROR_CODE && Keels::FFI::FFIData::Exist(id)) {
            Keels::FFI::FFIData::Release(id);
        }
    }
};

/**
 * @tc.name: ProgressMaskTest001
 * @tc.desc: Test create clamps negative values.
 * @tc.type: FUNC
 */
HWTEST_F(ProgressMaskTest, ProgressMaskTest001, TestSize.Level1)
{
    constexpr uint32_t COLOR_VALUE = 0xFF112233;
    auto progressId = FfiOHOSAceFrameworkProgressMaskCreate(-1.0f, -10.0f, COLOR_VALUE);
    ASSERT_NE(progressId, FFI_ERROR_CODE);

    auto nativeMask = Keels::FFI::FFIData::GetData<NativeProgressMask>(progressId);
    ASSERT_NE(nativeMask, nullptr);
    auto progressMask = nativeMask->GetProgressMask();
    ASSERT_NE(progressMask, nullptr);
    EXPECT_FLOAT_EQ(progressMask->GetValue(), 0.0f);
    EXPECT_FLOAT_EQ(progressMask->GetMaxValue(), 0.0f);
    EXPECT_EQ(progressMask->GetColor(), Keels::Ace::Color(COLOR_VALUE));
    EXPECT_FALSE(progressMask->GetEnableBreathe());

    TearDownProgressMask(progressId);
}

/**
 * @tc.name: ProgressMaskTest002
 * @tc.desc: Test update interfaces modify progress mask property.
 * @tc.type: FUNC
 */
HWTEST_F(ProgressMaskTest, ProgressMaskTest002, TestSize.Level1)
{
    constexpr float INIT_VALUE = 10.0f;
    constexpr float TOTAL_VALUE = 100.0f;
    constexpr uint32_t INIT_COLOR = 0xFF123456;
    constexpr float UPDATE_VALUE = 66.0f;
    constexpr uint32_t UPDATE_COLOR = 0xFF654321;
    auto progressId = FfiOHOSAceFrameworkProgressMaskCreate(INIT_VALUE, TOTAL_VALUE, INIT_COLOR);
    ASSERT_NE(progressId, FFI_ERROR_CODE);

    FfiOHOSAceFrameworkProgressMaskUpdateProgress(progressId, UPDATE_VALUE);
    FfiOHOSAceFrameworkProgressMaskUpdateColor(progressId, UPDATE_COLOR);
    FfiOHOSAceFrameworkProgressMaskEnableBreathingAnimation(progressId, true);

    auto nativeMask = Keels::FFI::FFIData::GetData<NativeProgressMask>(progressId);
    ASSERT_NE(nativeMask, nullptr);
    auto progressMask = nativeMask->GetProgressMask();
    ASSERT_NE(progressMask, nullptr);
    EXPECT_FLOAT_EQ(progressMask->GetValue(), UPDATE_VALUE);
    EXPECT_FLOAT_EQ(progressMask->GetMaxValue(), TOTAL_VALUE);
    EXPECT_EQ(progressMask->GetColor(), Keels::Ace::Color(UPDATE_COLOR));
    EXPECT_TRUE(progressMask->GetEnableBreathe());

    TearDownProgressMask(progressId);
}

/**
 * @tc.name: ProgressMaskTest003
 * @tc.desc: Test invalid id does not modify existing object.
 * @tc.type: FUNC
 */
HWTEST_F(ProgressMaskTest, ProgressMaskTest003, TestSize.Level1)
{
    constexpr int64_t INVALID_PROGRESS_ID = -1;
    constexpr float INIT_VALUE = 18.0f;
    constexpr float TOTAL_VALUE = 60.0f;
    constexpr uint32_t INIT_COLOR = 0xFF225588;
    auto progressId = FfiOHOSAceFrameworkProgressMaskCreate(INIT_VALUE, TOTAL_VALUE, INIT_COLOR);
    ASSERT_NE(progressId, FFI_ERROR_CODE);

    auto nativeMask = Keels::FFI::FFIData::GetData<NativeProgressMask>(progressId);
    ASSERT_NE(nativeMask, nullptr);
    auto progressMask = nativeMask->GetProgressMask();
    ASSERT_NE(progressMask, nullptr);

    FfiOHOSAceFrameworkProgressMaskUpdateProgress(INVALID_PROGRESS_ID, 99.0f);
    FfiOHOSAceFrameworkProgressMaskUpdateColor(INVALID_PROGRESS_ID, 0xFFFFFFFF);
    FfiOHOSAceFrameworkProgressMaskEnableBreathingAnimation(INVALID_PROGRESS_ID, true);

    EXPECT_FLOAT_EQ(progressMask->GetValue(), INIT_VALUE);
    EXPECT_FLOAT_EQ(progressMask->GetMaxValue(), TOTAL_VALUE);
    EXPECT_EQ(progressMask->GetColor(), Keels::Ace::Color(INIT_COLOR));
    EXPECT_FALSE(progressMask->GetEnableBreathe());

    TearDownProgressMask(progressId);
}

} // namespace Keels::Ace::Framework
