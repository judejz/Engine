#include "flutter/lib/foundation/timeline.h"

namespace keels {
    const int64_t kSliceSize = 500;

    // FlutterTimeline
    bool FlutterTimeline::collectionEnabled_ = false;
    
    BlockBuffer FlutterTimeline::buffer_ = BlockBuffer();
    
    bool FlutterTimeline::getDebugCollectionEnabled() {
        return collectionEnabled_;
    }
    
    void FlutterTimeline::setDebugCollectionEnabled(bool value) {
        if (kReleaseMode) {
            // TODO replace with throw error
            std::cerr << "FlutterTimeline metric collection not supported in release mode." << std::endl;
            return;
        }
        if (value == collectionEnabled_) {
            return;
        }
        collectionEnabled_ = value;
        debugReset();
    }

    void FlutterTimeline::startSync(
        const std::string& name,
        const std::optional<std::map<std::string, std::optional<std::any>>>& arguments,
        const std::optional<Flow>& flow
    ) {
        Timeline::startSync(name, arguments, flow);
        if (!kReleaseMode && collectionEnabled_) {
            buffer_.startSync(name, arguments, flow);
        }
    }

    void FlutterTimeline::finishSync() {
        Timeline::finishSync();
        if (!kReleaseMode && collectionEnabled_) {
            buffer_.finishSync();
        }
    }

    void FlutterTimeline::instantSync(
        const std::string& name, 
        const std::optional<std::map<std::string, std::optional<std::any>>>& arguments
    ) {
        Timeline::instantSync(name, arguments);
    }
    
    int64_t FlutterTimeline::getNow() {
        return static_cast<int64_t>(getPerformanceTimestamp());
    }

    double FlutterTimeline::getPerformanceTimestamp() {
        auto now = std::chrono::high_resolution_clock::now();
        auto duration = now.time_since_epoch();
        auto microseconds = std::chrono::duration_cast<std::chrono::microseconds>(duration).count();
        return static_cast<double>(microseconds);
    }

    AggregatedTimings FlutterTimeline::debugCollect() {
        if (kReleaseMode) {
            // TODO replace with throw error
            std::cerr << "FlutterTimeline metric collection not supported in release mode." << std::endl;
            return AggregatedTimings();
        }
        if (!collectionEnabled_) {
            // TODO replace with throw error
            std::cerr << "Timeline metric collection not enabled." << std::endl;
            return AggregatedTimings();
        }

        AggregatedTimings result = AggregatedTimings(buffer_.computeTimings());
        debugReset();
        return result;
    }

    void FlutterTimeline::debugReset() {
        if (kReleaseMode) {
            // TODO replace with throw error
            std::cerr << "FlutterTimeline metric collection not supported in release mode." << std::endl;
            return;
        }
        buffer_ = BlockBuffer();
    }

    // TimedBlock
    double TimedBlock::getDuration() {
        return end - start;
    }

    std::string TimedBlock::toString() {
        std::ostringstream oss;
        oss << "TimedBlock(" << name << ", " << std::to_string(start) << ", " << std::to_string(end) << ", " << std::to_string(getDuration()) << ")" << std::endl;
        return oss.str();
    }

    // AggregatedTimedBlock
    std::string AggregatedTimedBlock::toString() {
        std::ostringstream oss;
        oss << "AggregatedTimedBlock(" << name << ", " << std::to_string(duration) << ", " << std::to_string(count) << ", " << std::to_string(duration) << ")" << std::endl;
        return oss.str();
    }

    // AggregatedTimings
    std::vector<AggregatedTimedBlock> AggregatedTimings::computeAggregatedBlocks() {
        std::vector<AggregatedTimedBlock> result;
        std::map<std::string, std::pair<double, int64_t>> aggregate = {};
        for (TimedBlock block : timedBlocks) {
            auto it = aggregate.find(block.name);
            if (it == aggregate.end()) {
                aggregate[block.name] = {block.getDuration(), 1};
            } else {
                it->second.first += block.getDuration();
                it->second.second += 1;
            }
        }
        for (const auto& entry : aggregate) {
            result.emplace_back(entry.first, entry.second.first, entry.second.second);
        }
        return result;
    }

    AggregatedTimedBlock AggregatedTimings::getAggregated(const std::string& name) {
        for (const auto& block : aggregatedBlocks) {
            if (block.name == name) {
                return block;
            }
        }
        return AggregatedTimedBlock(name, 0, 0);
    }

