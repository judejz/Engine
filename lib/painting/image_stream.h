#ifndef FLUTTER_LIB_PAINTING_IMAGE_STREAM_H_
#define FLUTTER_LIB_PAINTING_IMAGE_STREAM_H_

#include <cstdint>
#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <future>
#include <system_error> // For std::error_code
#include <optional>
#include <atomic>
#include <cassert>
#include <algorithm>    // std::find
#include <chrono>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <any>
#include "flutter/lib/base/function_wrapper.h"
#include "flutter/lib/base/duration.h"
#include "flutter/lib/foundation/diagnostics.h"
#include "fml/memory/ref_ptr.h"
#include "flutter/lib/foundation/diagnostics.h"


namespace flutter{
class Codec;
}

namespace keels {

using Codec = ::flutter::Codec;
class FrameInfo;
class ImageInfo {
public:
    ImageInfo(std::shared_ptr<Image> image, double scale = 1.0, const std::string& debugLabel = "")
        : image_(image), scale_(scale), debugLabel_(debugLabel) {}

    std::shared_ptr<ImageInfo> clone() const {
        return std::make_shared<ImageInfo>(image_->clone(), scale_, debugLabel_);
    }

    bool isCloneOf(const ImageInfo& other) const {
        return other.image_ == image_ && scale_ == other.scale_ && other.debugLabel_ == debugLabel_;
    }

    int64_t sizeBytes() const {
        return image_->getHeight() * image_->getWidth() * 4; // Assuming RGBA
    }

    double scale() const { return scale_; }
    const std::string& debugLabel() const { return debugLabel_; }
    std::shared_ptr<Image> image() const { return image_; }

    void dispose() {
        image_->dispose();
    }

    std::string toString() const {
        std::ostringstream oss;
        oss << (debugLabel_.empty() ? "" : debugLabel_ + " ") << "Image @ " << scale_ << "x";
        return oss.str();
    }

    bool operator==(const ImageInfo& other) const {
        return image_ == other.image_ && scale_ == other.scale_ && debugLabel_ == other.debugLabel_;
    }

private:
    std::shared_ptr<Image> image_;
    double scale_;
    std::string debugLabel_;
};

// Forward declarations
class ImageChunkEvent;
class ImageStream;
class ImageStreamCompleter;
class ImageStreamCompleterHandle;
class OneFrameImageStreamCompleter;
class MultiFrameImageStreamCompleter;

using ImageListener = FunctionWrapper<void(const ImageInfo&, bool)>;
using ImageChunkListener = FunctionWrapper<void(const ImageChunkEvent&)>;
using ImageErrorListener = FunctionWrapper<void(std::string, const std::optional<std::string>&)>;

// @immutable  Annotation in Dart, indicating that the class is immutable.  In C++, we simulate this with const member functions.
class ImageStreamListener {
public:
    ImageStreamListener(
        ImageListener onImage = ImageListener(),
        ImageChunkListener onChunk = {},
        ImageErrorListener onError = {}
    ) : onImage_(std::move(onImage)), onChunk_(std::move(onChunk)), onError_(std::move(onError)) {}

    FunctionId imageId() const { return onImage_.id(); }
    FunctionId chunkId() const { return onChunk_.id(); }
    FunctionId errorId() const { return onError_.id(); }

    void callImage(const ImageInfo& image, bool synchronousCall) const {
        onImage_(image, synchronousCall);
    }

    void callChunk(const ImageChunkEvent& event) const {
        onChunk_(event);
    }

    void callError(std::string ec, const std::optional<std::string>& stackTrace) const {
        return onError_(ec, stackTrace);
    }

    bool operator==(const ImageStreamListener& other) const {
        return imageId() == other.imageId() &&
               chunkId() == other.chunkId() &&
               errorId() == other.errorId();
    }

    bool operator!=(const ImageStreamListener& other) const {
        return !(*this == other);
    }

    // std::string type() const { return "ImageStreamListener"; }

