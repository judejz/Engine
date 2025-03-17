#include <iostream>
#include "flutter/lib/painting/image_stream.h"
#include "flutter/lib/painting/decoration_image.h"
#include "flutter/lib/ui/painting.h"
#include "flutter/lib/ui/capsule_future.h"
namespace keels {

// ImageStream

void ImageStream::setCompleter(std::shared_ptr<ImageStreamCompleter> value) {
  // assert(_completer == null);
  if (!(_completer == nullptr)) {
      std::cerr << "_completer is not null" << std::endl;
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
    std::cerr << "_listener is null" << std::endl;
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

ImageStreamCompleterHandle::ImageStreamCompleterHandle(std::shared_ptr<ImageStreamCompleter> completer) : _completer(completer)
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
      std::cerr << "_completer is null" << std::endl;
      return;
    }
    if (!(_completer->_keepAliveHandles > 0)) {
        std::cerr <<  "_completer->_keepAliveHandles is not > 0" << std::endl;
        return;
    }
    if (!(!_completer->_disposed)) {
      std::cerr <<  "_completer->_disposed is true" << std::endl;
      return;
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
  _checkDisposed();
  _hadAtLeastOneListener = true;
  _listeners.push_back(listener);
  if (_currentImage) {
    //try {
      //listener.onImage(_currentImage!.clone(), !_addingInitialListeners);
     listener.onImage_(*(_currentImage->clone()), !_addingInitialListeners);
    //} catch (exception, stack) {
      //reportError(
      //  context: ErrorDescription('by a synchronously-called image listener'),
      //  exception: exception,
      //  stack: stack,
      //);
  }
  if (_currentError.has_value() && listener.onError_.getCallback() != nullptr) {
    //try {
      //listener.onError!(_currentError!.exception, _currentError!.stack);
    listener.onError_(_currentError.value(), std::nullopt);
    //} catch (newException, newStack) {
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
  }
}

void ImageStreamCompleter::addEphemeralErrorListener(ImageErrorListener listener) {
    //_checkDisposed();
    _checkDisposed();
  if (_currentError.has_value()) {
    //try {
      //listener(_currentError!.exception, _currentError!.stack);
      listener(_currentError.value(), std::nullopt);  // Assuming no stack trace
    //} catch (newException, newStack) {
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
  } else if (!_currentImage) {
    _ephemeralErrorListeners.push_back(listener);
  }
}

std::shared_ptr<ImageStreamCompleterHandle> ImageStreamCompleter::keepAlive() {
    //_checkDisposed();
   _checkDisposed();
  return   std::make_shared<ImageStreamCompleterHandle>(shared_from_this());
}

void ImageStreamCompleter::removeListener(const ImageStreamListener& listener) {
    //_checkDisposed();
  _checkDisposed();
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
  _currentImage.reset();
  _disposed = true;
}

void ImageStreamCompleter::_checkDisposed() {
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
    std::cerr << "Stream has been disposed. An ImageStream is considered" <<
            "disposed once at least one listener has been added and "<<
            "subsequently all listeners have been removed and no handles are outstanding" <<
            " from the keepAlive method. To resolve this error, maintain at " <<
            "least one listener on the stream, or create an ImageStreamCompleterHandle " <<
            "from the keepAlive method, or create a new stream for the image." << std::endl;
  }
}

void ImageStreamCompleter::setImage(const ImageInfo& image) {
    //_checkDisposed();
   _checkDisposed();
    if (_currentImage) {
        _currentImage->dispose();
    }
    _currentImage = image.clone();
    _ephemeralErrorListeners.clear();
    if (_listeners.empty()) {
        return;
    }
    std::vector<ImageStreamListener> localListeners = _listeners;
    for (const auto& listener : localListeners) {
        //try {
        //listener.onImage(image.clone(), false);
      listener.onImage_(*(image.clone()), false);
        //} catch (exception, stack) {
        //reportError(
        //  context: ErrorDescription('by an image listener'),
        //  exception: exception,
        //  stack: stack,
        //);
    }
}

//@pragma('vm:notify-debugger-on-exception')
void ImageStreamCompleter::reportError(const std::string& context, std::string ec, const std::optional<std::string>& stack, bool silent)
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
          errorListener(ec, stack);
          handled = true;
        //} catch (newException, newStack) {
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
    }

    if (!handled) {
        //FlutterError.reportError(_currentError!);
        // For simplicity, we'll just print the error to stderr.
        // In a real application, you might want to log the error or handle it in some other way.
        std::cerr << "Unhandled image error: " << context << ": " << ec << std::endl;
        if (stack) {
            std::cerr << "Stack trace: " << stack.value() << std::endl;
        }
    }
}

