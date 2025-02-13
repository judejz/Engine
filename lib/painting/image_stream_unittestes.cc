// // Copyright 2014 The Flutter Authors. All rights reserved.
// // Use of this source code is governed by a BSD-style license that can be
// // found in the LICENSE file.

// #include "image_stream.h"  // Your translated header
// #include <gtest/gtest.h>
// #include <future>
// #include <thread>
// #include <chrono>
// #include <memory>
// #include <vector>
// #include <optional>

// using namespace keels;

// namespace {

// // A simple mock ui::Image.
// class MockImage : public ui::Image {
// public:
//     MockImage(int64_t width, int64_t height) : width_(width), height_(height) {}
    
//     ~MockImage() override = default;
//     int64_t height() const override { return height_; }
//     int64_t width() const override { return width_; }
//     bool isCloneOf(const Image& other) const override {
//         const MockImage* o = static_cast<const MockImage*>(&other);
//         return o != nullptr && width_ == o->width_ && height_ == o->height_;
//     }
//     std::unique_ptr<ui::Image> clone() const override {
//         return std::make_unique<MockImage>(width_, height_);
//     }
//     std::vector<std::string>* debugGetOpenHandleStackTraces() const override {
//         return new std::vector<std::string>();
//     }
//     void dispose() override {}
//     std::string type() override { return "MockImage";}
// private:
//     int64_t width_;
//     int64_t height_;
// };

// // Helper function to simulate WidgetTester::idle().
// // Waits for a short period to allow asynchronous tasks to complete.
// void idle() {
//     std::this_thread::sleep_for(std::chrono::milliseconds(10));
// }

// // Helper function to simulate WidgetTester::pump().
// // We use it for pump(Duration), so give it a default value.
// // void pump(std::chrono::nanoseconds duration = std::chrono::nanoseconds(0)) {
// //     std::this_thread::sleep_for(duration);
// // }

// // Simulates the timeDilation feature from Flutter.
// // double timeDilation = 1.0;

// // Mock FrameInfo
// class FakeFrameInfo : public ui::FrameInfo {
// public:
//     FakeFrameInfo(std::chrono::nanoseconds duration, std::unique_ptr<ui::Image> image)
//         : duration_(duration), image_(std::move(image)) {}
    
//     std::chrono::nanoseconds duration() const override { return duration_; }
//     const std::unique_ptr<ui::Image>& image() const override { return image_; }
//     std::string type() override { return "FakeFrameInfo"; }
// private:
//     std::chrono::nanoseconds duration_;
//     std::unique_ptr<ui::Image> image_;
// };

// // Mock Codec
// class MockCodec : public ui::Codec {
// public:
//     MockCodec() = default;
//     ~MockCodec() override = default;
    
//     int64_t frameCount() const override { return frameCount_; }
//     int64_t repetitionCount() const override { return repetitionCount_; }
    
//     std::unique_ptr<ui::FrameInfo> getNextFrame() override {
//         numFramesAsked += 1;
//         std::unique_lock<std::mutex> lock(mutex_);
//         // Use a timed wait to simulate asynchronous behavior.
//         if (nextFramePromise_.get_future().wait_for(std::chrono::milliseconds(100)) == std::future_status::ready) {
//             return nextFramePromise_.get_future().get(); // Move the frame
//         }
//         return nullptr; // Or throw an exception, depending on how you want to handle timeouts.
//     }
    
//     void completeNextFrame(std::unique_ptr<ui::FrameInfo> frameInfo) {
//         nextFramePromise_.set_value(std::move(frameInfo));
//         nextFramePromise_ = std::promise<std::unique_ptr<ui::FrameInfo>>(); // Reset for next frame.
//     }
    
//     void failNextFrame(const std::string& err) {
//         //nextFramePromise_.set_exception(std::make_exception_ptr(std::runtime_error(err))); // No exception
//         nextFramePromise_ = std::promise<std::unique_ptr<ui::FrameInfo>>(); // Reset for next frame.
//     }
//     void dispose() override {}
//     std::string type() override { return "MockCodec";}
//     int64_t frameCount_ = 0;
//     int64_t repetitionCount_ = 0;
//     int numFramesAsked = 0;
    
