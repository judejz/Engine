/*
 * Copyright (c) 2023-2024 Huawei Device Co., Ltd.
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

#include "adapter/ohos_keels/capability/java/jni/bridge/bridge_jni.h"

#include <memory>
#include <unordered_map>

#include "adapter/ohos_keels/capability/java/jni/bridge/bridge_manager.h"
#include "core/common/container.h"
#include "frameworks/core/common/ace_engine.h"

namespace OHOS::Ace::Platform {
namespace {
static const std::string CONVER_FAILED = "error";
// Register the native method of jni in java.
const char ACE_BRIDGE_CLASS_NAME[] = "ohos/ace/adapter/capability/bridge/BridgeManager";
static const JNINativeMethod METHODS[] = { };

// Register the native method of java in jni.
static const char JS_CALL_METHOD_JNI[] = "jsCallMethod";
static const char JS_CALL_METHOD_JNI_PARAM[] = "(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;)V";
static const char JS_CALL_METHOD_RESULT_JNI[] = "jsSendMethodResult";
static const char JS_CALL_METHOD_RESULT_JNI_PARAM[] = "(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;)V";
static const char JS_SEND_MESSAGE_JNI[] = "jsSendMessage";
static const char JS_SEND_MESSAGE_JNI_PARAM[] = "(Ljava/lang/String;Ljava/lang/String;)V";
static const char JS_SEND_MESSAGE_RESPONSE_JNI[] = "jsSendMessageResponse";
static const char JS_SEND_MESSAGE_RESPONSE_JNI_PARAM[] = "(Ljava/lang/String;Ljava/lang/String;)V";
static const char JS_CANCEL_RESPONSE_JNI[] = "jsCancelMethod";
static const char JS_CANCEL_RESPONSE_JNI_PARAM[] = "(Ljava/lang/String;Ljava/lang/String;)V";
static const char JS_CALL_METHOD_BINARY_JNI[] = "jsCallMethodBinary";
static const char JS_CALL_METHOD_BINARY_JNI_PARAM[] = "(Ljava/lang/String;Ljava/lang/String;Ljava/nio/ByteBuffer;)V";
static const char JS_SEND_MESSAGE_BINARY_JNI[] = "jsSendMessageBinary";
static const char JS_SEND_MESSAGE_BINARY_JNI_PARAM[] = "(Ljava/lang/String;Ljava/nio/ByteBuffer;)V";
static const char JS_SEND_METHOD_RESULT_BINARY_JNI[] = "jsSendMethodResultBinary";
static const char JS_SEND_METHOD_RESULT_BINARY_JNI_PARAM[] =
    "(Ljava/lang/String;Ljava/lang/String;Ljava/nio/ByteBuffer;ILjava/lang/String;)V";

// java methodID and object.
struct {
    jmethodID JSCallMethodJni_;
    jmethodID JSSendMethodResultJni_;
    jmethodID JSSendMessageJni_;
    jmethodID JSSendMessageResponseJni_;
    jmethodID JSCancelMethodJni_;
    jmethodID JSCallMethodBinaryJni_;
    jmethodID JSSendMessageBinaryJni_;
    jmethodID JSSendMethodResultBinaryJni_;
} g_pluginClass;

std::unordered_map<jint, JniEnvironment::JavaGlobalRef> g_jobjects;
std::mutex g_bridgeJniLock;
static int32_t g_currentInstanceId;
} // namespace

jobject GetJObjectByInstanceId(const int32_t instanceId)
{
        return nullptr;
}

RefPtr<TaskExecutor> BridgeJni::GetPlatformTaskExecutor(int32_t instanceId)
{
        return nullptr;

}

std::string TransformString(JNIEnv* env, jstring jString)
{
    return "resultString";
}

void DeleteLocalRefString(std::shared_ptr<JNIEnv> env, jstring jString)
{

}

bool BridgeJni::Register(const std::shared_ptr<JNIEnv>& env)
{
        return true;
  
}

void BridgeJni::NativeInit(JNIEnv* env, jobject jobj, jint instanceId)
{

}

void BridgeJni::NativeUpdateCurrentInstanceId(JNIEnv* env, jobject jobj, jint instanceId)
{

}

void BridgeJni::JSCallMethodJni(const int32_t instanceId, const std::string& bridgeName, const std::string& methodName,
    const std::string& parameters)
{

}

void BridgeJni::PlatformSendMethodResult(
    JNIEnv* env, jobject jobj, jstring jBridgeName, jstring jMethodName, jstring jResult, jint instanceId)
{

}

void BridgeJni::PlatformCallMethod(
    JNIEnv* env, jobject jobj, jstring jBridgeName, jstring jMethodName, jstring jParam, jint instanceId)
{

}

void BridgeJni::JSSendMethodResultJni(const int32_t instanceId, const std::string& bridgeName,
    const std::string& methodName, const std::string& resultValue)
{

}

void BridgeJni::JSSendMessageJni(const int32_t instanceId, const std::string& bridgeName, const std::string& data)
{

}

void BridgeJni::PlatformSendMessageResponse(
    JNIEnv* env, jobject jobj, jstring jBridgeName, jstring jData, jint instanceId)
{

}

void BridgeJni::PlatformSendMessage(JNIEnv* env, jobject jobj, jstring jBridgeName, jstring jData, jint instanceId)
{

}

void BridgeJni::JSSendMessageResponseJni(
    const int32_t instanceId, const std::string& bridgeName, const std::string& data)
{

}

void BridgeJni::JSCancelMethodJni(
    const int32_t instanceId, const std::string& bridgeName, const std::string& methodName)
{

}

void BridgeJni::JSCallMethodBinaryJni(const int32_t instanceId, const std::string& bridgeName,
    const std::string& methodName, const std::vector<uint8_t>& data)
{

}

void BridgeJni::PlatformSendMethodResultBinary(JNIEnv* env, jobject jobj, jstring jBridgeName, jstring jMethodName,
    jobject jBuffer, jint instanceId, jint jErrorCode, jstring jErrorMessage)
{

}

void BridgeJni::JSSendMessageBinaryJni(
    const int32_t instanceId, const std::string& bridgeName, const std::vector<uint8_t>& data)
{

}

void BridgeJni::PlatformSendMessageBinary(
    JNIEnv* env, jobject jobj, jstring jBridgeName, jobject jBuffer, jint instanceId)
{

}

void BridgeJni::JSSendMethodResultBinaryJni(const int32_t instanceId, const std::string& bridgeName,
    const std::string& methodName, const int32_t errorCode, const std::string& errorMessage,
    std::unique_ptr<std::vector<uint8_t>> result)
{

}

void BridgeJni::PlatformCallMethodBinary(
    JNIEnv* env, jobject jobj, jstring jBridgeName, jstring jMethodName, jobject jBuffer, jint instanceId)
{

}

void BridgeJni::ReleaseInstance(int32_t instanceId)
{
    g_jobjects.erase(instanceId);
}

int32_t BridgeJni::GetCurrentInstanceId()
{
    return g_currentInstanceId;
}
} // namespace OHOS::Ace::Platform