    // Float64ListChain
    int64_t Float64ListChain::getLength() {
        return length;
    }

    void Float64ListChain::add(double element) {
        slice[pointer] = element;
        pointer += 1;
        length += 1;
        if (pointer >= kSliceSize) {
            chain.push_back(slice);
            slice = std::vector<double>(kSliceSize);
            pointer = 0;
        }
    }

    std::vector<double> Float64ListChain::extractElements() {
        std::vector<double> result = {};
        for (const auto& chainSlice : chain) {
            result.insert(result.end(), chainSlice.begin(), chainSlice.end());
        }
        result.insert(result.end(), slice.begin(), slice.begin() + pointer);
        return result;
    }

    // StringListChain
    int64_t StringListChain::getLength() {
        return length;
    }

    void StringListChain::add(std::string element) {
        slice[pointer] = element;
        pointer += 1;
        length += 1;
        if (pointer >= kSliceSize) {
            chain.push_back(slice);
            slice = std::vector<std::optional<std::string>>(kSliceSize, std::nullopt);
            pointer = 0;
        }
    }

    std::vector<std::string> StringListChain::extractElements() {
        std::vector<std::string> result = {};
        for (const auto& chainSlice : chain) {
            for (const auto& element : chainSlice) {
                if (element.has_value()) {
                    result.push_back(element.value());
                }
            }
        }
        for (int64_t i = 0; i < pointer; i++) {
            if (slice[i].has_value()) {
                result.push_back(slice[i].value());
            }
        }
        return result;
    }

    // BlockBuffer
    const int64_t BlockBuffer::stackDepth_ = 1000;

    std::vector<double> BlockBuffer::startStack_ = std::vector<double>(stackDepth_);

    std::vector<std::optional<std::string>> BlockBuffer::nameStack_ = std::vector<std::optional<std::string>>(stackDepth_, std::nullopt);

    int64_t BlockBuffer::stackPointer_ = 0;

    std::vector<TimedBlock> BlockBuffer::computeTimings() {
        assert([&](){
            auto result = stackPointer_ == 0;
            if (!result) {
                std::vector<std::string> nameStack(stackPointer_);
                int64_t index = 0;
                for (int64_t i = 0; i < stackPointer_ && index < static_cast<int64_t>(nameStack_.size()); ++i) {
                    if (nameStack_[index].has_value()) {
                        nameStack.push_back(nameStack_[index].value());
                    }
                    ++index;
                }
                std::ostringstream oss;
                oss << "Invalid sequence of `startSync` and `finishSync`.\n"
                    << "The operation stack was not empty. The following operations are still "
                    << "waiting to be finished via the `finishSync` method:\n"
                    << join(nameStack, ", ");
                std::cerr << oss.str() << std::endl;
            }
            return result;
        }());
        std::vector<TimedBlock> result = {};
        size_t length = finishes_.getLength();
        std::vector<double> starts = starts_.extractElements();
        std::vector<double> finishes = finishes_.extractElements();
        std::vector<std::string> names = names_.extractElements();
        
        assert(starts.size() == length);
        assert(finishes.size() == length);
        assert(names.size() == length);

        for (size_t i = 0; i < length; i++) {
            auto timedBlock = TimedBlock(names[i], starts[i], finishes[i]);
            result.push_back(timedBlock);
        }
    
        return result;
    }

    void BlockBuffer::startSync(
        const std::string& name, 
        const std::optional<std::map<std::string, std::optional<std::any>>>& arguments, 
        std::optional<Flow> flow
    ) {
        startStack_[stackPointer_] = FlutterTimeline::getPerformanceTimestamp();
        nameStack_[stackPointer_] = name;
        stackPointer_ += 1;
    }

    void BlockBuffer::finishSync() {
        assert([&](){
          auto result = (stackPointer_ > 0);
          if (!result) {
            std::ostringstream oss;
            oss << "Invalid sequence of `startSync` and `finishSync`.\n"
                << "Attempted to finish timing a block of code, but there are no pending "
                << "`startSync` calls.";
            std::cerr << oss.str() << std::endl;
          }
          return result;
        }());
    
        double finishTime = FlutterTimeline::getPerformanceTimestamp();
        double startTime = startStack_[stackPointer_ - 1];
        std::optional<std::string> name = nameStack_[stackPointer_ - 1];
        stackPointer_ -= 1;
    
        starts_.add(startTime);
        finishes_.add(finishTime);
        if (name.has_value()) {
            names_.add(name.value());
        }
      }
} // namespace keels