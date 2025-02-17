#ifndef FLUTTER_LIB_FOUNDATION_UNICODE_H_
#define FLUTTER_LIB_FOUNDATION_UNICODE_H_

#include <string>

class Unicode {
 public:
  // 删除拷贝构造函数和赋值运算符
  Unicode(const Unicode&) = delete;
  Unicode& operator=(const Unicode&) = delete;

  // Unicode 常量
  static const std::string LRE;  // U+202A LEFT-TO-RIGHT EMBEDDING
  static const std::string RLE;  // U+202B RIGHT-TO-LEFT EMBEDDING
  static const std::string PDF;  // U+202C POP DIRECTIONAL FORMATTING
  static const std::string LRO;  // U+202D LEFT-TO-RIGHT OVERRIDE
  static const std::string RLO;  // U+202E RIGHT-TO-LEFT OVERRIDE
  static const std::string LRI;  // U+2066 LEFT-TO-RIGHT ISOLATE
  static const std::string RLI;  // U+2067 RIGHT-TO-LEFT ISOLATE
  static const std::string FSI;  // U+2068 FIRST STRONG ISOLATE
  static const std::string PDI;  // U+2069 POP DIRECTIONAL ISOLATE
  static const std::string LRM;  // U+200E LEFT-TO-RIGHT MARK
  static const std::string RLM;  // U+200F RIGHT-TO-LEFT MARK
  static const std::string ALM;  // U+061C ARABIC LETTER MARK

 private:
  // 私有构造函数，防止实例化
  Unicode() = default;
};

#endif  // FLUTTER_LIB_FOUNDATION_UNICODE_H_