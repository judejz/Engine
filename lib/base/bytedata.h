#ifndef FLUTTER_LIB_BASE_BYTEDATA_H_
#define FLUTTER_LIB_BASE_BYTEDATA_H_

#include <cstdint>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <vector>

namespace keels {
enum class Endianness { BIG, LITTLE };
class ByteData {
 public:
  ByteData(size_t size = 0) : buffer(size, 0) {}
  ByteData(const std::vector<uint8_t>& d) : buffer(d) {}
  ByteData(std::vector<uint8_t>&& d) : buffer(std::move(d)) {}
  ByteData& operator=(const std::vector<uint8_t>& d) {
    buffer = d;
    return *this;
  }
  ByteData& operator=(std::vector<uint8_t>&& d) {
    buffer = std::move(d);
    return *this;
  }

  bool operator==(const ByteData& other) const {
    if (buffer.size() != other.buffer.size()) {
      return false;
    }
    for (size_t i = 0; i < buffer.size(); i++) {
      if (buffer[i] != other.buffer[i]) {
        return false;
      }
    }
    return true;
  }
  bool operator!=(const ByteData& other) const { return !(*this == other); }

  void setInt8(size_t index, int8_t value) {
    if (index < buffer.size()) {
      buffer[index] = static_cast<uint8_t>(value);
    }
  }

  int8_t getInt8(size_t index) const {
    if (index < buffer.size()) {
      return static_cast<int8_t>(buffer[index]);
    }
    return -1;  // TODO: throw exception
  }

  void setFloat32(size_t index,
                  float value,
                  Endianness endianness = Endianness::LITTLE) {
    if (index + sizeof(float) < buffer.size()) {
      float storageValue = (endianness == Endianness::LITTLE)
                               ? value
                               : convertToNetworkEndianness(value);
      std::memcpy(&buffer[index], &storageValue, sizeof(float));
    }
  }

  float getFloat32(size_t index,
                   Endianness endianness = Endianness::LITTLE) const {
    if (index + sizeof(float) < buffer.size()) {
      float storageValue = 0;
      std::memcpy(&storageValue, &buffer[index], sizeof(float));
      return (endianness == Endianness::LITTLE)
                 ? storageValue
                 : convertToHostEndianness(storageValue);
    }
    return -1.0f;
  }

  void setInt32(size_t index,
                int32_t value,
                Endianness endianness = Endianness::LITTLE) {
    if (index + sizeof(int32_t) <= buffer.size()) {
      int32_t storageValue =
          (endianness == Endianness::LITTLE) ? value : htonl_(value);
      std::memcpy(&buffer[index], &storageValue, sizeof(int32_t));
    }
  }

  int32_t getInt32(size_t index,
                   Endianness endianness = Endianness::LITTLE) const {
    if (index + sizeof(int32_t) < buffer.size()) {
      int32_t storageValue = 0;
      std::memcpy(&storageValue, &buffer[index], sizeof(int32_t));
      return (endianness == Endianness::LITTLE) ? storageValue
                                                : ntohl_(storageValue);
    }
    return -1;
  }

  void setInt64(size_t index,
                int64_t value,
                Endianness endianness = Endianness::LITTLE) {
    if (index + sizeof(int64_t) <= buffer.size()) {
      int64_t storageValue =
          (endianness == Endianness::LITTLE) ? htonl64_(value) : value;
      std::memcpy(&buffer[index], &storageValue, sizeof(int64_t));
    }
  }

  int64_t getInt64(size_t index,
                   Endianness endianness = Endianness::LITTLE) const {
    if (index + sizeof(int64_t) <= buffer.size()) {
      int64_t storageValue = 0;
      std::memcpy(&storageValue, &buffer[index], sizeof(int64_t));
      return (endianness == Endianness::LITTLE) ? ntohl64_(storageValue)
                                                : storageValue;
    }
    return -1;  // TODO: throw exception
  }

  void setFloat64(size_t index,
                  double value,
                  Endianness endianness = Endianness::LITTLE) {
    if (index + sizeof(double) <= buffer.size()) {
      double storageValue = (endianness == Endianness::LITTLE)
                                ? convertToNetworkEndianness64(value)
                                : value;
      std::memcpy(&buffer[index], &storageValue, sizeof(double));
    }
  }

  double getFloat64(size_t index,
                    Endianness endianness = Endianness::LITTLE) const {
    if (index + sizeof(double) <= buffer.size()) {
      double storageValue = 0;
      std::memcpy(&storageValue, &buffer[index], sizeof(double));
      return (endianness == Endianness::LITTLE)
                 ? convertToHostEndianness64(storageValue)
                 : storageValue;
    }
    return -1.0;  // TODO: throw exception
  }

