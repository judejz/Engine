#include "key.h"

namespace keels {
    std::unordered_map<KeyType, std::string> keyTypeToString = {
        {KeyType::STRING, "STRING"},
        {KeyType::KEY, "KEY"},
        {KeyType::LOCAL_KEY, "LOCAL_KEY"},
        {KeyType::UNIQUE_KEY, "UNIQUE_KEY"},
        {KeyType::VALUE_KEY, "VALUE_KEY"}
    };

    std::string KeyTypeToString(KeyType type) {
        return keyTypeToString[type];
    }

    KeyType Key::GetType() const {
        return KeyType::KEY;
    }

    KeyType LocalKey::GetType() const {
        return KeyType::LOCAL_KEY;
    }

    KeyType UniqueKey::GetType() const {
        return KeyType::UNIQUE_KEY;
    }

    std::string UniqueKey::ToString() const {
        return "[#" + std::to_string(reinterpret_cast<uintptr_t>(this)) + "]";
    }
}