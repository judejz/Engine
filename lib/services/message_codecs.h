#ifndef MESSAGE_CODECS_H
#define MESSAGE_CODECS_H

#include <vector>
#include <memory>
#include <cstdint>
#include <string>
#include <cassert>
#include <iostream>
#include <variant>
#include "third_party/json.hpp"
//#include "third_party/json/include/nlohmann/json.hpp"
#include "message_codec.h"

namespace keels {
class StringCodec : public MessageCodec<std::string> {
public:
    StringCodec() = default;
    std::optional<ByteData> encodeMessage(const std::string& message) override;
};

class JSONMessageCodec : public MessageCodec<std::any> {
public:
    JSONMessageCodec() = default;
    std::optional<ByteData> encodeMessage(const std::any& message);
};


class JSONMethodCodec : public MethodCodec {
public:
    JSONMethodCodec() = default;
    ByteData encodeMethodCall(const MethodCall& methodCall) override;
};

class WriteBuffer {
public:
    std::vector<uint8_t> data;
    explicit WriteBuffer(size_t capacity = 0) {
        data.reserve(capacity);
    }

    void putUint8(uint8_t value) {
        data.push_back(value);
    }

    void putUint8List(const std::vector<uint8_t>& value) {
        data.insert(data.end(), value.begin(), value.end());
    }

    ByteData done() {
        return data;
    }
};

class StandardMessageCodec : public MessageCodec<std::any> {
public:
    StandardMessageCodec() = default;

    std::optional<ByteData> encodeMessage(const std::any& message);

    void writeValue(WriteBuffer& buffer, const std::optional<std::any>& value);

    void writeSize(WriteBuffer& buffer, int value);


private:
    static const int valueNull_ = 0;
    static const int valueString_ = 7;
};


class StandardMethodCodec : public MethodCodec {
public:

    explicit StandardMethodCodec(std::shared_ptr<StandardMessageCodec> messageCodec = std::make_shared<StandardMessageCodec>())
        : messageCodec_(std::move(messageCodec)) {}

    ByteData encodeMethodCall(const MethodCall& methodCall) override;

private:
    std::shared_ptr<StandardMessageCodec> messageCodec_;
};
}

#endif // MESSAGE_CODECS_H
