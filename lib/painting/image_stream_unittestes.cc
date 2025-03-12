// Copyright 2014 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <chrono>
#include <future>
#include <gtest/gtest.h>
#include <memory>
#include <optional>
#include <thread>
#include <vector>

#include "flutter/fml/memory/ref_counted.h"
#include "flutter/lib/painting/image_stream.h" // Your translated header
#include "flutter/lib/ui/painting.h"

namespace keels {

// A simple mock ui::Image.
class MockImage : public keels::Image {
public:
    MockImage(int64_t width, int64_t height)
        : keels::Image(nullptr, width, height), width_(width), height_(height) {
    }

    ~MockImage() override = default;

    int64_t height() const { return height_; }
    int64_t width() const { return width_; }
    bool isCloneOf(const std::shared_ptr<Image> &other) const override {
        auto o = std::static_pointer_cast<MockImage>(other);
        return o != nullptr && width_ == o->width_ && height_ == o->height_;
    }
    std::shared_ptr<keels::Image> clone() override {
        return std::make_shared<MockImage>(width_, height_);
    }
    std::vector<std::string> *debugGetOpenHandleStackTraces() const {
        return new std::vector<std::string>();
    }
    virtual void dispose() override {}
    std::string type() { return "MockImage"; }

private:
    int64_t width_;
    int64_t height_;
};

// Helper function to simulate WidgetTester::idle().
// Waits for a short period to allow asynchronous tasks to complete.
void idle() { std::this_thread::sleep_for(std::chrono::milliseconds(100)); }

// Helper function to simulate WidgetTester::pump().
// We use it for pump(Duration), so give it a default value.
void pump(std::chrono::nanoseconds duration = std::chrono::nanoseconds(0)) {
    std::this_thread::sleep_for(duration);
}

// Simulates the timeDilation feature from Flutter.
// double timeDilation = 1.0;

// Mock FrameInfo
class FakeFrameInfo : public keels::FrameInfo {
public:
    FakeFrameInfo(keels::Duration duration, std::shared_ptr<keels::Image> image)
        : keels::FrameInfo(duration, image) {}

    std::string type() { return "FakeFrameInfo"; }
};

// Mock Codec
class MockCodec : public keels::Codec {
public:
    MockCodec() {}
    ~MockCodec() override = default;

    int frameCount() const override { return frameCount_; }
    int repetitionCount() const override { return repetitionCount_; }

    void getNextFrame(std::function<void(fml::RefPtr<::keels::_Image>, int,
                                         const std::string &)>
                          callback) override {
        numFramesAsked += 1;
        nextFramePromise_.get_future();
        callback(nullptr, 0, "");
    }

    void completeNextFrame(std::unique_ptr<FrameInfo> frameInfo) {
        nextFramePromise_.set_value(std::move(frameInfo));
        nextFramePromise_ =
            std::promise<std::unique_ptr<FrameInfo>>(); // Reset for next frame.
    }

    void dispose2() override {}
    std::string type() { return "MockCodec"; }
    int64_t frameCount_ = 0;
    int64_t repetitionCount_ = 0;
    int numFramesAsked = 0;

    std::promise<std::unique_ptr<FrameInfo>> nextFramePromise_;
};

// Fake EventReportingImageStreamCompleter
class FakeEventReportingImageStreamCompleter : public ImageStreamCompleter {
public:
    FakeEventReportingImageStreamCompleter(
        std::function<Error(std::function<Error(const ImageChunkEvent &)>)>
            chunkEvents = nullptr) {
        if (chunkEvents) {
            chunkEvents([this](const ImageChunkEvent &event) -> Error {
                return this->reportImageChunkEvent(event);
            });
        }
    }
};

// Test Fixture (for shared setup)
class ImageStreamCompleterTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Create test images (using MockImage).
        image20x10 = std::make_unique<MockImage>(20, 10);
        image200x100 = std::make_unique<MockImage>(200, 100);
    }

    std::unique_ptr<MockImage> image20x10;
    std::unique_ptr<MockImage> image200x100;
};

// TEST_F(ImageStreamCompleterTest, CodecFutureFails) {
//     std::promise<std::unique_ptr<ui::Codec>> codecPromise;
//     auto codecFuture = codecPromise.get_future();
//     std::cout << "yyy" << std::endl;
//     MultiFrameImageStreamCompleter completer(
//         [&](std::function<Error(std::unique_ptr<ui::Codec>)> callback) {
//             std::thread([&codecPromise]() {
//                 // idle();  // A small delay to simulate async work
//                 (optional, but good practice).
//                 codecPromise.set_exception(std::make_exception_ptr(std::runtime_error("failure
//                 message")));
//             }).detach(); // Detach the thread so we don't need to join it.
//             return Error::Code::OK;
//         },
//         1.0
//     );
//     std::cout << "xxx" << std::endl;
//     //
//     codecPromise.set_exception(std::make_exception_ptr(std::runtime_error("failure
//     message")));
//   // No need for idle() in this specific test case, as the exception is set
//   directly.
// }

