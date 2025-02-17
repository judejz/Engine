#include "serialization.h"
#include <iostream>

namespace keels {
    // Endian
    const Endian Endian::big = Endian(false);
    const Endian Endian::little = Endian(true);
    const Endian Endian::host = [](){
        union {
            uint16_t value;
            uint8_t bytes[2];
        } check;
        check.value = 1;
        return check.bytes[0] == 1 ? Endian::little : Endian::big;
    }();

    Endian::Endian(bool littleEndian) : littleEndian_(littleEndian) {}

    bool Endian::getLittleEndian() const {
        return littleEndian_;
    }

    bool Endian::operator==(const Endian& other) const { return littleEndian_ == other.getLittleEndian(); }


    // WriteBuffer
    const std::vector<uint8_t> WriteBuffer::zeroBuffer_(8, 0);

    WriteBuffer::WriteBuffer(int64_t startCapacity) : buffer_(startCapacity), eightBytes_(8), eightBytesAsList_(eightBytes_) {
        assert(startCapacity > 0);
    }

    WriteBuffer::WriteBuffer(std::vector<uint8_t>& buffer, std::vector<uint8_t>& eightBytes, std::vector<uint8_t>& eightBytesAsList)
        : buffer_(std::move(buffer)), eightBytes_(std::move(eightBytes)), eightBytesAsList_(std::move(eightBytesAsList)) {
            std::cout<< "buffer size"<< buffer_.size() << std::endl;
        }

    void WriteBuffer::add(int64_t byte) {
        if (currentSize_ == static_cast<int64_t>(buffer_.size())) {
            resize();
        }
        buffer_[currentSize_] = byte;
        currentSize_ += 1;
    }

    void WriteBuffer::append(const std::vector<uint8_t>& other) {
        int64_t newSize = currentSize_ + other.size();
        if (newSize >= static_cast<int64_t>(buffer_.size())) {
            resize(newSize);
        }
        std::copy_backward(other.begin(), other.begin() + newSize - currentSize_, buffer_.begin() + newSize);
        currentSize_ += other.size();
    }

    void WriteBuffer::addAll(const std::vector<uint8_t>& data, int64_t start, std::optional<int64_t> end) {
        int64_t newEnd = end.has_value() ? end.value() : eightBytesAsList_.size();
        int64_t newSize = currentSize_ + newEnd - start;
        if (newSize >= static_cast<int64_t>(buffer_.size())) {
            resize(newSize);
        }
        std::copy(data.begin(), data.begin() + newSize - currentSize_, buffer_.begin() + currentSize_);
        currentSize_ = newSize;
    }

    void WriteBuffer::resize(std::optional<int64_t> requiredLength) {
        int64_t doubleLength = buffer_.size() * 2;
        int64_t newLength = std::max(requiredLength.has_value() ? requiredLength.value() : 0, doubleLength);

        std::vector<uint8_t> newBuffer(newLength);
        std::copy_backward(buffer_.begin(), buffer_.begin() + (buffer_.size() - 0), newBuffer.begin() + buffer_.size());
        buffer_ = newBuffer;
    }

    void WriteBuffer::alignTo(int64_t alignment) {
        int64_t mod = currentSize_ % alignment;
        if (mod != 0) {
            addAll(zeroBuffer_, 0, alignment - mod);
        }
    }

    void WriteBuffer::putUint8(int64_t byte) {
        assert(!isDone_);
        add(byte);
    }

    void WriteBuffer::putUint16(int64_t value, std::optional<Endian> endian) {
        assert(!isDone_);
        Endian useEndian = endian.has_value() ? endian.value() : Endian::host;
        if (useEndian == Endian::little) {
            eightBytes_[0] = value & 0xFF;
            eightBytes_[1] = (value >> 8) & 0xFF;
        } else {
            eightBytes_[0] = (value >> 8) & 0xFF;
            eightBytes_[1] = value & 0xFF;
        }
        eightBytesAsList_ = eightBytes_;
        addAll(eightBytesAsList_, 0, 2);
    }

