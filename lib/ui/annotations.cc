#define FLUTTER_LIB_UI_ANNOTATIONS_CC_

#include "flutter/lib/ui/annotations.h"


namespace keels{

pragma::pragma(const std::string& name, const std::optional<std::any>& options)
    :name(name), options(options){
}

const pragma keepToString("flutter:keep-to-string", std::nullopt);

}