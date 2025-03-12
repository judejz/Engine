#include "flutter/lib/foundation/utils.h"

namespace keels {
    std::vector<std::string> split(const std::string& s, char delimiter) {
        std::vector<std::string> lines;
        std::string line;
        std::istringstream stream(s);
        while (std::getline(stream, line, delimiter)) {
            lines.push_back(line);
        }
        // keep the same as the split() of strings in Dart
        if (!s.empty() && s.back()==delimiter) {
            lines.push_back("");
        }
        return lines;
    }

    std::string join(const std::vector<std::string>& list, const std::string& delimiter) {
        std::ostringstream oss;
        for (size_t i = 0; i < list.size(); ++i) {
            if (i != 0) {
                oss << delimiter;
            }
            oss << list[i];
        }
        return oss.str();
    }

    std::string trimRight(const std::string& str) {
        auto it = std::find_if_not(str.rbegin(), str.rend(), [](unsigned char ch) {
            return std::isspace(ch);
        });
        return std::string(str.begin(), it.base());
    }

    std::pair<std::string, std::string> parseUriPath(const std::string& uriPath) {
        std::string package;
        std::string packagePath;
    
        size_t firstSlash = uriPath.find('/');
        if (firstSlash != std::string::npos) {
            package = uriPath.substr(0, firstSlash);
            packagePath = uriPath.substr(firstSlash + 1);
        } else {
            package = uriPath;
            packagePath = "";
        }
    
        return {package, packagePath};
    }

    std::string trim(const std::string& str) {
        auto start = std::find_if_not(str.begin(), str.end(), [](unsigned char ch) {
            return std::isspace(ch);
        });

        auto end = std::find_if_not(str.rbegin(), str.rend(), [](unsigned char ch) {
            return std::isspace(ch);
        });

        if (start >= end.base()) {
            return "";
        }

        return std::string(start, end.base());
    }

    template <>
    std::string to_string(const std::string& value) {
        return value;
    }

    template <>
    std::string to_string(const bool& value) {
        return value ? "true" : "false";
    }

    // Endian
    const Endian Endian::big = Endian(false);
    const Endian Endian::little = Endian(true);
    const Endian Endian::host = [](){
        union {
            uint16_t value;
            uint8_t bytes[2];
        } check;
        check.value = 1;
        return check.bytes[0] == 1 ? Endian::little : Endian::big;
    }();

    Endian::Endian(bool littleEndian) : littleEndian_(littleEndian) {}

    bool Endian::getLittleEndian() const {
        return littleEndian_;
    }

    bool Endian::operator==(const Endian& other) const { 
        return littleEndian_ == other.getLittleEndian(); 
    }

    // StackTrace
    const std::shared_ptr<StackTrace> StackTrace::empty = std::make_shared<StringStackTrace>("");

    std::shared_ptr<StackTrace> StackTrace::getCurrent() {
        // TODO Returns a representation of the current stack trace.
        return empty;
    }

    std::shared_ptr<StackTrace> StackTrace::fromString(const std::string& stackTraceString) {
        return std::make_shared<StringStackTrace>(stackTraceString);
    }

    // StringStackTrace
    std::string StringStackTrace::toString() const {
        return stackTrace;
    }

    // Zone
    std::shared_ptr<Zone> Zone::current_ = std::make_shared<RootZone>(RootZone());

    std::shared_ptr<Zone> Zone::getCurrent() {
        return current_;
    }

    int64_t taskId = 0;
    const bool hasTimeline = []() {
        const char* env = std::getenv("dart.developer.timeline");
        return env && std::string(env) != "false";
    }();

    bool isDartStreamEnabled() {
        return false;
    }

    int64_t getNextTaskId() {
        return taskId;
    }

    // SyncBlock
    void SyncBlock::startSync() {
        std::cout << "Starting sync for block: " << name << std::endl;
    }

    void SyncBlock::finish() {
        std::cout << "Finishing sync for block: " << name << std::endl;
    }

    // Timeline
    std::vector<std::optional<SyncBlock>> Timeline::stack_ = {};

    void Timeline::startSync(
        const std::string& name,
        const std::optional<std::map<std::string, std::optional<std::any>>>& arguments,
        const std::optional<Flow>& flow
    ) {
        if (!hasTimeline) {
            return;
        }

        if (name.empty()) {
            std::cerr << "name is empty for Timeline::startSync" << std::endl;
            return;
        }

        if (!isDartStreamEnabled()) {
            stack_.push_back(std::nullopt);
            return;
        }

        auto block = SyncBlock(name, getNextTaskId(), arguments, flow);
        stack_.push_back(block);
        block.startSync();
    }

    void Timeline::finishSync() {
        if (!hasTimeline) {
            return;
        }

        if (stack_.empty()) {
            // TODO replace with throw error
            std::cerr << "Uneven calls to startSync and finishSync" << std::endl;
            return;
        }

        auto& block = stack_.back();
        stack_.pop_back();
        if (!block.has_value()) {
            std::cout << "Dart stream was disabled when startSync was called." << std::endl;
            return;
        }

        block -> finish();
    }

    void Timeline::instantSync(
        const std::string& name, 
        const std::optional<std::map<std::string, std::optional<std::any>>>& arguments
    ) {
        if (!hasTimeline) {
            return;
        }
        if (!isDartStreamEnabled()) {
            return;
        }
        int taskId = 0;
        std::cout << "TaskEvent(" << taskId << ", " << "Instant" << ", " << name << ")\n";
    }
} // namespace keels