#ifndef MESSAGE_CODECS_H
#define MESSAGE_CODECS_H

#include <vector>
#include <memory>
#include <cstdint>
#include <string>
#include <cassert>
#include <iostream>
#include <variant>

#include "message_codec.h"
#include "flutter/lib/foundation/serialization.h"
#include "third_party/json/include/nlohmann/json.hpp"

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

class StandardMessageCodec : public MessageCodec<std::any> {
public:
    StandardMessageCodec() = default;

    std::optional<ByteData> encodeMessage(const std::any& message);

    void writeValue(WriteBuffer& buffer, const std::optional<std::any>& value);

    void writeSize(WriteBuffer& buffer, int64_t value);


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
