#ifndef IMAGE_STREAM_H
#define IMAGE_STREAM_H

#include <functional>
#include <memory>
#include <string>
#include <vector>
#include <unordered_map>
#include <iostream>
#include <cassert>
#include <future>
#include <chrono>
#include <variant>

namespace keels {
class ImageStream;
class ImageStreamListener;
class ImageInfo;
class ImageChunkEvent;
class Image;
class ImageStreamCompleter;
class FlutterErrorDetails;
class Codec;
class FrameInfo;
class ImageDescriptor;

using CallableVariant = std::variant<
    std::function<void(const ImageInfo&, bool)>,
    std::function<void(const ImageChunkEvent&)>,
    std::function<void(const std::exception_ptr&, const std::string&)>,
    std::function<void(const FlutterErrorDetails&)>
>;

bool compareCallables(const CallableVariant& f1, const CallableVariant& f2) {
    // Use std::visit to implement comparison based on the actual types.
    return std::visit([](auto&& arg1, auto&& arg2) -> bool {
        // Comparison logic, e.g., 
        if(std::is_same_v<std::decay_t<decltype(arg1)>, std::decay_t<decltype(arg2)>>) {
           return true; // Compare if types match
        }
        return false; // Handle cases with differing types
    }, f1, f2);
}

class ImageInfo {
public:
    ImageInfo(const std::shared_ptr<Image>& image, double scale = 1.0, const std::string& debugLabel = "")
        : image_(image), scale_(scale), debugLabel_(debugLabel) {}

    std::shared_ptr<ImageInfo> clone() const;
    bool isCloneOf(const ImageInfo& other) const;
    void dispose();
    std::string toString() const;
    bool operator==(const ImageInfo& other) const;
    size_t hashCode() const;

    std::shared_ptr<Image> image_;
    double scale_;
    std::string debugLabel_;
};

class ImageStreamListener {
public:
    ImageStreamListener(const std::function<void(const ImageInfo&, bool)>& onImage,
                        const std::function<void(const ImageChunkEvent&)>& onChunk = nullptr,
                        const std::function<void(const std::exception_ptr&, const std::string&)>& onError = nullptr);

    std::function<void(const ImageInfo&, bool)> onImage_;
    std::function<void(const ImageChunkEvent&)> onChunk_;
    std::function<void(const std::exception_ptr&, const std::string&)> onError_;

    bool operator==(const ImageStreamListener& other) const;
    size_t hashCode() const;
};

class ImageChunkEvent {
public:
    ImageChunkEvent(int cumulativeBytesLoaded, int expectedTotalBytes)
        : cumulativeBytesLoaded_(cumulativeBytesLoaded), expectedTotalBytes_(expectedTotalBytes) {}

    void debugFillProperties(std::ostream& properties) const;

    int cumulativeBytesLoaded_;
    int expectedTotalBytes_;
};

class ImageStream {
public:
    ImageStream();

    std::shared_ptr<ImageStreamCompleter> getCompleter() const;
    void setCompleter(const std::shared_ptr<ImageStreamCompleter>& value);
    void addListener(const ImageStreamListener& listener);
    void removeListener(const ImageStreamListener& listener);
    void debugFillProperties(std::ostream& properties) const;

    std::shared_ptr<ImageStreamCompleter> completer_;
    std::shared_ptr<std::vector<ImageStreamListener>> listeners_;
};

class ImageStreamCompleterHandle {
public:
    ImageStreamCompleterHandle(const std::shared_ptr<ImageStreamCompleter>& completer);
    void dispose();

    std::shared_ptr<ImageStreamCompleter> completer_;
};

class ImageStreamCompleter : public std::enable_shared_from_this<ImageStreamCompleter>{
public:
    ImageStreamCompleter();

    void addListener(const ImageStreamListener& listener);
    void addEphemeralErrorListener(const std::function<void(const std::exception_ptr&, const std::string&)>& listener);
    std::shared_ptr<ImageStreamCompleterHandle> keepAlive();
    void removeListener(const ImageStreamListener& listener);
    void maybeDispose();
    void checkDisposed();
    void addOnLastListenerRemovedCallback(const std::function<void()>& callback);
    void removeOnLastListenerRemovedCallback(const std::function<void()>& callback);
    void setImage(const std::shared_ptr<ImageInfo>& image);
    void reportError(const std::exception_ptr& exception, const std::string& stack);
    void reportImageChunkEvent(const ImageChunkEvent& event);
    void debugFillProperties(std::ostream& properties) const;
    std::string toString() { return "ImageStreamCompleter";  }

    std::vector<ImageStreamListener> listeners_;
    std::vector<std::function<void(const std::exception_ptr&, const std::string&)>> ephemeralErrorListeners_;
    std::shared_ptr<ImageInfo> currentImage_;
    std::shared_ptr<FlutterErrorDetails> currentError_;
    bool hadAtLeastOneListener_;
    bool addingInitialListeners_;
    bool disposed_;
    int keepAliveHandles_;
    std::vector<std::function<void()>> onLastListenerRemovedCallbacks_;
};

class OneFrameImageStreamCompleter : public ImageStreamCompleter {
public:
    OneFrameImageStreamCompleter(const std::future<std::shared_ptr<ImageInfo>>& image);
};

class MultiFrameImageStreamCompleter : public ImageStreamCompleter {
public:
    MultiFrameImageStreamCompleter(const std::future<std::shared_ptr<Codec>>& codec, double scale, const std::string& debugLabel = "", const std::shared_ptr<std::istream>& chunkEvents = nullptr);

    void handleCodecReady(const std::shared_ptr<Codec>& codec);
    void handleAppFrame(const std::chrono::duration<double>& timestamp);
    bool isFirstFrame() const;
    bool hasFrameDurationPassed(const std::chrono::duration<double>& timestamp) const;
    void decodeNextFrameAndSchedule();
    void scheduleAppFrame();
    void emitFrame(const std::shared_ptr<ImageInfo>& imageInfo);
    void addListener(const ImageStreamListener& listener);
    void removeListener(const ImageStreamListener& listener);
    void maybeDispose();

    std::future<std::shared_ptr<Codec>> codec_;
    double scale_;
    std::string debugLabel_;
    std::shared_ptr<std::istream> chunkEvents_;
    std::shared_ptr<FrameInfo> nextFrame_;
    std::chrono::duration<double> shownTimestamp_;
    std::chrono::duration<double> frameDuration_;
    int framesEmitted_;
    std::shared_ptr<std::chrono::steady_clock::time_point> timer_;
    bool frameCallbackScheduled_;
};

class FlutterErrorDetails {
public:
    FlutterErrorDetails(const std::exception_ptr& exception, const std::string& stack)
        : exception_(exception), stack_(stack) {}

    std::exception_ptr exception_;
    std::string stack_;
};

class Image {
public:
    void dispose();
    std::string toString() const;
};

class Codec {
public:
    std::future<std::shared_ptr<FrameInfo>> getNextFrame();
    int frameCount_;
    int repetitionCount_;
};

class FrameInfo {
public:
    std::shared_ptr<Image> image_;
    std::chrono::duration<double> duration_;
};

} // namespace flutter

#endif // IMAGE_STREAM_H