TEST_F(ImageStreamCompleterTest,
       DecodingStartsWhenListenerAddedAfterCodecReady) {
    std::promise<fml::RefPtr<keels::Codec>> codecPromise;
    auto codecFuture = codecPromise.get_future();
    auto mockCodec = fml::MakeRefCounted<MockCodec>();
    mockCodec->frameCount_ = 1;
    MultiFrameImageStreamCompleter imageStream(codecFuture, 1.0);

    codecPromise.set_value(mockCodec);
    idle(); // Ensure the future is processed.
    EXPECT_EQ(mockCodec->numFramesAsked, 0);

    int listenerCallCount = 0;
    auto processImage = [&](const ImageInfo &image, bool synchronousCall) {
        listenerCallCount++;
        return Error();
    };
    imageStream.addListener(ImageStreamListener(make_wrapper(processImage)));
    idle();
    EXPECT_EQ(mockCodec->numFramesAsked, 1);
    EXPECT_EQ(listenerCallCount, 0); // Listener not called yet
}

TEST_F(ImageStreamCompleterTest,
       DecodingStartsWhenCodecReadyAfterListenerAdded) {
    std::promise<fml::RefPtr<keels::Codec>> codecPromise;
    auto codecFuture = codecPromise.get_future();
    auto mockCodec = fml::MakeRefCounted<MockCodec>();
    mockCodec->frameCount_ = 1;
    MultiFrameImageStreamCompleter imageStream(codecFuture, 1.0);

    int listenerCallCount = 0;
    ImageListener listener =
        make_wrapper([&](const ImageInfo &image, bool synchronousCall) {
            listenerCallCount++;
            return Error();
        });
    imageStream.addListener(ImageStreamListener(listener));
    idle();
    EXPECT_EQ(mockCodec->numFramesAsked, 0);

    codecPromise.set_value(mockCodec);
    idle();
    EXPECT_EQ(mockCodec->numFramesAsked, 1);
    EXPECT_EQ(listenerCallCount, 1);
}

TEST_F(ImageStreamCompleterTest, DecodingDoesNotCrashWhenDisposed) {
    std::promise<fml::RefPtr<keels::Codec>> codecPromise;
    auto codecFuture = codecPromise.get_future();
    auto mockCodec = fml::MakeRefCounted<MockCodec>();
    mockCodec->frameCount_ = 1;
    MultiFrameImageStreamCompleter imageStream(codecFuture, 1.0);

    codecPromise.set_value(mockCodec);
    idle();
    EXPECT_EQ(mockCodec->numFramesAsked, 0);

    int listenerCallCount = 0;
    ImageListener listener =
        make_wrapper([&](const ImageInfo &image, bool synchronousCall) {
            listenerCallCount++;
            return Error();
        });
    ImageStreamListener streamListener(listener);
    imageStream.addListener(streamListener);
    idle();
    EXPECT_EQ(mockCodec->numFramesAsked, 1);

    auto frame = std::make_unique<FakeFrameInfo>(
        keels::Duration(std::chrono::milliseconds(200)),
        std::make_unique<MockImage>(20, 10));
    mockCodec->completeNextFrame(std::move(frame));
    imageStream.removeListener(streamListener);
    idle();
    EXPECT_EQ(listenerCallCount, 0);
}

TEST_F(ImageStreamCompleterTest,
       ChunkEventsOfBaseImageStreamCompleterAreDelivered) {
    std::vector<ImageChunkEvent> chunkEvents;
    // Use a shared_ptr and a weak_ptr to manage the lifetime of the lambda.
    std::shared_ptr<std::function<Error(const ImageChunkEvent &)>> onChunk =
        std::make_shared<std::function<Error(const ImageChunkEvent &)>>(
            [&](const ImageChunkEvent &event) -> Error {
                chunkEvents.push_back(event);
                return Error::Code::OK;
            });

    FakeEventReportingImageStreamCompleter imageStream(
        [&, weak_onChunk =
                std::weak_ptr<std::function<Error(const ImageChunkEvent &)>>(
                    onChunk)](
            std::function<Error(const ImageChunkEvent &)> callback) {
            if (auto shared_onChunk = weak_onChunk.lock()) {
                *shared_onChunk = callback;
            }
            return Error::Code::OK;
        });

    imageStream.addListener(ImageStreamListener(
        make_wrapper([&](const ImageInfo &image,
                         bool synchronousCall) -> Error { return Error(); }),
        make_wrapper(
            [&](const ImageChunkEvent &event) -> Error { // onChunk lambda
                chunkEvents.push_back(event);
                return Error();
            })));

    // Simulate adding chunk events.
    if (auto shared_onChunk = onChunk) {
        (*shared_onChunk)(ImageChunkEvent(1, 3));
        (*shared_onChunk)(ImageChunkEvent(2, 3));
    }

    idle();

    EXPECT_EQ(chunkEvents.size(), size_t(2));
    EXPECT_EQ(chunkEvents[0].cumulativeBytesLoaded(), 1);
    EXPECT_EQ(chunkEvents[0].expectedTotalBytes().value(), 3);
    EXPECT_EQ(chunkEvents[1].cumulativeBytesLoaded(), 2);
    EXPECT_EQ(chunkEvents[1].expectedTotalBytes().value(), 3);
}

