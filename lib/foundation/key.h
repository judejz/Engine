#ifndef KEY_H
#define KEY_H

#include <string>
#include <typeinfo>
#include <functional>
#include <memory>

namespace keels {
    enum class Type {
        STRING,
        KEY,
        LOCAL_KEY,
        UNIQUE_KEY,
        VALUE_KEY
    };

    // map for enum value to string
    extern std::unordered_map<Type, std::string> typeToString;

    // enum value to string
    std::string TypeToString(Type type);


    class Key {
    public:
        Key() = default;

        virtual ~Key() = default;

        virtual std::string ToString() const = 0; // 纯虚函数

        Type GetType() const;
    };

    // LocalKey 继承自 Key
    class LocalKey : public Key {
    public:
        LocalKey() : Key() {} // 构造函数

        Type GetType() const;
    };

    class UniqueKey : public LocalKey {
    public:
        UniqueKey() = default; // 默认构造函数

        std::string ToString() const override;

        Type GetType() const;
    };

    template <typename T>
    class ValueKey : public LocalKey {
    public:
        explicit ValueKey(const T& value) : value_(value) {} // 构造函数

        Type GetType() const {
            return Type::VALUE_KEY;
        }

        bool operator==(const ValueKey& other) const {
            return GetType() == other.GetType() && value_ == other.value_;
        }

        std::size_t HashCode() const {
            return std::hash<T>{}(value_) ^ static_cast<std::size_t>(GetType());
        }

        std::string ToString() const override {
            std::string valueString;
            if constexpr (std::is_same_v<T, std::string>) {
                valueString = "<'" + value_ + "'>";
            } else {
                valueString = "<" + std::to_string(value_) + ">";
            }

            return "[" + TypeToString(GetType()) + " " + valueString + "]";
        }

    private:
        const T value_;
    };
} // namespace keels

#endif // KEY_H