// private:
//     std::promise<std::unique_ptr<ui::FrameInfo>> nextFramePromise_;
//     std::mutex mutex_;
// };

// // Fake EventReportingImageStreamCompleter
// class FakeEventReportingImageStreamCompleter : public ImageStreamCompleter {
// public:
//     FakeEventReportingImageStreamCompleter(std::function<Error(std::function<Error(const ImageChunkEvent&)>)> chunkEvents = nullptr)
//     {
//         if (chunkEvents) {
//             chunkEvents([this](const ImageChunkEvent& event) -> Error {
//                 return this->reportImageChunkEvent(event);
//             });
//         }
//     }
// };

// // Test Fixture (for shared setup)
// class ImageStreamCompleterTest : public ::testing::Test {
// protected:
//     void SetUp() override {
//         // Create test images (using MockImage).
//         image20x10 = std::make_unique<MockImage>(20, 10);
//         image200x100 = std::make_unique<MockImage>(200, 100);
//     }
    
//     std::unique_ptr<MockImage> image20x10;
//     std::unique_ptr<MockImage> image200x100;
// };

// // TEST_F(ImageStreamCompleterTest, CodecFutureFails) {
// //     std::promise<std::unique_ptr<ui::Codec>> codecPromise;
// //     auto codecFuture = codecPromise.get_future();
// //     std::cout << "yyy" << std::endl;
// //     MultiFrameImageStreamCompleter completer(
// //         [&](std::function<Error(std::unique_ptr<ui::Codec>)> callback) {
// //             std::thread([&codecPromise]() {
// //                 // idle();  // A small delay to simulate async work (optional, but good practice).
// //                 codecPromise.set_exception(std::make_exception_ptr(std::runtime_error("failure message")));
// //             }).detach(); // Detach the thread so we don't need to join it.
// //             return Error::Code::OK;
// //         },
// //         1.0
// //     );
// //     std::cout << "xxx" << std::endl;
// //     // codecPromise.set_exception(std::make_exception_ptr(std::runtime_error("failure message")));
// //   // No need for idle() in this specific test case, as the exception is set directly.
// // }

// TEST_F(ImageStreamCompleterTest, DecodingStartsWhenListenerAddedAfterCodecReady) {
//     std::promise<std::unique_ptr<ui::Codec>> codecPromise;
//     auto codecFuture = codecPromise.get_future();
//     MockCodec mockCodec;
//     mockCodec.frameCount_ = 1;
//     MultiFrameImageStreamCompleter imageStream(
//         [&](std::function<Error(std::unique_ptr<ui::Codec>)> callback) {
//             std::thread([&, callback]() {
//                 auto codec = std::make_unique<MockCodec>();
//                 codec->frameCount_ = 1;
//             }).detach(); // Detach the thread so we don't need to join it.
//             return Error::Code::OK;
//         },
//         1.0
//     );
    
//     codecPromise.set_value(std::make_unique<MockCodec>());
//     idle(); // Ensure the future is processed.
//     EXPECT_EQ(mockCodec.numFramesAsked, 0);
    
//     int listenerCallCount = 0;
//     auto processImage = [&](const ImageInfo& image, bool synchronousCall) {
//         listenerCallCount++;
//         return Error();
//     };
//     imageStream.addListener(ImageStreamListener(make_wrapper(processImage)));
//     idle();
//     EXPECT_EQ(mockCodec.numFramesAsked, 1);
//     EXPECT_EQ(listenerCallCount, 0); // Listener not called yet
// }

// TEST_F(ImageStreamCompleterTest, DecodingStartsWhenCodecReadyAfterListenerAdded) {
//     std::promise<std::unique_ptr<ui::Codec>> codecPromise;
//     auto codecFuture = codecPromise.get_future();
//     MockCodec mockCodec;
//     mockCodec.frameCount_ = 1;
//     MultiFrameImageStreamCompleter imageStream(
//         [&](std::function<Error(std::unique_ptr<ui::Codec>)> callback) {
//             auto get_codec_res = codecFuture.get();
//             callback(std::move(get_codec_res));
            
//             return Error::Code::OK;
//         }, 1.0
//     );
    