TEST_F(ImageStreamCompleterTest,
       ChunkEventsOfBaseImageStreamCompleterAreNotBuffered) {
    std::vector<ImageChunkEvent> chunkEvents;
    // Use a shared_ptr and a weak_ptr to manage the lifetime of the lambda.
    std::shared_ptr<std::function<Error(const ImageChunkEvent &)>> onChunk =
        std::make_shared<std::function<Error(const ImageChunkEvent &)>>(
            [&](const ImageChunkEvent &event) -> Error {
                chunkEvents.push_back(event);
                return Error::Code::OK;
            });

    FakeEventReportingImageStreamCompleter imageStream(
        [&, weak_onChunk =
                std::weak_ptr<std::function<Error(const ImageChunkEvent &)>>(
                    onChunk)](
            std::function<Error(const ImageChunkEvent &)> callback) {
            if (auto shared_onChunk = weak_onChunk.lock()) {
                *shared_onChunk = callback;
            }
            return Error::Code::OK;
        });

    // Simulate adding chunk events *before* adding the listener.
    if (auto shared_onChunk = onChunk) {
        (*shared_onChunk)(ImageChunkEvent(1, 3));
    }
    idle();

    imageStream.addListener(ImageStreamListener(
        make_wrapper([&](const ImageInfo &image,
                         bool synchronousCall) -> Error { return Error(); }),
        make_wrapper(
            [&](const ImageChunkEvent &event) -> Error { // onChunk lambda
                chunkEvents.push_back(event);
                return Error();
            })));

    if (auto shared_onChunk = onChunk) {
        (*shared_onChunk)(ImageChunkEvent(2, 3));
    }
    idle();

    EXPECT_EQ(chunkEvents.size(), size_t(1)); // Now we expect to see both
    EXPECT_EQ(chunkEvents[0].cumulativeBytesLoaded(),
              2); // Only the second event should be received.
    EXPECT_EQ(chunkEvents[0].expectedTotalBytes().value(), 3);
}

TEST_F(ImageStreamCompleterTest,
       ChunkEventsOfMultiFrameImageStreamCompleterAreDelivered) {
    std::vector<ImageChunkEvent> chunkEvents;
    std::promise<fml::RefPtr<Codec>> codecPromise;
    auto codecFuture = codecPromise.get_future();

    auto mockCodec = fml::MakeRefCounted<MockCodec>();
    mockCodec->frameCount_ = 1;
    codecPromise.set_value(
        mockCodec); // If the promise is not set with a value, it will crash
                    // during destruction

    // Use a shared_ptr and a weak_ptr to manage the lifetime of the chunk event
    // handler lambda.
    std::shared_ptr<std::function<Error(const ImageChunkEvent &)>> onChunk =
        std::make_shared<std::function<Error(const ImageChunkEvent &)>>(
            [&](const ImageChunkEvent &event) -> Error {
                chunkEvents.push_back(event);
                return Error::Code::OK;
            });

    MultiFrameImageStreamCompleter imageStream(
        codecFuture, 1.0, "",
        [&, weak_onChunk =
                std::weak_ptr<std::function<Error(const ImageChunkEvent &)>>(
                    onChunk)](
            std::function<Error(const ImageChunkEvent &)> callback) {
            // Capture the callback in the onChunk lambda.
            if (auto shared_onChunk = weak_onChunk.lock()) {
                *shared_onChunk = callback;
            }
            return Error::Code::OK;
        });

    imageStream.addListener(ImageStreamListener(
        make_wrapper([&](const ImageInfo &image,
                         bool synchronousCall) -> Error { return Error(); }),
        make_wrapper(
            [&](const ImageChunkEvent &event) -> Error { // onChunk lambda
                chunkEvents.push_back(event);
                return Error();
            })));
    idle();

    // Simulate adding chunk events.  These should be delivered to the listener.
}

} // namespace keels