#include "key.h"

namespace keels {
    std::unordered_map<Type, std::string> typeToString = {
        {Type::STRING, "STRING"},
        {Type::KEY, "KEY"},
        {Type::LOCAL_KEY, "LOCAL_KEY"},
        {Type::UNIQUE_KEY, "UNIQUE_KEY"},
        {Type::VALUE_KEY, "VALUE_KEY"}
    };

    std::string TypeToString(Type type) {
        return typeToString[type];
    }

    Type Key::GetType() const {
        return Type::KEY;
    }

    Type LocalKey::GetType() const {
        return Type::LOCAL_KEY;
    }

    Type UniqueKey::GetType() const {
        return Type::UNIQUE_KEY;
    }

    std::string UniqueKey::ToString() const {
        return "[#" + std::to_string(reinterpret_cast<uintptr_t>(this)) + "]";
    }
}