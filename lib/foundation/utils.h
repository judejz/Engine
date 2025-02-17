#ifndef FLUTTER_LIB_FOUNDATION_UTILS_H_
#define FLUTTER_LIB_FOUNDATION_UTILS_H_

#include <cstdint>

namespace keels {
    class Endian {
    public:
        static const Endian big;
        static const Endian little;
        static const Endian host;

        bool getLittleEndian() const;

        bool operator==(const Endian& other) const;
    private:
        Endian(bool littleEndian);
        bool littleEndian_;
    };
} // namespace keels
#endif //FLUTTER_LIB_FOUNDATION_UTILS_H_