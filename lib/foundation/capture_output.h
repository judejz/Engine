#ifndef FLUTTER_LIB_FOUNDATION_CAPTURE_OUTPUT_H_
#define FLUTTER_LIB_FOUNDATION_CAPTURE_OUTPUT_H_

#include <sstream>
#include <vector>
#include <string>

namespace keels {
    class OutputCapturer {
    public:
        OutputCapturer() : original(std::cout.rdbuf(buffer.rdbuf())) {}

        ~OutputCapturer() { std::cout.rdbuf(original); }

        std::vector<std::string> getLines() {
            std::string line;
            while (std::getline(buffer, line)) {
                lines.push_back(line);
            }
            buffer.clear();
            return lines;
        }

        std::stringstream buffer;

        std::streambuf *original;

        std::vector<std::string> lines;
    };
} // namespace keels

#endif // FLUTTER_LIB_FOUNDATION_CAPTURE_OUTPUT_H_