    void WriteBuffer::putUint32(int64_t value, std::optional<Endian> endian) {
        assert(!isDone_);
        Endian useEndian = endian.has_value() ? endian.value() : Endian::host;
        if (useEndian == Endian::little) {
            eightBytes_[0] = value & 0xFF;
            eightBytes_[1] = (value >> 8) & 0xFF;
            eightBytes_[2] = (value >> 16) & 0xFF;
            eightBytes_[3] = (value >> 24) & 0xFF;
        } else {
            eightBytes_[0] = (value >> 24) & 0xFF;
            eightBytes_[1] = (value >> 16) & 0xFF;
            eightBytes_[2] = (value >> 8) & 0xFF;
            eightBytes_[3] = value & 0xFF;
        }
        eightBytesAsList_ = eightBytes_;
        addAll(eightBytesAsList_, 0, 4);
    }

    void WriteBuffer::putInt32(int64_t value, std::optional<Endian> endian) {
        assert(!isDone_);
        Endian useEndian = endian.has_value() ? endian.value() : Endian::host;
        if (useEndian == Endian::little) {
            eightBytes_[0] = value & 0xFF;
            eightBytes_[1] = (value >> 8) & 0xFF;
            eightBytes_[2] = (value >> 16) & 0xFF;
            eightBytes_[3] = (value >> 24) & 0xFF;
        } else {
            eightBytes_[0] = (value >> 24) & 0xFF;
            eightBytes_[1] = (value >> 16) & 0xFF;
            eightBytes_[2] = (value >> 8) & 0xFF;
            eightBytes_[3] = value & 0xFF;
        }
        eightBytesAsList_ = eightBytes_;
        addAll(eightBytesAsList_, 0, 4);
    }

    void WriteBuffer::putInt64(int64_t value, std::optional<Endian> endian) {
        assert(!isDone_);
        Endian useEndian = endian.has_value() ? endian.value() : Endian::host;
        if (useEndian == Endian::little) {
            for (int i = 0; i < 8; i++) {
                eightBytes_[i] = (value >> (i * 8)) & 0xFF;
            }
        } else {
            for (int i = 0; i < 8; i++) {
                eightBytes_[i] = (value >> ((7 - i) * 8)) & 0xFF;
            }
        }
        eightBytesAsList_ = eightBytes_;
        addAll(eightBytesAsList_, 0, 8);
    }

    void WriteBuffer::putFloat64(double value, std::optional<Endian> endian) {
        assert(!isDone_);
        alignTo(8);
        uint64_t intVal;
        Endian useEndian = endian.has_value() ? endian.value() : Endian::host;
        if (useEndian == Endian::little) {
            std::memcpy(&intVal, &value, sizeof(double));
            for (int i = 0; i < 8; i++) {
                eightBytes_[i] = (intVal >> (i * 8)) & 0xFF;
            }
        } else {
            std::memcpy(&intVal, &value, sizeof(double));
            for (int i = 0; i < 8; i++) {
                eightBytes_[i] = (intVal >> ((7 - i) * 8)) & 0xFF;
            }
        }
        eightBytesAsList_ = eightBytes_;
        addAll(eightBytesAsList_);
    }

    void WriteBuffer::putUint8List(const std::vector<uint8_t>& list) {
        assert(!isDone_);
        append(list);
    }

    void WriteBuffer::putInt32List(const std::vector<int32_t>& list) {
        assert(!isDone_);
        alignTo(4);
        std::vector<uint8_t> bytes;
        for (int32_t value : list) {
            for (int i = 0; i < 4; i++) {
                bytes.push_back((value >> (i * 8)) & 0xFF);
            }
        }
        append(bytes);
    }

    void WriteBuffer::putInt64List(const std::vector<int64_t>& list) {
        assert(!isDone_);
        alignTo(8);
        std::vector<uint8_t> bytes;
        for (int64_t value : list) {
            for (int i = 0; i < 8; i++) {
                bytes.push_back((value >> (i * 8)) & 0xFF);
            }
        }
        append(bytes);
    }

    void WriteBuffer::putFloat32List(const std::vector<float>& list) {
        assert(!isDone_);
        alignTo(4);
        std::vector<uint8_t> bytes;
        for (float value : list) {
            uint32_t intVal;
            std::memcpy(&intVal, &value, sizeof(float));
            for (int i = 0; i < 4; i++) {
                bytes.push_back((intVal >> (i * 8)) & 0xFF);
            }
        }
        append(bytes);
    }