    ImageListener onImage_;
    ImageChunkListener onChunk_;
    ImageErrorListener onError_;
};

// class ImageChunkEvent with Diagnosticable
class ImageChunkEvent : public Diagnosticable {
public:
    // const ImageChunkEvent({ required this.cumulativeBytesLoaded, required this.expectedTotalBytes, });
    ImageChunkEvent(int64_t cumulativeBytesLoaded, std::optional<int64_t> expectedTotalBytes) :
        cumulativeBytesLoaded_(cumulativeBytesLoaded),
        expectedTotalBytes_(expectedTotalBytes)
    {
        // assert(cumulativeBytesLoaded >= 0),
        // assert(expectedTotalBytes == null || expectedTotalBytes >= 0);
        if (!(cumulativeBytesLoaded >= 0)) {
            //throw std::invalid_argument("cumulativeBytesLoaded must be >= 0");
            std::cerr << "cumulativeBytesLoaded must be >= 0" << std::endl;
        }
        if (expectedTotalBytes.has_value() && !(expectedTotalBytes.value() >= 0)) {
            //throw std::invalid_argument("expectedTotalBytes must be >= 0 if provided");
            std::cerr << "expectedTotalBytes must be >= 0 if provided" << std::endl ;
        }
    }

    // final int cumulativeBytesLoaded;
    int64_t cumulativeBytesLoaded() const { return cumulativeBytesLoaded_; }

    // final int? expectedTotalBytes;
    const std::optional<int64_t>& expectedTotalBytes() const { return expectedTotalBytes_; }

    void debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) override {
        Diagnosticable::debugFillProperties(properties);
        auto pro1 = IntProperty("cumulativeBytesLoaded", cumulativeBytesLoaded_);
        auto pro2 = IntProperty(IntProperty("expectedTotalBytes", expectedTotalBytes_.value_or(-1)));
        properties->add(std::make_shared<DiagnosticsNode>(pro1));
        properties->add(std::make_shared<DiagnosticsNode>(pro2)); // Use -1 as a placeholder for null
    }
private:
    int64_t cumulativeBytesLoaded_;
    std::optional<int64_t> expectedTotalBytes_;
};

// class ImageStream with Diagnosticable
class ImageStream : public Diagnosticable {
public:
    // ImageStream();
    ImageStream() = default;

    // ImageStreamCompleter? get completer => _completer;
    std::shared_ptr<ImageStreamCompleter> completer() const { return _completer; }

    // void setCompleter(ImageStreamCompleter value)
    void setCompleter(std::shared_ptr<ImageStreamCompleter> value);

    // void addListener(ImageStreamListener listener)
    void addListener(const ImageStreamListener& listener);

    // void removeListener(ImageStreamListener listener)
    void removeListener(const ImageStreamListener& listener);

    // Object get key => _completer ?? this;
    // In C++, we use pointer emptiness to simulate Dart's ?? operator.
    // If _completer is not null, return the address of _completer, otherwise return this.
    void* key() const { return _completer ? (void*)_completer.get() : (void*)const_cast<ImageStream*>(this); }

    //void debugFillProperties(DiagnosticPropertiesBuilder properties)
    void debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) override {
        //super.debugFillProperties(properties);
        // properties.add(ObjectFlagProperty<std::shared_ptr<ImageStreamCompleter>>(
        //     "completer",
        //     _completer,
        //     "",//ifPresent: _completer?.toStringShort(),
        //     "unresolved"//ifNull: "unresolved",
        // ));
        // std::string listeners_info = "no listeners";
        // if (_listeners.has_value())
        // {
        //     int listeners_num = (*_listeners).size();
        //     listeners_info = std::to_string(listeners_num) + " listener" + (listeners_num == 1 ? "" : "s");
        // }
        // properties.add(ObjectFlagProperty2(
        //     "listeners",
        //     _listeners,
        //     listeners_info, //ifPresent: '${_listeners?.length} listener${_listeners?.length == 1 ? "" : "s" }',
        //     "no listeners",//ifNull: "no listeners",
        //     _completer != nullptr ? DiagnosticLevel::hidden : DiagnosticLevel::info//level: _completer != null ? DiagnosticLevel.hidden : DiagnosticLevel.info,
        // ));
        // if (_completer) {
        //     _completer->debugFillProperties(properties);
        // }
    }
private:
    // ImageStreamCompleter? _completer;
    std::shared_ptr<ImageStreamCompleter> _completer;

    // List<ImageStreamListener>? _listeners;
    std::optional<std::vector<ImageStreamListener>> _listeners;
};

