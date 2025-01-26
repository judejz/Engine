#ifndef ANNOTATIONS_H
#define ANNOTATIONS_H

#include <vector>
#include <string>

namespace keels {
    class Category {
    public:
        std::vector<std::string> sections_;

        explicit Category(const std::vector<std::string>& sections);
    };
}

#endif // ANNOTATIONS_H
