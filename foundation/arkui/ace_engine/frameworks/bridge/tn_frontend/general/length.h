// #ifndef TNFRONTEND_LENGTH_H
// #define TNFRONTEND_LENGTH_H

// #include <cstddef>
// #include <cstdint>

// namespace OHOS::Ace::Framework::TNFrontend {
// enum class Unit {
//     UNKNOWN = 0,
//     VP,
//     PX,
//     PERCENT,
// };

// class Length final {
// public:
//     Length() : unit_(Unit::UNKNOWN), value_(0) {}
//     explicit Length(float value) : unit_(Unit::VP), value_(value) {}
//     Length(Unit unit, float value) : unit_(unit), value_(value) {}

//     Unit GetUnit() const;
//     float GetValue() const;
//     Length ToPx() const;

// private:
//     Unit unit_ = Unit::PX;
//     float value_ = NAN;
// };
// } // namespace OHOS::Ace::Framework::TNFrontend

// #endif // TNFRONTEND_LENGTH_H