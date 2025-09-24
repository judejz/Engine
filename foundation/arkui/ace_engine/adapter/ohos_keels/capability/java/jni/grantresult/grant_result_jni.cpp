/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#include "adapter/ohos_keels/capability/java/jni/grantresult/grant_result_jni.h"

#include "jni_environment.h"

#include "adapter/ohos_keels/capability/java/jni/grantresult/grant_result_manager.h"
#include "base/log/log.h"

namespace OHOS::Ace::Platform {
namespace {
const char CLASS_NAME[] = "ohos/ace/adapter/capability/grantresult/GrantResult";

static const JNINativeMethod METHODS[] = {
};
} // namespace
bool GrantResultJni::Register(std::shared_ptr<JNIEnv> env)
{
    return true;
}

void GrantResultJni::OnRequestPremissionCallback(JNIEnv* env, jobject obj, jobjectArray stringArray, jintArray intArray)
{
}
} // namespace OHOS::Ace::Platform