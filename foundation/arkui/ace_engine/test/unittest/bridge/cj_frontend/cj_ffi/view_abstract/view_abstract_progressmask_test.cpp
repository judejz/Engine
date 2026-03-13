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

#define protected public
#define private public
#include "test/unittest/core/base/view_abstract_test_ng.h"
#undef private
#undef protected

#include "bridge/cj_frontend/interfaces/cj_ffi/cj_progressmask_ffi.h"
#include "bridge/cj_frontend/interfaces/cj_ffi/cj_view_abstract_ffi.h"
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
using Keels::Ace::NG::ViewAbstractTestNg;

class ViewAbstractProgressMaskBridgeTest : public ViewAbstractTestNg {
public:
    static void SetUpTestSuite()
    {
        ViewAbstractTestNg::SetUpTestSuite();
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
 * @tc.name: ViewAbstractProgressMaskBridgeTest001
 * @tc.desc: Test set mask by progress mask updates render context.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractProgressMaskBridgeTest, ViewAbstractProgressMaskBridgeTest001, TestSize.Level1)
{
    constexpr float PROGRESS_VALUE = 39.0f;
    constexpr float TOTAL_VALUE = 120.0f;
    constexpr uint32_t COLOR_VALUE = 0xFF3366AA;

    auto frameNode = Keels::Ace::NG::ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    auto progressId = FfiOHOSAceFrameworkProgressMaskCreate(PROGRESS_VALUE, TOTAL_VALUE, COLOR_VALUE);
    ASSERT_NE(progressId, FFI_ERROR_CODE);

    FfiOHOSAceFrameworkViewAbstractSetMaskByProgressMask(progressId);

    EXPECT_TRUE(renderContext->HasProgressMask());
    auto progressMask = renderContext->GetProgressMaskValue();
    ASSERT_NE(progressMask, nullptr);
    EXPECT_FLOAT_EQ(progressMask->GetValue(), PROGRESS_VALUE);
    EXPECT_FLOAT_EQ(progressMask->GetMaxValue(), TOTAL_VALUE);
    EXPECT_EQ(progressMask->GetColor(), Keels::Ace::Color(COLOR_VALUE));

    TearDownProgressMask(progressId);
}

/**
 * @tc.name: ViewAbstractProgressMaskBridgeTest002
 * @tc.desc: Test set mask by progress mask invalid id branch.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractProgressMaskBridgeTest, ViewAbstractProgressMaskBridgeTest002, TestSize.Level1)
{
    constexpr int64_t INVALID_PROGRESS_ID = -1;
    auto frameNode = Keels::Ace::NG::ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    FfiOHOSAceFrameworkViewAbstractSetMaskByProgressMask(INVALID_PROGRESS_ID);

    EXPECT_FALSE(renderContext->HasProgressMask());
}
} // namespace Keels::Ace::Framework
