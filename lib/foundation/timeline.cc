#include "timeline.h"

namespace keels {
    void SyncBlock::startSync() {
        std::cout << "Starting sync for block: " << name_ << std::endl;
    }

    void SyncBlock::finish() {
        std::cout << "Finishing sync for block: " << name_ << std::endl;
    }

    std::vector<std::optional<SyncBlock>> Timeline::stack_ = {};

    void Timeline::StartSync(
        const std::string& name,
        const std::optional<std::map<std::string, std::any>>& arguments,
        const std::optional<Flow>& flow
    ) {
        if (!hasTimeline) {
            return;
        }

        if (name.empty()) {
            return;
        }

        // TODO replace with impl in lib/developer
          stack_.push_back(std::nullopt);
    }

    void Timeline::FinishSync() {
         if (!hasTimeline) {
            return;
        }

        if (stack_.empty()) {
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


    void FlutterTimeline::StartSync(
        const std::string& name,
        const std::optional<std::map<std::string, std::any>>& arguments,
        const std::optional<Flow>& flow
    ) {
        Timeline::StartSync(name, arguments, flow);
        // TODO
    }

    void FlutterTimeline::FinishSync() {
        Timeline::FinishSync();
        // TODO

    }

    void FlutterTimeline::setCollectionEnabled(bool enabled) {
        // TODO
        return;
    }

    void FlutterTimeline::reset() {
        // TODO
        return;
    }
} // namespace keels