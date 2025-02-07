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
// MethodCall 类表示方法名和它的参数
class MethodCall {
public:
    // 构造函数，接受方法名和可选的参数
    MethodCall(const std::string& method, const std::any& arguments);

    // 公有成员变量
    std::string method;  // 方法名
    const std::any& arguments;
};

// TODO ByteData 暂时先在message_codec.h中定义。后续替换为sky_engine\lib\typed_data\typed_data.dart转换的C++
class ByteData {
public:
    std::vector<uint8_t> data;

    // 构造函数
    ByteData() = default;
    ByteData(const std::vector<uint8_t>& data) : data(data) {}

    // 将 ByteData 转换为 std::vector<uint8_t>
    static ByteData sublistView(const std::vector<uint8_t>& byteData) {
        return ByteData(byteData);
    }
};


// MessageCodec 是一个模板类，接受任何类型 T
template <typename T>
class MessageCodec {
public:
    virtual ~MessageCodec() = default;
    // 纯虚函数，接受类型 T 的消息并返回 ByteData
    virtual std::optional<ByteData> encodeMessage(const T& message) = 0;
};


// MethodCodec 类，编码 MethodCall
class MethodCodec {
public:
    virtual ~MethodCodec() = default;
    // 纯虚函数，接受 MethodCall 对象并返回 ByteData
    virtual ByteData encodeMethodCall(const MethodCall& methodCall) = 0;
};
}


#endif // MESSAGE_CODEC_H
