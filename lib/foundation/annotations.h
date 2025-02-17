#ifndef ANNOTATIONS_H
#define ANNOTATIONS_H

#include <vector>
#include <string>

namespace keels {
    class Category {
    public:
        explicit Category(const std::vector<std::string>& sections);

        std::vector<std::string> sections_;
    };

    class DocumentationIcon {
    public:
        DocumentationIcon(const std::string& url);

        std::string url_;
    };

    class Summary {
    public:
        Summary(const std::string& text);

        std::string text_;
    };
}

#endif // ANNOTATIONS_H
