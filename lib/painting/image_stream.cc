#include <iostream>
#include "flutter/lib/painting/image_stream.h"
#include "flutter/lib/painting/decoration_image.h"
#include "flutter/lib/ui/painting.h"
namespace keels {

// ImageStream

void ImageStream::setCompleter(std::shared_ptr<ImageStreamCompleter> value) {
  // assert(_completer == null);
  if (!(_completer == nullptr)) {
        Error(Error::Code::STATE_ERROR, "_completer is not null");
  }
  _completer = value;
  if (_listeners.has_value()) {
    std::vector<ImageStreamListener> initialListeners = _listeners.value();
    _listeners.reset();
    _completer->_addingInitialListeners = true;
    for (const auto& listener : initialListeners) {
      _completer->addListener(listener);
    }
    _completer->_addingInitialListeners = false;
  }
}

void ImageStream::addListener(const ImageStreamListener& listener) {
  if (_completer != nullptr) {
    _completer->addListener(listener);
    return;
  }
  if (!_listeners.has_value()) {
    _listeners = std::vector<ImageStreamListener>();
  }
  _listeners.value().push_back(listener);
}

void ImageStream::removeListener(const ImageStreamListener& listener) {
  if (_completer != nullptr) {
    _completer->removeListener(listener);
    return;
  }
  // assert(_listeners != null);
  if (!(_listeners.has_value()))
  {
    Error(Error::Code::STATE_ERROR, "_listener is null");
  }
  auto& listeners_vec = _listeners.value();
  for (size_t i = 0; i < listeners_vec.size(); ++i) {
    if (listeners_vec[i] == listener) {
      listeners_vec.erase(listeners_vec.begin() + i);
      break;
    }
  }
}

// ImageStreamCompleterHandle

ImageStreamCompleterHandle::ImageStreamCompleterHandle(ImageStreamCompleter* completer) : _completer(completer)
{
    //ImageStreamCompleter this._completer
    _completer->_keepAliveHandles += 1;
    //if (kFlutterMemoryAllocationsEnabled) {
    //    FlutterMemoryAllocations.instance.dispatchObjectCreated(
    //        library: _flutterPaintingLibrary,
    //        className: '$ImageStreamCompleterHandle',
    //        object: this,
    //    );
    //}
}

ImageStreamCompleterHandle::~ImageStreamCompleterHandle()
{
    if (_completer)
    {
        dispose();
    }
}

void ImageStreamCompleterHandle::dispose() {
  // assert(_completer != null);
  // assert(_completer!._keepAliveHandles > 0);
  // assert(!_completer!._disposed);
    if (!(_completer != nullptr)) {
        Error(Error::Code::STATE_ERROR, "_completer is null");
    }
    if (!(_completer->_keepAliveHandles > 0)) {
        Error(Error::Code::STATE_ERROR, "_completer->_keepAliveHandles is not > 0");
    }
    if (!(!_completer->_disposed)) {
        Error(Error::Code::STATE_ERROR, "_completer->_disposed is true");
    }
  _completer->_keepAliveHandles -= 1;
  _completer->_maybeDispose();
  _completer.reset(); // Release the shared_ptr
    //if (kFlutterMemoryAllocationsEnabled) {
    //    FlutterMemoryAllocations.instance.dispatchObjectDisposed(object: this);
    //}
}

// ImageStreamCompleter

void ImageStreamCompleter::addListener(const ImageStreamListener& listener) {
    //_checkDisposed();
    auto check_disposed_err = _checkDisposed();
    if (check_disposed_err != Error::Code::OK)
    {
        return;
    }
  _hadAtLeastOneListener = true;
  _listeners.push_back(listener);
  if (_currentImage) {
    //try {
      //listener.onImage(_currentImage!.clone(), !_addingInitialListeners);
      auto err = listener.onImage_(*(_currentImage->clone()), !_addingInitialListeners);
    //} catch (exception, stack) {
    if (err != Error::Code::OK) {
      //reportError(
      //  context: ErrorDescription('by a synchronously-called image listener'),
      //  exception: exception,
      //  stack: stack,
      //);
        reportError("by a synchronously-called image listener", err.code(), std::nullopt);
    }
  }
  if (_currentError.has_value() && listener.onError_.getCallback() != nullptr) {
    //try {
      //listener.onError!(_currentError!.exception, _currentError!.stack);
      auto err = listener.onError_(_currentError.value().code(), std::nullopt); // Assuming no stack trace
    //} catch (newException, newStack) {
    if (err != Error::Code::OK) {
      //if (newException != _currentError!.exception) {
        //FlutterError.reportError(
        //  FlutterErrorDetails(
        //    exception: newException,
        //    library: 'image resource service',
        //    context: ErrorDescription('by a synchronously-called image error listener'),
        //    stack: newStack,
        //  ),
        //);
      //}
        reportError("by a synchronously-called image error listener", err.code(), std::nullopt);
    }
  }
}

void ImageStreamCompleter::addEphemeralErrorListener(ImageErrorListener listener) {
    //_checkDisposed();
    auto check_disposed_err = _checkDisposed();
    if (check_disposed_err != Error::Code::OK)
    {
        return;
    }
  if (_currentError.has_value()) {
    //try {
      //listener(_currentError!.exception, _currentError!.stack);
      auto err = listener(_currentError.value().code(), std::nullopt);  // Assuming no stack trace
    //} catch (newException, newStack) {
    if (err != Error::Code::OK) {
      //if (newException != _currentError!.exception) {
        //FlutterError.reportError(
        //  FlutterErrorDetails(
        //    exception: newException,
        //    library: 'image resource service',
        //    context: ErrorDescription('by a synchronously-called image error listener'),
        //    stack: newStack,
        //  ),
        //);
      //}
        reportError("by a synchronously-called image error listener", err.code(), std::nullopt);
    }
  } else if (!_currentImage) {
    _ephemeralErrorListeners.push_back(listener);
  }
}

ImageStreamCompleterHandle ImageStreamCompleter::keepAlive() {
    //_checkDisposed();
    auto check_disposed_err = _checkDisposed();
    if (check_disposed_err != Error::Code::OK)
    {
        return ImageStreamCompleterHandle(nullptr);
    }
  return ImageStreamCompleterHandle(this);
}

void ImageStreamCompleter::removeListener(const ImageStreamListener& listener) {
    //_checkDisposed();
    auto check_disposed_err = _checkDisposed();
    if (check_disposed_err != Error::Code::OK)
    {
        return;
    }
  for (size_t i = 0; i < _listeners.size(); ++i) {
    if (_listeners[i] == listener) {
      _listeners.erase(_listeners.begin() + i);
      break;
    }
  }
  if (_listeners.empty()) {
      std::vector<std::function<void()>>& callbacks = _onLastListenerRemovedCallbacks;
      for (const auto& callback : callbacks) {
        callback();
      }
      _onLastListenerRemovedCallbacks.clear();
      _maybeDispose();
  }
}

//mustCallSuper
void ImageStreamCompleter::_maybeDispose() {
  if (!_hadAtLeastOneListener || _disposed || !_listeners.empty() || _keepAliveHandles != 0) {
    return;
  }
  _ephemeralErrorListeners.clear();
  if (_currentImage) {
    _currentImage->dispose();
  }
  _currentImage = nullptr;
  _disposed = true;
}

Error ImageStreamCompleter::_checkDisposed() {
  if (_disposed) {
    //throw StateError(
    //  'Stream has been disposed.\n'
    //  'An ImageStream is considered disposed once at least one listener has '
    //  'been added and subsequently all listeners have been removed and no '
    //  'handles are outstanding from the keepAlive method.\n'
    //  'To resolve this error, maintain at least one listener on the stream, '
    //  'or create an ImageStreamCompleterHandle from the keepAlive '
    //  'method, or create a new stream for the image.',
    //);
    return Error(Error::Code::STATE_ERROR,
            "Stream has been disposed. An ImageStream is considered" 
            "disposed once at least one listener has been added and "
            "subsequently all listeners have been removed and no handles are outstanding"
            " from the keepAlive method. To resolve this error, maintain at "
            "least one listener on the stream, or create an ImageStreamCompleterHandle "
            "from the keepAlive method, or create a new stream for the image.");
  }
  return Error::Code::OK;
}

Error ImageStreamCompleter::setImage(const ImageInfo& image) {
    //_checkDisposed();
    auto check_disposed_err = _checkDisposed();
    if (check_disposed_err != Error::Code::OK) {
        return check_disposed_err;
    }
    if (_currentImage) {
        _currentImage->dispose();
    }
    _currentImage = image.clone();
    _ephemeralErrorListeners.clear();
    if (_listeners.empty()) {
        return Error::Code::OK;
    }
    std::vector<ImageStreamListener> localListeners = _listeners;
    for (const auto& listener : localListeners) {
        //try {
        //listener.onImage(image.clone(), false);
        auto err = listener.onImage_(*(image.clone()), false);
        //} catch (exception, stack) {
        if (err != Error::Code::OK) {
        //reportError(
        //  context: ErrorDescription('by an image listener'),
        //  exception: exception,
        //  stack: stack,
        //);
            reportError("by an image listener", err.code(), std::nullopt);
        }
    }
    return Error::Code::OK;
}

//@pragma('vm:notify-debugger-on-exception')
Error ImageStreamCompleter::reportError(const std::string& context, Error::Code ec, const std::optional<std::string>& stack, bool silent)
{
    _currentError = ec;
    std::vector<ImageErrorListener> localErrorListeners;
    for (const auto& listener : _listeners) {
        if (listener.onError_.getCallback() != nullptr) {
            localErrorListeners.push_back(listener.onError_);
        }
    }
    localErrorListeners.insert(localErrorListeners.end(), _ephemeralErrorListeners.begin(), _ephemeralErrorListeners.end());
    _ephemeralErrorListeners.clear();

    bool handled = false;
    for (const auto& errorListener : localErrorListeners) {
        //try {
            //errorListener(exception, stack);
            //handled = true;
          auto err = errorListener(ec, stack);
          if (err == Error::Code::OK)
          {
            handled = true;
          }
        //} catch (newException, newStack) {
        if (err != Error::Code::OK)
        {
            //if (newException != exception) {
                //FlutterError.reportError(
                //    FlutterErrorDetails(
                //        context: ErrorDescription('when reporting an error to an image listener'),
                //        library: 'image resource service',
                //        exception: newException,
                //        stack: newStack,
                //    ),
                //);
            //}
            reportError("when reporting an error to an image listener", err.code(), std::nullopt);
        }
    }

    if (!handled) {
        //FlutterError.reportError(_currentError!);
        // For simplicity, we'll just print the error to stderr.
        // In a real application, you might want to log the error or handle it in some other way.
        std::cerr << "Unhandled image error: " << context << ": " << std::to_string(static_cast<int>(ec)) << std::endl;
        if (stack) {
            std::cerr << "Stack trace: " << stack.value() << std::endl;
        }
    }
    return Error::Code::OK;
}

Error ImageStreamCompleter::reportImageChunkEvent(const ImageChunkEvent& event) {
    //_checkDisposed();
    auto check_disposed_err = _checkDisposed();
    if (check_disposed_err != Error::Code::OK)
    {
        return check_disposed_err;
    }
  if (hasListeners()) {
    std::vector<ImageChunkListener> localListeners;
        for (const auto& listener : _listeners) {
            if (listener.onChunk_.getCallback() != nullptr) {
                localListeners.push_back(listener.onChunk_);
            }
        }
    for (const auto& listener : localListeners) {
      //listener(event);
      listener(event);
    }
  }
    return Error::Code::OK;
}

// OneFrameImageStreamCompleter

OneFrameImageStreamCompleter::OneFrameImageStreamCompleter(
  std::function<Error(std::function<Error(ImageInfo)>)> getImage,
  std::function<Error(const std::string&)> informationCollector
) {
  // image.then<void>(setImage, onError: (Object error, StackTrace stack) {
  //   reportError(
  //     context: ErrorDescription('resolving a single-frame image stream'),
  //     exception: error,
  //     stack: stack,
  //     informationCollector: informationCollector,
  //     silent: true,
  //   );
  // });

  // Using lambda expressions to simulate Future.then and onError
  getImage([this, informationCollector](ImageInfo image) ->Error {
    return setImage(image);
  });
  //, [this, informationCollector](const std::exception& error, const std::optional<std::string>& stack) {
  //  reportError(
  //    "resolving a single-frame image stream",
  //    error,
  //    stack,
  //    true
  //  );
  //});
}

// MultiFrameImageStreamCompleter
MultiFrameImageStreamCompleter::MultiFrameImageStreamCompleter(
  std::function<Error(std::function<Error(std::unique_ptr<Codec>)>)> getCodec,
  double scale,
  const std::string& debugLabel,
  std::function<Error(std::function<Error(const ImageChunkEvent&)>)> chunkEvents,
  std::function<Error(const std::string&)> informationCollector
) : _scale(scale), _informationCollector(informationCollector) {
  this->debugLabel = debugLabel;

  // codec.then<void>(_handleCodecReady, onError: (Object error, StackTrace stack) {
  //   reportError(
  //     context: ErrorDescription('resolving an image codec'),
  //     exception: error,
  //     stack: stack,
  //     informationCollector: informationCollector,
  //     silent: true,
  //   );
  // });
    getCodec([this](std::unique_ptr<Codec> codec)->Error {
        return _handleCodecReady(std::move(codec));
    });

  //if (chunkEvents != null) {
  //  _chunkSubscription = chunkEvents.listen(reportImageChunkEvent,
  //    onError: (Object error, StackTrace stack) {
  //      reportError(
  //        context: ErrorDescription('loading an image'),
  //        exception: error,
  //        stack: stack,
  //        informationCollector: informationCollector,
  //        silent: true,
  //      );
  //    },
  //  );
  //}
    if (chunkEvents)
    {
        _chunkSubscription = [this, chunkEvents]() -> void {
            chunkEvents([this](const ImageChunkEvent& event) -> Error {
                return this->reportImageChunkEvent(event);
                });
        };
    }
}

MultiFrameImageStreamCompleter::~MultiFrameImageStreamCompleter() {
  _timerCancelled = true;
  if (_timer && _timer->joinable()) {
    _timerCv.notify_all(); // Notify the timer thread to exit
    _timer->join();
  }
}

//void _handleCodecReady(ui.Codec codec)
Error MultiFrameImageStreamCompleter::_handleCodecReady(std::unique_ptr<Codec> codec) {
  _codec = std::move(codec);
  // assert(_codec != null);
    if (!(_codec != nullptr)) {
        return Error(Error::Code::STATE_ERROR, "_codec is null");
    }
  if (hasListeners()) {
    _decodeNextFrameAndSchedule();
  }
  return Error::Code::OK;
}

//void _handleAppFrame(Duration timestamp)
Error MultiFrameImageStreamCompleter::_handleAppFrame(::keels::Duration timestamp) {
  _frameCallbackScheduled = false;
  if (!hasListeners()) {
    return Error::Code::OK;
  }
  // assert(_nextFrame != null);
  if (!(_nextFrame != nullptr)) {
        return Error(Error::Code::STATE_ERROR, "_nextFrame is null");
    }

  if (_isFirstFrame() || _hasFrameDurationPassed(timestamp)) {
    //_emitFrame(ImageInfo(
    //  image: _nextFrame!.image.clone(),
    //  scale: _scale,
    //  debugLabel: debugLabel,
    //));
      auto err = _emitFrame(ImageInfo(
          ::keels::Image(_nextFrame->getImage()).clone(),
          _scale,
          debugLabel
      ));
      if (err != Error::Code::OK)
      {
          return err;
      }
    _shownTimestamp = timestamp;
    _frameDuration = _nextFrame->getDuration();
    _nextFrame->getImage()->dispose();
    _nextFrame = nullptr;
    int64_t completedCycles = _framesEmitted / _codec->frameCount();
    if (_codec->repetitionCount() == -1 || completedCycles <= _codec->repetitionCount()) {
      _decodeNextFrameAndSchedule();
    }
    return Error::Code::OK;
  }

  auto ms =  _frameDuration.value() - (timestamp - _shownTimestamp);
  std::chrono::nanoseconds  delay(ms.inMicroseconds() * 1000);
  _timer = std::make_shared<std::thread>([this, delay]() {
    std::unique_lock<std::mutex> lock(_timerMutex);
    if (_timerCv.wait_for(lock, delay, [this] { return _timerCancelled; })) {
      return; // Timer was cancelled, return directly
    }
    _scheduleAppFrame();
  });
    return Error::Code::OK;
}

bool MultiFrameImageStreamCompleter::_isFirstFrame() const {
  return !_frameDuration.has_value();
}

void MultiFrameImageStreamCompleter::addListener(const ImageStreamListener& listener) {
  if (!hasListeners() && _codec != nullptr && (_currentImage==nullptr || _codec->frameCount() > 1)) {
    _decodeNextFrameAndSchedule();
  }
  ImageStreamCompleter::addListener(listener);
}

void MultiFrameImageStreamCompleter::removeListener(const ImageStreamListener& listener) {
  ImageStreamCompleter::removeListener(listener);
  if (!hasListeners()) {
    _timerCancelled = true;
    if (_timer) {
      _timerCv.notify_all(); // Ensure the timer thread can exit
    }
  }
}
void MultiFrameImageStreamCompleter::_maybeDispose() {
    ImageStreamCompleter::_maybeDispose();
    if (_disposed) {
        if (_chunkSubscription)
        {
            _chunkSubscription.value()();
            _chunkSubscription.reset();
        }
    }
}

Error MultiFrameImageStreamCompleter::_decodeNextFrameAndSchedule() {
  if(_nextFrame != nullptr) {
    _nextFrame->getImage()->dispose2();
  }

  if(_codec==nullptr) {
    return Error::Code::OK;
  }

  ::keels::FrameInfo nf = ::keels::getNextFrame(_codec.get()).get();
  _nextFrame = std::make_unique<::keels::FrameInfo>(nf.getDuration(), nf.getImage());

  if (_codec->frameCount() == 1) {
    if (!hasListeners()) {
      return Error::Code::OK;
    }
     auto err = _emitFrame(ImageInfo(
      std::make_shared<::keels::Image>(_nextFrame->getImage())->clone(),
      _scale,
      debugLabel
    ));
    if (err != Error::Code::OK) {
        return err;
    }
    _nextFrame->getImage()->dispose2();
    _nextFrame = nullptr;
    return Error::Code::OK;
  }
  _scheduleAppFrame();
    return Error::Code::OK;
}

Error MultiFrameImageStreamCompleter::_scheduleAppFrame() {
  if (_frameCallbackScheduled) {
    return Error::Code::OK;
  }
  _frameCallbackScheduled = true;
  //SchedulerBinding.instance.scheduleFrameCallback(_handleAppFrame);
    // Simulating SchedulerBinding, directly calling _handleAppFrame
    // Note: Simplified, should be handled according to Flutter's scheduling mechanism in reality
    auto time_span = std::chrono::steady_clock::now().time_since_epoch();
    _handleAppFrame(::keels::Duration(std::chrono::duration_cast<std::chrono::milliseconds>(time_span)));
    return Error::Code::OK;
}

bool MultiFrameImageStreamCompleter::_hasFrameDurationPassed(::keels::Duration timestamp) const {
    return (timestamp - _shownTimestamp) >= _frameDuration.value();
}

Error MultiFrameImageStreamCompleter::_emitFrame(const ImageInfo& imageInfo) {
  auto err = setImage(imageInfo);
  if (err != Error::Code::OK)
  {
      return err;
  }
  _framesEmitted += 1;
  return Error::Code::OK;
}
} // namespace keels