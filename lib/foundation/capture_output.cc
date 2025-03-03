#include "capture_output.h"

namespace keels {
    std::vector<std::string> OutputCapturer::getLines() {
        std::string line;
        while (std::getline(buffer, line)) {
            lines.push_back(line);
        }
        buffer.clear();
        return lines;
    }

    void OutputCapturer::reset() {
        buffer.clear();
        lines.clear();
    }
} // namespace keels