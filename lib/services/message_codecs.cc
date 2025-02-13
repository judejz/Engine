#include "message_codecs.h"
#include <stdexcept>
#include <iostream>
#include <string>
#include <vector>
#include <cassert>
#include <variant>
#include <cstring>
#include <cstdint>
#include "third_party/json/include/nlohmann/json.hpp"

namespace keels {
constexpr int writeBufferStartCapacity_ = 64;


std::optional<ByteData> StringCodec::encodeMessage(const std::string& message) {
    if (message.empty()) {
        return std::nullopt;
    }

    std::vector<uint8_t> utf8Bytes(message.begin(), message.end());
    return ByteData::sublistView(utf8Bytes);
}


std::optional<ByteData> JSONMessageCodec::encodeMessage(const std::any& message) {

    const auto& jsonMessage = std::any_cast<const nlohmann::json&>(message);

    std::string jsonString = jsonMessage.dump();

    StringCodec stringCodec;
    auto encodedMessage = stringCodec.encodeMessage(jsonString);

    if (encodedMessage) {
        return *encodedMessage;
    } else {
        return std::nullopt;
    }
}


ByteData JSONMethodCodec::encodeMethodCall(const MethodCall& methodCall) {
    JSONMessageCodec jSONMessageCodec;
    auto result = jSONMessageCodec.encodeMessage(methodCall);
    if (result.has_value()) {
        return result.value();
    } else {
        return ByteData{};
    }
}


std::optional<ByteData> StandardMessageCodec::encodeMessage(const std::any& message) {
    WriteBuffer buffer;
    writeValue(buffer, message);
    if (buffer.data.empty()) {
        return std::nullopt;
    }
    return ByteData(buffer.data);
}

void StandardMessageCodec::writeValue(WriteBuffer& buffer, const std::optional<std::any>& value) {
    if (!value.has_value()) {
        buffer.putUint8(valueNull_);
    } else if (auto v = std::any_cast<bool>(&value.value())) {
    } else if (auto v = std::any_cast<double>(&value.value())) {
    } else if (auto v = std::any_cast<int>(&value.value())) {
    } else if (auto v = std::any_cast<std::string>(&value.value())) {
        buffer.putUint8(valueString_);
        std::vector<uint8_t> asciiBytes(v->length());
        std::vector<uint8_t> utf8Bytes;
        size_t utf8Offset = 0;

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
            writeSize(buffer, utf8Bytes.size());
            buffer.putUint8List(utf8Bytes);
        } else {
            writeSize(buffer, asciiBytes.size());
            buffer.putUint8List(asciiBytes);
        }
    } else {

    }
}

void StandardMessageCodec::writeSize(WriteBuffer& buffer, int64_t value) {
    assert(0 <= value && value <= static_cast<int64_t>(0xffffffff));
    if (value < 254) {
        buffer.putUint8(static_cast<uint8_t>(value));
    }
}

ByteData StandardMethodCodec::encodeMethodCall(const MethodCall& methodCall) {
    WriteBuffer buffer(writeBufferStartCapacity_);
    const std::string& method = methodCall.method;
    messageCodec_->writeValue(buffer, static_cast<const void*>(method.data()));
    messageCodec_->writeValue(buffer, methodCall.arguments);
    return buffer.done();
}
}