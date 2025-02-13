#include "bitfield.h"
// [TODO] temporarily to ignore compiling error caused by:
//        unused private field, ChangeNotifier::debugDisposed_, which is only used in assertion
#pragma clang diagnostic ignored "-Wunused-private-field"
namespace keels {
    extern const int64_t kMaxUnsignedSMI = 0x3FFFFFFFFFFFFFFF;

    // BitField
    bool BitField::operator[](int64_t index) const {
        // assert(index >= 0 && index < length_);
        return (bits_ & (1ULL << index)) != 0;
    }

    void BitField::set(int64_t index, bool value) {
        // assert(index >= 0 && index < length_);
        if (value) {
            bits_ |= (1ULL << index);
        } else {
            bits_ &= ~(1ULL << index);
        }
    }

    void BitField::reset(bool value) {
        bits_ = value ? allOnes_ : allZeros_;
    }

    const int64_t BitField::smiBits_ = 62;

    const int64_t BitField::allZeros_ = 0;

    const int64_t BitField::allOnes_ = kMaxUnsignedSMI; 
}