#include "message_codecs.h"
#include <stdexcept>
#include <iostream>
#include <string>
#include <vector>
#include <cassert>
#include <variant>
#include <cstring>  // For std::strlen
#include "json.hpp" // TODO 暂采用单文件引入，后续整改为第三方包

namespace keels {
// 设置缓冲区的起始容量
constexpr int writeBufferStartCapacity_ = 64;


// 实现 StringCodec 类的 encodeMessage 方法
std::optional<ByteData> StringCodec::encodeMessage(const std::string& message) {
    if (message.empty()) {
        return std::nullopt;
    }

    // 将字符串转换为 UTF-8 编码的字节数组
    std::vector<uint8_t> utf8Bytes(message.begin(), message.end());

    // 创建并返回 ByteData 对象
    return ByteData::sublistView(utf8Bytes);
}


// JSONMessageCodec 类实现
std::optional<ByteData> JSONMessageCodec::encodeMessage(const std::any& message) {

    // 尝试将 std::any 解码回 nlohmann::json
    const auto& jsonMessage = std::any_cast<const nlohmann::json&>(message);

    // 将 JSON 序列化为字符串
    std::string jsonString = jsonMessage.dump();

    // 使用 StringCodec 编码 JSON 字符串
    StringCodec stringCodec;
    auto encodedMessage = stringCodec.encodeMessage(jsonString);

    if (encodedMessage) {
        return *encodedMessage;  // 返回编码后的字节数据
    } else {
        return std::nullopt;  // 编码失败时返回 std::nullopt
    }
}


// JSONMethodCodec 类实现
ByteData JSONMethodCodec::encodeMethodCall(const MethodCall& methodCall) {
    JSONMessageCodec jSONMessageCodec;
    auto result = jSONMessageCodec.encodeMessage(methodCall);
    if (result.has_value()) {
        return result.value();
    } else {
        return ByteData{}; // 返回一个空 ByteData
    }
}


// StandardMessageCodec 类实现

//std::optional<ByteData> StandardMessageCodec::encodeMessage(void* const& message) {
std::optional<ByteData> StandardMessageCodec::encodeMessage(const std::any& message) {
    WriteBuffer buffer;
    writeValue(buffer, message);
    if (buffer.data.empty()) {
        return std::nullopt;  // 如果数据为空，返回 std::nullopt
    }
    return ByteData(buffer.data);
}

void StandardMessageCodec::writeValue(WriteBuffer& buffer, const std::optional<std::any>& value) {
    if (!value.has_value()) {
        buffer.putUint8(valueNull_);
    } else if (auto v = std::any_cast<bool>(&value.value())) {
        // buffer.putUint8(value ? _valueTrue : _valueFalse);
    } else if (auto v = std::any_cast<double>(&value.value())) {
        // Implement double encoding
    } else if (auto v = std::any_cast<int>(&value.value())) {
        // Implement int encoding
    } else if (auto v = std::any_cast<std::string>(&value.value())) {
        buffer.putUint8(valueString_);
        std::vector<uint8_t> asciiBytes(v->length());
        std::vector<uint8_t> utf8Bytes;
        size_t utf8Offset = 0;

        // 检查是否有非 ASCII 字符
        for (size_t i = 0; i < v->length(); ++i) {
            int charCode = (*v)[i];
            if (charCode <= 0x7F) {
                asciiBytes[i] = charCode;
            } else {
                utf8Bytes = std::vector<uint8_t>(v->begin() + i, v->end());
                utf8Offset = i;
                break;
            }
        }

        if (!utf8Bytes.empty()) {
            // 写入 utf8Bytes
            writeSize(buffer, utf8Bytes.size());
            buffer.putUint8List(utf8Bytes);
        } else {
            // 只写入 ASCII 编码
            writeSize(buffer, asciiBytes.size());
            buffer.putUint8List(asciiBytes);
        }
    } else {

    }
}


// writeSize 用于处理大小写入
void StandardMessageCodec::writeSize(WriteBuffer& buffer, int value) {
    assert(0 <= value && value <= 0xffffffff);
    if (value < 254) {
        buffer.putUint8(static_cast<uint8_t>(value));
    }
}



// StandardMethodCodec 类实现

ByteData StandardMethodCodec::encodeMethodCall(const MethodCall& methodCall) {
    WriteBuffer buffer(writeBufferStartCapacity_);
    const std::string& method = methodCall.method;
    messageCodec_->writeValue(buffer, static_cast<const void*>(method.data()));
    messageCodec_->writeValue(buffer, methodCall.arguments);
    return buffer.done();

}
}