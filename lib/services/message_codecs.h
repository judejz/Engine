#ifndef MESSAGE_CODECS_H
#define MESSAGE_CODECS_H

#include <vector>
#include <memory>
#include <cstdint>
#include <string>
#include <cassert>
#include <iostream>
#include <variant>
#include "json.hpp" // TODO 暂采用单文件引入，后续整改为第三方包

#include "message_codec.h"

namespace keels {
// StringCodec 类，编码 UTF-8 字符串消息
class StringCodec : public MessageCodec<std::string> {
public:
    // 构造函数
    StringCodec() = default;

    // 重载 encodeMessage 函数
    std::optional<ByteData> encodeMessage(const std::string& message) override;
};


// JSONMessageCodec 类，支持 JSON 编码和解码
class JSONMessageCodec : public MessageCodec<std::any> {
public:
    // 构造函数
    JSONMessageCodec() = default;

    // nlohmann::json 库：这是一个流行的 C++ JSON 库, vcpkg install nlohmann-json
    std::optional<ByteData> encodeMessage(const std::any& message);
};


// JSONMethodCodec 类，支持 JSON 编码的 MethodCall
class JSONMethodCodec : public MethodCodec {
public:
    // 构造函数
    JSONMethodCodec() = default;

    // 编码 MethodCall 为字节数据
    ByteData encodeMethodCall(const MethodCall& methodCall) override;
};


// WriteBuffer 类，用于写入字节数据
class WriteBuffer {
public:
    std::vector<uint8_t> data;

    // 添加构造函数，支持初始容量
    explicit WriteBuffer(size_t capacity = 0) {
        data.reserve(capacity); // 预分配容量，避免频繁扩展
    }

    // 写入 uint8_t 数据
    void putUint8(uint8_t value) {
        data.push_back(value);
    }

    // 写入 uint8_t 数组
    void putUint8List(const std::vector<uint8_t>& value) {
        data.insert(data.end(), value.begin(), value.end());
    }

    // 获取缓冲区内容
    ByteData done() {
        return data;
    }
};

// StandardMessageCodec 类，支持 Flutter 标准二进制编码
//class StandardMessageCodec : public MessageCodec<void*> {
class StandardMessageCodec : public MessageCodec<std::any> {
public:
    StandardMessageCodec() = default;

    // 实现 encodeMessage 函数
//    std::optional<ByteData> encodeMessage(void* const& message);
    std::optional<ByteData> encodeMessage(const std::any& message);

    // 编码不同类型的值
    void writeValue(WriteBuffer& buffer, const std::optional<std::any>& value);

    // 处理大小的写入
    void writeSize(WriteBuffer& buffer, int value);


private:
    static const int valueNull_ = 0;
    static const int valueString_ = 7;
};


// StandardMethodCodec 类，支持 Flutter 标准方法编码
class StandardMethodCodec : public MethodCodec {
public:

    /// 使用默认的 `StandardMessageCodec`
    explicit StandardMethodCodec(std::shared_ptr<StandardMessageCodec> messageCodec = std::make_shared<StandardMessageCodec>())
        : messageCodec_(std::move(messageCodec)) {}

    // 编码方法调用
    ByteData encodeMethodCall(const MethodCall& methodCall) override;

private:
    /// 该方法编码器使用的消息编码器
    std::shared_ptr<StandardMessageCodec> messageCodec_;
};
}

#endif // MESSAGE_CODECS_H
