#ifndef MESSAGE_CODEC_H
#define MESSAGE_CODEC_H

#include <string>
#include <variant>
#include <vector>
#include <iostream>
#include <any>
#include <future>
#include <optional>

namespace keels {
class MethodCall {
public:
    MethodCall(const std::string& method, const std::any& arguments);

    std::string method;
    const std::any& arguments;
};

// TODO ByteData 暂时先在message_codec.h中定义。后续替换为sky_engine\lib\typed_data\typed_data.dart转换的C++
class ByteData {
public:
    std::vector<uint8_t> data;

    ByteData() = default;
    ByteData(const std::vector<uint8_t>& data) : data(data) {}

    static ByteData sublistView(const std::vector<uint8_t>& byteData) {
        return ByteData(byteData);
    }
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
