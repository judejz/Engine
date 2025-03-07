#ifndef NETWORKIMAGE_H
#define NETWORKIMAGE_H

#include <cassert>
#include <future>
#include <map>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#include "imageProvider.h"

using _SimpleDecoderCallback =
    std::function<std::future<std::shared_ptr<Codec>>(
        std::shared_ptr<ImmutableBuffer>)>;

/// The C++ implementation of [image_provider.NetworkImage].
class NetworkImage
    : public image_provider::ImageProvider<image_provider::NetworkImage>,
      public image_provider::NetworkImage {
 public:
  /// Creates an object that fetches the image at the given URL.
  NetworkImage(
      const std::string& url,
      double scale = 1.0,
      std::optional<std::map<std::string, std::string>> headers = std::nullopt);

 public:
  const std::string url;
  const double scale;
  std::optional<std::map<std::string, std::string>> headers;

  std::future<image_provider::NetworkImage> obtainKey(
      const image_provider::ImageConfiguration& configuration) override;

  std::shared_ptr<image_provider::ImageStreamCompleter> loadBuffer(
      const image_provider::NetworkImage& key,
      const std::function<void(
          std::shared_ptr<image_provider::ImageChunkEvent>)>& decode) override;

  std::shared_ptr<image_provider::ImageStreamCompleter> loadImage(
      const image_provider::NetworkImage& key,
      const std::function<
          void(std::shared_ptr<ImmutableBuffer>,
               std::shared_ptr<image_provider::ImageDecoderCallback>)>& decode)
      override;

  static _SimpleDecoderCallback _loadAsync(
      NetworkImage key,
      std::function<void(std::shared_ptr<image_provider::ImageChunkEvent>)>
          chunkEvents,
      _SimpleDecoderCallback decode);

  bool operator==(const NetworkImage& other) const override;

  size_t getHashCode() const override;

  std::string toString() const override;

 private:
  // TODO http相关，暂不改
  // static std::shared_ptr<HttpClient> _sharedHttpClient;
  // static std::shared_ptr<HttpClient> _httpClient();
};

#endif  // NETWORKIMAGE_H