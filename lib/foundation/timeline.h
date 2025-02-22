#ifndef TIMELINE_H
#define TIMELINE_H

#include "constants.h"
#include "utils.h"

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
#include <memory>
#include <stdio.h>
#include <sstream>
#include <functional>
#include <algorithm>


namespace keels {
    extern const int64_t kSliceSize;

    template <typename T>
    using TimelineSyncFunction = std::function<T()>;

    class TimedBlock {
    public:
        TimedBlock(const std::string& name, double start, double end) : name(name), start(start), end(end) {
            assert([&](){
                auto result = (end >= start);
                if (!result) {
                    std::cerr << "The start timestamp must not be greater than the end timestamp.";
                }
                return result;
            }());
        }

        double getDuration();

        std::string toString();

        // member
        std::string name;
        double start;
        double end;
    };

    
    class Float64ListChain {
    public:
        Float64ListChain() = default;

        int64_t getLength();
        void add(double element);
        std::vector<double> extractElements();

        // member
        std::vector<std::vector<double>> chain = {};
        std::vector<double> slice =  std::vector<double>(kSliceSize);
        int64_t pointer = 0;
        int64_t length = 0;
    };

    class StringListChain {
    public:
        StringListChain() = default;

        int64_t getLength();
        void add(std::string element);
        std::vector<std::string> extractElements();

        std::vector<std::vector<std::optional<std::string>>> chain = {};
        std::vector<std::optional<std::string>> slice =  std::vector<std::optional<std::string>>(kSliceSize, std::nullopt);
        int64_t pointer = 0;
        int64_t length = 0;
    };

    class BlockBuffer {
    public:
        BlockBuffer() = default;

        std::vector<TimedBlock> computeTimings();

        void startSync(
            const std::string& name, 
            const std::optional<std::map<std::string, std::optional<std::any>>>& arguments = std::nullopt, 
            std::optional<Flow> flow = std::nullopt
        );

        void finishSync();

        static const int64_t stackDepth_;
        static std::vector<double> startStack_;
        static std::vector<std::optional<std::string>> nameStack_;
        static int64_t stackPointer_;

    private:
        // member
        Float64ListChain starts_ = Float64ListChain();
        Float64ListChain finishes_ = Float64ListChain();
        StringListChain names_ = StringListChain();
    };

    class AggregatedTimedBlock {
    public:
        AggregatedTimedBlock(const std::string& name, double duration, int64_t count) : name(name), duration(duration), count(count) {
            assert(duration >= 0);
        }

        std::string toString();

        // member
        std::string name;
        double duration;
        int64_t count;
    };

    class AggregatedTimings {
    public:
        AggregatedTimings() = default;

        AggregatedTimings(const std::vector<TimedBlock>& timedBlocks) : timedBlocks(timedBlocks) {}

        std::vector<AggregatedTimedBlock> computeAggregatedBlocks();

        AggregatedTimedBlock getAggregated(const std::string& name);
        
        // member
        std::vector<TimedBlock> timedBlocks;
        std::vector<AggregatedTimedBlock> aggregatedBlocks = computeAggregatedBlocks();
    };
    
    class FlutterTimeline {
    public:
        FlutterTimeline() = default;
        virtual ~FlutterTimeline() = default;

        static bool getDebugCollectionEnabled();

        static void setDebugCollectionEnabled(bool enabled);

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

        template <typename T>
        static T timeSync(
            const std::string& name, 
            const TimelineSyncFunction<T>& function,
            const std::optional<std::map<std::string, std::optional<std::any>>>& arguments,
            const std::optional<Flow>& flow = std::nullopt
        ) {
            function();
            finishSync();
        }

        static int64_t getNow();

        static AggregatedTimings debugCollect();

        static void debugReset();

        static double getPerformanceTimestamp();
    private:
        static bool collectionEnabled_;
        static BlockBuffer buffer_;      
    };
} // namespace keels

#endif // TIMELINE_H