  void setUint64(size_t index,
                 uint64_t value,
                 Endianness endianness = Endianness::LITTLE) {
    if (index + sizeof(uint64_t) <= buffer.size()) {
      uint64_t storageValue =
          (endianness == Endianness::LITTLE) ? htonl64_(value) : value;
      std::memcpy(&buffer[index], &storageValue, sizeof(uint64_t));
    }
  }

  uint64_t getUint64(size_t index,
                     Endianness endianness = Endianness::LITTLE) const {
    if (index + sizeof(uint64_t) <= buffer.size()) {
      uint64_t storageValue = 0;
      std::memcpy(&storageValue, &buffer[index], sizeof(uint64_t));
      return (endianness == Endianness::LITTLE) ? ntohl64_(storageValue)
                                                : storageValue;
    }
    return 0;  // TODO: throw exception
  }

  void setUFloat64(size_t index,
                   double value,
                   Endianness endianness = Endianness::LITTLE) {
    if (index + sizeof(double) <= buffer.size()) {
      double storageValue = (endianness == Endianness::LITTLE)
                                ? convertToNetworkEndianness64(value)
                                : value;
      std::memcpy(&buffer[index], &storageValue, sizeof(double));
    }
  }

  double getUFloat64(size_t index,
                     Endianness endianness = Endianness::LITTLE) const {
    if (index + sizeof(double) <= buffer.size()) {
      double storageValue = 0;
      std::memcpy(&storageValue, &buffer[index], sizeof(double));
      return (endianness == Endianness::LITTLE)
                 ? convertToHostEndianness64(storageValue)
                 : storageValue;
    }
    return 0.0;  // TODO: throw exception
  }

  const std::vector<uint8_t>& getBuffer() const { return buffer; }

  int64_t lengthInBytes() const { return buffer.size(); }

  // FIXME: delete in future
  uint8_t defaultValue = 0;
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
  const uint8_t* data() const { return buffer.data(); }

  // TODO complete in future
  static ByteData view(std::shared_ptr<ByteData> buffer,
                       int64_t offsetInBytes = 0,
                       int64_t length = 0) {
    return *buffer;
  }

 private:
  std::vector<uint8_t> buffer;

  uint32_t htonl_(uint32_t hostlong) const {
    return ((hostlong >> 24) & 0x000000FF) | ((hostlong >> 8) & 0x0000FF00) |
           ((hostlong << 8) & 0x00FF0000) | ((hostlong << 24) & 0xFF000000);
  }

  uint32_t ntohl_(uint32_t netlong) const {
    return ((netlong >> 24) & 0x000000FF) | ((netlong >> 8) & 0x0000FF00) |
           ((netlong << 8) & 0x00FF0000) | ((netlong << 24) & 0xFF000000);
  }

  uint64_t htonl64_(uint64_t hostlong) const {
    return ((hostlong >> 56) & 0x00000000000000FF) |
           ((hostlong >> 40) & 0x000000000000FF00) |
           ((hostlong >> 24) & 0x0000000000FF0000) |
           ((hostlong >> 8) & 0x00000000FF000000) |
           ((hostlong << 8) & 0x000000FF00000000) |
           ((hostlong << 24) & 0x0000FF0000000000) |
           ((hostlong << 40) & 0x00FF000000000000) |
           ((hostlong << 56) & 0xFF00000000000000);
  }

  uint64_t ntohl64_(uint64_t netlong) const {
    return ((netlong >> 56) & 0x00000000000000FF) |
           ((netlong >> 40) & 0x000000000000FF00) |
           ((netlong >> 24) & 0x0000000000FF0000) |
           ((netlong >> 8) & 0x00000000FF000000) |
           ((netlong << 8) & 0x000000FF00000000) |
           ((netlong << 24) & 0x0000FF0000000000) |
           ((netlong << 40) & 0x00FF000000000000) |
           ((netlong << 56) & 0xFF00000000000000);
  }

  float convertToNetworkEndianness(float value) const {
    uint32_t intValue;
    std::memcpy(&intValue, &value, sizeof(float));
    intValue = htonl_(intValue);
    std::memcpy(&value, &intValue, sizeof(float));
    return value;
  }

  float convertToHostEndianness(float value) const {
    uint32_t intValue;
    std::memcpy(&intValue, &value, sizeof(float));
    intValue = ntohl_(intValue);
    std::memcpy(&value, &intValue, sizeof(float));
    return value;
  }

  double convertToNetworkEndianness64(double value) const {
    uint64_t intValue;
    std::memcpy(&intValue, &value, sizeof(double));
    intValue = htonl64_(intValue);
    std::memcpy(&value, &intValue, sizeof(double));
    return value;
  }

  double convertToHostEndianness64(double value) const {
    uint64_t intValue;
    std::memcpy(&intValue, &value, sizeof(double));
    intValue = ntohl64_(intValue);
    std::memcpy(&value, &intValue, sizeof(double));
    return value;
  }
};
}  // namespace keels

#endif