// class ImageStreamCompleterHandle
class ImageStreamCompleterHandle {
public:
    //ImageStreamCompleterHandle._(ImageStreamCompleter this._completer)
    ImageStreamCompleterHandle(std::shared_ptr<ImageStreamCompleter> completer);
    ~ImageStreamCompleterHandle();
    //void dispose()
    void dispose();

private:
  // ImageStreamCompleter? _completer;
  // Using shared_ptr, and reset it in dispose.
  std::shared_ptr<ImageStreamCompleter> _completer;
};

// abstract class ImageStreamCompleter with Diagnosticable
class ImageStreamCompleter :  public std::enable_shared_from_this<ImageStreamCompleter> {
    friend class ImageStream;
    friend class ImageStreamCompleterHandle;
public:
    // ImageStreamCompleter();  // Default constructor

    virtual ~ImageStreamCompleter() = default; // Virtual destructor

    // bool get hasListeners => _listeners.isNotEmpty;
    bool hasListeners() const { return !_listeners.empty(); }

    // void addListener(ImageStreamListener listener)
    virtual void addListener(const ImageStreamListener& listener);

    // void addEphemeralErrorListener(ImageErrorListener listener)
    virtual void addEphemeralErrorListener(ImageErrorListener listener);

    // ImageStreamCompleterHandle keepAlive()
    std::shared_ptr<ImageStreamCompleterHandle> keepAlive();

    // void removeListener(ImageStreamListener listener)
    virtual void removeListener(const ImageStreamListener& listener);

    // void setImage(ImageInfo image)
    void setImage(const ImageInfo& image);

    // void reportError
    void reportError(const std::string& context,  std::string ec, const std::optional<std::string>& stack = std::nullopt, bool silent = false);

    // void reportImageChunkEvent(ImageChunkEvent event)
    void reportImageChunkEvent(const ImageChunkEvent& event);

   //void addOnLastListenerRemovedCallback(VoidCallback callback)
   void addOnLastListenerRemovedCallback(std::function<void()> callback) {
       _onLastListenerRemovedCallbacks.push_back(callback);
   }
   //void removeOnLastListenerRemovedCallback(VoidCallback callback)
   void removeOnLastListenerRemovedCallback(std::function<void()> callback) {
    // todo
    //    auto it = std::find(_onLastListenerRemovedCallbacks.begin(), _onLastListenerRemovedCallbacks.end(), callback);
    //    if (it != _onLastListenerRemovedCallbacks.end()) {
    //        _onLastListenerRemovedCallbacks.erase(it);
    //    }
   }
    //void debugFillProperties(DiagnosticPropertiesBuilder description)
    // void debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>& description) override {
        //super.debugFillProperties(description);
        // description.add(DiagnosticsProperty(
        //     "current",
        //     _currentImage,
        //     "unresolved", //ifNull: "unresolved",
        //     false//showName: false
        // ));

        // std::string listeners_info = std::to_string(_listeners.size()) + " listener" + (_listeners.size() == 1 ? "" : "s");

        // description.add(ObjectFlagProperty(
        //     "listeners",
        //     _listeners,
        //     listeners_info//ifPresent: '${_listeners.length} listener${_listeners.length == 1 ? "" : "s" }',
        // ));
        // std::string error_listeners_info = std::to_string(_ephemeralErrorListeners.size()) + " ephemeralErrorListener" + (_ephemeralErrorListeners.size() == 1 ? "" : "s");

        // description.add(ObjectFlagProperty(
        //     "ephemeralErrorListeners",
        //     _ephemeralErrorListeners,
        //     error_listeners_info//ifPresent: '${_ephemeralErrorListeners.length} ephemeralErrorListener${_ephemeralErrorListeners.length == 1 ? "" : "s" }',
        // ));
        // description.add(FlagProperty("disposed", _disposed, "<disposed>"/*ifTrue: '<disposed>'*/));
    // }
    //void _maybeDispose()
    virtual void _maybeDispose();
    //String? debugLabel;
    std::string debugLabel;
    //ImageInfo? _currentImage;
    std::shared_ptr<ImageInfo> _currentImage;
    //void _checkDisposed()
    void _checkDisposed();
    //final List<VoidCallback> _onLastListenerRemovedCallbacks = <VoidCallback>[];
    std::vector<std::function<void()>> _onLastListenerRemovedCallbacks;
    //List<ImageStreamListener> _listeners = <ImageStreamListener>[];
    std::vector<ImageStreamListener> _listeners;
    //List<ImageErrorListener> _ephemeralErrorListeners = <ImageErrorListener>[];
    std::vector<ImageErrorListener> _ephemeralErrorListeners;
    //FlutterErrorDetails? _currentError; // Simplified to std::optional<std::exception>
    std::optional<std::string> _currentError;
    //bool _hadAtLeastOneListener = false;
    bool _hadAtLeastOneListener = false;
    //bool _addingInitialListeners = false;
    bool _addingInitialListeners = false;

