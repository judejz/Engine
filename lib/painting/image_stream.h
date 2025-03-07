#ifndef FLUTTER_LIB_PAINTING_IMAGE_STREAM_H_
#define FLUTTER_LIB_PAINTING_IMAGE_STREAM_H_

#include <cstdint>
#include <string>
#include <vector>
#include <memory>
#include <functional>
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


namespace flutter{
class Codec;
}

namespace keels {

using Codec = ::flutter::Codec;
class FrameInfo;
class ImageInfo;

// Simple Error class (Error)
class Error {
public:
  enum class Code {
    OK,
    INVALID_ARGUMENT,
    STATE_ERROR,
    // ... other error codes ...
    UNKNOWN
  };

  Error(Code code = Code::OK, const std::string& message = "") : code_(code), message_(message) {}

  Code code() const { return code_; }
  const std::string& message() const { return message_; }

  bool operator==(const Error& other) const {
    return code_ == other.code_ && message_ == other.message_;
  }
  bool operator!=(const Error& other) const{
    return !(*this == other);
  }
private:
  Code code_;
  std::string message_;
};
// Simulates Dart's Diagnosticable, simplified to an empty class here.
// In a real application, you might need to add debugging information as needed.
class Diagnosticable {
public:
  virtual ~Diagnosticable() = default;
  virtual std::string type() {return "Diagnosticable";}
};

// Simulates Dart's DiagnosticPropertiesBuilder, also simplified here.
class DiagnosticPropertiesBuilder {
public:
    void add(std::any& property) {} // Placeholder implementation
};

// Simulates Dart's ObjectFlagProperty, IntProperty, etc., simplified here
template <typename T>
class ObjectFlagProperty : public Diagnosticable {
public:
    ObjectFlagProperty(const std::string& name, const T& value, const std::string& ifPresent = "", const std::string& ifNull = "") {}
    std::string type() override {return "ObjectFlagProperty";}
};

class IntProperty : public Diagnosticable {
public:
    IntProperty(const std::string& name, int64_t value) {}
    std::string type() override {return "IntProperty";}
};

// class DiagnosticsProperty : public Diagnosticable
// {
// public:
//     DiagnosticsProperty(const std::string& name, const std::any& value, const std::string& ifNull = "", bool showName = true) {}
//     std::string type() override {return "DiagnosticsProperty";}
// };
enum class DiagnosticLevel {
    hidden,
    info
};

class ObjectFlagProperty2 : public Diagnosticable {
public:
    ObjectFlagProperty2(const std::string& name, const std::any& value, const std::string& ifPresent = "", const std::string& ifNull = "", DiagnosticLevel level = DiagnosticLevel::info) {}
    std::string type() override {return "ObjectFlagProperty2";}
};

class FlagProperty : public Diagnosticable {
public:
    FlagProperty(const std::string& name, bool value, const std::string& ifTrue = "") {}
    std::string type() override {return "FlagProperty";}
};

// Forward declarations
class ImageChunkEvent;
class ImageStream;
class ImageStreamCompleter;
class ImageStreamCompleterHandle;
class OneFrameImageStreamCompleter;
class MultiFrameImageStreamCompleter;

using ImageListener = FunctionWrapper<Error(const ImageInfo&, bool)>;
using ImageChunkListener = FunctionWrapper<Error(const ImageChunkEvent&)>;
using ImageErrorListener = FunctionWrapper<Error(Error::Code, const std::optional<std::string>&)>;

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

    Error callImage(const ImageInfo& image, bool synchronousCall) const {
        return onImage_(image, synchronousCall);
    }

    Error callChunk(const ImageChunkEvent& event) const {
        return onChunk_(event);
    }

