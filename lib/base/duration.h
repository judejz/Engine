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

    bool isValid() const {
        return duration_ >= 0;
    }

    std::string toString() const {
        return "Duration(" + std::to_string(duration_) + " microseconds)";
    }

    static Duration Zero() {
        return Duration(0);
    }

    static Duration OneDay() { return Duration(24 * 60 * 60 * 1000000LL); }

    static Duration OneHour() { return Duration(60 * 60 * 1000000LL); }

    static Duration OneMinute() { return Duration(60 * 1000000LL); }

    static Duration Now() {
        return Duration(std::chrono::duration_cast<std::chrono::microseconds>(
                            std::chrono::system_clock::now().time_since_epoch())
                            .count());
    }

    static Duration FromMilliseconds(int64_t milliseconds) {
        return Duration(milliseconds * 1000LL);
    }
    static Duration FromSeconds(int64_t seconds) {
        return Duration(seconds * 1000000LL);
    }
    static Duration FromMinutes(int64_t minutes) {
        return Duration(minutes * 60 * 1000000LL);
    }

    static Duration Invalid() {
        return Duration(-1);
    }

private:
    int64_t duration_; // in microseconds
};

} // namespace keels

#endif // DURATION_H
