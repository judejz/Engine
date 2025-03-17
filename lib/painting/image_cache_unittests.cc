#include <gtest/gtest.h>
#include <memory>
#include <vector>
#include "flutter/lib/painting/image_cache.h"

namespace keels {

class TestImageStreamCompleter : public ImageStreamCompleter {
public:
    TestImageStreamCompleter() {}
    
    void testSetImage(std::shared_ptr<Image> image) {
        ImageInfo info(image);
        setImage(info);
    }

    void addListener(const ImageStreamListener& listener) override {
        ImageStreamCompleter::addListener(listener);
        if (_currentImage) {
            listener.callImage(*_currentImage, false);
        }
    }

    void removeListener(const ImageStreamListener& listener) override {
        auto it = std::find_if(_listeners.begin(), _listeners.end(),
            [&listener](const ImageStreamListener& l) { return l == listener; });
        if (it != _listeners.end()) {
            _listeners.erase(it);
            if (!hasListeners() && _hadAtLeastOneListener) {
                for (const auto& callback : _onLastListenerRemovedCallbacks) {
                    callback();
                }
            }
        }
    }
};

class MockSchedulerBinding {
public:
    static MockSchedulerBinding& getInstance() {
        static MockSchedulerBinding instance;
        return instance;
    }
    void addPostFrameCallback(std::function<void(Duration)> callback, const std::string& debugLabel) {
        callbacks_.push_back(callback);
    }
    void endOfFrame() {
        for (auto& cb : callbacks_) {
            cb(Duration(0));
        }
        callbacks_.clear();
    }
    void reset() { callbacks_.clear(); }

private:
    std::vector<std::function<void(Duration)>> callbacks_;
};

// Test fixture
class ImageCacheTest : public ::testing::Test {
protected:
    void SetUp() override {
        cache_ = std::make_unique<ImageCache>();
        MockSchedulerBinding::getInstance().reset();
        Image::onCreate = std::nullopt;
        Image::onDispose = std::nullopt;
    }

    void TearDown() override {
        cache_->clear();
        cache_->clearLiveImages();
        cache_->setMaximumSize(_kDefaultSize);
        cache_->setMaximumSizeBytes(_kDefaultSizeBytes);
    }

    std::shared_ptr<TestImageStreamCompleter> createImage(const std::string& key, int width = 8, int height = 8, bool complete = true) {
        auto completer = std::make_shared<TestImageStreamCompleter>();
        if (complete) {
            auto image = Image::Create(_Image::Create(), width, height);
            completer->testSetImage(image);
        }
        cache_->putIfAbsent(key, [=]() { return completer; });
        return completer;
    }

