#ifndef FLUTTER_LIB_FOUNDATION_BITFIELD_H_
#define FLUTTER_LIB_FOUNDATION_BITFIELD_H_

#include <cassert>
#include <cstdint>

namespace keels {
    // The dart:io implementation of [bitfield.kMaxUnsignedSMI].
    extern const int64_t kMaxUnsignedSMI;

    // The dart:io implementation of [bitfield.Bitfield].
    class BitField {
    public:
        BitField(int64_t length) : length_(length), bits_(allZeros_) {
            assert(length <= smiBits_);
        }

        BitField(int64_t length, bool value) : length_(length), bits_(value ? allOnes_ : allZeros_) {
            assert(length <= smiBits_);
        }

        bool operator[](int64_t index) const;

        void set(int64_t index, bool value);
    
        void reset(bool value = false);

    private:
        // member
        [[maybe_unused]] int64_t length_;
        uint64_t  bits_;

        // see https://www.dartlang.org/articles/numeric-computation/#smis-and-mints
        static const int64_t smiBits_;
        static const int64_t allZeros_;
        static const int64_t allOnes_; 
    };
} // namespace keels
#endif // FLUTTER_LIB_FOUNDATION_BITFIELD_H_