    Error callError(Error::Code ec, const std::optional<std::string>& stackTrace) const {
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

    std::string type() const { return "ImageStreamListener"; }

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
            Error(Error::Code::INVALID_ARGUMENT, "cumulativeBytesLoaded must be >= 0");
        }
        if (expectedTotalBytes.has_value() && !(expectedTotalBytes.value() >= 0)) {
            //throw std::invalid_argument("expectedTotalBytes must be >= 0 if provided");
            Error(Error::Code::INVALID_ARGUMENT, "expectedTotalBytes must be >= 0 if provided");
        }
    }

    // final int cumulativeBytesLoaded;
    int64_t cumulativeBytesLoaded() const { return cumulativeBytesLoaded_; }

    // final int? expectedTotalBytes;
    const std::optional<int64_t>& expectedTotalBytes() const { return expectedTotalBytes_; }

    //void debugFillProperties(DiagnosticPropertiesBuilder properties)
    void debugFillProperties(DiagnosticPropertiesBuilder& properties) {
        // todo
        //super.debugFillProperties(properties);
        // auto pro1 = IntProperty("cumulativeBytesLoaded", cumulativeBytesLoaded_);
        // auto pro2 = IntProperty(IntProperty("expectedTotalBytes", expectedTotalBytes_.value_or(-1)));
        // properties.add(std::any(pro1));
        // properties.add(std::any(pro2)); // Use -1 as a placeholder for null
    }
    std::string type() override {return "ImageChunkEvent";}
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
    ImageStreamCompleter* completer() const { return _completer.get(); }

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
    void debugFillProperties(DiagnosticPropertiesBuilder& properties) {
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
    std::string type() override {return "ImageStream";}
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
    ImageStreamCompleterHandle(ImageStreamCompleter* completer);
    ~ImageStreamCompleterHandle();
    //void dispose()
    void dispose();

private:
  // ImageStreamCompleter? _completer;
  // Using shared_ptr, and reset it in dispose.
  std::shared_ptr<ImageStreamCompleter> _completer;
};

// abstract class ImageStreamCompleter with Diagnosticable
class ImageStreamCompleter : public Diagnosticable {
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
    ImageStreamCompleterHandle keepAlive();

    // void removeListener(ImageStreamListener listener)
    virtual void removeListener(const ImageStreamListener& listener);

    // void setImage(ImageInfo image)
    Error setImage(const ImageInfo& image);

    // void reportError
    Error reportError(const std::string& context, Error::Code ec, const std::optional<std::string>& stack = std::nullopt, bool silent = false);

    // void reportImageChunkEvent(ImageChunkEvent event)
    Error reportImageChunkEvent(const ImageChunkEvent& event);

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
    void debugFillProperties(DiagnosticPropertiesBuilder& description) {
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
    }
    std::string type() override {return "ImageStreamCompleter";}
    //void _maybeDispose()
    virtual void _maybeDispose();
    //String? debugLabel;
    std::string debugLabel;
    //ImageInfo? _currentImage;
    std::shared_ptr<ImageInfo> _currentImage;
    //void _checkDisposed()
    Error _checkDisposed();
    //final List<VoidCallback> _onLastListenerRemovedCallbacks = <VoidCallback>[];
    std::vector<std::function<void()>> _onLastListenerRemovedCallbacks;
    //List<ImageStreamListener> _listeners = <ImageStreamListener>[];
    std::vector<ImageStreamListener> _listeners;
    //List<ImageErrorListener> _ephemeralErrorListeners = <ImageErrorListener>[];
    std::vector<ImageErrorListener> _ephemeralErrorListeners;
    //FlutterErrorDetails? _currentError; // Simplified to std::optional<std::exception>
    std::optional<Error> _currentError;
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
    OneFrameImageStreamCompleter(std::function<Error(std::function<Error(ImageInfo)>)> getImage, std::function<Error(const std::string&)> informationCollector = nullptr);
    std::string type() override {return "OneFrameImageStreamCompleter";}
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
        std::function<Error(std::function<Error(std::unique_ptr<Codec>)>)> getCodec,
        double scale,
        const std::string& debugLabel = "",
        std::function<Error(std::function<Error(const ImageChunkEvent&)>)> chunkEvents = nullptr,
        std::function<Error(const std::string&)> informationCollector = nullptr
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
    std::unique_ptr<Codec> _codec;

    // final double _scale;
    double _scale;

    // final InformationCollector? _informationCollector;
    std::function<Error(const std::string&)> _informationCollector;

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
    Error _handleCodecReady(std::unique_ptr<Codec> codec);

    // void _handleAppFrame(Duration timestamp)
    Error _handleAppFrame(::keels::Duration timestamp);

    // bool _isFirstFrame()
    bool _isFirstFrame() const;

    // bool _hasFrameDurationPassed(Duration timestamp)
    bool _hasFrameDurationPassed(::keels::Duration timestamp) const;

    // Future<void> _decodeNextFrameAndSchedule()
    Error _decodeNextFrameAndSchedule();

    // void _scheduleAppFrame()
    Error _scheduleAppFrame();

    // void _emitFrame(ImageInfo imageInfo)
    Error _emitFrame(const ImageInfo& imageInfo);
    std::string type() override {return "MultiFrameImageStreamCompleter";}
};

} // namespace keels

#endif // IMAGE_STREAM_H