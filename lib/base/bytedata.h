#ifndef BYTEDATA_H
#define BYTEDATA_H

#include <arpa/inet.h>
#include <cstdint>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <vector>

namespace keels {

enum class Endianness {
  HOST,    // littel endian
  NETWORK  // big endian
};

class ByteData {
 public:
  ByteData(size_t size) : buffer(size, 0) {}

  void setInt8(size_t index, int value) {
    if (index < buffer.size()) {
      buffer[index] = static_cast<uint8_t>(value);
    }
  }

  void setFloat32(size_t index,
                  float value,
                  Endianness endianness = Endianness::HOST) {
    if (index + 3 < buffer.size()) {
      float storageValue = (endianness == Endianness::HOST)
                               ? convertToNetworkEndianness(value)
                               : value;
      std::memcpy(&buffer[index], &storageValue, sizeof(float));
    }
  }

  float getFloat32(size_t index,
                   Endianness endianness = Endianness::HOST) const {
    if (index + 3 < buffer.size()) {
      float storageValue = 0;
      std::memcpy(&storageValue, &buffer[index], sizeof(float));
      return (endianness == Endianness::HOST)
                 ? convertToHostEndianness(storageValue)
                 : storageValue;
    }
    return -1.0f;
  }

  void setInt32(size_t index,
                int32_t value,
                Endianness endianness = Endianness::HOST) {
    if (index + sizeof(int32_t) <= buffer.size()) {
      int32_t storageValue =
          (endianness == Endianness::HOST) ? htonl(value) : value;
      std::memcpy(&buffer[index], &storageValue, sizeof(int32_t));
    }
  }

  int32_t getInt32(size_t index,
                   Endianness endianness = Endianness::HOST) const {
    if (index + 3 < buffer.size()) {
      int32_t storageValue = 0;
      std::memcpy(&storageValue, &buffer[index], sizeof(int32_t));
      return (endianness == Endianness::HOST) ? ntohl(storageValue)
                                              : storageValue;
    }
    return -1;
  }

  const std::vector<uint8_t>& getBuffer() const { return buffer; }

  int lengthInBytes() const { return buffer.size(); }

  uint8_t defaultValue = 0;  // delete in future

  uint8_t& operator[](size_t index) {
    if (index >= buffer.size()) {
      // throw std::out_of_range("Index out of range");
      return defaultValue;
    }
    return buffer[index];
  }

  const uint8_t& operator[](size_t index) const {
    if (index >= buffer.size()) {
      // throw std::out_of_range("Index out of range");
      return defaultValue;
    }
    return buffer[index];
  }

 private:
  std::vector<uint8_t> buffer;

  float convertToNetworkEndianness(float value) const {
    uint32_t intValue;
    std::memcpy(&intValue, &value, sizeof(float));
    intValue = htonl(intValue);
    std::memcpy(&value, &intValue, sizeof(float));
    return value;
  }

  float convertToHostEndianness(float value) const {
    uint32_t intValue;
    std::memcpy(&intValue, &value, sizeof(float));
    intValue = ntohl(intValue);
    std::memcpy(&value, &intValue, sizeof(float));
    return value;
  }
};
}  // namespace keels

#endif