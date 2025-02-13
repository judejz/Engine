#include "flutter/fml/task_runner.h"
#include "image_stream.h"
#include <future>
#include <thread>
#include <chrono>
#include <iostream>

namespace keels {

std::shared_ptr<ImageInfo> ImageInfo::clone() const {
    return std::make_shared<ImageInfo>(image_, scale_, debugLabel_);
}

bool ImageInfo::isCloneOf(const ImageInfo& other) const {
    return other.image_ == image_ && scale_ == other.scale_ && debugLabel_ == other.debugLabel_;
}

void ImageInfo::dispose() {
    image_->dispose();
}

std::string ImageInfo::toString() const {
    return debugLabel_.empty() ? image_->toString() + " @ " + std::to_string(scale_) + "x"
                               : debugLabel_ + " " + image_->toString() + " @ " + std::to_string(scale_) + "x";
}

bool ImageInfo::operator==(const ImageInfo& other) const {
    return image_ == other.image_ && scale_ == other.scale_ && debugLabel_ == other.debugLabel_;
}

size_t ImageInfo::hashCode() const {
    return std::hash<std::shared_ptr<Image>>()(image_) ^ std::hash<double>()(scale_) ^ std::hash<std::string>()(debugLabel_);
}

ImageStreamListener::ImageStreamListener(const std::function<void(const ImageInfo&, bool)>& onImage,
                                       const std::function<void(const ImageChunkEvent&)>& onChunk,
                                       const std::function<void(const std::exception_ptr&, const std::string&)>& onError)
    : onImage_(onImage), onChunk_(onChunk), onError_(onError) {}

bool ImageStreamListener::operator==(const ImageStreamListener& other) const {
    return onImage_.target_type() == other.onImage_.target_type() &&
           onChunk_.target_type() == other.onChunk_.target_type() &&
           onError_.target_type() == other.onError_.target_type();
}

size_t ImageStreamListener::hashCode() const {
    // return (&onImage_) ^ (&onChunk_) ^ (&onError_);
    // fix me
    return 0;
}

void ImageChunkEvent::debugFillProperties(std::ostream& properties) const {
    properties << "cumulativeBytesLoaded: " << cumulativeBytesLoaded_ << ", expectedTotalBytes: " << expectedTotalBytes_;
}

ImageStream::ImageStream() : completer_(nullptr), listeners_(nullptr) {}

std::shared_ptr<ImageStreamCompleter> ImageStream::getCompleter() const {
    return completer_;
}

void ImageStream::setCompleter(const std::shared_ptr<ImageStreamCompleter>& value) {
    assert(completer_ == nullptr);
    completer_ = value;
    if (listeners_ != nullptr) {
        std::vector<ImageStreamListener> initialListeners = *listeners_;
        listeners_ = nullptr;
        completer_->addingInitialListeners_ = true;
        for (const auto& listener : initialListeners) {
            completer_->addListener(listener);
        }
        completer_->addingInitialListeners_ = false;
    }
}

void ImageStream::addListener(const ImageStreamListener& listener) {
    if (completer_ != nullptr) {
        completer_->addListener(listener);
        return;
    }
    if (listeners_ == nullptr) {
        listeners_ = std::make_shared<std::vector<ImageStreamListener>>();
    }
    listeners_->push_back(listener);
}

void ImageStream::removeListener(const ImageStreamListener& listener) {
    if (completer_ != nullptr) {
        completer_->removeListener(listener);
        return;
    }
    assert(listeners_ != nullptr);
    for (auto it = listeners_->begin(); it != listeners_->end(); ++it) {
        if (*it == listener) {
            listeners_->erase(it);
            break;
        }
    }
}

void ImageStream::debugFillProperties(std::ostream& properties) const {
    properties << "completer: " << (completer_ ? completer_->toString() : "unresolved") << ", listeners: " << (listeners_ ? std::to_string(listeners_->size()) + " listener" + (listeners_->size() == 1 ? "" : "s") : "no listeners");
}

ImageStreamCompleterHandle::ImageStreamCompleterHandle(const std::shared_ptr<ImageStreamCompleter>& completer)
    : completer_(completer) {
    completer_->keepAliveHandles_ += 1;
}

void ImageStreamCompleterHandle::dispose() {
    assert(completer_ != nullptr);
    assert(completer_->keepAliveHandles_ > 0);
    assert(!completer_->disposed_);
    completer_->keepAliveHandles_ -= 1;
    completer_->maybeDispose();
    completer_ = nullptr;
}

ImageStreamCompleter::ImageStreamCompleter() : listeners_(), ephemeralErrorListeners_(), currentImage_(nullptr), currentError_(nullptr), hadAtLeastOneListener_(false), addingInitialListeners_(false), disposed_(false), keepAliveHandles_(0) {}

void ImageStreamCompleter::addListener(const ImageStreamListener& listener) {
    checkDisposed();
    hadAtLeastOneListener_ = true;
    listeners_.push_back(listener);
    if (currentImage_ != nullptr) {
        try {
            listener.onImage_(*currentImage_->clone(), !addingInitialListeners_);
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << std::endl;
        }
    }
    if (currentError_ != nullptr && listener.onError_ != nullptr) {
        try {
            listener.onError_(currentError_->exception_, currentError_->stack_);
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << std::endl;
        }
    }
}

void ImageStreamCompleter::addEphemeralErrorListener(const std::function<void(const std::exception_ptr&, const std::string&)>& listener) {
    checkDisposed();
    if (currentError_ != nullptr) {
        try {
            listener(currentError_->exception_, currentError_->stack_);
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << std::endl;
        }
    } else if (currentImage_ == nullptr) {
        ephemeralErrorListeners_.push_back(listener);
    }
}

std::shared_ptr<ImageStreamCompleterHandle> ImageStreamCompleter::keepAlive() {
    checkDisposed();
    return std::make_shared<ImageStreamCompleterHandle>(shared_from_this());
}

void ImageStreamCompleter::removeListener(const ImageStreamListener& listener) {
    checkDisposed();
    for (auto it = listeners_.begin(); it != listeners_.end(); ++it) {
        if (*it == listener) {
            listeners_.erase(it);
            break;
        }
    }
    if (listeners_.empty()) {
        for (const auto& callback : onLastListenerRemovedCallbacks_) {
            callback();
        }
        onLastListenerRemovedCallbacks_.clear();
        maybeDispose();
    }
}

void ImageStreamCompleter::maybeDispose() {
    if (!hadAtLeastOneListener_ || disposed_ || !listeners_.empty() || keepAliveHandles_ != 0) {
        return;
    }
    ephemeralErrorListeners_.clear();
    if (currentImage_ != nullptr) {
        currentImage_->dispose();
        currentImage_ = nullptr;
    }
    disposed_ = true;
}

void ImageStreamCompleter::checkDisposed() {
    if (disposed_) {
        throw std::runtime_error("Stream has been disposed.");
    }
}

void ImageStreamCompleter::addOnLastListenerRemovedCallback(const std::function<void()>& callback) {
    checkDisposed();
    onLastListenerRemovedCallbacks_.push_back(callback);
}

void ImageStreamCompleter::removeOnLastListenerRemovedCallback(const std::function<void()>& callback) {
    checkDisposed();
    // fix me
    // onLastListenerRemovedCallbacks_.erase(std::remove(onLastListenerRemovedCallbacks_.begin(), onLastListenerRemovedCallbacks_.end(), callback), onLastListenerRemovedCallbacks_.end());
}

void ImageStreamCompleter::setImage(const std::shared_ptr<ImageInfo>& image) {
    checkDisposed();
    if (currentImage_ != nullptr) {
        currentImage_->dispose();
    }
    currentImage_ = image;
    ephemeralErrorListeners_.clear();
    if (listeners_.empty()) {
        return;
    }
    std::vector<ImageStreamListener> localListeners = listeners_;
    for (const auto& listener : localListeners) {
        try {
            listener.onImage_(*image->clone(), false);
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << std::endl;
        }
    }
}

void ImageStreamCompleter::reportError(const std::exception_ptr& exception, const std::string& stack) {
    currentError_ = std::make_shared<FlutterErrorDetails>(exception, stack);
    std::vector<std::function<void(const std::exception_ptr&, const std::string&)>> localErrorListeners;
    for (const auto& listener : listeners_) {
        if (listener.onError_ != nullptr) {
            localErrorListeners.push_back(listener.onError_);
        }
    }
    for (const auto& listener : ephemeralErrorListeners_) {
        localErrorListeners.push_back(listener);
    }
    ephemeralErrorListeners_.clear();
    bool handled = false;
    for (const auto& errorListener : localErrorListeners) {
        try {
            errorListener(exception, stack);
            handled = true;
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << std::endl;
        }
    }
    if (!handled) {
        std::cerr << "Unhandled error: " << std::endl;
    }
}

void ImageStreamCompleter::reportImageChunkEvent(const ImageChunkEvent& event) {
    checkDisposed();
    if (!listeners_.empty()) {
        std::vector<std::function<void(const ImageChunkEvent&)>> localListeners;
        for (const auto& listener : listeners_) {
            if (listener.onChunk_ != nullptr) {
                localListeners.push_back(listener.onChunk_);
            }
        }
        for (const auto& listener : localListeners) {
            listener(event);
        }
    }
}

void ImageStreamCompleter::debugFillProperties(std::ostream& properties) const {
    properties << "current: " << (currentImage_ ? currentImage_->toString() : "unresolved") << ", listeners: " << listeners_.size() << " listener" << (listeners_.size() == 1 ? "" : "s") << ", ephemeralErrorListeners: " << ephemeralErrorListeners_.size() << " ephemeralErrorListener" << (ephemeralErrorListeners_.size() == 1 ? "" : "s") << ", disposed: " << (disposed_ ? "<disposed>" : "");
}

OneFrameImageStreamCompleter::OneFrameImageStreamCompleter(const std::future<std::shared_ptr<ImageInfo>>& image) {
    // fix me: need to handle the case where the image is already resolved
    // PostTask([weak_this = std::weak_ptr<OneFrameImageStreamCompleter>(this)]() {
    //     if (auto shared_this = weak_this.lock()) {
    //       try {
    //         if (shared_this->image_.wait_for(std::chrono::milliseconds(0)) == std::future_status::ready) {
    //           std::shared_ptr<ImageInfo> image_info = shared_this->image_.get();
    //           PostTaskToUiThread([shared_this, image_info]() {
    //             shared_this->setImage(image_info);
    //           });
    //         } else {
    //           PostTask(std::move(shared_this)); 
    //         }
    //       } catch (const std::exception& e) {
    //         PostTaskToUiThread([shared_this, e = std::current_exception()]() { 
    //         });
    //       }
    //     }
    //   });
}

MultiFrameImageStreamCompleter::MultiFrameImageStreamCompleter(const std::future<std::shared_ptr<Codec>>& codec, double scale, const std::string& debugLabel, const std::shared_ptr<std::istream>& chunkEvents)
    : /*codec_(codec)*,*/ scale_(scale), debugLabel_(debugLabel), chunkEvents_(chunkEvents), frameCallbackScheduled_(false) {
    // fix me - need to handle the case where the codec is already resolved
        // codec_.then([this](const std::shared_ptr<Codec>& codec) {
    //     handleCodecReady(codec);
    // }).onError([this](const std::exception_ptr& e, const std::string& stack) {
    //     reportError(e, stack);
    // });
    // if (chunkEvents_ != nullptr) {
    //     chunkSubscription_ = chunkEvents_->listen([this](const ImageChunkEvent& event) {
    //         reportImageChunkEvent(event);
    //     }).onError([this](const std::exception_ptr& e, const std::string& stack) {
    //         reportError(e, stack);
    //     });
    // }
}

void MultiFrameImageStreamCompleter::handleCodecReady(const std::shared_ptr<Codec>& codec) {
    // fix me
    // codec_ = codec;
    // assert(codec_ != nullptr);
    // if (!listeners_.empty()) {
    //     decodeNextFrameAndSchedule();
    // }
}

void MultiFrameImageStreamCompleter::handleAppFrame(const std::chrono::duration<double>& timestamp) {
    // fix me
    // frameCallbackScheduled_ = false;
    // if (listeners_.empty()) {
    //     return;
    // }
    // assert(nextFrame_ != nullptr);
    // if (isFirstFrame() || hasFrameDurationPassed(timestamp)) {
    //     emitFrame(std::make_shared<ImageInfo>(nextFrame_->image_->clone(), scale_, debugLabel_));
    //     shownTimestamp_ = timestamp;
    //     frameDuration_ = nextFrame_->duration_;
    //     nextFrame_->image_->dispose();
    //     nextFrame_ = nullptr;
    //     int completedCycles = framesEmitted_ / codec_->frameCount_;
    //     if (codec_->repetitionCount_ == -1 || completedCycles <= codec_->repetitionCount_) {
    //         decodeNextFrameAndSchedule();
    //     }
    //     return;
    // }
    // auto delay = frameDuration_ - (timestamp - shownTimestamp_);
    // timer_ = std::make_shared<std::chrono::steady_clock::time_point>(std::chrono::steady_clock::now() + delay);
    // std::this_thread::sleep_until(*timer_);
    // scheduleAppFrame();
}

bool MultiFrameImageStreamCompleter::isFirstFrame() const {
    // fix me
    // return frameDuration_ == nullptr;
    return false;
}

bool MultiFrameImageStreamCompleter::hasFrameDurationPassed(const std::chrono::duration<double>& timestamp) const {
    return timestamp - shownTimestamp_ >= frameDuration_;
}

void MultiFrameImageStreamCompleter::decodeNextFrameAndSchedule() {
    // fix me
    // if (nextFrame_ != nullptr) {
    //     nextFrame_->image_->dispose();
    //     nextFrame_ = nullptr;
    // }
    // try {
    //     nextFrame_ = codec_->getNextFrame().get();
    // } catch (const std::exception& e) {
    //     reportError(std::current_exception(), std::string());
    //     return;
    // }
    // if (codec_->frameCount_ == 1) {
    //     if (listeners_.empty()) {
    //         return;
    //     }
    //     emitFrame(std::make_shared<ImageInfo>(nextFrame_->image_->clone(), scale_, debugLabel_));
    //     nextFrame_->image_->dispose();
    //     nextFrame_ = nullptr;
    //     return;
    // }
    // scheduleAppFrame();
}

void MultiFrameImageStreamCompleter::scheduleAppFrame() {
    if (frameCallbackScheduled_) {
        return;
    }
    frameCallbackScheduled_ = true;
    std::chrono::steady_clock::time_point now = std::chrono::steady_clock::now();
    std::this_thread::sleep_until(now + std::chrono::milliseconds(16)); // 60 FPS
    handleAppFrame(std::chrono::duration<double>(std::chrono::steady_clock::now() - now));
}

void MultiFrameImageStreamCompleter::emitFrame(const std::shared_ptr<ImageInfo>& imageInfo) {
    setImage(imageInfo);
    framesEmitted_ += 1;
}

void MultiFrameImageStreamCompleter::addListener(const ImageStreamListener& listener) {
    // fix me
    // if (listeners_.empty() && codec_ != nullptr && (currentImage_ == nullptr || codec_->frameCount_ > 1)) {
    //     decodeNextFrameAndSchedule();
    // }
    // ImageStreamCompleter::addListener(listener);
}

void MultiFrameImageStreamCompleter::removeListener(const ImageStreamListener& listener) {
    // fix me
    // ImageStreamCompleter::removeListener(listener);
    // if (listeners_.empty()) {
    //     if (timer_ != nullptr) {
    //         timer_->cancel();
    //         timer_ = nullptr;
    //     }
    // }
}

void MultiFrameImageStreamCompleter::maybeDispose() {
    // fix me
    // ImageStreamCompleter::maybeDispose();
    // if (disposed_) {
    //     if (chunkSubscription_ != nullptr) {
    //         chunkSubscription_->cancel();
    //         chunkSubscription_ = nullptr;
    //     }
    // }
}

void Image::dispose() {
    // Implementation for disposing the image
}

std::string Image::toString() const {
    // Implementation for converting image to string
    return "Image";
}

std::future<std::shared_ptr<FrameInfo>> Codec::getNextFrame() {
    // Implementation for getting the next frame
    return std::async([]() -> std::shared_ptr<FrameInfo> {
        return std::make_shared<FrameInfo>();
    });
}

} // namespace flutter