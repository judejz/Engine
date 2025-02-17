#include "annotations.h"

namespace keels {
    Category::Category(const std::vector<std::string>& sections) : sections_(sections) {}

    DocumentationIcon::DocumentationIcon(const std::string& url): url_(url) {}

    Summary::Summary(const std::string& text) : text_(text) {}
}