    //int _keepAliveHandles = 0;
    std::atomic<int> _keepAliveHandles{ 0 };
    //bool _disposed = false;
    std::atomic<bool> _disposed{ false };

};

// class OneFrameImageStreamCompleter extends ImageStreamCompleter
class OneFrameImageStreamCompleter : public ImageStreamCompleter {
public:
    // OneFrameImageStreamCompleter(Future<ImageInfo> image, { InformationCollector? informationCollector })
    OneFrameImageStreamCompleter(std::function<void(std::function<void(ImageInfo)>)> getImage, std::function<void(const std::string&)> informationCollector = nullptr);
};

// class MultiFrameImageStreamCompleter extends ImageStreamCompleter
class MultiFrameImageStreamCompleter : public ImageStreamCompleter {
public:
    // MultiFrameImageStreamCompleter({
    //   required Future<ui.Codec> codec,
    //   required double scale,
    //   String? debugLabel,
    //   Stream<ImageChunkEvent>? chunkEvents,
    //   InformationCollector? informationCollector,
    // })
    MultiFrameImageStreamCompleter(
        std::future<fml::RefPtr<keels::Codec>>& codec,
        double scale,
        const std::string& debugLabel = "",
        std::function<void(std::function<void(const ImageChunkEvent&)>)> chunkEvents = nullptr,
        std::function<void(const std::string&)> informationCollector = nullptr
    );

    // Destructor
    ~MultiFrameImageStreamCompleter() override;

    // void addListener(ImageStreamListener listener) override;
    void addListener(const ImageStreamListener& listener) override;

    // void removeListener(ImageStreamListener listener) override;
    void removeListener(const ImageStreamListener& listener) override;
    void _maybeDispose() override;
private:
    // StreamSubscription<ImageChunkEvent>? _chunkSubscription;
    // Using std::function to simulate StreamSubscription.
    std::optional<std::function<void()>> _chunkSubscription;

    // ui.Codec? _codec;
    fml::RefPtr<Codec> _codec;

    // final double _scale;
    double _scale;

    // final InformationCollector? _informationCollector;
    std::function<void(const std::string&)> _informationCollector;

    // ui.FrameInfo? _nextFrame;
    std::unique_ptr<FrameInfo> _nextFrame;

    // late Duration _shownTimestamp;
    ::keels::Duration _shownTimestamp;

    // Duration? _frameDuration;
    std::optional<::keels::Duration> _frameDuration;

    // int _framesEmitted = 0;
    int64_t _framesEmitted = 0;

    // Timer? _timer;
    // Using std::shared_ptr<std::thread> and std::condition_variable to simulate Timer.
    std::shared_ptr<std::thread> _timer;
    std::condition_variable _timerCv;
    std::mutex _timerMutex;
    bool _timerCancelled = false; // Used to mark whether the timer has been cancelled

    // bool _frameCallbackScheduled = false;
    bool _frameCallbackScheduled = false;

    // void _handleCodecReady(ui.Codec codec)
    void _handleCodecReady(fml::RefPtr<Codec> codec);

    // void _handleAppFrame(Duration timestamp)
    void _handleAppFrame(::keels::Duration timestamp);

    // bool _isFirstFrame()
    bool _isFirstFrame() const;

    // bool _hasFrameDurationPassed(Duration timestamp)
    bool _hasFrameDurationPassed(::keels::Duration timestamp) const;

    // Future<void> _decodeNextFrameAndSchedule()
    void _decodeNextFrameAndSchedule();

    // void _scheduleAppFrame()
    void _scheduleAppFrame();

    // void _emitFrame(ImageInfo imageInfo)
    void _emitFrame(const ImageInfo& imageInfo);
};

} // namespace keels

#endif // IMAGE_STREAM_H