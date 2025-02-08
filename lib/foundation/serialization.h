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
        explicit WriteBuffer(int startCapacity = 8);

        void PutUint8(uint8_t byte);

        void PutUint8List(const std::vector<uint8_t>& list);

        std::optional<std::vector<uint8_t>> Done();

    private:
        WriteBuffer(std::vector<uint8_t> buffer, std::vector<uint8_t> eightBytes);

        void Add(uint8_t byte);

        void Append(const std::vector<uint8_t>& list);

        void Resize(size_t minCapacity = 0);

        std::vector<uint8_t> buffer_;
        std::vector<uint8_t> eightBytes_;
        size_t currentSize_;
        bool isDone_;
    };
} // namespace keels

#endif // SERIALIZATION_H