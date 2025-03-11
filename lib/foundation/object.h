#ifndef FLUTTER_LIB_FOUNDATION_OBJECT_H_
#define FLUTTER_LIB_FOUNDATION_OBJECT_H_

#include <string>
#include <memory>

namespace keels {
    template <typename T, typename = void>
    struct supportGetType : std::false_type {};

    template <typename T>
    struct supportGetType<T, std::void_t<decltype(std::is_same_v<std::string, decltype(std::declval<T>().getType())>)>> 
        : std::bool_constant<std::is_same_v<std::string, decltype(std::declval<T>().getType())>> {};

    template <typename T>
    std::string objectRuntimeType(const std::shared_ptr<T>& object, const std::string& optimizedValue) {
        if (!object) {
            return optimizedValue;
        }
        std::string result = optimizedValue;
        assert([&](){
            if constexpr (supportGetType<T>::value) {
                result = object->getType();
            }
            return true;
        }());
        return result;
    }
} // namespace keels
#endif // FLUTTER_LIB_FOUNDATION_OBJECT_H_