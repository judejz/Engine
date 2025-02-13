#ifndef MESSAGE_CODEC_H
#define MESSAGE_CODEC_H

#include <string>
#include <variant>
#include <vector>
#include <iostream>
#include <any>
#include <future>
#include <optional>
#include "flutter/lib/base/bytedata.h"

namespace keels {
class MethodCall {
public:
    MethodCall(const std::string& method, const std::any& arguments);

    std::string method;
    const std::any& arguments;
};



template <typename T>
class MessageCodec {
public:
    virtual ~MessageCodec() = default;
    virtual std::optional<ByteData> encodeMessage(const T& message) = 0;
};


class MethodCodec {
public:
    virtual ~MethodCodec() = default;
    virtual ByteData encodeMethodCall(const MethodCall& methodCall) = 0;
};
}


#endif // MESSAGE_CODEC_H