void ImageStreamCompleter::reportImageChunkEvent(const ImageChunkEvent& event) {
    //_checkDisposed();
    _checkDisposed();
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
}

// OneFrameImageStreamCompleter

OneFrameImageStreamCompleter::OneFrameImageStreamCompleter(
  std::function<void(std::function<void(ImageInfo)>)> getImage,
  std::function<void(const std::string&)> informationCollector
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
  getImage([this, informationCollector](ImageInfo image)  {
      setImage(image);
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
  std::future<fml::RefPtr<::keels::Codec>>& codec,
  double scale,
  const std::string& debugLabel,
  std::function<void(std::function<void(const ImageChunkEvent&)>)> chunkEvents,
  std::function<void(const std::string&)> informationCollector
) : _scale(scale), _informationCollector(informationCollector) {
  this->debugLabel = debugLabel;

  std::function<void()> fn=[&](){
    auto c = codec.get();
    _handleCodecReady(c);
  };
  CapsuleFuture::RunTask(fn);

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
            chunkEvents([this](const ImageChunkEvent& event)  {
                this->reportImageChunkEvent(event);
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
void MultiFrameImageStreamCompleter::_handleCodecReady(fml::RefPtr<Codec> codec) {
  _codec = codec;
  assert(_codec);
  if (hasListeners()) {
    _decodeNextFrameAndSchedule();
  }
}

//void _handleAppFrame(Duration timestamp)
void MultiFrameImageStreamCompleter::_handleAppFrame(::keels::Duration timestamp) {
  _frameCallbackScheduled = false;
  if (!hasListeners()) {
    return;
  }
  // assert(_nextFrame != null);
  if (!(_nextFrame != nullptr)) {
        std::cerr << "_nextFrame is null" << std::endl;
        return;
    }

  if (_isFirstFrame() || _hasFrameDurationPassed(timestamp)) {
    //_emitFrame(ImageInfo(
    //  image: _nextFrame!.image.clone(),
    //  scale: _scale,
    //  debugLabel: debugLabel,
    //));
    _emitFrame(ImageInfo( _nextFrame->getImage(), _scale, debugLabel));
    _shownTimestamp = timestamp;
    _frameDuration = _nextFrame->getDuration();
    _nextFrame->getImage()->dispose();
    _nextFrame = nullptr;
    int64_t completedCycles = _framesEmitted / _codec->frameCount();
    if (_codec->repetitionCount() == -1 || completedCycles <= _codec->repetitionCount()) {
      _decodeNextFrameAndSchedule();
    }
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
}

bool MultiFrameImageStreamCompleter::_isFirstFrame() const {
  return !_frameDuration.has_value();
}

void MultiFrameImageStreamCompleter::addListener(const ImageStreamListener& listener) {
  if (!hasListeners() && (bool)_codec && (_currentImage==nullptr || _codec->frameCount() > 1)) {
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

void MultiFrameImageStreamCompleter::_decodeNextFrameAndSchedule() {
  if(_nextFrame != nullptr) {
    _nextFrame->getImage()->dispose();
  }

  ::keels::FrameInfo nf = ::keels::getNextFrame(_codec.get()).get();
  _nextFrame = std::make_unique<::keels::FrameInfo>(nf.getDuration(), nf.getImage());

  if (_codec->frameCount() == 1) {
    if (!hasListeners()) {
      return;
    }
      _emitFrame(ImageInfo(
      _nextFrame->getImage()->clone(),
      _scale,
      debugLabel
    ));
    _nextFrame->getImage()->dispose();
    _nextFrame = nullptr;
    return;
  }
  _scheduleAppFrame();
}

void MultiFrameImageStreamCompleter::_scheduleAppFrame() {
  if (_frameCallbackScheduled) {
    return;
  }
  _frameCallbackScheduled = true;
  //SchedulerBinding.instance.scheduleFrameCallback(_handleAppFrame);
    // Simulating SchedulerBinding, directly calling _handleAppFrame
    // Note: Simplified, should be handled according to Flutter's scheduling mechanism in reality
    auto time_span = std::chrono::steady_clock::now().time_since_epoch();
    _handleAppFrame(::keels::Duration(std::chrono::duration_cast<std::chrono::milliseconds>(time_span)));
}

bool MultiFrameImageStreamCompleter::_hasFrameDurationPassed(::keels::Duration timestamp) const {
    return (timestamp - _shownTimestamp) >= _frameDuration.value();
}

void MultiFrameImageStreamCompleter::_emitFrame(const ImageInfo& imageInfo) {
  setImage(imageInfo);
  _framesEmitted += 1;
}
} // namespace keels