#ifndef IMAGE_PROVIDER_H
#define IMAGE_PROVIDER_H

#include <functional>
#include <future>
#include <iostream>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include "flutter/lib/ui/painting.h"
#include "flutter/lib/ui/text_glyphinfo.h"
namespace keels {
class ImageConfiguration {
 public:
  ImageConfiguration(std::optional<std::string> bundle = std::nullopt,
                     std::optional<double> devicePixelRatio = std::nullopt,
                     std::optional<std::string> locale = std::nullopt,
                     TextDirection textDirection = TextDirection::UNSET,
                     std::optional<Size> size = std::nullopt,
                     std::optional<std::string> platform = std::nullopt);

  std::optional<std::string> bundle;
  std::optional<double> devicePixelRatio;
  std::optional<std::string> locale;
  TextDirection textDirection;
  std::optional<Size> size;
  std::optional<std::string> platform;

  static const ImageConfiguration empty;

  bool operator==(const ImageConfiguration& other) const;
  bool operator!=(const ImageConfiguration& other) const;

  std::string toString() const;
};

class ImageStream;

class ImageProvider {
 public:
  virtual ~ImageProvider() = default;

  virtual std::shared_ptr<ImageStream> resolve(
      const ImageConfiguration& configuration) = 0;

  // [TODO] obtainKey has a different return type in AssetImage class, dart2cpp
  // canot implement the function Because the definition of ImageProvider class
  // is '@optionalTypeArgs' in dart virtual std::future<std::string>
  // obtainKey(const ImageConfiguration& configuration) = 0;

  virtual std::shared_ptr<ImageStream> createStream(
      const ImageConfiguration& configuration);

  virtual void resolveStreamForKey(
      const ImageConfiguration& configuration,
      std::shared_ptr<ImageStream> stream,
      const std::string& key,
      std::function<void(std::exception_ptr)> handleError) = 0;

  virtual std::shared_ptr<ImageStream> loadImage(
      const std::string& key,
      std::function<std::future<void>(std::string)> decode) = 0;
};

class AssetBundleImageProvider : public ImageProvider {
 public:
  AssetBundleImageProvider(const std::string& assetName,
                           double scale = 1.0,
                           std::optional<std::string> bundle = std::nullopt,
                           std::optional<std::string> package = std::nullopt);

  std::string assetName;
  double scale;
  std::optional<std::string> bundle;
  std::optional<std::string> package;

  std::string getKeyName() const;

  std::shared_ptr<ImageStream> resolve(
      const ImageConfiguration& configuration) override;

  // [TODO] obtainKey has a different return type in AssetImage class, see the
  // definition of ImageProvider class for details std::future<std::string>
  // obtainKey(const ImageConfiguration& configuration) override;
  std::future<std::string> obtainKey(const ImageConfiguration& configuration);

  void resolveStreamForKey(
      const ImageConfiguration& configuration,
      std::shared_ptr<ImageStream> stream,
      const std::string& key,
      std::function<void(std::exception_ptr)> handleError) override;

  std::shared_ptr<ImageStream> loadImage(
      const std::string& key,
      std::function<std::future<void>(std::string)> decode) override;
};

class ImageProviderNetworkImage{};
using DecoderBufferCallback =
    std::function<std::future<Codec>(const ImmutableBuffer& buffer,
                                     int cacheWidth,
                                     int cacheHeight,
                                     bool allowUpscaling)>;

using ImageProviderImageDecoderCallback = std::function<std::future<Codec>(
    const ImmutableBuffer& buffer,
    const TargetImageSizeCallback& getTargetSize)>;

}  // namespace keels
#endif  // IMAGE_PROVIDER_H