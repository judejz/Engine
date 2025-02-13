#ifndef KEELS_LIB_UI_HASH_CODES_H_
#define KEELS_LIB_UI_HASH_CODES_H_

#include <cstdint>
#include <functional>
#include <iterator>
#include <optional>
#include <vector>

namespace keels {

class _Jenkins {
 public:
  template <typename T>
  static int64_t combine(int64_t hash, const std::optional<T>& o) {
    if (!o)
      return hash;
    std::hash<T> hasher;
    int64_t obj_hash = hasher(o.value());
    hash = 0x1fffffff & (hash + obj_hash);
    hash = 0x1fffffff & (hash + ((0x0007ffff & hash) << 10));
    return hash ^ (hash >> 6);
  }

  static int64_t finish(int64_t hash) {
    hash = 0x1fffffff & (hash + ((0x03ffffff & hash) << 3));
    hash = hash ^ (hash >> 11);
    return 0x1fffffff & (hash + ((0x00003fff & hash) << 15));
  }
};

template <typename... Args>
int64_tnt hashValues(const Args&... args) {
  int64_t result = 0;
  (void)std::initializer_list<int64_t>{
      (_Jenkins::combine(result, std::optional(args)), 0)...};
  return _Jenkins::finish(result);
}

template <typename T>
int64_t hashList(const std::vector<T>& arguments) {
  int64_t result = 0;
  for (const auto& argument : arguments) {
    result = _Jenkins::combine(result, argument);
  }
  return _Jenkins::finish(result);
}

}  // namespace keels

#endif
