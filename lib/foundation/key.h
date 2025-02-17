#ifndef FLUTTER_LIB_FOUNDATION_KEY_H_
#define FLUTTER_LIB_FOUNDATION_KEY_H_

#include <string>
#include <typeinfo>
#include <functional>
#include <memory>

namespace keels {
    enum class KeyType {
        STRING,
        KEY,
        LOCAL_KEY,
        UNIQUE_KEY,
        VALUE_KEY
    };

    // map for enum value to string
    extern std::unordered_map<KeyType, std::string> keyTypeToString;

    // enum value to string
    std::string KeyTypeToString(KeyType type);

    class Key {
    public:
        Key() = default;

        virtual ~Key() = default;

        virtual std::string ToString() const = 0;

        virtual KeyType GetType() const;
    };

    class LocalKey : public Key {
    public:
        LocalKey() : Key() {}

        KeyType GetType() const override;
    };

    class UniqueKey : public LocalKey {
    public:
        UniqueKey() = default;

        std::string ToString() const override;

        KeyType GetType() const override;
    };

    template <typename T>
    class ValueKey : public LocalKey {
    public:
        explicit ValueKey(const T& value) : value_(value) {}

        KeyType GetType() const override {
            return KeyType::VALUE_KEY;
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

            return "[" + KeyTypeToString(GetType()) + " " + valueString + "]";
        }

    private:
        const T value_;
    };
} // namespace keels

#endif // FLUTTER_LIB_FOUNDATION_KEY_H_