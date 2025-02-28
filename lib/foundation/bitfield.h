#ifndef FLUTTER_LIB_FOUNDATION_BITFIELD_H_
#define FLUTTER_LIB_FOUNDATION_BITFIELD_H_

#include <cassert>
#include <cstdint>

namespace keels {
    // The dart:io implementation of [bitfield.kMaxUnsignedSMI].
    extern const int64_t kMaxUnsignedSMI;

    // The dart:io implementation of [bitfield.Bitfield].
    template <typename T>
    class BitField {
    public:
        BitField(int64_t length) : length_(length), bits_(allZeros_){
            assert(length <= smiBits_);
        }

        BitField(int64_t length, bool value) : length_(length), bits_(value ? allOnes_ : allZeros_) {
            assert(length <= smiBits_);
        }

        bool operator[](int64_t index) const {
            assert(index >= 0 && index < length_);
            return (bits_ & (1ULL << index)) != 0;
        }

        void set(int64_t index, bool value) {
            assert(index >= 0 && index < length_);
            if (value) {
                bits_ |= (1ULL << index);
            } else {
                bits_ &= ~(1ULL << index);
            }
        }
    
        void reset(bool value = false) {
            bits_ = value ? allOnes_ : allZeros_;
        }

    private:
        // member
        int64_t length_;
        uint64_t  bits_;

        // see https://www.dartlang.org/articles/numeric-computation/#smis-and-mints
        static const int64_t smiBits_;
        static const int64_t allZeros_;
        static const int64_t allOnes_; 
    };

    template <typename T>
    const int64_t BitField<T>::smiBits_ = 62;

    template <typename T>
    const int64_t BitField<T>::allZeros_ = 0;

    template <typename T>
    const int64_t BitField<T>::allOnes_ = kMaxUnsignedSMI; 
} // namespace keels
#endif // FLUTTER_LIB_FOUNDATION_BITFIELD_H_