    std::unique_ptr<ImageCache> cache_;
};

TEST_F(ImageCacheTest, MaintainsCacheSize) {
    cache_->setMaximumSize(3);

    createImage("1_1");
    createImage("1_2");
    createImage("1_3");
    createImage("1_4");
    createImage("1_5");
    createImage("1_6");
    EXPECT_EQ(cache_->getCurrentSize(), (size_t)1);

    createImage("2_7");
    EXPECT_EQ(cache_->getCurrentSize(), (size_t)2);

    createImage("1_8");
    EXPECT_EQ(cache_->getCurrentSize(), (size_t)2);

    createImage("3_9");
    EXPECT_EQ(cache_->getCurrentSize(), (size_t)3);

    createImage("1_10");
    EXPECT_EQ(cache_->getCurrentSize(), (size_t)3);

    createImage("4_11");
    EXPECT_EQ(cache_->getCurrentSize(), (size_t)3);

    createImage("1_12");
    EXPECT_EQ(cache_->getCurrentSize(), (size_t)3);

    createImage("2_13");
    EXPECT_EQ(cache_->getCurrentSize(), (size_t)3);

    createImage("3_14");
    EXPECT_EQ(cache_->getCurrentSize(), (size_t)3);

    createImage("4_15");
    EXPECT_EQ(cache_->getCurrentSize(), (size_t)3);

    createImage("1_16");
    EXPECT_EQ(cache_->getCurrentSize(), (size_t)3);
}

TEST_F(ImageCacheTest, ClearRemovesAllImages) {
    EXPECT_EQ(cache_->getCurrentSize(), (size_t)0);
    EXPECT_EQ(cache_->getCurrentSizeBytes(), 0);

    createImage("1");
    createImage("2");

    EXPECT_EQ(cache_->getCurrentSize(),(size_t) 2);
    EXPECT_EQ(cache_->getCurrentSizeBytes(), 256 * 2);

    cache_->clear();

    EXPECT_EQ(cache_->getCurrentSize(),(size_t) 0);
    EXPECT_EQ(cache_->getCurrentSizeBytes(), 0);
}

TEST_F(ImageCacheTest, EvictsIndividualImages) {
    createImage("1");
    createImage("2");

    EXPECT_EQ(cache_->getCurrentSize(), (size_t)2);
    EXPECT_EQ(cache_->getCurrentSizeBytes(), 256 * 2);

    EXPECT_TRUE(cache_->evict("1"));
    EXPECT_EQ(cache_->getCurrentSize(), (size_t)1);
    EXPECT_EQ(cache_->getCurrentSizeBytes(), 256);
}

TEST_F(ImageCacheTest, DoNotCacheLargeImages) {
    cache_->setMaximumSizeBytes(1);
    createImage("1");

    EXPECT_EQ(cache_->getCurrentSize(), (size_t)0);
    EXPECT_EQ(cache_->getCurrentSizeBytes(), 0);
    EXPECT_EQ(cache_->getMaximumSizeBytes(), 1);
}

// TEST_F(ImageCacheTest, ReturnsNullOnError) {
//     bool errorCaught = false;
//     auto result = cache_->putIfAbsent("error", []() -> std::shared_ptr<ImageStreamCompleter> {
//         std::cerr << "Image load failed" << std::endl;
//         // throw std::runtime_error("Image load failed");
//     }, [&](const std::string& error, const std::string*) {
//         errorCaught = true;
//     });

//     EXPECT_EQ(result, nullptr);
//     EXPECT_TRUE(errorCaught);
// }

// TEST_F(ImageCacheTest, ReturnsPendingImage) {
//     auto completer1 = std::make_shared<TestImageStreamCompleter>();
//     auto completer2 = std::make_shared<TestImageStreamCompleter>();

//     auto result1 = cache_->putIfAbsent("1", [=]() { return completer1; });
//     auto result2 = cache_->putIfAbsent("1", [=]() { return completer2; });

//     EXPECT_EQ(result1, completer1);
//     EXPECT_EQ(result2, completer1); // Should return the first completer
// }

// TEST_F(ImageCacheTest, PendingImageRemovedOnClear) {
//     auto completer1 = std::make_shared<TestImageStreamCompleter>();
//     auto completer2 = std::make_shared<TestImageStreamCompleter>();
//     auto image = Image::Create(_Image::Create(), 8, 8);

//     cache_->putIfAbsent("1", [=]() { return completer1; });
//     completer1->addListener(ImageStreamListener(
//         [](const ImageInfo&, bool) { return Error(Error::Code::OK); }
//     ));

//     EXPECT_TRUE(cache_->statusForKey("1").pending);
//     EXPECT_TRUE(cache_->statusForKey("1").live);

//     cache_->clear();
//     EXPECT_FALSE(cache_->statusForKey("1").pending);
//     EXPECT_TRUE(cache_->statusForKey("1").live);

//     cache_->clearLiveImages();
//     EXPECT_FALSE(cache_->statusForKey("1").live);

//     auto result2 = cache_->putIfAbsent("1", [=]() { return completer2; });
//     EXPECT_EQ(result2, completer2);
// }

// TEST_F(ImageCacheTest, PendingImageRemovedOnEvict) {
//     auto completer1 = std::make_shared<TestImageStreamCompleter>();
//     auto completer2 = std::make_shared<TestImageStreamCompleter>();

//     cache_->putIfAbsent("1", [=]() { return completer1; });
//     cache_->evict("1");

//     auto result2 = cache_->putIfAbsent("1", [=]() { return completer2; });

//     EXPECT_EQ(result2, completer2);
// }

// TEST_F(ImageCacheTest, FailedImageEvicted) {
//     bool errorOccurred = false;
//     auto completer = std::make_shared<TestImageStreamCompleter>();
//     completer->addListener(ImageStreamListener(
//         [](const ImageInfo&, bool) { FAIL() << "Image should not complete"; return Error(Error::Code::OK); },
//         ImageChunkListener(),
//         [&](Error::Code ec, const std::optional<std::string>&) {
//             errorOccurred = true;
//             EXPECT_TRUE(cache_->evict("1"));
//             return Error(Error::Code::OK);
//         }
//     ));

//     cache_->putIfAbsent("1", []() -> std::shared_ptr<ImageStreamCompleter> {
//         throw std::runtime_error("Image load failed");
//     });
//     MockSchedulerBinding::getInstance().endOfFrame();

//     EXPECT_TRUE(errorOccurred);
// }

// TEST_F(ImageCacheTest, ContainsKeyPending) {
//     auto completer = std::make_shared<TestImageStreamCompleter>();
//     cache_->putIfAbsent("1", [=]() { return completer; });

//     EXPECT_TRUE(cache_->containsKey("1"));
// }

// TEST_F(ImageCacheTest, ContainsKeyCompleted) {
//     auto completer = createImage("1");
//     EXPECT_TRUE(cache_->containsKey("1"));
// }

// TEST_F(ImageCacheTest, PutIfAbsentUpdatesLRU) {
//     cache_->setMaximumSize(1);
//     auto completer1 = std::make_shared<TestImageStreamCompleter>();
//     auto completer2 = std::make_shared<TestImageStreamCompleter>();
//     auto image1 = Image::Create(fml::RefPtr<fml::_Image>(new fml::_Image()), 8, 8);
//     auto image2 = Image::Create(fml::RefPtr<fml::_Image>(new fml::_Image()), 10, 10);

//     completer1->testSetImage(image1);
//     completer1->addListener(ImageStreamListener(
//         [](const ImageInfo&, bool) { return Error(Error::Code::OK); }
//     ));
//     completer2->testSetImage(image2);

//     cache_->putIfAbsent("1", [=]() { return completer1; });
//     EXPECT_FALSE(cache_->statusForKey("1").pending);
//     EXPECT_TRUE(cache_->statusForKey("1").keepAlive);
//     EXPECT_TRUE(cache_->statusForKey("1").live);
//     EXPECT_TRUE(cache_->statusForKey("2").untracked());

//     cache_->putIfAbsent("2", [=]() { return completer2; });
//     EXPECT_FALSE(cache_->statusForKey("1").keepAlive);
//     EXPECT_TRUE(cache_->statusForKey("1").live);
//     EXPECT_TRUE(cache_->statusForKey("2").keepAlive);
//     EXPECT_FALSE(cache_->statusForKey("2").live);
// }

// TEST_F(ImageCacheTest, AvoidsLeaksUnlistenedStreams) {
//     cache_->setMaximumSize(3);
//     createImage("1");
//     createImage("2");
//     createImage("3");
//     createImage("4");
//     createImage("5");
//     createImage("6");

//     MockSchedulerBinding::getInstance().endOfFrame();

//     EXPECT_EQ(cache_->getCurrentSize(), 3);
//     EXPECT_EQ(cache_->getLiveImageCount(), 0);
// }

// TEST_F(ImageCacheTest, DisabledCacheNoLeaks) {
//     cache_->setMaximumSize(0);
//     createImage("1");
//     createImage("2");
//     createImage("3");
//     createImage("4");
//     createImage("5");
//     createImage("6");

//     MockSchedulerBinding::getInstance().endOfFrame();

//     EXPECT_EQ(cache_->getCurrentSize(), 0);
//     EXPECT_EQ(cache_->getLiveImageCount(), 0);
// }

// TEST_F(ImageCacheTest, ClearDoesNotLeakLiveImages) {
//     cache_->setMaximumSize(1);
//     auto completer1 = std::make_shared<TestImageStreamCompleter>();
//     auto completer2 = std::make_shared<TestImageStreamCompleter>();
//     auto image1 = Image::Create(fml::RefPtr<fml::_Image>(new fml::_Image()), 8, 8);
//     auto image2 = Image::Create(fml::RefPtr<fml::_Image>(new fml::_Image()), 10, 10);

//     cache_->putIfAbsent("1", [=]() { return completer1; });
//     EXPECT_TRUE(cache_->statusForKey("1").pending);
//     EXPECT_TRUE(cache_->statusForKey("1").live);

//     cache_->clear();
//     EXPECT_FALSE(cache_->statusForKey("1").pending);
//     EXPECT_FALSE(cache_->statusForKey("1").live);

//     completer1->testSetImage(image1);
//     EXPECT_FALSE(cache_->statusForKey("1").keepAlive);

//     completer2->testSetImage(image2);
//     cache_->putIfAbsent("2", [=]() { return completer2; });
//     EXPECT_FALSE(cache_->statusForKey("1").tracked());
//     EXPECT_TRUE(cache_->statusForKey("2").tracked());
// }

// TEST_F(ImageCacheTest, EvictPendingClearsLiveByDefault) {
//     auto completer = std::make_shared<TestImageStreamCompleter>();
//     cache_->putIfAbsent("1", [=]() { return completer; });

//     EXPECT_TRUE(cache_->statusForKey("1").pending);
//     EXPECT_TRUE(cache_->statusForKey("1").live);
//     EXPECT_FALSE(cache_->statusForKey("1").keepAlive);

//     cache_->evict("1");
//     EXPECT_TRUE(cache_->statusForKey("1").untracked());
// }

// TEST_F(ImageCacheTest, EvictPendingNoLiveWhenIncludeLiveFalseNoOtherListeners) {
//     auto completer = std::make_shared<TestImageStreamCompleter>();
//     cache_->putIfAbsent("1", [=]() { return completer; });

//     EXPECT_TRUE(cache_->statusForKey("1").pending);
//     EXPECT_TRUE(cache_->statusForKey("1").live);
//     EXPECT_FALSE(cache_->statusForKey("1").keepAlive);

//     cache_->evict("1", false);
//     EXPECT_FALSE(cache_->statusForKey("1").pending);
//     EXPECT_FALSE(cache_->statusForKey("1").live);
//     EXPECT_FALSE(cache_->statusForKey("1").keepAlive);
// }

// TEST_F(ImageCacheTest, EvictPendingLiveWhenIncludeLiveFalseWithListener) {
//     auto completer = std::make_shared<TestImageStreamCompleter>();
//     cache_->putIfAbsent("1", [=]() { return completer; });
//     completer->addListener(ImageStreamListener(
//         [](const ImageInfo&, bool) { return Error(Error::Code::OK); }
//     ));

//     EXPECT_TRUE(cache_->statusForKey("1").pending);
//     EXPECT_TRUE(cache_->statusForKey("1").live);
//     EXPECT_FALSE(cache_->statusForKey("1").keepAlive);

//     cache_->evict("1", false);
//     EXPECT_FALSE(cache_->statusForKey("1").pending);
//     EXPECT_TRUE(cache_->statusForKey("1").live);
//     EXPECT_FALSE(cache_->statusForKey("1").keepAlive);
// }

// TEST_F(ImageCacheTest, EvictCompletedClearsLiveByDefault) {
//     auto completer = createImage("1");
//     completer->addListener(ImageStreamListener(
//         [](const ImageInfo&, bool) { return Error(Error::Code::OK); }
//     ));

//     EXPECT_FALSE(cache_->statusForKey("1").pending);
//     EXPECT_TRUE(cache_->statusForKey("1").live);
//     EXPECT_TRUE(cache_->statusForKey("1").keepAlive);

//     cache_->evict("1");
//     EXPECT_TRUE(cache_->statusForKey("1").untracked());
// }

// TEST_F(ImageCacheTest, EvictCompletedKeepsLiveWhenIncludeLiveFalse) {
//     auto completer = createImage("1");
//     completer->addListener(ImageStreamListener(
//         [](const ImageInfo&, bool) { return Error(Error::Code::OK); }
//     ));

//     EXPECT_FALSE(cache_->statusForKey("1").pending);
//     EXPECT_TRUE(cache_->statusForKey("1").live);
//     EXPECT_TRUE(cache_->statusForKey("1").keepAlive);

//     cache_->evict("1", false);
//     EXPECT_FALSE(cache_->statusForKey("1").pending);
//     EXPECT_TRUE(cache_->statusForKey("1").live);
//     EXPECT_FALSE(cache_->statusForKey("1").keepAlive);
// }

// TEST_F(ImageCacheTest, ClearLiveImagesRemovesCallbacks) {
//     auto completer1 = createImage("1");
//     auto completer2 = std::make_shared<TestImageStreamCompleter>();
//     auto image = Image::Create(fml::RefPtr<fml::_Image>(new fml::_Image()), 8, 8);
//     completer2->testSetImage(image);

//     completer1->addListener(ImageStreamListener(
//         [](const ImageInfo&, bool) { return Error(Error::Code::OK); }
//     ));
//     EXPECT_TRUE(cache_->statusForKey("1").live);
//     EXPECT_TRUE(cache_->statusForKey("1").keepAlive);

//     cache_->clear();
//     cache_->clearLiveImages();
//     EXPECT_FALSE(cache_->statusForKey("1").live);
//     EXPECT_FALSE(cache_->statusForKey("1").keepAlive);

//     cache_->putIfAbsent("1", [=]() { return completer2; });
//     completer2->addListener(ImageStreamListener(
//         [](const ImageInfo&, bool) { return Error(Error::Code::OK); }
//     ));
//     EXPECT_TRUE(cache_->statusForKey("1").live);
//     EXPECT_TRUE(cache_->statusForKey("1").keepAlive);

//     completer1->removeListener(ImageStreamListener(
//         [](const ImageInfo&, bool) { return Error(Error::Code::OK); }
//     ));
//     EXPECT_TRUE(cache_->statusForKey("1").live);
// }

// TEST_F(ImageCacheTest, LiveImageSizeUpdated) {
//     auto completer = std::make_shared<TestImageStreamCompleter>();
//     auto image = Image::Create(fml::RefPtr<fml::_Image>(new fml::_Image()), 8, 8);
//     const int testImageSize = 8 * 8 * 4;

//     completer->addListener(ImageStreamListener(
//         [](const ImageInfo&, bool) { return Error(Error::Code::OK); }
//     ));
//     cache_->putIfAbsent("1", [=]() { return completer; });

//     EXPECT_TRUE(cache_->statusForKey("1").pending);
//     EXPECT_TRUE(cache_->statusForKey("1").live);
//     EXPECT_FALSE(cache_->statusForKey("1").keepAlive);
//     EXPECT_EQ(cache_->getCurrentSizeBytes(), 0);

//     completer->testSetImage(image);
//     EXPECT_FALSE(cache_->statusForKey("1").pending);
//     EXPECT_TRUE(cache_->statusForKey("1").live);
//     EXPECT_TRUE(cache_->statusForKey("1").keepAlive);
//     EXPECT_EQ(cache_->getCurrentSizeBytes(), testImageSize);

//     cache_->evict("1", false);
//     EXPECT_FALSE(cache_->statusForKey("1").keepAlive);
//     EXPECT_EQ(cache_->getCurrentSizeBytes(), 0);

//     cache_->putIfAbsent("1", [=]() { return completer; });
//     EXPECT_TRUE(cache_->statusForKey("1").keepAlive);
//     EXPECT_EQ(cache_->getCurrentSizeBytes(), testImageSize);
// }

// TEST_F(ImageCacheTest, ImageObtainedAndDisposedProperly) {
//     auto image = Image::Create(fml::RefPtr<fml::_Image>(new fml::_Image()), 8, 8);
//     auto completer = std::make_shared<TestImageStreamCompleter>();
//     std::shared_ptr<ImageInfo> imageInfo;

//     completer->addListener(ImageStreamListener(
//         [&](const ImageInfo& info, bool) { imageInfo = std::make_shared<ImageInfo>(info.image()); return Error(Error::Code::OK); }
//     ));
//     cache_->putIfAbsent("1", [=]() { return completer; });
//     EXPECT_EQ(image->debugGetOpenHandleStackTraces()->size(), 1);

//     completer->testSetImage(image);
//     EXPECT_NE(imageInfo, nullptr);
//     EXPECT_EQ(image->debugGetOpenHandleStackTraces()->size(), 2);

//     completer->removeListener(ImageStreamListener(
//         [](const ImageInfo&, bool) { return Error(Error::Code::OK); }
//     ));
//     MockSchedulerBinding::getInstance().endOfFrame();
//     EXPECT_EQ(image->debugGetOpenHandleStackTraces()->size(), 2);

//     EXPECT_TRUE(cache_->evict("1"));
//     MockSchedulerBinding::getInstance().endOfFrame();
//     EXPECT_EQ(image->debugGetOpenHandleStackTraces()->size(), 1);

//     imageInfo->dispose();
//     EXPECT_FALSE(image->debugGetOpenHandleStackTraces().has_value());
// }

// TEST_F(ImageCacheTest, ImageDisposedWithActiveListener) {
//     auto image = Image::Create(fml::RefPtr<fml::_Image>(new fml::_Image()), 8, 8);
//     auto completer = std::make_shared<TestImageStreamCompleter>();
//     std::shared_ptr<ImageInfo> imageInfo;

//     completer->addListener(ImageStreamListener(
//         [&](const ImageInfo& info, bool) { imageInfo = std::make_shared<ImageInfo>(info.image()); return Error(Error::Code::OK); }
//     ));
//     cache_->putIfAbsent("1", [=]() { return completer; });
//     EXPECT_EQ(image->debugGetOpenHandleStackTraces()->size(), 1);

//     completer->testSetImage(image);
//     EXPECT_EQ(image->debugGetOpenHandleStackTraces()->size(), 2);

//     EXPECT_TRUE(cache_->evict("1"));
//     MockSchedulerBinding::getInstance().endOfFrame();
//     EXPECT_EQ(image->debugGetOpenHandleStackTraces()->size(), 2);

//     completer->removeListener(ImageStreamListener(
//         [](const ImageInfo&, bool) { return Error(Error::Code::OK); }
//     ));
//     EXPECT_EQ(image->debugGetOpenHandleStackTraces()->size(), 1);

//     imageInfo->dispose();
//     EXPECT_FALSE(image->debugGetOpenHandleStackTraces().has_value());
// }


// TEST_F(ImageCacheTest, ClearDoesNotLeavePendingStuck) {
//     auto completer = std::make_shared<TestImageStreamCompleter>();
//     cache_->putIfAbsent("1", [=]() { return completer; });

//     EXPECT_TRUE(cache_->statusForKey("1").pending);
//     EXPECT_TRUE(cache_->statusForKey("1").live);
//     EXPECT_FALSE(cache_->statusForKey("1").keepAlive);

//     cache_->clear();
//     EXPECT_FALSE(cache_->statusForKey("1").pending);
//     EXPECT_FALSE(cache_->statusForKey("1").live);
//     EXPECT_FALSE(cache_->statusForKey("1").keepAlive);
// }

} // namespace keels