    void WriteBuffer::putFloat64List(const std::vector<double>& list) {
        assert(!isDone_);
        alignTo(8);
        std::vector<uint8_t> bytes;
        for (double value : list) {
            uint64_t intVal;
            std::memcpy(&intVal, &value, sizeof(double));
            for (int i = 0; i < 8; i++) {
                bytes.push_back((intVal >> (i * 8)) & 0xFF);
            }
        }
        append(bytes);
    }

    std::vector<uint8_t> WriteBuffer::done() {
        if (isDone_) {
            // TODO replace with throw error
            std::cerr<< "done() must not be called more than once on the same WriteBuffer" << std::endl;
            return std::vector<uint8_t> {};
        }
        std::vector<uint8_t> result(buffer_.begin(), buffer_.begin() + currentSize_);
        buffer_.clear();
        isDone_ = true;
        return result;
    }

    // ReadBuffer
    ReadBuffer::ReadBuffer(std::vector<uint8_t>& data): data_(data) {}

    bool ReadBuffer::hasRemaining() const {
        return position_ < static_cast<int64_t>(data_.size());
    }

    int64_t ReadBuffer::getUint8() {
        return data_[position_++];
    }

    int64_t ReadBuffer::getUint16(std::optional<Endian> endian) {
        Endian useEndian = endian.has_value() ? endian.value() : Endian::host;
        int64_t value = (data_[position_] | (data_[position_ + 1] << 8));
        if (useEndian == Endian::big) {
            value = ((value & 0xFF) << 8) | ((value >> 8) & 0xFF);
        }
        position_ += 2;
        return value;
    }

    int64_t ReadBuffer::getUint32(std::optional<Endian> endian) {
        int value = (data_[position_] | (data_[position_ + 1] << 8) | (data_[position_ + 2] << 16) | (data_[position_ + 3] << 24));
        Endian useEndian = endian.has_value() ? endian.value() : Endian::host;
        if (useEndian == Endian::big) {
            value = ((value & 0xFF) << 24) | ((value & 0xFF00) << 8) | ((value & 0xFF0000) >> 8) | ((value & 0xFF000000) >> 24);
        }
        position_ += 4;
        return value;
    }

    int64_t ReadBuffer::getInt32(std::optional<Endian> endian) {
        int value = static_cast<int32_t>(getUint32(endian));
        return value;
    }

    int64_t ReadBuffer::getInt64(std::optional<Endian> endian) {
        uint64_t value = (static_cast<uint64_t>(data_[position_]) |
                          (static_cast<uint64_t>(data_[position_ + 1]) << 8) |
                          (static_cast<uint64_t>(data_[position_ + 2]) << 16) |
                          (static_cast<uint64_t>(data_[position_ + 3]) << 24) |
                          (static_cast<uint64_t>(data_[position_ + 4]) << 32) |
                          (static_cast<uint64_t>(data_[position_ + 5]) << 40) |
                          (static_cast<uint64_t>(data_[position_ + 6]) << 48) |
                          (static_cast<uint64_t>(data_[position_ + 7]) << 56));
        Endian useEndian = endian.has_value() ? endian.value() : Endian::host;
        if (useEndian == Endian::big) {
            value = ((value & 0xFF) << 56) | ((value & 0xFF00) << 40) | ((value & 0xFF0000) << 24) | ((value & 0xFF000000) << 8) |
                    ((value & 0xFF00000000) >> 8) | ((value & 0xFF0000000000) >> 24) | ((value & 0xFF000000000000) >> 40) | ((value & 0xFF00000000000000) >> 56);
        }
        position_ += 8;
        return static_cast<int64_t>(value);
    }