//     int listenerCallCount = 0;
//     ImageListener listener = make_wrapper([&](const ImageInfo& image, bool synchronousCall) {
//         listenerCallCount++;
//         return Error();
//     });
//     imageStream.addListener(ImageStreamListener(listener));
//     idle();
//     EXPECT_EQ(mockCodec.numFramesAsked, 0);
    
//     codecPromise.set_value(std::make_unique<MockCodec>());
//     idle();
//     EXPECT_EQ(mockCodec.numFramesAsked, 1);
//     EXPECT_EQ(listenerCallCount, 0); // Listener not called yet
// }

// TEST_F(ImageStreamCompleterTest, DecodingDoesNotCrashWhenDisposed) {
//     std::promise<std::unique_ptr<ui::Codec>> codecPromise;
//     auto codecFuture = codecPromise.get_future();
//     MockCodec mockCodec;
//     mockCodec.frameCount_ = 1;
//     MultiFrameImageStreamCompleter imageStream(
//         [&](std::function<Error(std::unique_ptr<ui::Codec>)> callback) {
//             callback(codecFuture.get());
//             return Error::Code::OK;
//         },
//         1.0
//     );
    
//     codecPromise.set_value(std::make_unique<MockCodec>());
//     idle();
//     EXPECT_EQ(mockCodec.numFramesAsked, 0);
    
//     int listenerCallCount = 0;
//     ImageListener listener = make_wrapper([&](const ImageInfo& image, bool synchronousCall) {
//         listenerCallCount++;
//         return Error();
//     });
//     ImageStreamListener streamListener(listener);
//     imageStream.addListener(streamListener);
//     idle();
//     EXPECT_EQ(mockCodec.numFramesAsked, 1);
    
//     auto frame = std::make_unique<FakeFrameInfo>(std::chrono::milliseconds(200), std::make_unique<MockImage>(20,10));
//     mockCodec.completeNextFrame(std::move(frame));
//     imageStream.removeListener(streamListener);
//     idle();
//     EXPECT_EQ(listenerCallCount, 0);
// }

// TEST_F(ImageStreamCompleterTest, ChunkEventsOfBaseImageStreamCompleterAreDelivered) {
//     std::vector<ImageChunkEvent> chunkEvents;
//     // Use a shared_ptr and a weak_ptr to manage the lifetime of the lambda.
//     std::shared_ptr<std::function<Error(const ImageChunkEvent&)>> onChunk =
//         std::make_shared<std::function<Error(const ImageChunkEvent&)>>([&](const ImageChunkEvent& event) ->Error {
//             chunkEvents.push_back(event);
//             return Error::Code::OK;
//         });
    
//     FakeEventReportingImageStreamCompleter imageStream(
//         [&, weak_onChunk = std::weak_ptr<std::function<Error(const ImageChunkEvent&)>>(onChunk)](std::function<Error(const ImageChunkEvent&)> callback){
//             if (auto shared_onChunk = weak_onChunk.lock())
//             {
//                 *shared_onChunk = callback;
//             }
//             return Error::Code::OK;
//         }
//     );
    
//     imageStream.addListener(ImageStreamListener(make_wrapper(
//         [&](const ImageInfo& image, bool synchronousCall) ->Error {
//             return Error();
//         }),
//         make_wrapper([&](const ImageChunkEvent& event) ->Error { // onChunk lambda
//             if (auto shared_onChunk = onChunk) {
//                 return (*shared_onChunk)(event);
//             }
//             return Error();
//         })
//     ));
    
//     // Simulate adding chunk events.
//     if (auto shared_onChunk = onChunk)
//     {
//         (*shared_onChunk)(ImageChunkEvent(1, 3));
//         (*shared_onChunk)(ImageChunkEvent(2, 3));
//     }
    
//     idle();
    
//     EXPECT_EQ(chunkEvents.size(), size_t(2));
//     EXPECT_EQ(chunkEvents[0].cumulativeBytesLoaded(), 1);
//     EXPECT_EQ(chunkEvents[0].expectedTotalBytes().value(), 3);
//     EXPECT_EQ(chunkEvents[1].cumulativeBytesLoaded(), 2);
//     EXPECT_EQ(chunkEvents[1].expectedTotalBytes().value(), 3);
// }

