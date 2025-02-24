#ifndef FLUTTER_LIB_UI_ANNOTATIONS_H_
#define FLUTTER_LIB_UI_ANNOTATIONS_H_

#include <string>
#include <optional>
#include <any>

namespace keels{

class pragma {
public:
    /// The name of the hint.
    ///
    /// A string that is recognized by one or more tools, or such a string prefixed
    /// by a tool identifier and a colon, which is only recognized by that
    /// particular tool.
    std::string name;
  
    /// Optional extra data parameterizing the hint.
    std::optional<std::any> options;
  
    pragma(const std::string& name, const std::optional<std::any>& options);
};

#ifndef FLUTTER_LIB_UI_ANNOTATIONS_CC_
extern const pragma keepToString;
#endif

}

#endif