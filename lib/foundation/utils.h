#ifndef FLUTTER_LIB_FOUNDATION_UTILS_H_
#define FLUTTER_LIB_FOUNDATION_UTILS_H_

#include <cstdint>
#include <vector>
#include <memory>
#include <optional>
#include <string>
#include <iostream>
#include <sstream>
#include <any>
#include <map>
#include <algorithm>


// [TODO] All contents in this file are mocked. NEED TO REMOVE

namespace keels {
    std::vector<std::string> split(const std::string& s, char delimiter);

    std::string join(const std::vector<std::string>& list, const std::string& delimiter);

    std::string trimRight(const std::string& str);

    std::string trim(const std::string& str);

    std::pair<std::string, std::string> parseUriPath(const std::string& uriPath);
     
    template <typename T>
    std::string describeEnum(const T& enumEntry) {
        return "enum entry not support to string";
    }

    template <typename T, typename = void>
    struct supportToString : std::false_type {};

    template <typename T>
    struct supportToString<T, std::void_t<decltype(std::declval<T>().toString())>> : std::true_type {};

    // common toString
    template <typename T>
    std::string to_string(const T& value) {
        if constexpr (supportToString<T>::value) {
            return value.toString();
        }

        if constexpr(std::is_arithmetic_v<T>) {
            return std::to_string(value);
        }
        
        if constexpr(std::is_convertible_v<T, std::string>) {
            return static_cast<std::string>(value);
        }

        return "value not support to string";
    }

    class Endian {
    public:
        static const Endian big;
        static const Endian little;
        static const Endian host;

        bool getLittleEndian() const;

        bool operator==(const Endian& other) const;
    private:
        Endian(bool littleEndian);
        bool littleEndian_;
    };

    class StringStackTrace;
    class StackTrace {
    public:        
        virtual ~StackTrace() = default;

        virtual std::string toString() const = 0;

        static const std::shared_ptr<StackTrace> empty;
        static std::shared_ptr<StackTrace> getCurrent();
        static std::shared_ptr<StackTrace> fromString(const std::string& stackTraceString);
    protected:
        StackTrace() = default;
    };

    class StringStackTrace : public  StackTrace {
    public:
        StringStackTrace(const std::string& stackTrace) : stackTrace(stackTrace) {}    
        
        std::string toString() const;

        std::string stackTrace;
    };

    
    template <typename T>
    class AssertionError : public std::runtime_error {
    public:
        AssertionError(const std::optional<T>& message) : std::runtime_error(""), message(message) {}

        std::string toString() {
            if (message.has_value) {
                std::ostringstream oss;
                oss << "Assertion failed: " << message;
                return oss.str();
            }
            return "Assertion failed";
        }

        std::optional<T> message;
    };

     // TODO this is a simplified mock, should replace with lib/async/zone.h
    class Zone {
    public:
        Zone() = default;
        virtual ~Zone() = default;

        static std::shared_ptr<Zone> getCurrent();
    private:
        static std::shared_ptr<Zone> current_;
    };

    class RootZone : public Zone {
    public:
        RootZone() = default;   
    };

    extern const bool hasTimeline;
    extern int64_t taskId;

    // TODO this is a simplified mock, should replace with isDartStreamEnabled in lib/developer
    bool isDartStreamEnabled();

    // TODO this is a simplified mock, should replace with getNextTaskId in lib/developer
    int64_t getNextTaskId();

    // TODO this is a simplified mock, should replace with Flow in lib/developer
    class Flow {
    public:
        Flow() = default;
    };

    // TODO this is a simplified mock, should replace with SyncBlock in lib/developer
    class SyncBlock {
    public:
        SyncBlock(
            const std::string& name, 
            int64_t taskId, 
            const std::optional<std::map<std::string, std::optional<std::any>>>& arguments = std::nullopt,
            const std::optional<Flow>& flow = std::nullopt
        ) : name(name), taskId(taskId), arguments(arguments), flow(flow) {}

        void startSync();

        void finish();

        std::string name;
        int64_t taskId;
        std::optional<std::map<std::string, std::optional<std::any>>> arguments;
        std::optional<Flow> flow;
    };

    // TODO this is a simplified mock, should replace with Timeline in lib/developer
    class Timeline {
    public:
        Timeline() = default;
        virtual ~Timeline() = default;
        static void startSync(
            const std::string& name,
            const std::optional<std::map<std::string, std::optional<std::any>>>& arguments = std::nullopt,
            const std::optional<Flow>& flow = std::nullopt
        );

        static void finishSync();

        static void instantSync(
            const std::string& name, 
            const std::optional<std::map<std::string, std::optional<std::any>>>& arguments = std::nullopt
        );

        static std::vector<std::optional<SyncBlock>> stack_;
    };

} // namespace keels
#endif //FLUTTER_LIB_FOUNDATION_UTILS_H_