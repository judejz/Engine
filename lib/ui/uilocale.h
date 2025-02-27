#ifndef FLUTTER_LIB_UI_LOCALE_H_
#define FLUTTER_LIB_UI_LOCALE_H_

#include <string>
#include <optional>
#include <unordered_map>

namespace keels{
class Locale {
    public:
        Locale(const std::string& languageCode,
               const std::optional<std::string>&  _countryCode=std::nullopt);
    
        static Locale fromSubtags(const std::optional<std::string>& scriptCode,
                                  const std::optional<std::string> &countryCode,
                                  const std::string &languageCode = "und");
    
        std::string languageCode() const;
        std::optional<std::string> countryCode() const;
        bool operator ==(Locale other) const;
        size_t hashCode() const;
        std::string toLanguageTag() const {return  _rawToString("-"); }
        std::string toString() const {return _rawToString("="); }
        std::optional<std::string> scriptCode;
    private:
        std::string _rawToString(std::string separator) const;
        std::string _languageCode;
        std::optional<std::string> _countryCode;
        static const std::unordered_map<std::string, std::string> _deprecatedLanguageSubtagMap;
        static const std::unordered_map<std::string, std::string> _deprecatedRegionSubtagMap;
    };

}
#endif