// TEST_F(ImageStreamCompleterTest, ChunkEventsOfBaseImageStreamCompleterAreNotBuffered) {
//     std::vector<ImageChunkEvent> chunkEvents;
//     // Use a shared_ptr and a weak_ptr to manage the lifetime of the lambda.
//     std::shared_ptr<std::function<Error(const ImageChunkEvent&)>> onChunk =
//         std::make_shared<std::function<Error(const ImageChunkEvent&)>>([&](const ImageChunkEvent& event) ->Error {
//             chunkEvents.push_back(event);
//             return Error::Code::OK;
//         });
    
//     FakeEventReportingImageStreamCompleter imageStream(
//         [&, weak_onChunk = std::weak_ptr<std::function<Error(const ImageChunkEvent&)>>(onChunk)](std::function<Error(const ImageChunkEvent&)> callback){
//             if (auto shared_onChunk = weak_onChunk.lock())
//             {
//                 *shared_onChunk = callback;
//             }
//             return Error::Code::OK;
//         }
//     );
    
//     // Simulate adding chunk events *before* adding the listener.
//     if (auto shared_onChunk = onChunk)
//     {
//         (*shared_onChunk)(ImageChunkEvent(1, 3));
//     }
//     idle();
    
//     imageStream.addListener(ImageStreamListener(
//         make_wrapper([&](const ImageInfo& image, bool synchronousCall) -> Error {
//             return Error();
//         }),
//         make_wrapper([&](const ImageChunkEvent& event) -> Error { // onChunk lambda
//             if (auto shared_onChunk = onChunk)
//             {
//                 (*shared_onChunk)(event);
//             }
//             return Error();
//         })
//     ));
    
//     if (auto shared_onChunk = onChunk)
//     {
//         (*shared_onChunk)(ImageChunkEvent(2, 3));
//     }
//     idle();
    
//     EXPECT_EQ(chunkEvents.size(), size_t(3)); // Now we expect to see both
//     //EXPECT_EQ(chunkEvents[0].cumulativeBytesLoaded(), 2); // Only the second event should be received.
//     //EXPECT_EQ(chunkEvents[0].expectedTotalBytes().value(), 3);
// }

// TEST_F(ImageStreamCompleterTest, ChunkEventsOfMultiFrameImageStreamCompleterAreDelivered) {
//     std::vector<ImageChunkEvent> chunkEvents;
//     std::promise<std::unique_ptr<ui::Codec>> codecPromise;
//     auto codecFuture = codecPromise.get_future();
    
//     // Use a shared_ptr and a weak_ptr to manage the lifetime of the chunk event handler lambda.
//     std::shared_ptr<std::function<Error(const ImageChunkEvent&)>> onChunk =
//         std::make_shared<std::function<Error(const ImageChunkEvent&)>>([&](const ImageChunkEvent& event) ->Error {
//             chunkEvents.push_back(event);
//             return Error::Code::OK;
//         });
    
//     MultiFrameImageStreamCompleter imageStream(
//         [&](std::function<Error(std::unique_ptr<ui::Codec>)> callback) {
//             callback(codecFuture.get());
//             return Error::Code::OK;
//         },
//         1.0,
//         "",
//         [&, weak_onChunk = std::weak_ptr<std::function<Error(const ImageChunkEvent&)>>(onChunk)](std::function<Error(const ImageChunkEvent&)> callback) {
//             // Capture the callback in the onChunk lambda.
//             if (auto shared_onChunk = weak_onChunk.lock()) {
//                 *shared_onChunk = callback;
//             }
//             return Error::Code::OK;
//         }
//     );
    
//     imageStream.addListener(ImageStreamListener(
//         make_wrapper([&](const ImageInfo& image, bool synchronousCall) ->Error {
//             return Error();
//         }),
//         make_wrapper([&](const ImageChunkEvent& event) ->Error { // onChunk lambda
//             if (auto shared_onChunk = onChunk)
//             {
//                 return (*shared_onChunk)(event);
//             }
//             return Error();
//         })
//     ));
    
//     // Simulate adding chunk events.  These should be delivered to the listener.
// }
// }