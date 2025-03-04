#ifndef FLUTTER_LIB_FOUNDATION_SERIALIZATION_H_
#define FLUTTER_LIB_FOUNDATION_SERIALIZATION_H_

#include "utils.h"
#include <vector>
#include <cstdint>
#include <optional>
#include <cassert>
#include <algorithm>
#include <iostream>

namespace keels {
    class WriteBuffer {
    public:
        // [TODO] data used in StandardMessageCodec::encodeMessage
        std::vector<uint8_t> data;
        WriteBuffer(int64_t startCapacity = 8) : buffer_(startCapacity), eightBytes_(8), eightBytesAsList_(eightBytes_) {
            assert(startCapacity > 0);
        }

        void putUint8(int64_t byte);
        void putUint16(int64_t value, std::optional<Endian> endian = std::nullopt);
        void putUint32(int64_t value, std::optional<Endian> endian = std::nullopt);
        void putInt32(int64_t value, std::optional<Endian> endian = std::nullopt);
        void putInt64(int64_t value, std::optional<Endian> endian = std::nullopt);
        void putFloat64(double value, std::optional<Endian> endian = std::nullopt);
        void putUint8List(const std::vector<uint8_t>& list);
        void putInt32List(const std::vector<int32_t>& list);
        void putInt64List(const std::vector<int64_t>& list);
        void putFloat32List(const std::vector<float>& list);
        void putFloat64List(const std::vector<double>& list);

        std::vector<uint8_t> done();

    private:
        WriteBuffer(std::vector<uint8_t>& buffer, std::vector<uint8_t>& eightBytes, std::vector<uint8_t>& eightBytesAsList)
            : buffer_(std::move(buffer)), eightBytes_(std::move(eightBytes)), eightBytesAsList_(std::move(eightBytesAsList)) {}

        void add(int64_t byte);
        void append(const std::vector<uint8_t>& other);
        void addAll(const std::vector<uint8_t>& data, int64_t start = 0, std::optional<int64_t> end = std::nullopt);
        void resize(std::optional<int64_t> requiredLength = std::nullopt);
        void alignTo(int64_t alignment);

        std::vector<uint8_t> buffer_;
        int64_t currentSize_ = 0;
        bool isDone_ = false;
        std::vector<uint8_t> eightBytes_;
        std::vector<uint8_t> eightBytesAsList_;

        static const std::vector<uint8_t> zeroBuffer_;
    };

    class ReadBuffer {
    public:
        ReadBuffer(std::vector<uint8_t>& data) : data_(data) {}

        bool hasRemaining() const;

        int64_t getUint8();
        int64_t getUint16(std::optional<Endian> endian = std::nullopt);
        int64_t getUint32(std::optional<Endian> endian = std::nullopt);
        int64_t getInt32(std::optional<Endian> endian = std::nullopt);
        int64_t getInt64(std::optional<Endian> endian = std::nullopt);
        double getFloat64(std::optional<Endian> endian = std::nullopt);
        std::vector<uint8_t> getUint8List(int64_t length);
        std::vector<int32_t> getInt32List(int64_t length);
        std::vector<int64_t> getInt64List(int64_t length);
        std::vector<float> getFloat32List(int64_t length);
        std::vector<double> getFloat64List(int64_t length);

        void alignTo(int64_t alignment);

        std::vector<uint8_t> data_;
        int64_t position_ = 0;

    };
} // namespace keels

#endif // FLUTTER_LIB_FOUNDATION_SERIALIZATION_H_