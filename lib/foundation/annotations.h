#ifndef FLUTTER_LIB_FOUNDATION_ANNOTATIONS_H_
#define FLUTTER_LIB_FOUNDATION_ANNOTATIONS_H_

#include <vector>
#include <string>

namespace keels {
    class Category {
    public:
        explicit Category(const std::vector<std::string>& sections) : sections_(sections) {}

        std::vector<std::string> sections_;
    };

    class DocumentationIcon {
    public:
        DocumentationIcon(const std::string& url): url_(url) {}

        std::string url_;
    };

    class Summary {
    public:
        Summary(const std::string& text) : text_(text) {}

        std::string text_;
    };
}

#endif // FLUTTER_LIB_FOUNDATION_ANNOTATIONS_H_
