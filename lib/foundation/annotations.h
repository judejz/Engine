#ifndef FLUTTER_LIB_FOUNDATION_ANNOTATIONS_H_
#define FLUTTER_LIB_FOUNDATION_ANNOTATIONS_H_

#include <vector>
#include <string>

namespace keels {
    // A category with which to annotate a class, for documentation purposes.
    class Category {
    public:
        explicit Category(const std::vector<std::string>& sections) : sections_(sections) {}

        // The strings the correspond to the section and subsection of the category represented by this object.
        std::vector<std::string> sections_;
    };

    // A class annotation to provide a URL to an image that represents the class.
    class DocumentationIcon {
    public:
        DocumentationIcon(const std::string& url): url_(url) {}

        // The URL to an image that represents the annotated class.
        std::string url_;
    };

    // An annotation that provides a short description of a class for use
    class Summary {
    public:
        Summary(const std::string& text) : text_(text) {}

        // The text of the summary of the annotated class.
        std::string text_;
    };
}

#endif // FLUTTER_LIB_FOUNDATION_ANNOTATIONS_H_
