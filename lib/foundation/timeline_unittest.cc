#include "flutter/lib/foundation/timeline.h"
#include "flutter/lib/foundation/capture_output.h"
#include <gtest/gtest.h>

using namespace keels;

class TimelineTest : public ::testing::Test {
protected:
    void SetUp() override {
        FlutterTimeline::debugReset();
        FlutterTimeline::setDebugCollectionEnabled(false);        
    }
};

TEST_F(TimelineTest, DoesNotCollectWhenCollectionNotEnabled) {
    OutputCapturer oc(std::cerr);
    FlutterTimeline::startSync("TEST");
    FlutterTimeline::finishSync();
    FlutterTimeline::debugCollect();
    EXPECT_EQ(oc.getLines(), (std::vector<std::string>{"Timeline metric collection not enabled."}));
}

TEST_F(TimelineTest, CollectsWhenCollectionIsEnabled) {
    FlutterTimeline::setDebugCollectionEnabled(true);
    FlutterTimeline::startSync("TEST");
    FlutterTimeline::finishSync();
    AggregatedTimings data = FlutterTimeline::debugCollect();
    EXPECT_EQ(data.timedBlocks.size(), static_cast<size_t>(1));
    EXPECT_EQ(data.aggregatedBlocks.size(), static_cast<size_t>(1));

    AggregatedTimedBlock block = data.getAggregated("TEST");
    EXPECT_EQ(block.name, "TEST");
    EXPECT_EQ(block.count, 1);

    AggregatedTimings data2 = FlutterTimeline::debugCollect();
    EXPECT_EQ(data2.timedBlocks.empty(), true);
    EXPECT_EQ(data2.aggregatedBlocks.empty(), true);
}

TEST_F(TimelineTest, DeletesOldDataWhenReset) {
    FlutterTimeline::setDebugCollectionEnabled(true);
    FlutterTimeline::startSync("TEST");
    FlutterTimeline::finishSync();
    FlutterTimeline::debugReset();
    AggregatedTimings data = FlutterTimeline::debugCollect();
    EXPECT_EQ(data.timedBlocks.empty(), true);
    EXPECT_EQ(data.aggregatedBlocks.empty(), true);
}

TEST_F(TimelineTest, ReportsZeroAggregationWhenRequestedMissingBlock) {
    FlutterTimeline::setDebugCollectionEnabled(true);
    AggregatedTimings data = FlutterTimeline::debugCollect();
    AggregatedTimedBlock block = data.getAggregated("MISSING");
    EXPECT_EQ(block.name, "MISSING");
    EXPECT_EQ(block.count, 0);
    EXPECT_EQ(block.duration, 0);
}

TEST_F(TimelineTest, MeasuresTheRuntimeOfAFunction) {
    FlutterTimeline::setDebugCollectionEnabled(true);
    int64_t start = FlutterTimeline::getNow() - 1; 
    FlutterTimeline::timeSync<void>(
        "TEST",
        [](){
            auto start = std::chrono::high_resolution_clock::now();
            while (true) {
                auto now = std::chrono::high_resolution_clock::now();
                auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - start).count();
                if (elapsed >= 5) {
                    break;
                }
            }
        }
    );

    int64_t end = FlutterTimeline::getNow() + 1; 
    AggregatedTimings data = FlutterTimeline::debugCollect();
    EXPECT_EQ(data.timedBlocks.size(), static_cast<size_t>(1));
    EXPECT_EQ(data.aggregatedBlocks.size(), static_cast<size_t>(1));

    TimedBlock block = data.timedBlocks[0];
    EXPECT_EQ(block.name, "TEST");
    EXPECT_TRUE(block.start >= start);
    EXPECT_TRUE(block.end <= end);
    EXPECT_TRUE(block.getDuration() >= 0);
}

TEST_F(TimelineTest, FlutterTimelineInstanceSyncDoesNotCollectAnything) {
    FlutterTimeline::setDebugCollectionEnabled(true);
    FlutterTimeline::instantSync("TEST");

    AggregatedTimings data = FlutterTimeline::debugCollect();
    EXPECT_EQ(data.timedBlocks.empty(), true);
    EXPECT_EQ(data.aggregatedBlocks.empty(), true);
}

TEST_F(TimelineTest, FlutterTimelineNowReturnsAValue) {
    FlutterTimeline::setDebugCollectionEnabled(true);
    EXPECT_TRUE(FlutterTimeline::getNow() != 0);
}

TEST_F(TimelineTest, CanCollectMoreThanOneSliceOfData) {
    FlutterTimeline::setDebugCollectionEnabled(true);

    for (int64_t i = 0; i < 10 * kSliceSize; i++) {
        FlutterTimeline::startSync("TEST");
        FlutterTimeline::finishSync();
    }

    AggregatedTimings data = FlutterTimeline::debugCollect();
    EXPECT_EQ(data.timedBlocks.size(), static_cast<size_t>(10 * kSliceSize));
    EXPECT_EQ(data.aggregatedBlocks.size(), static_cast<size_t>(1));

    AggregatedTimedBlock block = data.getAggregated("TEST");
    EXPECT_EQ(block.name, "TEST");
    EXPECT_EQ(block.count, 10 * kSliceSize);
}

TEST_F(TimelineTest, CollectsBlocksInACorrectOrder) {
    FlutterTimeline::setDebugCollectionEnabled(true);
    const int64_t testCount = 7 * kSliceSize / 2;

    for (int64_t i = 0; i < testCount; i++) {
        FlutterTimeline::startSync("TEST" + std::to_string(i));
        FlutterTimeline::finishSync();
    }

    AggregatedTimings data = FlutterTimeline::debugCollect();
    EXPECT_EQ(data.timedBlocks.size(), static_cast<size_t>(testCount));

    std::vector<std::string> names(data.timedBlocks.size());
    std::transform(
        data.timedBlocks.begin(), 
        data.timedBlocks.end(), 
        names.begin(),
        [](const TimedBlock& block) { return block.name; }
    );

    std::vector<std::string> expectNames;
    for (int64_t i = 0; i < testCount; i++) {
        expectNames.push_back("TEST" + std::to_string(i));
    }
    EXPECT_EQ(names, expectNames);
}

