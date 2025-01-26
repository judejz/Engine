#ifndef TIMELINE_H
#define TIMELINE_H

#include <string>
#include <map>
#include <optional>
#include <iostream>
#include <chrono>
#include <vector>
#include <string>
#include <stdexcept>
#include <cassert>
#include <any>

namespace keels {
    const bool hasTimeline = []() {
        const char* env = std::getenv("dart.developer.timeline");
        return env && std::string(env) != "false";
    }();

    // TODO replace with Flow in lib/developer
    class Flow {
    public:
        Flow() = default;
    };


    class SyncBlock {
    public:
        SyncBlock(const std::string& name, int taskId)
            : name_(name), taskId_(taskId) {}

        void startSync();

        void finish();

        std::string name_;
        int taskId_;
    };

    // TODO replace with Flow in lib/developer
    class Timeline {
    public:
        Timeline() = default;
        virtual ~Timeline() = default;
        static void StartSync(
            const std::string& name,
            const std::optional<std::map<std::string, std::any>>& arguments = std::nullopt,
            const std::optional<Flow>& flow = std::nullopt
        );

        static void FinishSync();

        static std::vector<std::optional<SyncBlock>> stack_;
    };

    // abstract
    class FlutterTimeline {
    public:
        FlutterTimeline() = default;
        virtual ~FlutterTimeline() = default;
        static void StartSync(
            const std::string& name,
            const std::optional<std::map<std::string, std::any>>& arguments = std::nullopt,
            const std::optional<Flow>& flow = std::nullopt
        );

        static void FinishSync();

        static void setCollectionEnabled(bool enabled);

        static void reset();
    };
} // namespace keels

#endif // TIMELINE_H