#ifndef DURATION_H
#define DURATION_H

#include <chrono>
#include <string>

namespace keels {

class Duration {
public:
    Duration() : duration_(0) {}
    explicit Duration(int64_t microseconds) : duration_(microseconds) {}
    explicit Duration(std::chrono::milliseconds ms) : duration_(ms.count() * 1000) {}

    int64_t inMicroseconds() const { return duration_; }
    int64_t inMilliseconds() const { return duration_ / 1000; }
    int64_t inSeconds() const { return duration_ / 1000000; }

    Duration operator+(const Duration& other) const {
        return Duration(duration_ + other.duration_);
    }

    Duration operator-(const Duration& other) const {
        return Duration(duration_ - other.duration_);
    }

    bool operator==(const Duration& other) const {
        return duration_ == other.duration_;
    }

    bool operator!=(const Duration& other) const {
        return duration_ != other.duration_;
    }

    bool operator <(const Duration& other) const {
        return this->duration_ < other.duration_;
    }

    bool operator >(const Duration& other) const {
        return this->duration_ > other.duration_;
    }

    bool operator <=(const Duration& other) const {
        return this->duration_ <= other.duration_;
    }

    bool operator >=(const Duration& other) const {
        return this->duration_ >= other.duration_;
    }

    std::string toString() const {
        return "Duration(" + std::to_string(duration_) + " microseconds)";
    }

    static Duration Zero() {
        return Duration(0);
    }

private:
    int64_t duration_; // in microseconds
};

} // namespace keels

#endif // DURATION_H
