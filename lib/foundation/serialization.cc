#include "serialization.h"
#include <iostream>

namespace keels {
    WriteBuffer::WriteBuffer(int startCapacity) {
        assert(startCapacity > 0);
        std::vector<uint8_t> buffer(startCapacity);
        std::vector<uint8_t> eightBytes(8);
        *this = WriteBuffer(std::move(buffer), std::move(eightBytes));
    }

    WriteBuffer::WriteBuffer(std::vector<uint8_t> buffer, std::vector<uint8_t> eightBytes)
        : buffer_(std::move(buffer)), eightBytes_(std::move(eightBytes)), currentSize_(0), isDone_(false) {}

    void WriteBuffer::PutUint8(uint8_t byte) {
        assert(!isDone_);
        Add(byte);
    }

    void WriteBuffer::PutUint8List(const std::vector<uint8_t>& list) {
        assert(!isDone_);
        Append(list);
    }

    std::optional<std::vector<uint8_t>> WriteBuffer::Done() {
        if (isDone_) {
            return std::nullopt;
        }
        std::vector<uint8_t> result(buffer_.begin(), buffer_.begin() + currentSize_);
        buffer_.clear();
        currentSize_ = 0;
        isDone_ = true;
        return result;
    }

    void WriteBuffer::Add(uint8_t byte) {
        if (currentSize_ == buffer_.size()) {
            Resize();
        }
        buffer_[currentSize_++] = byte;
    }

    void WriteBuffer::Append(const std::vector<uint8_t>& list) {
        size_t newSize = currentSize_ + list.size();
        if (newSize > buffer_.size()) {
            Resize(newSize);
        }
        std::copy(list.begin(), list.end(), buffer_.begin() + currentSize_);
        currentSize_ += list.size();
    }

    void WriteBuffer::Resize(size_t minCapacity) {
        size_t newCapacity = buffer_.empty() ? 8 : buffer_.size() * 2;
        if (minCapacity > newCapacity) {
            newCapacity = minCapacity;
        }
        buffer_.resize(newCapacity);
    }
} // namespace keels