    double ReadBuffer::getFloat64(std::optional<Endian> endian) {
        alignTo(8);
        uint64_t value = (static_cast<uint64_t>(data_[position_]) |
                          (static_cast<uint64_t>(data_[position_ + 1]) << 8) |
                          (static_cast<uint64_t>(data_[position_ + 2]) << 16) |
                          (static_cast<uint64_t>(data_[position_ + 3]) << 24) |
                          (static_cast<uint64_t>(data_[position_ + 4]) << 32) |
                          (static_cast<uint64_t>(data_[position_ + 5]) << 40) |
                          (static_cast<uint64_t>(data_[position_ + 6]) << 48) |
                          (static_cast<uint64_t>(data_[position_ + 7]) << 56));
        Endian useEndian = endian.has_value() ? endian.value() : Endian::host;
        if (useEndian == Endian::big) {
            value = ((value & 0xFF) << 56) | ((value & 0xFF00) << 40) | ((value & 0xFF0000) << 24) | ((value & 0xFF000000) << 8) |
                    ((value & 0xFF00000000) >> 8) | ((value & 0xFF0000000000) >> 24) | ((value & 0xFF000000000000) >> 40) | ((value & 0xFF00000000000000) >> 56);
        }
        double result;
        std::memcpy(&result, &value, sizeof(double));
        position_ += 8;
        return result;
    }

    std::vector<uint8_t> ReadBuffer::getUint8List(int64_t length) {
        std::vector<uint8_t> list(data_.begin() + position_, data_.begin() + position_ + length);
        position_ += length;
        return list;
    }

    std::vector<int32_t> ReadBuffer::getInt32List(int64_t length) {
        alignTo(4);
        std::vector<int32_t> list;
        for (int64_t i = 0; i < length; i++) {
            int64_t value = (data_[position_] | (data_[position_ + 1] << 8) | (data_[position_ + 2] << 16) | (data_[position_ + 3] << 24));
            list.push_back(value);
            position_ += 4;
        }
        return list;
    }

    std::vector<int64_t> ReadBuffer::getInt64List(int64_t length) {
        alignTo(8);
        std::vector<int64_t> list;
        for (int i = 0; i < length; i++) {
            uint64_t value = (static_cast<uint64_t>(data_[position_]) |
                              (static_cast<uint64_t>(data_[position_ + 1]) << 8) |
                              (static_cast<uint64_t>(data_[position_ + 2]) << 16) |
                              (static_cast<uint64_t>(data_[position_ + 3]) << 24) |
                              (static_cast<uint64_t>(data_[position_ + 4]) << 32) |
                              (static_cast<uint64_t>(data_[position_ + 5]) << 40) |
                              (static_cast<uint64_t>(data_[position_ + 6]) << 48) |
                              (static_cast<uint64_t>(data_[position_ + 7]) << 56));
            list.push_back(static_cast<int64_t>(value));
            position_ += 8;
        }
        return list;
    }

    std::vector<float> ReadBuffer::getFloat32List(int64_t length) {
        alignTo(4);
        std::vector<float> list;
        for (int i = 0; i < length; i++) {
            uint32_t value = (data_[position_] | (data_[position_ + 1] << 8) | (data_[position_ + 2] << 16) | (data_[position_ + 3] << 24));
            float result;
            std::memcpy(&result, &value, sizeof(float));
            list.push_back(result);
            position_ += 4;
        }
        return list;
    }

    std::vector<double> ReadBuffer::getFloat64List(int64_t length) {
        alignTo(8);
        std::vector<double> list;
        for (int i = 0; i < length; i++) {
            uint64_t value = (static_cast<uint64_t>(data_[position_]) |
                              (static_cast<uint64_t>(data_[position_ + 1]) << 8) |
                              (static_cast<uint64_t>(data_[position_ + 2]) << 16) |
                              (static_cast<uint64_t>(data_[position_ + 3]) << 24) |
                              (static_cast<uint64_t>(data_[position_ + 4]) << 32) |
                              (static_cast<uint64_t>(data_[position_ + 5]) << 40) |
                              (static_cast<uint64_t>(data_[position_ + 6]) << 48) |
                              (static_cast<uint64_t>(data_[position_ + 7]) << 56));
            double result;
            std::memcpy(&result, &value, sizeof(double));
            list.push_back(result);
            position_ += 8;
        }
        return list;
    }

    void ReadBuffer::alignTo(int64_t alignment) {
        int64_t mod = position_ % alignment;
        if (mod != 0) {
            position_ += alignment - mod;
        }
    }

} // namespace keels
