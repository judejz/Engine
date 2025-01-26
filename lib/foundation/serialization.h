#ifndef SERIALIZATION_H
#define SERIALIZATION_H

#include <vector>
#include <cstdint>
#include <optional>
#include <cassert>
#include <algorithm>

namespace keels {
    class WriteBuffer {
    public:
        // 构造函数
        explicit WriteBuffer(int startCapacity = 8);

        // 添加一个字节
        void PutUint8(uint8_t byte);

        // 添加一个字节列表
        void PutUint8List(const std::vector<uint8_t>& list);

        // 完成写入并返回结果
        std::optional<std::vector<uint8_t>> Done();

    private:
        // 私有构造函数
        WriteBuffer(std::vector<uint8_t> buffer, std::vector<uint8_t> eightBytes);

        // 添加一个字节到缓冲区
        void Add(uint8_t byte);

        // 添加一个字节列表到缓冲区
        void Append(const std::vector<uint8_t>& list);

        // 调整缓冲区大小
        void Resize(size_t minCapacity = 0);

        std::vector<uint8_t> buffer_; // 缓冲区
        std::vector<uint8_t> eightBytes_; // 8 字节的二进制数据
        size_t currentSize_; // 当前缓冲区大小
        bool isDone_; // 是否已完成
    };
} // namespace keels

#endif // SERIALIZATION_H