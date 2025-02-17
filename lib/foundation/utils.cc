#include "utils.h"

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
} // namespace keels