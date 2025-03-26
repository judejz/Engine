#ifndef TIMELINE_H
#define TIMELINE_H

#include "flutter/lib/foundation/constants.h"
#include "flutter/lib/foundation/utils.h"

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

    // Provides [start], [end], and [duration] of a named block of code, timed by [FlutterTimeline].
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

        // How long the measured block of code took to execute in microseconds.
        double getDuration();

        std::string toString();

        // member
        // A readable label for a block of code that was measured.
        std::string name;

        // The timestamp in microseconds that marks the beginning of the measured block of code.
        double start;

        // The timestamp in microseconds that marks the end of the measured block of code.
        double end;
    };

    // A growable list of float64 values with predictable [add] performance.
    class Float64ListChain {
    public:
        Float64ListChain() = default;

        int64_t getLength();
        void add(double element);

        // Returns all elements added to this chain.
        std::vector<double> extractElements();

        // member
        std::vector<std::vector<double>> chain = {};
        std::vector<double> slice =  std::vector<double>(kSliceSize);
        int64_t pointer = 0;
        int64_t length = 0;
    };

    // Same as [_Float64ListChain] but for recording string values.
    class StringListChain {
    public:
        StringListChain() = default;

        int64_t getLength();
        void add(std::string element);

        // Returns all elements added to this chain.
        std::vector<std::string> extractElements();

        std::vector<std::vector<std::optional<std::string>>> chain = {};
        std::vector<std::optional<std::string>> slice =  std::vector<std::optional<std::string>>(kSliceSize, std::nullopt);
        int64_t pointer = 0;
        int64_t length = 0;
    };

    // A buffer that records starts and ends of code blocks, and their names.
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

    // Aggregates multiple [TimedBlock] objects that share a [name].
    class AggregatedTimedBlock {
    public:
        AggregatedTimedBlock(const std::string& name, double duration, int64_t count) : name(name), duration(duration), count(count) {
            assert(duration >= 0);
        }

        std::string toString();

        // member
        // A readable label for a block of code that was measured.
        std::string name;

        // The sum of [TimedBlock.duration] values of aggregated blocks.
        double duration;

        // The number of [TimedBlock] objects aggregated.
        int64_t count;
    };

    // Provides aggregated results for timings collected by [FlutterTimeline].
    class AggregatedTimings {
    public:
        AggregatedTimings() = default;

        AggregatedTimings(const std::vector<TimedBlock>& timedBlocks) : timedBlocks(timedBlocks) {}

        std::vector<AggregatedTimedBlock> computeAggregatedBlocks();

        // Returns aggregated numbers for a named block of code.
        AggregatedTimedBlock getAggregated(const std::string& name);
        
        // member
        // All timed blocks collected between the last reset and [FlutterTimeline.debugCollect].
        std::vector<TimedBlock> timedBlocks;

        // Aggregated timed blocks collected between the last reset and [FlutterTimeline.debugCollect].
        std::vector<AggregatedTimedBlock> aggregatedBlocks = computeAggregatedBlocks();
    };
    
    // Measures how long blocks of code take to run.
    class FlutterTimeline {
    public:
        FlutterTimeline() = default;
        virtual ~FlutterTimeline() = default;

        // Whether block timings are collected and can be retrieved using the [debugCollect] method.
        static bool getDebugCollectionEnabled();

        // Enables metric collection.
        static void setDebugCollectionEnabled(bool enabled);

        // Start a synchronous operation labeled `name`.
        static void startSync(
            const std::string& name,
            const std::optional<std::map<std::string, std::optional<std::any>>>& arguments = std::nullopt,
            const std::optional<Flow>& flow = std::nullopt
        );

        // Finish the last synchronous operation that was started.
        static void finishSync();

        // Emit an instant event.
        static void instantSync(
            const std::string& name, 
            const std::optional<std::map<std::string, std::optional<std::any>>>& arguments = std::nullopt
        );

        // A utility method to time a synchronous `function`. Internally calls `function` bracketed by calls to [startSync] and [finishSync].
        template <typename T>
        static T timeSync(
            const std::string& name, 
            const TimelineSyncFunction<T>& function,
            const std::optional<std::map<std::string, std::optional<std::any>>>& arguments  = std::nullopt,
            const std::optional<Flow>& flow = std::nullopt
        ) {
            startSync(name, arguments, flow);
            function();
            finishSync();
        }

        // The current time stamp from the clock used by the timeline in microseconds.
        static int64_t getNow();

        // Returns timings collected since [debugCollectionEnabled] was set to true, since the previous [debugCollect], or since the previous [debugReset], whichever was last.
        static AggregatedTimings debugCollect();

        // Forgets all previously collected timing data.
        static void debugReset();

        static double getPerformanceTimestamp();
    private:
        static bool collectionEnabled_;
        static BlockBuffer buffer_;      
    };
} // namespace keels

#endif // TIMELINE_H